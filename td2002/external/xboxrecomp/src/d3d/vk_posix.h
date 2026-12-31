/*
 * vk_posix.h - what nv2a_pb_vk.c and its tween header use of Win32, on Linux
 * (XBOXRECOMP_VK_POSIX). Included by nv2a_pb_vk.c alone, after everything
 * else: it puts plain pthread locks behind the slim-lock names, since the
 * presenter's thread waits on a condition with its lock held and the
 * toolkit's POSIX SRWLOCK is a rwlock, which cannot do that.
 */
#ifndef VK_POSIX_H
#define VK_POSIX_H

#include <errno.h>
#include <pthread.h>
#include <strings.h>
#include <time.h>
#include <unistd.h>

#undef SRWLOCK_INIT
#undef CONDITION_VARIABLE_INIT
#define SRWLOCK                     pthread_mutex_t
#define SRWLOCK_INIT                PTHREAD_MUTEX_INITIALIZER
#define CONDITION_VARIABLE          pthread_cond_t
#define CONDITION_VARIABLE_INIT     PTHREAD_COND_INITIALIZER
#define AcquireSRWLockExclusive(l)  ((void)pthread_mutex_lock(l))
#define ReleaseSRWLockExclusive(l)  ((void)pthread_mutex_unlock(l))
#define WakeConditionVariable(c)    ((void)pthread_cond_signal(c))
#define WakeAllConditionVariable(c) ((void)pthread_cond_broadcast(c))
#define SleepConditionVariableSRW(c, l, ms, flags) vkp_cond_wait(c, l, ms)
#define InterlockedExchange64(p, v) __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST)
#ifndef _stricmp
#define _stricmp strcasecmp
#endif

/* 0 when the time ran out, as SleepConditionVariableSRW. */
static inline int vkp_cond_wait(pthread_cond_t *c, pthread_mutex_t *l, unsigned ms)
{
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    t.tv_sec += ms / 1000u;
    t.tv_nsec += (long)(ms % 1000u) * 1000000L;
    if (t.tv_nsec >= 1000000000L) {
        t.tv_sec++;
        t.tv_nsec -= 1000000000L;
    }
    return pthread_cond_timedwait(c, l, &t) != ETIMEDOUT;
}

static inline void vkp_sleep_ms(double ms)
{
    struct timespec t;
    if (ms <= 0)
        return;
    t.tv_sec = (time_t)(ms / 1000.0);
    t.tv_nsec = (long)((ms - (double)t.tv_sec * 1000.0) * 1e6);
    while (clock_nanosleep(CLOCK_MONOTONIC, 0, &t, &t) == EINTR)
        ;
}

#endif /* VK_POSIX_H */
