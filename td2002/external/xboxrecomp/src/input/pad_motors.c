/* pad_motors.c: the four motors of an Xbox One or Series controller.
 *
 * Two ways out, both part of Windows 10 and 11:
 *   - Windows.Gaming.Input's Gamepad.Vibration, for a cable and the Xbox
 *     Wireless Adapter, and for Bluetooth where the second is not offered;
 *   - over Bluetooth, the pad's own vibration report (id 3), written to its
 *     HID device when that takes one. It names its duration, so it also ends
 *     by itself.
 * One thread owns both. The callers only store levels, each with a time it
 * ends at, so a stalled or crashed game cannot leave a motor on. */
#ifdef _WIN32
#define COBJMACROS
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <initguid.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <roapi.h>
#include <winstring.h>
#include <windows.gaming.input.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "pad_motors.h"

#define PORTS 4
typedef __x_ABI_CWindows_CGaming_CInput_CIGamepad WGamepad;
typedef __x_ABI_CWindows_CGaming_CInput_CIGamepadStatics WStatics;
typedef __FIVectorView_1_Windows__CGaming__CInput__CGamepad WView;

static struct motor_port {
    int present, gen;                   /* gen: another pad than before */
    uint16_t level[4];                  /* grips left, right; triggers left, right */
    ULONGLONG until[4];
    float axis[6];
} s_port[PORTS];
static LONG s_ready[PORTS];
static CRITICAL_SECTION s_lock;
static INIT_ONCE s_once = INIT_ONCE_STATIC_INIT;
static HANDLE s_wake, s_still;
static LONG s_stop;

/* the thread's own */
static struct out {
    int gen, how, bluetooth;            /* how: 0 none, 1 Windows, 2 HID */
    WGamepad *pad;
    HANDLE hid;
    unsigned len;
    int sent[4];
    ULONGLONG at;
} s_out[PORTS];
static WStatics *s_wgi;
static HANDLE s_hid_event;

/* ── finding the pads ─────────────────────────────────────────────────── */

static void wgi_open(void)
{
    HMODULE m = LoadLibraryW(L"combase.dll");
    HRESULT (WINAPI *init)(RO_INIT_TYPE) = m ? (void *)GetProcAddress(m, "RoInitialize") : NULL;
    HRESULT (WINAPI *get)(HSTRING, REFIID, void **) = m ? (void *)GetProcAddress(m, "RoGetActivationFactory") : NULL;
    HRESULT (WINAPI *ref)(PCWSTR, UINT32, HSTRING_HEADER *, HSTRING *) =
        m ? (void *)GetProcAddress(m, "WindowsCreateStringReference") : NULL;
    static const WCHAR name[] = L"Windows.Gaming.Input.Gamepad";
    HSTRING_HEADER h;
    HSTRING s;
    HRESULT hr = E_NOINTERFACE;

    if (init && get && ref) {
        init(RO_INIT_MULTITHREADED);
        hr = ref(name, (UINT32)wcslen(name), &h, &s);
        if (SUCCEEDED(hr))
            hr = get(s, &IID___x_ABI_CWindows_CGaming_CInput_CIGamepadStatics, (void **)&s_wgi);
    }
    if (FAILED(hr)) {
        s_wgi = NULL;
        fprintf(stderr, "[INPUT] trigger motors: Windows.Gaming.Input is not there (%08lx)\n", (long)hr);
    }
}

/* The pads Windows lists, each with a reference. */
static int wgi_list(WGamepad *pads[8])
{
    WView *v = NULL;
    UINT32 n = 0, i;
    int got = 0;

    if (!s_wgi || FAILED(s_wgi->lpVtbl->get_Gamepads(s_wgi, &v)) || !v)
        return 0;
    v->lpVtbl->get_Size(v, &n);
    for (i = 0; i < n && got < 8; i++)
        if (SUCCEEDED(v->lpVtbl->GetAt(v, i, &pads[got])) && pads[got])
            got++;
    v->lpVtbl->Release(v);
    return got;
}

static float wgi_apart(WGamepad *p, const float a[6])
{
    __x_ABI_CWindows_CGaming_CInput_CGamepadReading r;
    float d;

    if (FAILED(p->lpVtbl->GetCurrentReading(p, &r)))
        return 9.0f;
    d = fabsf((float)r.LeftThumbstickX - a[0]);
    d = fmaxf(d, fabsf((float)r.LeftThumbstickY - a[1]));
    d = fmaxf(d, fabsf((float)r.RightThumbstickX - a[2]));
    d = fmaxf(d, fabsf((float)r.RightThumbstickY - a[3]));
    d = fmaxf(d, fabsf((float)r.LeftTrigger - a[4]));
    return fmaxf(d, fabsf((float)r.RightTrigger - a[5]));
}

/* The port's pad among those. One pad is the one; of several, the one that
 * reads the same while this port's is being used and no other does. */
static WGamepad *wgi_find(const struct motor_port *p)
{
    WGamepad *pads[8], *hit = NULL;
    int n = wgi_list(pads), i, best = -1, near_ones = 0;
    float use = 0.0f;

    if (n == 1) {
        best = 0;
    } else if (n > 1) {
        for (i = 0; i < 6; i++)
            use = fmaxf(use, fabsf(p->axis[i]));
        for (i = 0; use > 0.4f && i < n; i++) {
            float d = wgi_apart(pads[i], p->axis);

            if (d < 0.12f)
                best = i;
            near_ones += d < 0.35f;
        }
        if (near_ones != 1)
            best = -1;
    }
    for (i = 0; i < n; i++)
        if (i == best)
            hit = pads[i];
        else
            pads[i]->lpVtbl->Release(pads[i]);
    return hit;
}

/* The one Microsoft pad on Bluetooth that takes output reports. *bt: how
 * many there are on Bluetooth at all. */
static HANDLE hid_find(unsigned *len, int *bt)
{
    HMODULE m = LoadLibraryW(L"hid.dll");
    void (WINAPI *guid)(GUID *) = m ? (void *)GetProcAddress(m, "HidD_GetHidGuid") : NULL;
    BOOLEAN (WINAPI *attr)(HANDLE, HIDD_ATTRIBUTES *) = m ? (void *)GetProcAddress(m, "HidD_GetAttributes") : NULL;
    BOOLEAN (WINAPI *prep)(HANDLE, PHIDP_PREPARSED_DATA *) = m ? (void *)GetProcAddress(m, "HidD_GetPreparsedData") : NULL;
    BOOLEAN (WINAPI *drop)(PHIDP_PREPARSED_DATA) = m ? (void *)GetProcAddress(m, "HidD_FreePreparsedData") : NULL;
    NTSTATUS (WINAPI *caps)(PHIDP_PREPARSED_DATA, HIDP_CAPS *) = m ? (void *)GetProcAddress(m, "HidP_GetCaps") : NULL;
    HANDLE got = INVALID_HANDLE_VALUE;
    SP_DEVICE_INTERFACE_DATA d = { sizeof d, { 0 }, 0, 0 };
    HDEVINFO set;
    GUID g;
    DWORD i;
    int many = 0;

    *bt = 0;
    if (!guid || !attr || !prep || !drop || !caps)
        return got;
    guid(&g);
    set = SetupDiGetClassDevsW(&g, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE)
        return got;
    for (i = 0; SetupDiEnumDeviceInterfaces(set, NULL, &g, i, &d); i++) {
        union { SP_DEVICE_INTERFACE_DETAIL_DATA_W d; BYTE room[1200]; } u;
        HIDD_ATTRIBUTES a = { sizeof a, 0, 0, 0 };
        PHIDP_PREPARSED_DATA pp;
        HIDP_CAPS c = { 0 };
        HANDLE h;

        u.d.cbSize = sizeof u.d;
        if (!SetupDiGetDeviceInterfaceDetailW(set, &d, &u.d, sizeof u, NULL, NULL))
            continue;
        _wcslwr(u.d.DevicePath);
        if (!wcsstr(u.d.DevicePath, L"00001812-0000-1000-8000-00805f9b34fb")
                && !wcsstr(u.d.DevicePath, L"00001124-0000-1000-8000-00805f9b34fb"))
            continue;
        h = CreateFileW(u.d.DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        if (attr(h, &a) && a.VendorID == 0x045E && prep(h, &pp)) {
            caps(pp, &c);
            drop(pp);
        }
        CloseHandle(h);
        /* generic desktop: game pad (or joystick) */
        if (c.UsagePage != 1 || (c.Usage != 5 && c.Usage != 4))
            continue;
        ++*bt;
        if (c.OutputReportByteLength < 9 || c.OutputReportByteLength > 64)
            continue;
        h = CreateFileW(u.d.DevicePath, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                        OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        if (many++) {
            CloseHandle(h);
            continue;
        }
        got = h;
        *len = c.OutputReportByteLength;
    }
    SetupDiDestroyDeviceInfoList(set);
    if (many > 1) {                     /* which is whose is not known */
        CloseHandle(got);
        got = INVALID_HANDLE_VALUE;
    }
    return got;
}

/* ── sending ──────────────────────────────────────────────────────────── */

static void out_close(int port)
{
    struct out *o = &s_out[port];

    InterlockedExchange(&s_ready[port], 0);
    if (o->pad)
        o->pad->lpVtbl->Release(o->pad);
    if (o->how == 2)
        CloseHandle(o->hid);
    memset(o, 0, sizeof *o);
}

static void out_open(int port, const struct motor_port *p, int alone, int no_hid)
{
    struct out *o = &s_out[port];
    int bt = 0;
    HANDLE h = alone ? hid_find(&o->len, &bt) : INVALID_HANDLE_VALUE;

    o->bluetooth = bt > 0;
    if (h != INVALID_HANDLE_VALUE && !no_hid) {
        o->hid = h;
        o->how = 2;
    } else {
        if (h != INVALID_HANDLE_VALUE)
            CloseHandle(h);
        o->pad = wgi_find(p);
        o->how = o->pad != NULL;
    }
    if (!o->how)
        return;
    fprintf(stderr, "[INPUT] trigger motors: port=%d by %s%s\n", port,
            o->how == 2 ? "its own report" : "Windows.Gaming.Input", o->bluetooth ? ", Bluetooth" : "");
    fflush(stderr);
    InterlockedExchange(&s_ready[port], 1);
}

static FILE *s_dry;
static INIT_ONCE s_dry_once = INIT_ONCE_STATIC_INIT;

static BOOL CALLBACK dry_init(PINIT_ONCE once, PVOID arg, PVOID *ctx)
{
    const char *p = getenv("RECOMP_MOTORS_DRY");

    (void)once; (void)arg; (void)ctx;
    if (p && *p && !(s_dry = fopen(p, "a")))
        s_dry = stderr;                 /* asked for: never fall back to the pad */
    return TRUE;
}

int xbox_MotorsDry(void)
{
    InitOnceExecuteOnce(&s_dry_once, dry_init, NULL, NULL);
    return s_dry != NULL;
}

static int out_send(struct out *o, const int v[4])
{
    static int told;

    if (xbox_MotorsDry()) {
        fprintf(s_dry, "%lu way %d grips %d %d triggers %d %d\n", (unsigned long)GetTickCount(),
                o->how, v[0], v[1], v[2], v[3]);
        fflush(s_dry);
        return 1;
    }
    if (!told && (v[2] || v[3])) {
        told = 1;
        fprintf(stderr, "[INPUT] trigger motors: first level sent (%d %d)\n", v[2], v[3]);
        fflush(stderr);
    }
    if (o->how == 1) {
        __x_ABI_CWindows_CGaming_CInput_CGamepadVibration w;

        w.LeftMotor = v[0] / 100.0;
        w.RightMotor = v[1] / 100.0;
        w.LeftTrigger = v[2] / 100.0;
        w.RightTrigger = v[3] / 100.0;
        return SUCCEEDED(o->pad->lpVtbl->put_Vibration(o->pad, w));
    } else {
        /* id, motors on, triggers, grips, then 10 ms units: on, wait, again */
        BYTE b[64] = { 0x03, 0x0F, (BYTE)v[2], (BYTE)v[3], (BYTE)v[0], (BYTE)v[1], 40, 0, 0 };
        OVERLAPPED ov = { 0 };
        DWORD n = 0;

        ov.hEvent = s_hid_event;
        ResetEvent(s_hid_event);
        if (WriteFile(o->hid, b, o->len, NULL, &ov))
            return 1;
        if (GetLastError() != ERROR_IO_PENDING)
            return 0;
        if (WaitForSingleObject(s_hid_event, 250) == WAIT_OBJECT_0)
            return GetOverlappedResult(o->hid, &ov, &n, FALSE) != 0;
        CancelIoEx(o->hid, &ov);
        GetOverlappedResult(o->hid, &ov, &n, TRUE);
        return 0;
    }
}

static DWORD WINAPI motor_thread(LPVOID arg)
{
    static int no_hid[PORTS], fails[PORTS];
    ULONGLONG look = 0;

    (void)arg;
    wgi_open();
    s_hid_event = CreateEventW(NULL, TRUE, FALSE, NULL);
    for (;;) {
        struct motor_port in[PORTS];
        ULONGLONG now;
        int i, k, busy = 0, alone, here = 0, stop = InterlockedCompareExchange(&s_stop, 0, 0) != 0;

        EnterCriticalSection(&s_lock);
        memcpy(in, s_port, sizeof in);
        LeaveCriticalSection(&s_lock);
        now = GetTickCount64();
        for (i = 0; i < PORTS; i++)
            here += in[i].present;
        alone = here == 1;
        for (i = 0; i < PORTS; i++) {
            struct out *o = &s_out[i];
            int v[4], on = 0, same;

            if (o->how && (!in[i].present || o->gen != in[i].gen)) {
                out_close(i);
                no_hid[i] = 0;
            }
            if (!in[i].present || stop) {
                if (!o->how)
                    continue;
            } else if (!o->how) {
                if (now < look)
                    continue;
                out_open(i, &in[i], alone, no_hid[i]);
                o->gen = in[i].gen;
                if (!o->how)
                    continue;
            }
            for (k = 0; k < 4; k++) {
                v[k] = !stop && now < in[i].until[k] ? (in[i].level[k] * 100 + 32767) / 65535 : 0;
                on |= v[k];
            }
            busy |= on;
            same = !memcmp(v, o->sent, sizeof v);
            if (same && (!on || now - o->at < 200))
                continue;
            busy = 1;
            if (!stop && now - o->at < (o->bluetooth ? 50u : 15u))
                continue;
            o->at = now;
            if (out_send(o, v)) {
                memcpy(o->sent, v, sizeof v);
                fails[i] = 0;
            } else if (++fails[i] >= 3) {       /* try the other way, or again */
                fprintf(stderr, "[INPUT] trigger motors: port=%d refused, looking again\n", i);
                no_hid[i] |= o->how == 2;
                fails[i] = 0;
                out_close(i);
            }
        }
        if (now >= look)
            look = now + (here > 1 ? 400 : 2000);
        if (stop)
            SetEvent(s_still);
        WaitForSingleObject(s_wake, busy ? 8 : here ? 400 : INFINITE);
    }
    return 0;
}

static BOOL CALLBACK motors_init(PINIT_ONCE once, PVOID arg, PVOID *ctx)
{
    HANDLE t;

    (void)once; (void)arg; (void)ctx;
    InitializeCriticalSection(&s_lock);
    s_wake = CreateEventW(NULL, FALSE, FALSE, NULL);
    s_still = CreateEventW(NULL, FALSE, FALSE, NULL);
    t = CreateThread(NULL, 0, motor_thread, NULL, 0, NULL);
    if (t)
        CloseHandle(t);
    atexit(xbox_MotorsStop);
    return TRUE;
}

/* ── the callers' side ────────────────────────────────────────────────── */

static LONG s_started;

void xbox_MotorsPad(int port, int present)
{
    if (port < 0 || port >= PORTS || (!present && !s_started))
        return;
    InitOnceExecuteOnce(&s_once, motors_init, NULL, NULL);
    InterlockedExchange(&s_started, 1);
    EnterCriticalSection(&s_lock);
    {
        int gen = s_port[port].gen + 1;

        memset(&s_port[port], 0, sizeof s_port[port]);
        s_port[port].gen = gen;
        s_port[port].present = present;
    }
    LeaveCriticalSection(&s_lock);
    SetEvent(s_wake);
}

int xbox_MotorsReady(int port)
{
    return port >= 0 && port < PORTS && InterlockedCompareExchange(&s_ready[port], 0, 0) != 0;
}

static void motors_set(int port, int first, uint16_t l, uint16_t r, unsigned ms)
{
    struct motor_port *p;
    ULONGLONG until = GetTickCount64() + ms;
    int changed;

    if (port < 0 || port >= PORTS || !s_started)
        return;
    p = &s_port[port];
    EnterCriticalSection(&s_lock);
    changed = p->level[first] != l || p->level[first + 1] != r;
    p->level[first] = l;
    p->level[first + 1] = r;
    p->until[first] = p->until[first + 1] = until;
    LeaveCriticalSection(&s_lock);
    if (changed)
        SetEvent(s_wake);
}

void xbox_MotorsGrips(int port, uint16_t l, uint16_t r, unsigned ms) { motors_set(port, 0, l, r, ms); }
void xbox_MotorsTriggers(int port, uint16_t l, uint16_t r, unsigned ms) { motors_set(port, 2, l, r, ms); }

void xbox_MotorsReading(int port, const float axis[6])
{
    if (port < 0 || port >= PORTS || !s_started || xbox_MotorsReady(port))
        return;
    EnterCriticalSection(&s_lock);
    memcpy(s_port[port].axis, axis, sizeof s_port[port].axis);
    LeaveCriticalSection(&s_lock);
}

void xbox_MotorsDrySdl(int port, uint16_t l, uint16_t r)
{
    fprintf(s_dry, "%lu sdl %d grips %u %u\n", (unsigned long)GetTickCount(), port, l, r);
    fflush(s_dry);
}

void xbox_MotorsStop(void)
{
    if (!s_started || InterlockedExchange(&s_stop, 1))
        return;
    SetEvent(s_wake);
    WaitForSingleObject(s_still, 300);
}
#endif
