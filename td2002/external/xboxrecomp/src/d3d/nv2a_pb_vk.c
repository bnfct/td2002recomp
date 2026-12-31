/**
 * A Vulkan backend for the pushbuffer executor (struct nv2a_pb_backend).
 *
 * RECOMP_PB_BACKEND=vulkan. The executor (src/kernel/nv2a_pb_exec.c) decodes
 * the title's pushbuffer into the state in nv2a_pb_state.h and calls the
 * hooks of struct nv2a_pb_backend; this file answers them with Vulkan 1.3
 * directly: no D3D11, no DXVK. What a batch means (its target, stages,
 * hor+ placement, visibility tests) follows nv2a_pb_d3d11.c rule for rule,
 * and the comments there explain the rules; how it reaches the GPU is this
 * file's own:
 *
 *   shaders    the HLSL the D3D11 backend generates, compiled to SPIR-V by
 *              dxcompiler.dll (vk_dxc.c) and kept in <HDD root>/ShaderCache/spirv
 *   pipelines  made per (program, pixel shader, stream formats, blend,
 *              topology class, depth attachment); everything else is dynamic
 *              state. VkPipelineCache is kept beside the SPIR-V.
 *   passes     dynamic rendering, opened by the first draw or clear of a
 *              target and closed only by a target switch, a copy, a barrier
 *              or a submit
 *   memory     streams, indices, constants and texels go through host-visible
 *              chunks recycled once the GPU has passed them; images share
 *              device memory blocks
 *   uploads    a texture not yet drawn with in this batch of commands is
 *              filled in a command buffer of its own that runs first, so an
 *              upload does not break the pass being drawn
 *   present    the frame goes through one pass (scale, gamma ramp) straight
 *              into the swapchain image, the overlay on top
 *
 * Needs Vulkan 1.3 and VK_KHR_push_descriptor. Without them, or without
 * the shader compiler, registration hands over to the D3D11 backend.
 *
 * Not drawn here: render.ao, present.shader, textures.detile, the mods' 3D
 * debug draw and the tex_mag / px traces (D3D11 keeps them).
 *
 * Everything runs on the NV2A ack thread, but launch_picture (see there)
 * and, with present.fps other than 60, the presenter of nv2a_pb_vk_tween.h.
 */
#if (defined(_WIN32) && defined(XBOXRECOMP_WIN_SDL3)) || defined(XBOXRECOMP_VK_POSIX)

#ifdef __SSE2__
#include <emmintrin.h>
#endif
#define VK_NO_PROTOTYPES
#if defined(_WIN32)
#include <windows.h>
#define VK_USE_PLATFORM_WIN32_KHR
#endif
#include <vulkan/vulkan.h>
#if !defined(_WIN32)
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include "win32_compat.h"
#include "vk_posix.h"
#include "video/fb_present_swap.h"
#endif
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A Vulkan struct is named by its type and otherwise zero. */
#pragma clang diagnostic ignored "-Wmissing-field-initializers"

#include "recomp_env.h"
#include "pb_backend.h"
#include "img_dump.h"
#include "d3d8_vsh_parse.h"
#include "d3d8_combiners_parse.h"
#include "d3d8_hlsl.h"
#include "d3d8_swizzle.h"
#include "nv2a_basic_hlsl.h"
#include "nv2a_pb_state.h"
#include "nv2a_2d.h"
#include "nv2a_backend_common.h"
#include "../kernel/kernel_launch.h"
#include "nv2a_pb_cost.h"
#include "nv2a_stats.h"
#include "nv2a_tex_dump.h"
#include "nv2a_tex_pack.h"
#include "nv2a_tex_redraw.h"
#include "nv2a_host_image.h"
#ifdef XBOXRECOMP_ENHANCE
#include "nv2a_overlay.h"
#endif
#include "shader_cache.h"
#include "d3d11_host.h"
#include "vk_dxc.h"
#include "xbox_memory_layout.h"

#define LOGP "[vulkan] "

/* kernel_path.c: <HDD root>/ShaderCache, which the SPIR-V cache sits under. */
int xbox_path_shader_cache(char *out, size_t n);

/* ---- entry points ---------------------------------------------------------- */

#if defined(_WIN32)
#define VK_WIN32_FNS(X) X(vkCreateWin32SurfaceKHR) X(vkGetPhysicalDeviceWin32PresentationSupportKHR)
#define VK_CAN_PRESENT(pd, family) vkGetPhysicalDeviceWin32PresentationSupportKHR(pd, family)
#else
#define VK_WIN32_FNS(X)
#define VK_CAN_PRESENT(pd, family) SDL_Vulkan_GetPresentationSupport(s_inst, pd, family)
#endif
#define VK_INSTANCE_FNS(X) \
    X(vkDestroyInstance) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) \
    X(vkGetPhysicalDeviceFeatures2) X(vkGetPhysicalDeviceMemoryProperties) \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkEnumerateDeviceExtensionProperties) \
    X(vkCreateDevice) X(vkGetDeviceProcAddr) VK_WIN32_FNS(X) \
    X(vkGetPhysicalDeviceSurfaceSupportKHR) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR)

#define VK_DEVICE_FNS(X) \
    X(vkGetDeviceQueue) X(vkDeviceWaitIdle) X(vkQueueSubmit2) X(vkQueuePresentKHR) \
    X(vkAllocateMemory) X(vkFreeMemory) X(vkMapMemory) \
    X(vkCreateBuffer) X(vkDestroyBuffer) X(vkGetBufferMemoryRequirements) X(vkBindBufferMemory) \
    X(vkCreateImage) X(vkDestroyImage) X(vkGetImageMemoryRequirements) X(vkBindImageMemory) \
    X(vkCreateImageView) X(vkDestroyImageView) X(vkCreateSampler) \
    X(vkCreateShaderModule) X(vkDestroyShaderModule) \
    X(vkCreateDescriptorSetLayout) X(vkCreatePipelineLayout) X(vkCreateGraphicsPipelines) \
    X(vkCreatePipelineCache) X(vkGetPipelineCacheData) \
    X(vkCreateSemaphore) X(vkDestroySemaphore) X(vkWaitSemaphores) X(vkGetSemaphoreCounterValue) \
    X(vkCreateCommandPool) X(vkResetCommandPool) X(vkAllocateCommandBuffers) \
    X(vkBeginCommandBuffer) X(vkEndCommandBuffer) \
    X(vkCmdWriteTimestamp2) X(vkCmdResetQueryPool) X(vkCreateQueryPool) X(vkResetQueryPool) X(vkGetQueryPoolResults) \
    X(vkCmdBeginQuery) X(vkCmdEndQuery) X(vkCmdPipelineBarrier2) \
    X(vkCmdBeginRendering) X(vkCmdEndRendering) X(vkCmdClearAttachments) \
    X(vkCmdClearColorImage) X(vkCmdClearDepthStencilImage) \
    X(vkCmdCopyImage) X(vkCmdCopyBufferToImage) X(vkCmdCopyImageToBuffer) \
    X(vkCmdBindPipeline) X(vkCmdBindVertexBuffers2) X(vkCmdBindIndexBuffer) \
    X(vkCmdPushDescriptorSetKHR) X(vkCmdDraw) X(vkCmdDrawIndexed) \
    X(vkCmdSetViewport) X(vkCmdSetScissor) X(vkCmdSetDepthBias) X(vkCmdSetBlendConstants) \
    X(vkCmdSetStencilCompareMask) X(vkCmdSetStencilWriteMask) X(vkCmdSetStencilReference) \
    X(vkCmdSetCullMode) X(vkCmdSetFrontFace) \
    X(vkCmdSetDepthTestEnable) X(vkCmdSetDepthWriteEnable) X(vkCmdSetDepthCompareOp) \
    X(vkCmdSetStencilTestEnable) X(vkCmdSetStencilOp) X(vkCmdSetDepthBiasEnable) \
    X(vkCreateSwapchainKHR) X(vkDestroySwapchainKHR) X(vkGetSwapchainImagesKHR) \
    X(vkAcquireNextImageKHR)

#define X(f) static PFN_##f f;
VK_INSTANCE_FNS(X)
VK_DEVICE_FNS(X)
#undef X

/* ---- device ---------------------------------------------------------------- */

static int              s_failed;       /* no window or swapchain: draw nothing */
static VkInstance       s_inst;
static VkPhysicalDevice s_phys;
static VkPhysicalDeviceProperties s_props;
static VkPhysicalDeviceMemoryProperties s_memp;
static VkDevice         s_dev;
static VkQueue          s_queue;
static VkQueue          s_pqueue;       /* the presenter's own to present on, or s_queue */
static SRWLOCK          s_qlock = SRWLOCK_INIT; /* s_queue takes one caller at a time */
static uint32_t         s_qfam;
static int              s_has_border, s_has_aniso, s_has_bc;
static uint32_t         s_max_dim;
static VkFormat         s_zfmt = VK_FORMAT_D32_SFLOAT_S8_UINT;

/* ---- command batches ------------------------------------------------------- */

/* One submit's commands. Batches are numbered from 1; s_tl counts them as
 * they finish on the GPU. A slot is taken again once its batch is done. */
#define SLOTS 16
typedef struct {
    VkCommandPool   pool;
    VkCommandBuffer up, main;       /* up runs first */
    int             up_on;
    uint64_t        batch;
} Slot;
static Slot        s_slot[SLOTS];
static unsigned    s_slot_i;
static int         s_open;          /* the current slot is recording */
static uint64_t    s_batch = 1;     /* the batch being recorded */
static uint64_t    s_done;          /* the last one known finished */
static VkSemaphore s_tl;
static uint64_t    s_flushes;       /* submits outside a present */

static uint64_t batch_done(void)
{
    uint64_t v = 0;
    if (vkGetSemaphoreCounterValue(s_dev, s_tl, &v) == VK_SUCCESS && v > s_done)
        s_done = v;
    return s_done;
}

static const char *volatile s_at = "";     /* for hang_thread */

static int batch_wait(uint64_t b, uint64_t ns)
{
    VkSemaphoreWaitInfo wi = { VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO };
    VkResult r;
    if (b <= s_done)
        return 1;
    wi.semaphoreCount = 1;
    wi.pSemaphores = &s_tl;
    wi.pValues = &b;
    s_at = "waiting for the GPU";
    r = vkWaitSemaphores(s_dev, &wi, ns);
    s_at = "";
    if (r != VK_SUCCESS) {
        static int said;
        if (r != VK_TIMEOUT && !said++)
            fprintf(stderr, LOGP "vkWaitSemaphores: %d (batch %llu)\n", (int)r,
                    (unsigned long long)b);
        return 0;
    }
    if (b > s_done)
        s_done = b;
    return 1;
}

/* What the draw path last put in the main command buffer; all unknown in a
 * new one. */
static struct {
    VkPipeline pipe;
    VkDescriptorBufferInfo ub[VK_DXC_PS_B + 2];
    VkImageView view[8];
    VkImageLayout layout[8];
    VkSampler smp[8];
    VkViewport vp;
    VkRect2D sr;
    float bf[4], bias[2];
    int32_t cull, front, zt, zw, zf, st, sref, srm, swm, sop, bias_on;
    VkBuffer ib;
} s_sc;

static void sc_reset(void)
{
    memset(&s_sc, 0xFF, sizeof s_sc);
}

/* What the card spends on each command buffer, for render.quality=auto: two
 * timestamps for each slot here (gt_*'s k) and in nv2a_pb_vk_tween.h after
 * them, read when the slot comes round again. */
enum { GT_N = SLOTS + 8 /* >= TW_SLOTS */ };
static VkQueryPool s_gt_pool;
static int s_gt_have;                       /* 0 not made, 1 yes, -1 none */
static uint8_t s_gt_used[GT_N];
static atomic_uint s_gt_us;                 /* since the last flip */

static void gt_begin(int k, VkCommandBuffer c)
{
    uint64_t v[2];

    if (s_gt_have <= 0 || k >= GT_N)
        return;
    if (s_gt_used[k] && vkGetQueryPoolResults(s_dev, s_gt_pool, (uint32_t)k * 2, 2, sizeof v, v,
                                              8, VK_QUERY_RESULT_64_BIT) == VK_SUCCESS
            && v[1] > v[0])
        atomic_fetch_add(&s_gt_us, (unsigned)((double)(v[1] - v[0])
                                              * s_props.limits.timestampPeriod / 1000.0));
    s_gt_used[k] = 1;
    vkCmdResetQueryPool(c, s_gt_pool, (uint32_t)k * 2, 2);
    vkCmdWriteTimestamp2(c, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s_gt_pool, (uint32_t)k * 2);
}

/* Before the pass onto the window, which waits for the display. */
static void gt_end(int k, VkCommandBuffer c)
{
    if (s_gt_have <= 0 || k >= GT_N || s_gt_used[k] != 1)
        return;
    s_gt_used[k] = 2;
    vkCmdWriteTimestamp2(c, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s_gt_pool,
                         (uint32_t)k * 2 + 1);
}

static void gt_flip(void)
{
    static double last;
    double now = d3d11_host_now_ms();

    if (!s_gt_have) {
        VkQueryPoolCreateInfo qi = { VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO };
        qi.queryType = VK_QUERY_TYPE_TIMESTAMP;
        qi.queryCount = GT_N * 2;
        s_gt_have = s_props.limits.timestampComputeAndGraphics
            && vkCreateQueryPool(s_dev, &qi, NULL, &s_gt_pool) == VK_SUCCESS ? 1 : -1;
    }
    if (last > 0.0)
        nv2a_host_gpu_flip(atomic_exchange(&s_gt_us, 0u) / 1000.0, now - last);
    last = now;
}

/* RECOMP_TRACE=d3d11_prof: the graphics card's time per pass size, for the
 * renderer's command buffers; a table every 300 flips. */
enum { GP_N = 256 };
static VkQueryPool s_gp_pool;
static int s_gp_on = -1;
static struct { uint32_t n; int open; uint64_t key[GP_N]; } s_gp[SLOTS];
static struct { uint64_t key, ns, n; } s_gp_sum[64];

static void gp_begin(int slot, VkCommandBuffer c)
{
    static uint64_t v[GP_N * 2];
    uint32_t i, k;

    if (s_gp_on < 0) {
        VkQueryPoolCreateInfo qi = { VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO };
        qi.queryType = VK_QUERY_TYPE_TIMESTAMP;
        qi.queryCount = SLOTS * GP_N * 2;
        s_gp_on = recomp_env_on(RENV_D3D11_PROF)
            && vkCreateQueryPool(s_dev, &qi, NULL, &s_gp_pool) == VK_SUCCESS;
    }
    if (!s_gp_on)
        return;
    if (s_gp[slot].n && vkGetQueryPoolResults(s_dev, s_gp_pool, slot * GP_N * 2,
            s_gp[slot].n * 2, sizeof v, v, 8, VK_QUERY_RESULT_64_BIT) == VK_SUCCESS)
        for (i = 0; i < s_gp[slot].n; i++) {
            for (k = 0; k < 63 && s_gp_sum[k].n && s_gp_sum[k].key != s_gp[slot].key[i]; k++)
                ;
            s_gp_sum[k].key = s_gp[slot].key[i];
            s_gp_sum[k].ns += (uint64_t)((double)(v[i * 2 + 1] - v[i * 2])
                                         * s_props.limits.timestampPeriod);
            s_gp_sum[k].n++;
        }
    s_gp[slot].n = 0;
    s_gp[slot].open = 0;
    vkCmdResetQueryPool(c, s_gp_pool, slot * GP_N * 2, GP_N * 2);
}

static void gp_pass(int slot, VkCommandBuffer c, uint64_t key)
{
    if (s_gp_on <= 0 || s_gp[slot].n >= GP_N)
        return;
    s_gp[slot].key[s_gp[slot].n] = key;
    s_gp[slot].open = 1;
    vkCmdWriteTimestamp2(c, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s_gp_pool,
                         (uint32_t)(slot * GP_N * 2) + s_gp[slot].n * 2);
}

static void gp_end(int slot, VkCommandBuffer c)
{
    if (s_gp_on <= 0 || !s_gp[slot].open)
        return;
    s_gp[slot].open = 0;
    vkCmdWriteTimestamp2(c, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s_gp_pool,
                         (uint32_t)(slot * GP_N * 2) + s_gp[slot].n++ * 2 + 1);
}

static void gp_report(void)
{
    uint32_t k;

    if (s_gp_on <= 0)
        return;
    for (k = 0; k < 64; k++)
        if (s_gp_sum[k].n)
            fprintf(stderr, "[GPU-PROF] %s%ux%u%s: %.1f a flip, %.0f us a flip\n",
                    s_gp_sum[k].key >> 60 & 1 ? "window " : "",
                    (uint32_t)(s_gp_sum[k].key >> 24 & 0xFFFFFF),
                    (uint32_t)(s_gp_sum[k].key & 0xFFFFFF),
                    s_gp_sum[k].key >> 61 & 1 ? " z" : "", s_gp_sum[k].n / 300.0,
                    s_gp_sum[k].ns / 300e3);
    memset(s_gp_sum, 0, sizeof s_gp_sum);
}

static VkCommandBuffer cb(void)
{
    Slot *s = &s_slot[s_slot_i];
    if (!s_open) {
        VkCommandBufferBeginInfo bi = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
        batch_wait(s->batch, UINT64_MAX);
        vkResetCommandPool(s_dev, s->pool, 0);
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        vkBeginCommandBuffer(s->main, &bi);
        gt_begin(s_slot_i, s->main);
        gp_begin(s_slot_i, s->main);
        s->up_on = 0;
        s->batch = s_batch;
        s_open = 1;
        sc_reset();
    }
    return s->main;
}

static VkCommandBuffer cb_up(void)
{
    Slot *s;
    cb();
    s = &s_slot[s_slot_i];
    if (!s->up_on) {
        VkCommandBufferBeginInfo bi = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        vkBeginCommandBuffer(s->up, &bi);
        s->up_on = 1;
    }
    return s->up;
}

static uint64_t tw_retired(void);   /* nv2a_pb_vk_tween.h */
static uint64_t tw_serial(void);
static void tw_broken(void);
static int tw_live(void);

static void rend_end(void);
static void query_cut(void);

/* Ends and submits the batch being recorded, if any. */
static void submit(VkSemaphore wait, VkSemaphore sig)
{
    Slot *s = &s_slot[s_slot_i];
    VkCommandBufferSubmitInfo c[2];
    VkSemaphoreSubmitInfo w, g[2];
    VkSubmitInfo2 si = { VK_STRUCTURE_TYPE_SUBMIT_INFO_2 };
    uint32_t n = 0;
    VkResult r;

    if (!s_open)
        return;
    rend_end();
    gt_end(s_slot_i, s->main);
    vkEndCommandBuffer(s->main);
    memset(c, 0, sizeof c);
    memset(&w, 0, sizeof w);
    memset(g, 0, sizeof g);
    if (s->up_on) {
        vkEndCommandBuffer(s->up);
        c[n].sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
        c[n++].commandBuffer = s->up;
    }
    c[n].sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
    c[n++].commandBuffer = s->main;
    si.commandBufferInfoCount = n;
    si.pCommandBufferInfos = c;
    if (wait) {
        w.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
        w.semaphore = wait;
        w.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        si.waitSemaphoreInfoCount = 1;
        si.pWaitSemaphoreInfos = &w;
    }
    g[0].sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    g[0].semaphore = s_tl;
    g[0].value = s_batch;
    g[0].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    si.signalSemaphoreInfoCount = 1;
    if (sig) {
        g[1] = g[0];
        g[1].semaphore = sig;
        g[1].value = 0;
        si.signalSemaphoreInfoCount = 2;
    }
    si.pSignalSemaphoreInfos = g;
    AcquireSRWLockExclusive(&s_qlock);
    r = vkQueueSubmit2(s_queue, 1, &si, VK_NULL_HANDLE);
    ReleaseSRWLockExclusive(&s_qlock);
    if (r != VK_SUCCESS) {
        static int said;
        if (!said++)
            fprintf(stderr, LOGP "vkQueueSubmit2: %d; the picture stops here\n", (int)r);
        s_failed = 1;       /* a lost device: nothing would signal s_tl */
        s_done = s_batch;
    }
    s_batch++;
    s_slot_i = (s_slot_i + 1) % SLOTS;
    s_open = 0;
}

/* ---- memory ---------------------------------------------------------------- */

static int mem_type(uint32_t bits, VkMemoryPropertyFlags want)
{
    uint32_t i;
    for (i = 0; i < s_memp.memoryTypeCount; i++)
        if ((bits >> i & 1u) && (s_memp.memoryTypes[i].propertyFlags & want) == want)
            return (int)i;
    return -1;
}

/* Images share 32 MB blocks, first fit over a block's sorted free spans; one
 * of 8 MB or more (the targets) has an allocation of its own. */
#define MEM_BLOCK (32ull << 20)
#define MEM_OWN   (8ull << 20)
#define MEM_SPANS 512
typedef struct {
    VkDeviceMemory mem;
    uint32_t type;
    int n;
    struct { VkDeviceSize at, size; } fr[MEM_SPANS];
} MemBlock;
typedef struct { VkDeviceMemory mem; MemBlock *b; VkDeviceSize at, size; } Mem;
static MemBlock *s_mb[256];
static int       s_mb_n;
static uint64_t  s_mem_bytes;

static VkDeviceMemory mem_raw(VkDeviceSize size, uint32_t type)
{
    VkMemoryAllocateInfo ai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    VkDeviceMemory m = VK_NULL_HANDLE;
    ai.allocationSize = size;
    ai.memoryTypeIndex = type;
    if (vkAllocateMemory(s_dev, &ai, NULL, &m) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    s_mem_bytes += size;
    return m;
}

static int mem_get(const VkMemoryRequirements *rq, Mem *out)
{
    int t = mem_type(rq->memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT), i, k;
    VkDeviceSize al = rq->alignment ? rq->alignment : 1, size = (rq->size + 255) & ~255ull;

    memset(out, 0, sizeof *out);
    if (al < 256)
        al = 256;
    if (t < 0)
        t = mem_type(rq->memoryTypeBits, 0);
    if (t < 0)
        return 0;
    out->size = size;
    if (size >= MEM_OWN)
        return (out->mem = mem_raw(size, (uint32_t)t)) != VK_NULL_HANDLE;
    for (i = 0; i <= s_mb_n; i++) {
        MemBlock *b;
        if (i == s_mb_n) {
            if (s_mb_n == 256 || !(b = (MemBlock *)calloc(1, sizeof *b)))
                return 0;
            if (!(b->mem = mem_raw(MEM_BLOCK, (uint32_t)t))) {
                free(b);
                return 0;
            }
            b->type = (uint32_t)t;
            b->n = 1;
            b->fr[0].size = MEM_BLOCK;
            s_mb[s_mb_n++] = b;
        }
        b = s_mb[i];
        /* room for the two spans a piece can leave */
        if (b->type != (uint32_t)t || b->n > MEM_SPANS - 2)
            continue;
        for (k = 0; k < b->n; k++) {
            VkDeviceSize at = (b->fr[k].at + al - 1) / al * al;
            VkDeviceSize end = b->fr[k].at + b->fr[k].size;
            if (at + size > end)
                continue;
            if (at > b->fr[k].at) {     /* the gap before it stays free */
                memmove(&b->fr[k + 1], &b->fr[k], (size_t)(b->n - k) * sizeof b->fr[0]);
                b->n++;
                b->fr[k].size = at - b->fr[k].at;
                k++;
            }
            b->fr[k].at = at + size;
            b->fr[k].size = end - at - size;
            if (!b->fr[k].size) {
                memmove(&b->fr[k], &b->fr[k + 1], (size_t)(b->n - k - 1) * sizeof b->fr[0]);
                b->n--;
            }
            out->mem = b->mem;
            out->b = b;
            out->at = at;
            return 1;
        }
    }
    return 0;
}

static void mem_put(Mem *m)
{
    MemBlock *b = m->b;
    int k;
    if (!m->mem)
        return;
    if (!b) {
        vkFreeMemory(s_dev, m->mem, NULL);
        s_mem_bytes -= m->size;
        return;
    }
    for (k = 0; k < b->n && b->fr[k].at < m->at; k++)
        ;
    if (k && b->fr[k - 1].at + b->fr[k - 1].size == m->at) {
        b->fr[k - 1].size += m->size;
        if (k < b->n && b->fr[k - 1].at + b->fr[k - 1].size == b->fr[k].at) {
            b->fr[k - 1].size += b->fr[k].size;
            memmove(&b->fr[k], &b->fr[k + 1], (size_t)(b->n - k - 1) * sizeof b->fr[0]);
            b->n--;
        }
    } else if (k < b->n && m->at + m->size == b->fr[k].at) {
        b->fr[k].at = m->at;
        b->fr[k].size += m->size;
    } else if (b->n < MEM_SPANS) {
        memmove(&b->fr[k + 1], &b->fr[k], (size_t)(b->n - k) * sizeof b->fr[0]);
        b->fr[k].at = m->at;
        b->fr[k].size = m->size;
        b->n++;
    }   /* else the span is lost to the block: mem_get stops short of this */
}

/* Host-visible chunks for everything the CPU writes: vertices, indices,
 * constants, texels. A chunk is filled front to back and used again once
 * the last batch that read it is done. */
#define CHUNK (8u << 20)
typedef struct { VkBuffer buf; VkDeviceMemory mem; uint8_t *p; uint32_t size;
                 uint64_t batch, hold; } Chunk;
static Chunk    s_chunk[256];
static int      s_chunk_n, s_chunk_cur = -1;
static uint32_t s_chunk_at;

static int buf_make(uint32_t size, VkBufferUsageFlags use, VkMemoryPropertyFlags want, Chunk *c)
{
    VkBufferCreateInfo bi = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    VkMemoryRequirements rq;
    int t;
    memset(c, 0, sizeof *c);
    bi.size = size;
    bi.usage = use;
    if (vkCreateBuffer(s_dev, &bi, NULL, &c->buf) != VK_SUCCESS)
        return 0;
    vkGetBufferMemoryRequirements(s_dev, c->buf, &rq);
    t = mem_type(rq.memoryTypeBits, want);
    if (t < 0)
        t = mem_type(rq.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
                                        | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (t < 0 || !(c->mem = mem_raw(rq.size, (uint32_t)t))
            || vkBindBufferMemory(s_dev, c->buf, c->mem, 0) != VK_SUCCESS
            || vkMapMemory(s_dev, c->mem, 0, VK_WHOLE_SIZE, 0, (void **)&c->p) != VK_SUCCESS) {
        vkDestroyBuffer(s_dev, c->buf, NULL);
        if (c->mem)
            vkFreeMemory(s_dev, c->mem, NULL);
        memset(c, 0, sizeof *c);
        return 0;
    }
    c->size = size;
    return 1;
}

/* n bytes for the batch being recorded: where to write them, and the buffer
 * and offset the GPU reads them at. NULL when out of memory. */
static void *arena(uint32_t n, uint32_t align, VkBuffer *buf, VkDeviceSize *off)
{
    uint32_t at = (s_chunk_at + align - 1) / align * align;
    Chunk *c = s_chunk_cur >= 0 ? &s_chunk[s_chunk_cur] : NULL;
    int i;

    cb();       /* so that s_batch is the batch that will read it */
    if (!c || at + n > c->size) {
        uint32_t size = n > CHUNK ? (n + 0xFFFFFu) & ~0xFFFFFu : CHUNK;
        uint64_t done = batch_done();
        for (i = 0; i < s_chunk_n; i++)
            if (i != s_chunk_cur && s_chunk[i].batch <= done && s_chunk[i].size >= n
                    && s_chunk[i].hold <= tw_retired())
                break;
        if (i == s_chunk_n) {
            if (i == 256 || !buf_make(size, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT
                                            | VK_BUFFER_USAGE_INDEX_BUFFER_BIT
                                            | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT
                                            | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                                      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
                                      | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &s_chunk[i])) {
                static int said;
                if (!said++)
                    fprintf(stderr, LOGP "no upload memory (%u bytes)\n", n);
                return NULL;
            }
            s_chunk_n++;
        }
        s_chunk_cur = i;
        c = &s_chunk[i];
        at = 0;
    }
    c->batch = s_batch;
    c->hold = tw_serial();
    s_chunk_at = at + n;
    *buf = c->buf;
    *off = at;
    return c->p + at;
}

/* ---- images ---------------------------------------------------------------- */

typedef struct Img {
    VkImage       img;
    VkImageView   view;         /* sampled: the colour, or the depth half */
    VkImageView   att;          /* attached */
    VkFormat      fmt;
    uint32_t      w, h, levels, layers;
    int           depth;
    Mem           mem;
    VkImageLayout layout;
    VkPipelineStageFlags2 st;   /* what touched it since its last barrier */
    VkAccessFlags2        acc;
    uint64_t      used;         /* the last batch whose main buffer names it */
    int           target;       /* drawn into */
    uint32_t      ver;          /* moves when it is */
} Img;

#define ACC_WRITES (VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT \
                    | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT \
                    | VK_ACCESS_2_TRANSFER_WRITE_BIT)

/* Freed once the batch that may still read them is done. */
static struct { Img *im; uint64_t batch, hold; } *s_trash;
static int s_trash_n, s_trash_cap;

static void img_destroy(Img *im)
{
    if (im->att && im->att != im->view)
        vkDestroyImageView(s_dev, im->att, NULL);
    if (im->view)
        vkDestroyImageView(s_dev, im->view, NULL);
    if (im->img)
        vkDestroyImage(s_dev, im->img, NULL);
    mem_put(&im->mem);
    free(im);
}

static void img_free(Img *im)
{
    if (!im)
        return;
    if (s_trash_n == s_trash_cap) {
        int c = s_trash_cap ? s_trash_cap * 2 : 256;
        void *p = realloc(s_trash, (size_t)c * sizeof *s_trash);
        if (!p)
            return;     /* leaked rather than freed under the GPU */
        s_trash = p;
        s_trash_cap = c;
    }
    s_trash[s_trash_n].im = im;
    s_trash[s_trash_n].hold = tw_serial();
    s_trash[s_trash_n++].batch = s_batch;
}

static void trash_empty(void)
{
    uint64_t done = batch_done();
    int i, k = 0;
    for (i = 0; i < s_trash_n; i++)
        if (s_trash[i].batch <= done && s_trash[i].hold <= tw_retired())
            img_destroy(s_trash[i].im);
        else
            s_trash[k++] = s_trash[i];
    s_trash_n = k;
}

enum { IMG_TEX, IMG_TARGET, IMG_DEPTH };

static Img *img_make(int kind, VkFormat fmt, uint32_t w, uint32_t h, uint32_t levels, int cube)
{
    VkImageCreateInfo ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    VkMemoryRequirements rq;
    Img *im = (Img *)calloc(1, sizeof *im);

    if (!im)
        return NULL;
    im->fmt = fmt;
    im->w = w;
    im->h = h;
    im->levels = levels;
    im->layers = cube ? 6 : 1;
    im->depth = kind == IMG_DEPTH;
    im->target = kind == IMG_TARGET;
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = fmt;
    ci.extent.width = w;
    ci.extent.height = h;
    ci.extent.depth = 1;
    ci.mipLevels = levels;
    ci.arrayLayers = im->layers;
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.flags = cube ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : 0;
    ci.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    if (kind == IMG_TARGET)
        ci.usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    else if (kind == IMG_DEPTH)
        ci.usage |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
    if (vkCreateImage(s_dev, &ci, NULL, &im->img) != VK_SUCCESS) {
        im->img = VK_NULL_HANDLE;
        goto bad;
    }
    vkGetImageMemoryRequirements(s_dev, im->img, &rq);
    if (!mem_get(&rq, &im->mem)
            || vkBindImageMemory(s_dev, im->img, im->mem.mem, im->mem.at) != VK_SUCCESS)
        goto bad;
    vi.image = im->img;
    vi.viewType = cube ? VK_IMAGE_VIEW_TYPE_CUBE : VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange.aspectMask = im->depth ? VK_IMAGE_ASPECT_DEPTH_BIT
                                               : VK_IMAGE_ASPECT_COLOR_BIT;
    vi.subresourceRange.levelCount = levels;
    vi.subresourceRange.layerCount = im->layers;
    if (vkCreateImageView(s_dev, &vi, NULL, &im->view) != VK_SUCCESS)
        goto bad;
    im->att = im->view;
    if (im->depth) {
        vi.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
        if (vkCreateImageView(s_dev, &vi, NULL, &im->att) != VK_SUCCESS) {
            im->att = VK_NULL_HANDLE;
            goto bad;
        }
    }
    return im;
bad:
    img_destroy(im);
    return NULL;
}

/* im in `layout` for `acc` at `st`, in command buffer c. Reads in a layout
 * it already has need nothing. */
static void img_barrier(VkCommandBuffer c, Img *im, VkImageLayout layout,
                        VkPipelineStageFlags2 st, VkAccessFlags2 acc, int discard)
{
    VkImageMemoryBarrier2 b = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
    VkDependencyInfo di = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
    b.srcStageMask = im->st;
    b.srcAccessMask = im->acc & ACC_WRITES;
    b.dstStageMask = st;
    b.dstAccessMask = acc;
    b.oldLayout = discard ? VK_IMAGE_LAYOUT_UNDEFINED : im->layout;
    b.newLayout = layout;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = im->img;
    b.subresourceRange.aspectMask = im->depth
        ? VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    b.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
    b.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;
    di.imageMemoryBarrierCount = 1;
    di.pImageMemoryBarriers = &b;
    vkCmdPipelineBarrier2(c, &di);
    im->layout = layout;
    im->st = st;
    im->acc = acc;
}

static int img_ready(const Img *im, VkImageLayout layout, VkAccessFlags2 acc)
{
    return im->layout == layout && !((im->acc | acc) & ACC_WRITES);
}

/* The same in the main command buffer, outside a pass. */
static void img_to(Img *im, VkImageLayout layout, VkPipelineStageFlags2 st, VkAccessFlags2 acc)
{
    VkCommandBuffer c = cb();
    im->used = s_batch;
    if (img_ready(im, layout, acc)) {
        im->st |= st;
        im->acc |= acc;
        return;
    }
    rend_end();
    img_barrier(c, im, layout, st, acc, 0);
}

static void img_sampled(Img *im)
{
    img_to(im, im->depth ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL
                         : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
           VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_SAMPLED_READ_BIT);
}

/* A colour target's first contents, as a D3D11 texture's: zeros. */
static void img_clear(Img *im, uint32_t argb)
{
    VkImageSubresourceRange r = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
    VkClearColorValue v;
    v.float32[0] = (float)(argb >> 16 & 0xFF) / 255.0f;
    v.float32[1] = (float)(argb >> 8 & 0xFF) / 255.0f;
    v.float32[2] = (float)(argb & 0xFF) / 255.0f;
    v.float32[3] = (float)(argb >> 24) / 255.0f;
    rend_end();
    img_to(im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
           VK_ACCESS_2_TRANSFER_WRITE_BIT);
    vkCmdClearColorImage(cb(), im->img, im->layout, &v, 1, &r);
}

/* sw x sh pixels of src at (sx, sy) onto dst at (dx, dy). */
static void img_copy(Img *dst, uint32_t dx, uint32_t dy, Img *src, uint32_t sx, uint32_t sy,
                     uint32_t w, uint32_t h)
{
    VkImageCopy c;
    memset(&c, 0, sizeof c);
    dst->ver++;
    if (dst->target)
        tw_broken();
    rend_end();
    img_to(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
           VK_ACCESS_2_TRANSFER_READ_BIT);
    img_to(dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
           VK_ACCESS_2_TRANSFER_WRITE_BIT);
    c.srcSubresource.aspectMask = c.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    c.srcSubresource.layerCount = c.dstSubresource.layerCount = 1;
    c.srcOffset.x = (int32_t)sx;
    c.srcOffset.y = (int32_t)sy;
    c.dstOffset.x = (int32_t)dx;
    c.dstOffset.y = (int32_t)dy;
    c.extent.width = w;
    c.extent.height = h;
    c.extent.depth = 1;
    vkCmdCopyImage(cb(), src->img, src->layout, dst->img, dst->layout, 1, &c);
}

/* One subresource's texels per region, `bytes` of them in all, tightly
 * packed. A target's (w x h at 0, 0 of level 0) goes into the main buffer in
 * its order; a texture's into the upload buffer unless this batch already
 * draws with it. */
static int img_upload(Img *im, const void *src, size_t bytes, VkBufferImageCopy *rg, uint32_t n,
                      int whole)
{
    VkBuffer b;
    VkDeviceSize off;
    VkCommandBuffer c;
    uint32_t i;
    void *p = arena((uint32_t)bytes, 16, &b, &off);

    if (!p)
        return 0;
    memcpy(p, src, bytes);
    for (i = 0; i < n; i++)
        rg[i].bufferOffset += off;
    if (im->used == s_batch) {
        rend_end();
        c = cb();
    } else {
        c = cb_up();
    }
    img_barrier(c, im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
                VK_ACCESS_2_TRANSFER_WRITE_BIT, whole);
    vkCmdCopyBufferToImage(c, b, im->img, im->layout, n, rg);
    img_barrier(c, im, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_SAMPLED_READ_BIT, 0);
    return 1;
}

/* w x h pixels at the top left of a target, over what is there. */
static int img_write(Img *im, const uint32_t *px, uint32_t stride, uint32_t w, uint32_t h)
{
    VkBufferImageCopy r;
    memset(&r, 0, sizeof r);
    r.bufferRowLength = stride;
    r.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r.imageSubresource.layerCount = 1;
    r.imageExtent.width = w;
    r.imageExtent.height = h;
    r.imageExtent.depth = 1;
    im->used = (cb(), s_batch);     /* a target's writes keep their order */
    im->ver++;
    tw_broken();
    return img_upload(im, px, (size_t)stride * h * 4u, &r, 1, 0);
}

/* w x h pixels at (x, y) of a colour image, in *px (malloc'd, w * 4 bytes a
 * row). Submits, and waits for the GPU. */
static uint32_t *img_read(Img *im, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
{
    static Chunk rb;
    VkBufferImageCopy r;
    VkMemoryBarrier2 mb = { VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 };
    VkDependencyInfo di = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
    uint32_t bytes = w * h * 4u, *out;
    uint64_t b;

    if (!im || !w || !h || x + w > im->w || y + h > im->h || s_failed)
        return NULL;
    if (rb.size < bytes) {
        if (rb.buf) {               /* idle: every read waited for its own */
            vkDestroyBuffer(s_dev, rb.buf, NULL);
            vkFreeMemory(s_dev, rb.mem, NULL);
        }
        if (!buf_make(bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
                      | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, &rb))
            return NULL;
    }
    memset(&r, 0, sizeof r);
    r.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r.imageSubresource.layerCount = 1;
    r.imageOffset.x = (int32_t)x;
    r.imageOffset.y = (int32_t)y;
    r.imageExtent.width = w;
    r.imageExtent.height = h;
    r.imageExtent.depth = 1;
    rend_end();
    img_to(im, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
           VK_ACCESS_2_TRANSFER_READ_BIT);
    vkCmdCopyImageToBuffer(cb(), im->img, im->layout, rb.buf, 1, &r);
    mb.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
    mb.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    mb.dstStageMask = VK_PIPELINE_STAGE_2_HOST_BIT;
    mb.dstAccessMask = VK_ACCESS_2_HOST_READ_BIT;
    di.memoryBarrierCount = 1;
    di.pMemoryBarriers = &mb;
    vkCmdPipelineBarrier2(cb(), &di);
    b = s_batch;
    submit(VK_NULL_HANDLE, VK_NULL_HANDLE);
    s_flushes++;
    if (s_failed || !batch_wait(b, 2000000000ull) || !(out = (uint32_t *)malloc(bytes)))
        return NULL;
    memcpy(out, rb.p, bytes);
    return out;
}

/* ---- the open pass --------------------------------------------------------- */

static struct { int on; Img *c, *d; VkImageView view; } s_r;

static void rend_end(void)
{
    if (s_r.on) {
        query_cut();        /* a query stays inside its pass */
        vkCmdEndRendering(s_slot[s_slot_i].main);
        gp_end(s_slot_i, s_slot[s_slot_i].main);
        s_r.on = 0;
    }
}

/* A pass over colour image c (or, with c NULL, the view of a swapchain
 * image) and depth buffer d (NULL: none), its contents kept. */
static void rend_begin(Img *c, Img *d, VkImageView view, uint32_t w, uint32_t h, int clear)
{
    VkRenderingAttachmentInfo ca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingAttachmentInfo da = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingInfo ri = { VK_STRUCTURE_TYPE_RENDERING_INFO };

    if (s_r.on && s_r.c == c && s_r.d == d && s_r.view == view && !clear)
        return;
    rend_end();
    if (c) {
        img_to(c, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
        view = c->att;
        c->ver++;
    }
    if (d)
        img_to(d, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
               VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT
               | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
               VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT
               | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
    ca.imageView = view;
    ca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    ca.loadOp = clear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
    ca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    ca.clearValue.color.float32[3] = 1.0f;     /* black: a present's bars */
    ri.renderArea.extent.width = w;
    ri.renderArea.extent.height = h;
    ri.layerCount = 1;
    ri.colorAttachmentCount = 1;
    ri.pColorAttachments = &ca;
    if (d) {
        da.imageView = d->att;
        da.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        da.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        da.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        ri.pDepthAttachment = ri.pStencilAttachment = &da;
    }
    if (!c)
        gt_end(s_slot_i, cb());
    gp_pass(s_slot_i, cb(), (uint64_t)w << 24 | h | (c ? 0 : 1ull << 60) | (d ? 1ull << 61 : 0));
    vkCmdBeginRendering(cb(), &ri);
    s_r.on = 1;
    s_r.c = c;
    s_r.d = d;
    s_r.view = c ? VK_NULL_HANDLE : view;
}

/* ---- constants ------------------------------------------------------------- */

/* The uniform buffers by SPIR-V binding (vk_dxc.h): the present and overlay
 * shaders' b0, the vertex programs' b1 (c[192]) and b2 (viewport), the pixel
 * shaders' b0 (nv2a_ps_consts) and b1 (nv2a_wdepth_consts). */
enum { UB_FULL = VK_DXC_VS_B, UB_CONSTS = VK_DXC_VS_B + 1, UB_VP = VK_DXC_VS_B + 2,
       UB_PS = VK_DXC_PS_B, UB_PSW = VK_DXC_PS_B + 1, UB_N };

typedef struct nv2a_ps_consts PsConsts;

static struct {
    uint8_t  data[NV2A_VSH_CONSTANTS * 16];
    uint32_t n, gen;
    uint64_t batch;
    VkDescriptorBufferInfo bi;
} s_ub[UB_N];

/* n bytes as uniform buffer k from the next draw on; the copy last made is
 * kept while its bytes are the same. gen, when not 0, names them: the same
 * gen is the same bytes, with no compare. */
static void ub_put(int k, const void *src, uint32_t n, uint32_t gen)
{
    uint32_t al = (uint32_t)s_props.limits.minUniformBufferOffsetAlignment;
    int fresh = s_ub[k].n == n && ((gen && s_ub[k].gen == gen) || !memcmp(s_ub[k].data, src, n));
    void *p;

    s_ub[k].gen = gen;
    if (fresh && s_ub[k].batch == s_batch)
        return;
    if (!(p = arena(n, al > 16 ? al : 16, &s_ub[k].bi.buffer, &s_ub[k].bi.offset)))
        return;
    memcpy(p, src, n);
    if (!fresh)
        memcpy(s_ub[k].data, src, n);
    s_ub[k].n = n;
    s_ub[k].bi.range = n;
    s_ub[k].batch = s_batch;
}

/* ---- counters -------------------------------------------------------------- */

static uint64_t s_presents, s_clears, s_draws, s_draws_skipped, s_draws_culled;
static uint64_t s_draws_bconst, s_draws_stretch, s_draws_z, s_draws_prog, s_draws_tex;
static uint64_t s_tex_uploads, s_tex_rehash, s_tex_changed, s_tex_mip_uploads;
static uint64_t s_vb_native, s_vb_expanded, s_zclears, s_rtt_binds, s_loop_hits;
static uint64_t s_passes, s_pipes_made;
static double   s_pipe_ms;
static unsigned s_sh_compiled, s_sh_cached;
static double   s_sh_compile_ms, s_sh_cached_ms;

static void skip_note(const char *why, const struct nv2a_pb_draw *d)
{
    static int on = -1;
    if (on < 0)
        on = recomp_env(RENV_SKIP_TRACE) != NULL;
    if (on) {
        int a;
        fprintf(stderr, LOGP "flip %llu: draw skipped (%s): prim %u idx %u prog %08X"
                " batches %u inline %u", (unsigned long long)s_presents + 1, why, d->prim,
                d->idx_count,
                d->program ? nv2a_vsh_program_hash(nv2a_pb_vsh_state(), NULL) : 0u,
                d->batches, d->inline_data ? d->inline_bytes : 0u);
        for (a = 0; a < NV_VERTEX_ATTRS; a++)
            if (d->attr[a].size)
                fprintf(stderr, " a%d:t%us%u@%u/%u", a, d->attr[a].type, d->attr[a].size,
                        d->attr[a].offset, d->attr[a].stride);
        fputc('\n', stderr);
    }
}


static int memo_on(void)
{
    return 1;
}

/* ---- shader modules -------------------------------------------------------- */

typedef struct { VkShaderModule m; uint32_t id; } PsMod;

static shader_cache s_shc;
static uint32_t     s_mod_next;     /* names a module in a pipeline's key */

static void cache_dir(char *out, size_t n)
{
    out[0] = 0;
    if (xbox_path_shader_cache(out, n - 32))
        strcat(out, "/spirv");
    else
        out[0] = 0;
}

static void shader_cache_setup(void)
{
    char dir[1024];
    if (shader_cache_env(recomp_env(RENV_DXBC_CACHE)) == SHADER_CACHE_ENV_OFF)
        return;
    cache_dir(dir, sizeof dir);
    if (dir[0] && shader_cache_init(&s_shc, dir))
        fprintf(stderr, LOGP "shader cache: %s (%u old files removed)\n", s_shc.dir,
                shader_cache_prune(&s_shc, SHADER_CACHE_DEFAULT_CAP));
    else
        fprintf(stderr, LOGP "shader cache: off\n");
}

static int compile(const char *what, const char *src, int ps, PsMod *out)
{
    VkShaderModuleCreateInfo ci = { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
    shader_cache_key key;
    double t0 = d3d11_host_now_ms();
    size_t n = 0;
    void *code = NULL;
    VkResult r;

    key.compiler = vk_dxc_id();
    key.target = ps ? "ps_6_0-spirv" : "vs_6_0-spirv";
    key.entry = "main";
    key.flags1 = key.flags2 = 0;
    key.src = src;
    key.src_len = strlen(src);
    if (s_shc.dir[0])
        code = shader_cache_load(&s_shc, &key, &n);
    if (code) {
        s_sh_cached++;
        s_sh_cached_ms += d3d11_host_now_ms() - t0;
    } else {
        if (!(code = vk_dxc_compile(what, src, ps, &n))) {
            if (recomp_env(RENV_D3D11_VERBOSE))
                fprintf(stderr, "--- source ---\n%s\n--- end ---\n", src);
            return 0;
        }
        s_sh_compiled++;
        s_sh_compile_ms += d3d11_host_now_ms() - t0;
        if (s_shc.dir[0])
            shader_cache_store(&s_shc, &key, code, n);
    }
    ci.codeSize = n;
    ci.pCode = (const uint32_t *)code;
    r = vkCreateShaderModule(s_dev, &ci, NULL, &out->m);
    free(code);
    if (r != VK_SUCCESS)
        return 0;
    out->id = ++s_mod_next;
    return 1;
}

/* ---- render targets (nv2a_pb_d3d11.c has the rules) ------------------------ */

/* This title's night races draw into 19 at a time: three screens, the six
 * faces of the reflections and a glow chain of ten or more. With 16 each new
 * one threw another out with its picture still needed. */
#define RT_MAX 64
#define ZONLY_MAX 2
#define DT_MAX 8
typedef struct {
    uint32_t offset, addr;      /* color_offset as set, and resolved */
    UINT     w, h, hw, hh, pad; /* guest size, host size, hor+ pad (guest pixels a side) */
    unsigned n;                 /* the render.scale factor used */
    Img     *tex;
    uint64_t last_use, last_draw, last_clear;
    uint32_t pitch, fmt;
    struct nv2a_rt_own own;
    uint32_t bar_flip[2];
    uint32_t zeta;
    int      has_zeta;
    int      copy;
    uint32_t copy_flip;
    int      full;
    float    squeeze;
} RenderTarget;

typedef struct {
    uint32_t zeta;
    UINT     w, h, hw, hh, pad;
    Img     *tex;
    uint64_t last_use;
} DepthTarget;

typedef struct nv2a_stage Stage;
static RenderTarget  s_rt[RT_MAX], s_zonly[ZONLY_MAX];
static DepthTarget   s_dt[DT_MAX];
static RenderTarget *s_drawn;   /* what the last flip presented */
static RenderTarget *s_cur;     /* the target of the batch being drawn */
static unsigned      s_draw_n;
static uint64_t      s_tick, s_seq;
static uint32_t      s_rt_gen;
static uint64_t      s_stale_drops, s_retired, s_evict_lost, s_grows, s_partial_clears;
static uint64_t      s_blits_gpu, s_blits_guest, s_blit_writebacks, s_blit_dropped;

static int init(void);

static void rt_release(RenderTarget *rt)
{
    s_rt_gen++;
    if (s_drawn == rt)
        s_drawn = NULL;
    img_free(rt->tex);
    memset(rt, 0, sizeof *rt);
}

static int alias_check_on(void)
{
    static int on = -1;
    if (on < 0) {
        const char *e = recomp_env(RENV_RT_ALIAS_CHECK);
        on = !(e && e[0] == '0');
    }
    return on;
}


/* Drop rt when the title has rewritten its memory; 1 if it was dropped. */
static int rt_drop_if_stale(RenderTarget *rt, const char *why)
{
    static int said;
    if (!alias_check_on() || !rt->tex || !rt->pitch
            || !nv2a_rt_own_stale(&rt->own, (const uint8_t *)xbox_GetMemoryOffset(),
                                  rt->addr, rt->pitch, rt->h, (uint32_t)s_presents))
        return 0;
    s_stale_drops++;
    if (said++ < 20)
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target dropped (%s): the title"
                " rewrote its %u bytes; last drawn at flip %u, now %llu\n",
                rt->offset, rt->w, rt->h, why, rt->pitch * rt->h, rt->own.draw_flip,
                (unsigned long long)s_presents);
    rt_release(rt);
    return 1;
}


static Img *target_img(UINT hw, UINT hh, const char *what, unsigned n)
{
    Img *im = img_make(IMG_TARGET, VK_FORMAT_B8G8R8A8_UNORM, hw, hh, 1, 0);
    if (im)
        img_clear(im, 0);
    else
        nv2a_host_target_fail(what, hw, hh, n);
    return im;
}

/* rt made w x h, what it holds kept at its guest place. */
static int rt_grow(RenderTarget *rt, UINT w, UINT h)
{
    static int said;
    UINT hw, hh, pad = nv2a_host_pad(w, h), dx = 0, sx, cw, chh;
    unsigned n = nv2a_host_size(w + 2u * pad, h, nv2a_host_render_scale(), s_max_dim, &hw, &hh);
    Img *tex = target_img(hw, hh, "render target", n);

    if (!tex)
        return 0;
    sx = rt->pad > pad ? (rt->pad - pad) * n : 0;
    if (pad > rt->pad)
        dx = (pad - rt->pad) * n;
    cw = rt->hw > sx ? rt->hw - sx : 0;
    if (cw > hw - dx)
        cw = hw - dx;
    chh = rt->hh < hh ? rt->hh : hh;
    if (cw && chh)
        img_copy(tex, dx, 0, rt->tex, sx, 0, cw, chh);
    s_grows++;
    if (said++ < 20)
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target grown to %ux%u\n",
                rt->offset, rt->w, rt->h, w, h);
    img_free(rt->tex);
    rt->tex = tex;
    s_rt_gen++;
    rt->w = w;
    rt->h = h;
    rt->hw = hw;
    rt->hh = hh;
    rt->pad = pad;
    rt->n = n;
    rt->full = 0;
    rt->squeeze = 0.0f;
    if (alias_check_on() && rt->pitch)
        nv2a_rt_own_reset(&rt->own, (const uint8_t *)xbox_GetMemoryOffset(),
                          rt->addr, rt->pitch, h, (uint32_t)s_presents);
    return 1;
}

static int is_zonly(const RenderTarget *rt)
{
    return rt >= s_zonly && rt < s_zonly + ZONLY_MAX;
}


/* The colour side of a depth-only pass. */
static RenderTarget *zonly_surface(UINT w, UINT h)
{
    const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    unsigned n;
    RenderTarget *z = NULL;
    int i;

    if (!v->zeta_offset || !w || !h)
        return NULL;
    /* The key is the scale the surface is made at, which nv2a_host_size
     * lowers past the texture limit: z->n holds that, never render.scale. */
    n = nv2a_host_scale_fit(nv2a_host_render_scale(), w + 2u * nv2a_host_pad(w, h), h,
                            s_max_dim);
    s_tick++;
    for (i = 0; i < ZONLY_MAX; i++) {
        RenderTarget *c = &s_zonly[i];
        if (c->tex && c->w == w && c->h == h && c->n == n) {
            z = c;
            break;
        }
        if (!z || !c->tex || (z->tex && c->last_use < z->last_use))
            z = c;
    }
    if (z->tex && (z->w != w || z->h != h || z->n != n))
        rt_release(z);
    if (!z->tex) {
        static int said;
        z->pad = nv2a_host_pad(w, h);
        z->n = nv2a_host_size(w + 2u * z->pad, h, n, s_max_dim, &z->hw, &z->hh);
        if (!(z->tex = target_img(z->hw, z->hh, "depth-only surface", z->n)))
            return NULL;
        z->w = w;
        z->h = h;
        if (said++ < 4)
            fprintf(stderr, LOGP "depth-only pass: zeta 0x%08X drawn %ux%u with no colour"
                    " surface\n", v->zeta_offset, w, h);
    }
    z->fmt = g->format;
    z->last_use = s_tick;
    return z;
}


/* The picture the image before this one left on screen (kernel_launch.h). */
static struct xbox_launch_picture s_seed;
static uint32_t *s_seed_px;

static int launch_seed(RenderTarget *rt)
{
    static int tried, said;
    uint32_t *px = s_seed_px;
    UINT x, y;

    if (!tried) {
        tried = 1;
        px = s_seed_px = xbox_LaunchPicture(&s_seed);
    }
    if (!px || rt->w != s_seed.w || rt->h != s_seed.h)
        return 0;
    if (rt->hw != s_seed.hw || rt->hh != s_seed.hh || rt->pad != s_seed.pad) {
        /* Another host size (the window changed shape): nearest sample. */
        px = (uint32_t *)calloc((size_t)rt->hw * rt->hh, 4u);
        if (!px)
            return 0;
        for (y = 0; y < rt->hh; y++) {
            UINT sy = y * s_seed.n / rt->n;
            for (x = 0; sy < s_seed.hh && x < rt->hw; x++) {
                int sx = ((int)x - (int)(rt->pad * rt->n)) * (int)s_seed.n / (int)rt->n
                       + (int)(s_seed.pad * s_seed.n);
                if (sx >= 0 && sx < (int)s_seed.hw)
                    px[(size_t)y * rt->hw + x] = s_seed_px[(size_t)sy * s_seed.hw + (UINT)sx];
            }
        }
    }
    img_write(rt->tex, px, rt->hw, rt->hw, rt->hh);
    if (px != s_seed_px)
        free(px);
    if (said++ < 4)
        fprintf(stderr, LOGP "surface 0x%08X: starts from the picture the image before"
                " left (%ux%u host)\n", rt->offset, s_seed.hw, s_seed.hh);
    return 1;
}


static void launch_seed_drop(const RenderTarget *rt)
{
    if (s_seed_px && rt->w == s_seed.w && rt->h == s_seed.h) {
        free(s_seed_px);
        s_seed_px = NULL;
    }
}


static RenderTarget *surface(void)
{
    const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
    UINT w = g->clip_x + g->clip_w, h = g->clip_y + g->clip_h;
    RenderTarget *free_rt = NULL, *lru = &s_rt[0];
    int i;

    if (!g->color_offset)
        return zonly_surface(w, h);
    if (!w || !h)
        return NULL;
    s_tick++;
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        if (rt->tex && rt->offset == g->color_offset && rt->w == w && rt->h == h) {
            /* First use this flip of a target the title may have rewritten:
             * a stale one is made again. */
            if (rt_drop_if_stale(rt, "reuse"))
                break;
            rt->last_use = s_tick;
            if (rt->fmt != g->format)
                s_rt_gen++;
            rt->fmt = g->format;
            rt->copy = 0;
            nv2a_rt_own_drawn(&rt->own, (uint32_t)s_presents);
            return rt;
        }
    }
    /* The same surface under another clip extent: one target per surface,
     * as large as any clip it was drawn with. A title can draw its 640x480
     * back buffer with clips of 640x464, 623x401, 159x344 and more in one
     * frame; a target per extent split the frame across textures, the
     * overlap rule below dropped each in turn (this backend writes nothing
     * back), and the flip found no target of the frame's size: a black
     * title screen and a frozen race. Draws map guest pixels to NDC through
     * rt->w/h, so a larger target keeps every position. What that asks of
     * the rest: a clear covers only its clear rect or clip (clear_region),
     * and a flip shows only the frame's extent (present_extent). Another
     * pitch at the same offset is a new allocation, not another clip: it
     * gets a target of its own and the overlap rule retires this one. */
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        if (!rt->tex || rt->offset != g->color_offset || rt->pitch != g->pitch)
            continue;
        if (rt_drop_if_stale(rt, "reuse"))
            break;
        if ((rt->w >= w && rt->h >= h)
                || rt_grow(rt, rt->w > w ? rt->w : w, rt->h > h ? rt->h : h)) {
            rt->last_use = s_tick;
            if (rt->fmt != g->format)
                s_rt_gen++;
            rt->fmt = g->format;
            rt->copy = 0;
            nv2a_rt_own_drawn(&rt->own, (uint32_t)s_presents);
            return rt;
        }
        break;
    }
    /* No two live targets share memory: one the new target overlaps is
     * dropped (this backend has nothing to write back). */
    if (alias_check_on()) {
        uint32_t addr = nv2a_pb_dma_resolve(g->color_offset);
        for (i = 0; i < RT_MAX; i++) {
            RenderTarget *rt = &s_rt[i];
            if (rt->tex && nv2a_rt_overlap(rt->addr, rt->pitch * rt->h, addr, g->pitch * h)) {
                if (s_retired++ < 20)
                    fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target retired:"
                            " 0x%08X %ux%u overlaps it\n", rt->offset, rt->w, rt->h,
                            g->color_offset, w, h);
                rt_release(rt);
            }
        }
    }
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        if (!rt->tex && !free_rt)
            free_rt = rt;
        /* never the picture on screen: the next one is recorded beside it */
        if (rt != s_drawn && (lru == s_drawn || rt->last_use < lru->last_use))
            lru = rt;
    }
    if (!free_rt) {
        free_rt = lru;
        /* Nothing is written back: a target drawn into loses its pixels. */
        if (free_rt->last_draw && s_evict_lost++ < 20)
            fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target evicted for"
                    " 0x%08X, its pixels lost (RT_MAX %d full)\n", free_rt->offset,
                    free_rt->w, free_rt->h, g->color_offset, RT_MAX);
        rt_release(free_rt);
    }
    free_rt->pad = nv2a_host_pad(w, h);
    free_rt->n = nv2a_host_size(w + 2u * free_rt->pad, h, nv2a_host_render_scale(),
                                s_max_dim, &free_rt->hw, &free_rt->hh);
    if (!(free_rt->tex = target_img(free_rt->hw, free_rt->hh, "render target", free_rt->n)))
        return NULL;
    s_rt_gen++;
    free_rt->offset = g->color_offset;
    free_rt->addr = nv2a_pb_dma_resolve(g->color_offset);
    free_rt->w = w;
    free_rt->h = h;
    free_rt->pitch = g->pitch;
    free_rt->fmt = g->format;
    free_rt->last_use = s_tick;
    free_rt->full = launch_seed(free_rt);
    if (alias_check_on() && free_rt->pitch)
        nv2a_rt_own_reset(&free_rt->own, (const uint8_t *)xbox_GetMemoryOffset(),
                          free_rt->addr, free_rt->pitch, h, (uint32_t)s_presents);
    nv2a_rt_own_drawn(&free_rt->own, (uint32_t)s_presents);
    if (free_rt->hw != w)
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target (%ux%u host)\n",
                g->color_offset, w, h, free_rt->hw, free_rt->hh);
    else
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target\n",
                g->color_offset, w, h);
    return free_rt;
}


static DepthTarget *depth_target(UINT w, UINT h)
{
    uint32_t zeta = nv2a_pb_vsh_state()->zeta_offset;
    VkImageSubresourceRange r = { VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT,
                                  0, 1, 0, 1 };
    VkClearDepthStencilValue v = { 1.0f, 0 };
    DepthTarget *e = NULL, *lru = &s_dt[0];
    unsigned n;
    int i;

    for (i = 0; i < DT_MAX; i++) {
        DepthTarget *d = &s_dt[i];
        if (d->tex && d->zeta == zeta && d->w == w && d->h == h) {
            d->last_use = s_tick;
            return d;
        }
        if (!d->tex && !e)
            e = d;
        if (d->last_use < lru->last_use)
            lru = d;
    }
    if (!e)
        e = lru;
    img_free(e->tex);
    memset(e, 0, sizeof *e);
    e->pad = nv2a_host_pad(w, h);
    n = nv2a_host_size(w + 2u * e->pad, h, nv2a_host_render_scale(), s_max_dim, &e->hw, &e->hh);
    if (!(e->tex = img_make(IMG_DEPTH, s_zfmt, e->hw, e->hh, 1, 0))) {
        nv2a_host_target_fail("depth buffer", e->hw, e->hh, n);
        return NULL;
    }
    img_to(e->tex, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
           VK_ACCESS_2_TRANSFER_WRITE_BIT);
    vkCmdClearDepthStencilImage(cb(), e->tex->img, e->tex->layout, &v, 1, &r);
    e->zeta = zeta;
    e->w = w;
    e->h = h;
    e->last_use = s_tick;
    fprintf(stderr, LOGP "zeta 0x%08X: %ux%u depth buffer\n", zeta, w, h);
    return e;
}

/* The pass a clear or a draw of rt runs in: the open one's depth buffer
 * stays attached when d is NULL, so a batch without depth does not split
 * the pass. */
static Img *pass_open(RenderTarget *rt, Img *d)
{
    if (!d && s_r.on && s_r.c == rt->tex)
        d = s_r.d;
    if (!(s_r.on && s_r.c == rt->tex && s_r.d == d)) {
        rend_begin(rt->tex, d, VK_NULL_HANDLE, rt->hw, rt->hh, 0);
        s_passes++;
    }
    return d;
}

static void tw_clear(const RenderTarget *rt, Img *d, const VkClearAttachment *a,
                     const VkClearRect *r);

/* A reflection's face the lowest quality leaves as it was this flip: three of
 * the six are drawn, the other three the next time. Not with in-between
 * pictures, which are drawn from every face's commands. */
static int face_rests(const RenderTarget *rt)
{
    return rt->w == rt->h && rt->last_draw && !tw_live() && nv2a_host_square_rests()
        && ((uint64_t)(rt - s_rt) + s_presents) % 2u;
}

static void vk_on_zclear(uint32_t param)
{
    const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    RenderTarget *rt;
    DepthTarget *dt;
    VkClearAttachment a;
    VkClearRect r;

    if (!(param & 3u) || !init())
        return;
    rt = surface();
    if (!rt || face_rests(rt) || !(dt = depth_target(rt->w, rt->h)))
        return;
    rt->zeta = dt->zeta;
    rt->has_zeta = 1;
    memset(&a, 0, sizeof a);
    a.aspectMask = ((param & 1u) ? VK_IMAGE_ASPECT_DEPTH_BIT : 0u)
                 | ((param & 2u) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0u);
    a.clearValue.depthStencil.depth = nv2a_zclear_depth(g->format, v->zclear);
    a.clearValue.depthStencil.stencil = v->zclear & 0xFFu;
    memset(&r, 0, sizeof r);
    r.rect.extent.width = rt->hw;
    r.rect.extent.height = rt->hh;
    r.layerCount = 1;
    pass_open(rt, dt->tex);
    query_cut();
    vkCmdClearAttachments(cb(), 1, &a, 1, &r);
    tw_clear(rt, dt->tex, &a, &r);
    if (param & 1u)
        s_zclears++;
}

static void vk_on_clear(uint32_t param)
{
    const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
    RenderTarget *rt;
    VkClearAttachment a;
    VkClearRect r;
    uint32_t argb, b[4], hb[4];

    if (!(param & 0xF0) || !init())
        return;
    rt = surface();
    if (!rt || face_rests(rt))
        return;
    argb = nv2a_clear_argb(g);
    /* The clear rect, else the clip: one target serves every clip of its
     * surface. */
    if (nv2a_clear_box(g, rt->w, rt->h, b)) {
        memset(&a, 0, sizeof a);
        a.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        a.clearValue.color.float32[0] = (float)((argb >> 16) & 0xFF) / 255.0f;
        a.clearValue.color.float32[1] = (float)((argb >> 8) & 0xFF) / 255.0f;
        a.clearValue.color.float32[2] = (float)(argb & 0xFF) / 255.0f;
        a.clearValue.color.float32[3] = (float)(argb >> 24) / 255.0f;
        hb[0] = hb[1] = 0;
        hb[2] = rt->hw;
        hb[3] = rt->hh;
        if (!b[0] && !b[1] && b[2] == rt->w && b[3] == rt->h) {
            rt->full = 1;
            rt->squeeze = 0.0f;
        } else {
            nv2a_aspect_box(b, rt->w, rt->h, rt->pad, rt->n, NV2A_PLACE_CENTRE, 0, 0, hb);
            s_partial_clears++;
        }
        memset(&r, 0, sizeof r);
        if (hb[2] > rt->hw) hb[2] = rt->hw;
        if (hb[3] > rt->hh) hb[3] = rt->hh;
        if (hb[2] > hb[0] && hb[3] > hb[1]) {
            r.rect.offset.x = (int32_t)hb[0];
            r.rect.offset.y = (int32_t)hb[1];
            r.rect.extent.width = hb[2] - hb[0];
            r.rect.extent.height = hb[3] - hb[1];
            r.layerCount = 1;
            Img *d = pass_open(rt, NULL);
            query_cut();
            vkCmdClearAttachments(cb(), 1, &a, 1, &r);
            tw_clear(rt, d, &a, &r);
        }
    }
    rt->last_clear = ++s_seq;
    s_clears++;
    launch_seed_drop(rt);
}

/* ---- vertices -------------------------------------------------------------- */

/* One attribute of one vertex as float4, as the CPU path decodes it. 0 if
 * the stream has no data for it. */
static int fetch(const struct nv2a_pb_draw *d, const VertexAttr *a,
                 uint32_t index, float out[4])
{
    const uint8_t *p;

    out[0] = out[1] = out[2] = 0.0f;
    out[3] = 1.0f;
    if (d->inline_data) {
        size_t at = (size_t)a->offset + (size_t)index * a->stride;
        uint32_t comp;
        if (at + nv2a_vtx_bytes(a->type, a->size, &comp) > d->inline_bytes)
            return 0;
        p = (const uint8_t *)d->inline_buf + at;
    } else {
        if (!a->offset)
            return 0;
        p = (const uint8_t *)xbox_GetMemoryOffset() + a->offset
          + (size_t)index * a->stride;
    }
    return nv2a_vtx_decode(a->type, a->size, p, out);
}


static void vtx_input(const struct nv2a_pb_draw *d, const struct nv2a_pb_vsh *v,
                      unsigned i, uint32_t index, float out[4])
{
    const VertexAttr *a = &d->attr[i];

    if (a->size && a->stride ? fetch(d, a, index, out) : a->size && fetch(d, a, 0, out))
        return;
    memcpy(out, v->inl[i], 16);
}


/* vtx_input for vertices lo..lo+count-1, `step` floats apart in out: the
 * type is looked at once, not per vertex. Values as nv2a_vtx_decode's. */
static void vtx_input_run(const struct nv2a_pb_draw *d, const struct nv2a_pb_vsh *v,
                          unsigned i, uint32_t lo, uint32_t count, float *out, size_t step)
{
    const VertexAttr *a = &d->attr[i];
    const uint8_t *p;
    uint32_t k = 0, comp, stride = a->stride, n = a->size;

    if (!a->size || !stride || count < 2) {
        float f[4];
        vtx_input(d, v, i, lo, f);
        for (k = 0; k < count; k++)
            memcpy(out + k * step, f, 16);
        return;
    }
    if (d->inline_data) {
        size_t last = (size_t)a->offset + ((size_t)lo + count - 1u) * stride;
        if (last + nv2a_vtx_bytes(a->type, n, &comp) > d->inline_bytes) {
            for (k = 0; k < count; k++)
                vtx_input(d, v, i, lo + k, out + k * step);
            return;
        }
        p = (const uint8_t *)d->inline_buf + a->offset;
    } else {
        if (!a->offset) {
            for (k = 0; k < count; k++)
                memcpy(out + k * step, v->inl[i], 16);
            return;
        }
        p = (const uint8_t *)xbox_GetMemoryOffset() + a->offset;
    }
    p += (size_t)lo * stride;
    if (n > 4)
        n = 4;
#ifdef __SSE2__
    /* Four components at once. The element is read as 4 or 8 bytes, so the
     * last vertex, whose element may end the buffer, goes one by one. */
    if (a->type == NV2A_VTX_UBYTE || a->type == NV2A_VTX_S32K || a->type == NV2A_VTX_S1
            || a->type == NV2A_VTX_CMP) {
        static const uint32_t keep_[5][4] = {
            { 0, 0, 0, 0 }, { ~0u, 0, 0, 0 }, { ~0u, ~0u, 0, 0 }, { ~0u, ~0u, ~0u, 0 },
            { ~0u, ~0u, ~0u, ~0u } };
        const __m128 one = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
        const __m128 keep = _mm_loadu_ps((const float *)(const void *)
                                         keep_[a->type == NV2A_VTX_CMP ? 3 : n]);
        const __m128 rest = _mm_andnot_ps(keep, one);
        const __m128i zero = _mm_setzero_si128();
        const uint32_t end = count - 1u;
        __m128 f;
        switch (a->type) {
        case NV2A_VTX_UBYTE: {
            const __m128 div = _mm_set1_ps(255.0f);
            for (; k < end; k++, p += stride, out += step) {
                int32_t w;
                memcpy(&w, p, 4);
                f = _mm_cvtepi32_ps(_mm_unpacklo_epi16(
                        _mm_unpacklo_epi8(_mm_cvtsi32_si128(w), zero), zero));
                _mm_storeu_ps(out, _mm_or_ps(_mm_and_ps(_mm_div_ps(f, div), keep), rest));
            }
            break;
        }
        case NV2A_VTX_CMP: {
            const __m128 div = _mm_set_ps(1.0f, 511.0f, 1023.0f, 1023.0f);
            for (; k < end; k++, p += stride, out += step) {
                uint32_t w;
                memcpy(&w, p, 4);
                f = _mm_cvtepi32_ps(_mm_set_epi32(0, (int32_t)w >> 22,
                                                  (int32_t)(w << 10) >> 21,
                                                  (int32_t)(w << 21) >> 21));
                _mm_storeu_ps(out, _mm_or_ps(_mm_and_ps(_mm_div_ps(f, div), keep), rest));
            }
            break;
        }
        default: {
            const __m128 div = _mm_set1_ps(32767.0f), low = _mm_set1_ps(-1.0f);
            const int norm = a->type == NV2A_VTX_S1;
            for (; k < end; k++, p += stride, out += step) {
                __m128i s = _mm_loadl_epi64((const __m128i *)(const void *)p);
                f = _mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(s, s), 16));
                if (norm)
                    f = _mm_max_ps(_mm_div_ps(f, div), low);
                _mm_storeu_ps(out, _mm_or_ps(_mm_and_ps(f, keep), rest));
            }
            break;
        }
        }
    }
#endif
#define RUN(...) for (; k < count; k++, p += stride, out += step) { __VA_ARGS__ }
    switch (a->type) {
    case NV2A_VTX_FLOAT:
        switch (n) {
        case 4: RUN(memcpy(out, p, 16);) break;
        case 3: RUN(memcpy(out, p, 12); out[3] = 1.0f;) break;
        case 2: RUN(memcpy(out, p, 8); out[2] = 0.0f; out[3] = 1.0f;) break;
        default: RUN(memcpy(out, p, 4); out[1] = out[2] = 0.0f; out[3] = 1.0f;) break;
        }
        return;
    case NV2A_VTX_S32K:
    case NV2A_VTX_S1: {
        int norm = a->type == NV2A_VTX_S1;
        RUN(
            int16_t s[4] = { 0, 0, 0, 0 };
            float f[4];
            memcpy(s, p, n == 4 ? 8 : n == 3 ? 6 : n == 2 ? 4 : 2);
            f[0] = (float)s[0]; f[1] = (float)s[1];
            f[2] = (float)s[2]; f[3] = (float)s[3];
            if (norm) {
                f[0] = f[0] / 32767.0f; f[1] = f[1] / 32767.0f;
                f[2] = f[2] / 32767.0f; f[3] = f[3] / 32767.0f;
                f[0] = f[0] < -1.0f ? -1.0f : f[0];
                f[1] = f[1] < -1.0f ? -1.0f : f[1];
                f[2] = f[2] < -1.0f ? -1.0f : f[2];
                f[3] = f[3] < -1.0f ? -1.0f : f[3];
            }
            if (n < 4) f[3] = 1.0f;
            memcpy(out, f, 16);
        )
        return;
    }
    case NV2A_VTX_CMP:
        RUN(
            uint32_t w;
            memcpy(&w, p, 4);
            out[0] = (float)((int32_t)(w << 21) >> 21) / 1023.0f;
            out[1] = (float)((int32_t)(w << 10) >> 21) / 1023.0f;
            out[2] = (float)((int32_t)w >> 22) / 511.0f;
            out[3] = 1.0f;
        )
        return;
    default:
        RUN(if (!nv2a_vtx_decode(a->type, n, p, out)) memcpy(out, v->inl[i], 16);)
        return;
    }
#undef RUN
}

/* The format a stream can be read in as it is; 0 for the types and sizes
 * that go up as float4. *bytes: one element's size. */
static VkFormat native_format(const VertexAttr *a, UINT *bytes)
{
    static const uint8_t f32[5] = { 0, VK_FORMAT_R32_SFLOAT, VK_FORMAT_R32G32_SFLOAT,
                                    VK_FORMAT_R32G32B32_SFLOAT, VK_FORMAT_R32G32B32A32_SFLOAT };
    static const uint8_t u8[5] = { 0, VK_FORMAT_R8_UNORM, VK_FORMAT_R8G8_UNORM, 0,
                                   VK_FORMAT_R8G8B8A8_UNORM };
    static const uint8_t s16[5] = { 0, VK_FORMAT_R16_SNORM, VK_FORMAT_R16G16_SNORM, 0,
                                    VK_FORMAT_R16G16B16A16_SNORM };
    if (a->size < 1 || a->size > 4)
        return 0;
    switch (a->type) {
    case NV2A_VTX_D3DCOLOR: *bytes = 4;           return VK_FORMAT_B8G8R8A8_UNORM;
    case NV2A_VTX_FLOAT:    *bytes = 4 * a->size; return (VkFormat)f32[a->size];
    case NV2A_VTX_UBYTE:    *bytes = a->size;     return (VkFormat)u8[a->size];
    case NV2A_VTX_S1:       *bytes = 2 * a->size; return (VkFormat)s16[a->size];
    default:                return 0;
    }
}

/* ---- vertex programs ------------------------------------------------------- */

#define VS_MAX 256
typedef struct {
    uint32_t hash;              /* 0 = pass-through (no program) */
    int      used, bad;
    uint16_t inputs;            /* ATTR slots the shader reads */
    struct nv2a_aspect_gate hp; /* hor+: is this program 2D */
    PsMod    vs;
    int mvp;                    /* nv2a_pb_vk_tween.h: 1 oPos is dp4 with c[72..75],
                                 * 2 positions are on the screen already */
} VsEntry;
static VsEntry s_vs[VS_MAX];

static uint32_t program_hash(const struct nv2a_pb_vsh *v)
{
    uint32_t h = nv2a_vsh_program_hash(v, NULL);
    return h ? h : 1;
}


static VsEntry *vertex_shader(int program)
{
    static NV2AVshProgram parsed;
    static char hlsl[65536];
    static struct { int valid, program; uint32_t dwords, start; VsEntry *e; } memo;
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    uint32_t hash = 0;
    VsEntry *e = NULL;
    char name[32];
    int i;

    if (memo.valid && memo.program == program
            && memo.dwords == v->prog_dwords && memo.start == v->start)
        return memo.e;
    if (program)
        hash = program_hash(v);
    for (i = 0; i < VS_MAX && !e; i++)
        if (!s_vs[i].used || s_vs[i].hash == hash)
            e = &s_vs[i];
    if (!e)
        return NULL;
    if (!e->used) {
        e->used = 1;
        e->hash = hash;
        e->bad = 1;
        e->hp.two_d = -1;
        e->inputs = (1u << 0) | (1u << 3) | (1u << 4) | (0xFu << 9);
        snprintf(name, sizeof name, program ? "nv2a_vsh_%08X" : "nv2a_vsh_passthrough", hash);
        if (program) {
            d3d8_vsh_parse(&v->prog[v->start][0], NV2A_VSH_SLOTS - (int)v->start, &parsed);
            e->inputs = parsed.inputs_read;
            e->bad = d3d8_vsh_generate_hlsl_ex(&parsed, NV2A_VSH_HLSL_SCREEN_SPACE,
                                               hlsl, sizeof hlsl) <= 0
                     || !compile(name, hlsl, 0, &e->vs);
            e->mvp = strstr(hlsl, ", c[75])") && strstr(hlsl, ", c[72])")
                     && strstr(hlsl, "R12, c[58]") ? 1
                   : strstr(hlsl, "nv_mad(v0, c[65], R2)") ? 2 : 0;
        } else {
            static const char pass[] = NV2A_HLSL_VS_PASS;
            e->bad = !compile(name, pass, 0, &e->vs);
        }
        if (e->bad)
            fprintf(stderr, LOGP "program %08X: no shader, its batches are skipped\n", hash);
    }
    memo.valid = 1;
    memo.program = program;
    memo.dwords = v->prog_dwords;
    memo.start = v->start;
    memo.e = e->bad ? NULL : e;
    return memo.e;
}

/* ---- textures (nv2a_pb_d3d11.c has the rules) ------------------------------ */

static Stage         s_stage[4];
static const char   *s_stage_src[4];
static RenderTarget *s_stage_rt[4];
static int s_stage_cmp[4];      /* 1 + the compare function of a shadow-map stage */
static int s_stage_fail;        /* a shadow-map stage with nothing to bind */

#define TEX_MAX_TEXELS (2048u * 2048u)
#define TEX_CACHE 512   /* array bound; entries in use: tex_cache_n() */
typedef struct {
    uint32_t offset, color, width, height, pitch, palette, levels;
    int      cube;          /* six faces in a cube texture (nv2a_stage_cube_bind) */
    uint32_t gen;
    uint64_t used;          /* s_tc_clock at its last bind (nv2a_tex_cache_older) */
    uint32_t pack_gen;      /* nv2a_tex_pack_gen() it was uploaded under */
    uint64_t hash;
    int      live;
    /* What tex holds: the guest size, or a pack entry's (textures.pack);
     * a re-upload of another size or format makes a new texture. */
    uint32_t tex_w, tex_h, tex_levels;
    int      tex_bc, tex_cube;      /* tex_bc: XRTP_BC_* */
    /* What the sampler follows (nv2a_stage_lod): the entry's scale over the
     * guest texture, and its chain. 1 and tex_levels for guest texels. */
    uint32_t pack_scale, pack_levels;
    /* The entry is marked XRTP_FLAG_MIP_BLEND (nv2a_stage_lod's blend). */
    int pack_blend;
    /* The pack entry it holds is marked XRTP_FLAG_DETILE_HEX: kept whatever
     * textures.detile says, so the menu's toggle needs no re-upload. */
    int      pack_detile;
    /* The signed channels it was bound for (s_tex_sgn), in the key: the
     * same texels bound unsigned are another entry. `biased`: they went up
     * biased (nv2a_tex_signed_bias); a pack entry's never do. */
    int      sgn, biased;
    /* Guest texels standing in until nv2a_tex_redraw has drawn them. */
    int      redraw;
    /* Holds a redrawn texture: let go of once unused (tex_trim_redrawn). */
    int      redrawn;
    /* Redrawn by the host's painter: its edges are in its alpha. */
    int      painted;
    Img *tex;
} TexEntry;


static TexEntry  s_tc[TEX_CACHE];
static uint64_t  s_tc_clock;
static uint16_t  s_tc_hint[NV2A_TEX_CACHE_HINTS];
static uint32_t *s_texels;
static size_t    s_texels_cap;
static Img      *s_black, *s_magenta, *s_black_cube;    /* (0,0,0,1); undecoded; a cube's */
static uint32_t  s_stage_gen, s_tc_gen;
static TexEntry *s_tex_last;
static int       s_tex_sgn;

static void tex_free(TexEntry *e);
static void tex_trim_redrawn(void);
static int s_draw_painted;     /* the draw's first texture is the painter's */

static uint32_t tex_cache_n(void)
{
    static long n = -1;
    if (n < 0)
        n = nv2a_tex_cache_entries(recomp_env_int(RENV_TEX_CACHE, 512), TEX_CACHE);
    return (uint32_t)n;
}


static uint32_t tc_slot(const Stage *t, int cube)
{
    return nv2a_tex_cache_slot(t->offset, t->color, t->width, t->height, t->pitch, t->palette,
                               t->levels, cube);
}


static int no_mips(void)
{
    static int off = -1;
    if (off < 0)
        off = recomp_env(RENV_D3D11_NO_MIPS) != NULL;
    return off;
}


static void build_stages(void)
{
    extern uint32_t xbox_ContiguousAllocatedBytes(void);
    const uint32_t *regs = nv2a_pb_tex_regs();
    const uint8_t  *sets = nv2a_pb_tex_regs_set();
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    /* The stages are a function of the texture registers, the shader
     * program and the DMA resolve, whose answer moves only with the
     * contiguous arena's high-water mark. Unchanged, the last decode
     * stands: ~1.3 ms a flip on the Deck at 10k batches. */
    static struct { uint32_t gen, prog, contig; int set, ok; } memo;
    uint32_t gen = nv2a_pb_tex_regs_gen(), contig = xbox_ContiguousAllocatedBytes();
    int n;

    if (memo_on() && memo.ok && memo.gen == gen && memo.prog == v->shader_prog
        && memo.set == v->shader_set && memo.contig == contig)
        return;
    memo.gen = gen;
    memo.prog = v->shader_prog;
    memo.set = v->shader_set;
    memo.contig = contig;
    memo.ok = 1;
    s_stage_gen++;
    for (n = 0; n < 4; n++) {
        Stage *t = &s_stage[n];
        int mode;

        nv2a_stage_decode(n, &regs[(0x40u * n) / 4], &sets[(0x40u * n) / 4],
                          v->shader_set, v->shader_prog, nv2a_pb_dma_resolve,
                          NV2A_STAGE_P8_PALETTE | NV2A_STAGE_PITCH_LINEAR
                          | (no_mips() ? 0u : NV2A_STAGE_MIPS), t);
        mode = t->raw_mode;
        if (mode && mode != 4 && (!t->on || !t->valid)) {
            /* The program asks for a texture this stage cannot give: it
             * reads (0, 0, 0, 1) now, as a NONE stage. Said once per stage, mode and format, since a
             * world drawn in flat vertex colour starts exactly here. */
            static uint8_t said[4][32][32];
            uint8_t bit = (uint8_t)(1u << (t->color & 7));
            if (!(said[n][mode & 31][(t->color >> 3) & 31] & bit)) {
                said[n][mode & 31][(t->color >> 3) & 31] |= bit;
                fprintf(stderr, LOGP "\x1b[1;35mstage %d: mode %d with no texture"
                        " (enabled %d, offset 0x%08X, format 0x%02X, %ux%u, pitch %u)"
                        "\x1b[0m\n", n, mode, t->on, t->offset, t->color,
                        t->width, t->height, t->pitch);
            }
        }
        if (t->mode == 5)
            t->mode = 0;    /* CLIP_PLANE: no texture, the register reads 0;
                             * the kill is clip_mode's (nv2a_ps_consts_fill) */
    }
}


/* A cube map whose six faces are live targets, one each (reflections the
 * title draws itself): kept as a cube of its own, a face copied over when it
 * was drawn since. A wide view's extra columns at a target's sides (hor+ pad)
 * are left out. */
static struct {
    uint32_t addr, stride, w;   /* the last one bound; stride 0: none yet */
    RenderTarget *rt[6];
    Img *im, *from[6];
    uint32_t ver[6];
} s_cube;
static int s_cube_live[4];      /* this draw's stages that read it */

static int cube_live(const Stage *t)
{
    uint32_t stride = nv2a_stage_cube_extent(t) / 6u;
    int i, k;
    RenderTarget *rt[6];
    if (!stride || !t->width || t->width != t->height)
        return 0;
    for (k = 0; k < 6; k++) {
        for (i = 0; i < RT_MAX; i++)
            if (s_rt[i].tex && s_rt[i].addr == t->offset + (uint32_t)k * stride
                    && s_rt[i].w == t->width && s_rt[i].h == t->height)
                break;
        if (i == RT_MAX || (k && (s_rt[i].hh != rt[0]->hh || s_rt[i].hw != rt[0]->hw))
                || s_rt[i].hw < s_rt[i].hh)
            return 0;
        rt[k] = &s_rt[i];
    }
    s_cube.addr = t->offset;
    s_cube.stride = stride;
    s_cube.w = t->width;
    memcpy(s_cube.rt, rt, sizeof rt);
    return 1;
}

static Img *cube_img(void)
{
    uint32_t n = s_cube.rt[0]->hh;
    int k;
    if (s_cube.im && s_cube.im->w != n) {
        img_free(s_cube.im);
        s_cube.im = NULL;
    }
    if (!s_cube.im) {
        memset(s_cube.from, 0, sizeof s_cube.from);
        if (!(s_cube.im = img_make(IMG_TEX, VK_FORMAT_B8G8R8A8_UNORM, n, n, 1, 1)))
            return NULL;
    }
    for (k = 0; k < 6; k++) {
        Img *src = s_cube.rt[k]->tex;
        VkImageCopy c;
        if (s_cube.from[k] == src && s_cube.ver[k] == src->ver)
            continue;
        s_cube.from[k] = src;
        s_cube.ver[k] = src->ver;
        rend_end();
        img_to(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
               VK_ACCESS_2_TRANSFER_READ_BIT);
        img_to(s_cube.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
               VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
        memset(&c, 0, sizeof c);
        c.srcSubresource.aspectMask = c.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        c.srcSubresource.layerCount = c.dstSubresource.layerCount = 1;
        c.dstSubresource.baseArrayLayer = (uint32_t)k;
        c.srcOffset.x = (int32_t)(src->w - n) / 2;
        c.extent.width = c.extent.height = n;
        c.extent.depth = 1;
        vkCmdCopyImage(cb(), src->img, src->layout, s_cube.im->img, s_cube.im->layout, 1, &c);
    }
    return s_cube.im;
}

/* nv2a_stage.cube_rt for this draw's stages, against the live targets. */
static void stages_cube_rt(void)
{
    int n, i;
    for (n = 0; n < 4; n++) {
        Stage *t = &s_stage[n];
        t->cube_rt = 0;
        for (i = 0; t->cube && i < RT_MAX && !t->cube_rt; i++)
            /* Only a live target: one the title has since overwritten
             * (a level's cube loaded over a menu's leftover target) is
             * dropped here, as rt_texture drops one at its own address,
             * or the cube would read 2D until the target was evicted. */
            t->cube_rt = s_rt[i].tex
                         && nv2a_stage_cube_over_rt(t, s_rt[i].addr, s_rt[i].pitch * s_rt[i].h)
                         && !rt_drop_if_stale(&s_rt[i], "cube");
        s_cube_live[n] = t->cube_rt && cube_live(t);
        if (s_cube_live[n])
            t->cube_rt = 0;
    }
}


static uint32_t tex_extent(const Stage *t, int cube)
{
    if (!t->valid || (uint64_t)t->width * t->height > TEX_MAX_TEXELS)
        return 0;
    if (cube)
        return nv2a_stage_cube_extent(t);
    return nv2a_tex_extent(t->color, t->width, t->height, t->pitch, t->levels);
}


static int decode_texture(const Stage *t, uint32_t faces)
{
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset() + t->offset;
    size_t n = nv2a_tex_texels(t->width, t->height, t->levels);
    const uint32_t *pal = NULL;
    uint32_t f, stride = faces > 1 ? nv2a_stage_face_stride(t) : 0;

    if (n * faces > s_texels_cap) {
        uint32_t *p = (uint32_t *)realloc(s_texels, n * faces * 4);
        if (!p)
            return 0;
        s_texels = p;
        s_texels_cap = n * faces;
    }
    if (t->color == NV2A_TEX_P8)
        pal = (const uint32_t *)((const uint8_t *)xbox_GetMemoryOffset()
                                 + t->palette);
    if (s_tex_sgn & NV2A_TEX_YUV_RAW) {   /* YUV is linear 2D: one face */
        nv2a_tex_decode_yuv_raw(mem, t->color, t->width, t->height, t->pitch, s_texels);
        return 1;
    }
    for (f = 0; f < faces; f++)
        nv2a_tex_decode(mem + f * stride, t->color, t->width, t->height, t->pitch, t->levels,
                        pal, pal ? t->pal_len : 0, s_texels + n * f);
    return 1;
}


/* e's image at this size: a new one is made before the old one goes, so a
 * refusal leaves e as it was. */
static int tex_alloc(TexEntry *e, uint32_t width, uint32_t height, uint32_t levels,
                     int bc, int cube)
{
    Img *im;
    if (e->tex && e->tex_w == width && e->tex_h == height && e->tex_levels == levels
            && e->tex_bc == bc && e->tex_cube == cube)
        return 1;
    im = img_make(IMG_TEX, bc == XRTP_BC_3 ? VK_FORMAT_BC3_UNORM_BLOCK
                           : bc == XRTP_BC_1 ? VK_FORMAT_BC1_RGBA_UNORM_BLOCK
                                             : VK_FORMAT_B8G8R8A8_UNORM,
                  width, height, levels, cube);
    if (!im)
        return 0;
    img_free(e->tex);
    e->tex = im;
    e->tex_w = width;
    e->tex_h = height;
    e->tex_levels = levels;
    e->tex_bc = bc;
    e->tex_cube = cube;
    return 1;
}

static void up_region(VkBufferImageCopy *r, size_t at, uint32_t level, uint32_t face,
                      uint32_t w, uint32_t h)
{
    memset(r, 0, sizeof *r);
    r->bufferOffset = at;
    r->imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r->imageSubresource.mipLevel = level;
    r->imageSubresource.baseArrayLayer = face;
    r->imageSubresource.layerCount = 1;
    r->imageExtent.width = w;
    r->imageExtent.height = h;
    r->imageExtent.depth = 1;
}

static int tex_upload(TexEntry *e, const Stage *t, uint64_t hash)
{
    s_tc_gen++;
    const uint32_t *src = NULL;
    const uint8_t *p;
    uint32_t width = t->width, height = t->height, levels = t->levels;
    uint32_t l, f, nrg = 0;
    VkBufferImageCopy rg[6 * 16];
    int bc = XRTP_BC_NONE;
    struct nv2a_tex_pack_entry *pe = NULL;
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    int redrawn = 0, redraw = 0;
    uint64_t plane = 0;
    e->redraw = 0;
    if (e->cube) {
        /* No pack entry is a cube map: the six faces go up from the guest.
         * tex_dump writes face 0, the first texels decoded. */
        if (!decode_texture(t, 6) || !tex_alloc(e, width, height, levels, 0, 1))
            return 0;
        nv2a_tex_signed_bias(s_texels, nv2a_tex_texels(width, height, levels) * 6,
                             s_tex_sgn & 0xF);
        e->biased = (s_tex_sgn & 0xF) != 0;
        p = (const uint8_t *)s_texels;
        for (f = 0; f < 6; f++)
            for (l = 0; l < levels; l++) {
                uint32_t w = nv2a_tex_level_dim(width, l), h = nv2a_tex_level_dim(height, l);
                up_region(&rg[nrg++], (size_t)(p - (const uint8_t *)s_texels), l, f, w, h);
                p += (size_t)w * h * 4u;
            }
        if (!img_upload(e->tex, s_texels, (size_t)(p - (const uint8_t *)s_texels), rg, nrg, 1))
            return 0;
        e->pack_scale = 1;
        e->pack_levels = levels;
        e->pack_blend = 0;
        e->pack_detile = 0;
        s_tex_uploads++;
        nv2a_stats_add(NV2A_STAT_TEX_UPLOADS, 1);
        if (levels > 1)
            s_tex_mip_uploads++;
        return 1;
    }
    /* A provider's host image (nv2a_host_image.h: a texture the game
     * writes as it runs, drawn at the render scale) comes before the pack,
     * whose entries cannot key such a texture. Its buffer is the
     * provider's, never s_texels. A size the device refuses falls through
     * to the pack and then the guest, as on Metal (tex_alloc keeps the
     * texture it made, so the upload below does not make it again). */
    if (nv2a_host_image_count() && !(s_tex_sgn & NV2A_TEX_YUV_RAW)) {
        struct nv2a_host_image hi;
        if (nv2a_host_image_get(mem, t, hash, nv2a_host_render_scale(), &hi)
                && tex_alloc(e, hi.width, hi.height, 1, XRTP_BC_NONE, 0)) {
            src = hi.texels;
            width = hi.width;
            height = hi.height;
            levels = 1;
        }
    }
    /* A pack entry holds RGB: a stage bound raw YUV goes up from the
     * guest. */
    if (!src && nv2a_tex_pack_count() && !(s_tex_sgn & NV2A_TEX_YUV_RAW)) {
        /* The exact entry, else a P8 plane's recolour entry under the
         * palette bound now (into the pack's buffer, never s_texels). */
        pe = nv2a_stage_pack_find(mem, t, hash);
        /* D3D11 has no ASTC (a pack v7 entry for GLES phones): the guest
         * texels go up, the entry counted refused. */
        if (pe && (pe->bc == XRTP_BC_ASTC || (pe->bc && !s_has_bc)))
            pe = NULL;
        if (pe && (src = nv2a_stage_pack_texels(mem, t, pe)) != NULL) {
            width = pe->width;
            height = pe->height;
            levels = pe->levels;
            bc = pe->bc;
        } else {
            nv2a_tex_pack_miss(hash, t->width, t->height, t->color, t->levels);
        }
    }
    /* A texture the host wants redrawn: the guest's until it is done. */
    if (!src && t->color == NV2A_TEX_P8 && t->levels == 1 && !s_tex_sgn
            && t->pal_len == 256
            && (nv2a_tex_redraw_has_painter() || (nv2a_tex_redraw_planes_n() && nv2a_tex_pack_kind_enabled(XRTP_KIND_WORLD)))
            && (nv2a_tex_redraw_paints(plane = nv2a_stage_plane_hash(mem, t), (int)t->width, (int)t->height)
                || (nv2a_tex_redraw_planes_n() && nv2a_tex_pack_kind_enabled(XRTP_KIND_WORLD) && nv2a_tex_redraw_wants(plane)))) {
        int scale;
        redraw = 1;
        if ((src = nv2a_tex_redraw_get(hash, &scale)) != NULL) {
            width = t->width * (uint32_t)scale;
            height = t->height * (uint32_t)scale;
            levels = NV2A_TEX_REDRAW_LEVELS;
            redrawn = 1;
        }
    }
    if (src && !tex_alloc(e, width, height, levels, bc, 0)) {
        /* A refused entry is a miss too, tagged so in the trace. A
         * recolour entry's output buffer is done with all the same: past
         * its threshold, release frees it. */
        if (pe) {
            nv2a_tex_pack_miss(hash, t->width, t->height, t->color, t->levels);
            if (pe->flags & XRTP_FLAG_RECOLOUR)
                nv2a_tex_pack_release(pe);
        }
        src = NULL;
        redrawn = redraw = 0;
        width = t->width;
        height = t->height;
        levels = t->levels;
        bc = XRTP_BC_NONE;
    }
    /* RECOMP_DEBUG=tex_dump writes the guest's texels, never the pack's. */
    if (src && nv2a_tex_dump_on())
        nv2a_stage_dump_upload(mem, t, hash, nv2a_tex_dump_wants(t, hash) && decode_texture(t, 1)
                                             ? s_texels : NULL);
    if (!src) {
        if (!decode_texture(t, 1) || !tex_alloc(e, width, height, levels, 0, 0))
            return 0;
        src = s_texels;
        if (nv2a_tex_dump_on() && !(s_tex_sgn & NV2A_TEX_YUV_RAW))
            nv2a_stage_dump_upload(mem, t, hash, s_texels);
        if (redraw)
            e->redraw = nv2a_tex_redraw_submit(hash, plane, (const uint32_t *)(mem + t->palette), s_texels, (int)width, (int)height);
        nv2a_tex_signed_bias(s_texels, nv2a_tex_texels(width, height, levels), s_tex_sgn & 0xF);
    }
    /* Block levels go up as they are, one row of 4x4 blocks per pitch. */
    p = (const uint8_t *)src;
    for (l = 0; l < levels; l++) {
        uint32_t w = nv2a_tex_level_dim(width, l), h = nv2a_tex_level_dim(height, l);
        uint32_t row = bc ? (w + 3u) / 4u * (bc == XRTP_BC_1 ? 8u : 16u) : w * 4u;
        uint32_t rows = bc ? (h + 3u) / 4u : h;
        up_region(&rg[nrg++], (size_t)(p - (const uint8_t *)src), l, 0, w, h);
        p += (size_t)row * rows;
    }
    if (!img_upload(e->tex, src, (size_t)(p - (const uint8_t *)src), rg, nrg, 1)) {
        if (pe && src != s_texels)
            nv2a_tex_pack_release(pe);
        return 0;
    }
    /* src is the guest's when the entry was refused above. */
    e->pack_scale = src != s_texels ? nv2a_stage_pack_scale(t->width, width) : 1u;
    e->pack_levels = levels;
    e->redrawn = redrawn;
    e->painted = redrawn && nv2a_tex_redraw_paints(plane, (int)t->width, (int)t->height) != 0;
    if (redrawn)
        tex_trim_redrawn();
    e->pack_blend = redrawn || (pe && src != s_texels && (pe->flags & XRTP_FLAG_MIP_BLEND));
    e->pack_detile = pe && src != s_texels && (pe->flags & XRTP_FLAG_DETILE_HEX);
    e->biased = src == s_texels && (s_tex_sgn & 0xF) != 0;
    if (pe && src != s_texels)
        nv2a_tex_pack_release(pe);
    s_tex_uploads++;
    nv2a_stats_add(NV2A_STAT_TEX_UPLOADS, 1);
    if (levels > 1)
        s_tex_mip_uploads++;
    return 1;
}


/* Redrawn textures are large, and a game that streams (a car in and out of a
 * showroom) would fill the cache with ones it is done with: those not bound
 * for some seconds go as new ones come. The redraw keeps the latest. */
static void tex_trim_redrawn(void)
{
    uint32_t i, flips = nv2a_pb_gpu_state()->flips;

    for (i = 0; i < TEX_CACHE; i++)
        if (s_tc[i].live && s_tc[i].redrawn && flips - s_tc[i].gen > 300u)
            tex_free(&s_tc[i]);
}


static void tex_free(TexEntry *e)
{
    s_tc_gen++;
    img_free(e->tex);
    memset(e, 0, sizeof *e);
}

static uint64_t tex_hash_pal(const uint8_t *mem, const Stage *t, uint32_t bytes)
{
    return nv2a_stage_hash(mem, t, bytes);
}


static Img *tex_bind_body(const Stage *t, int cube);

static Img *tex_bind(const Stage *t, int cube)
{
    Img *v = tex_bind_body(t, cube);
    return cube && (v == s_black || v == s_magenta) ? s_black_cube : v;
}


static Img *tex_bind_body(const Stage *t, int cube)
{
    const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    uint32_t bytes = tex_extent(t, cube), i;
    TexEntry *e = NULL, *victim = &s_tc[0];
    uint32_t slot;

    s_tex_last = NULL;

    if (!bytes) {
        /* A format with no decoder is magenta, and said once, loudly: white
         * or black passes for a texture that decoded to that. */
        static uint8_t said[256];
        if ((uint64_t)t->width * t->height > TEX_MAX_TEXELS)
            return s_black;
        if (!said[t->color & 0xFF]) {
            said[t->color & 0xFF] = 1;
            fprintf(stderr, LOGP "\x1b[1;35mtexture format 0x%02X (%ux%u at"
                    " 0x%08X) not decoded: drawn magenta\x1b[0m\n",
                    t->color, t->width, t->height, t->offset);
        }
        return s_magenta ? s_magenta : s_black;
    }
    slot = tc_slot(t, cube);
    if (memo_on() && s_tc_hint[slot]) {
        TexEntry *c = &s_tc[s_tc_hint[slot] - 1];
        if (c->live && c->offset == t->offset && c->color == t->color
                && c->width == t->width && c->height == t->height
                && c->pitch == t->pitch && c->palette == t->palette
                && c->levels == t->levels && c->cube == cube && c->sgn == s_tex_sgn)
            e = c;
    }
    uint32_t n = tex_cache_n();
    for (i = 0; !e && i < n; i++) {
        TexEntry *c = &s_tc[i];
        if (c->live && c->offset == t->offset && c->color == t->color
                && c->width == t->width && c->height == t->height
                && c->pitch == t->pitch && c->palette == t->palette
                && c->levels == t->levels && c->cube == cube && c->sgn == s_tex_sgn) {
            e = c;
            break;
        }
        if (nv2a_tex_cache_older(c->live, c->used, victim->live, victim->used))
            victim = c;
    }
    if (e) {
        /* A pack toggle (nv2a_tex_pack_gen) changes what the same texels
         * upload as: re-upload as if the hash had moved. */
        uint32_t pg = nv2a_tex_pack_gen();
        if (e->gen != g->flips || e->pack_gen != pg) {
            uint64_t h = tex_hash_pal(mem, t, bytes);
            s_tex_rehash++;
            e->gen = g->flips;
            if (h != e->hash || e->pack_gen != pg || (e->redraw && nv2a_tex_redraw_ready(h))) {
                s_tex_changed++;
                /* The hash moves only with the texels: a failed upload keeps
                 * the old texture and is tried again next flip. */
                if (!tex_upload(e, t, h))
                    return s_black;
                e->hash = h;
                e->pack_gen = pg;
            }
        }
    } else {
        e = victim;
        tex_free(e);
        e->offset = t->offset;
        e->color = t->color;
        e->width = t->width;
        e->height = t->height;
        e->pitch = t->pitch;
        e->palette = t->palette;
        e->levels = t->levels;
        e->cube = cube;
        e->sgn = s_tex_sgn;
        e->gen = g->flips;
        e->hash = tex_hash_pal(mem, t, bytes);
        e->pack_gen = nv2a_tex_pack_gen();
        if (!tex_upload(e, t, e->hash)) {
            tex_free(e);
            return s_black;
        }
        e->live = 1;
    }
    e->used = ++s_tc_clock;
    s_tc_hint[slot] = (uint16_t)(e - s_tc + 1);
    s_tex_last = e;
    return e->tex;
}


static Img *solid_texture(uint32_t argb, int cube)
{
    uint32_t px[6] = { argb, argb, argb, argb, argb, argb };
    Img *im = img_make(IMG_TEX, VK_FORMAT_B8G8R8A8_UNORM, 1, 1, 1, cube);
    VkBufferImageCopy r;
    up_region(&r, 0, 0, 0, 1, 1);
    r.imageSubresource.layerCount = cube ? 6 : 1;
    if (im && !img_upload(im, px, cube ? sizeof px : 4, &r, 1, 1)) {
        img_free(im);
        return NULL;
    }
    return im;
}

/* ---- samplers -------------------------------------------------------------- */

static VkSamplerAddressMode address_mode(uint32_t m)
{
    switch (m) {
    case 1:  return VK_SAMPLER_ADDRESS_MODE_REPEAT;
    case 2:  return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    case NV2A_ADDR_BORDER: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
    default: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    }
}

#define SMP_MAX 1024
static struct { uint64_t key; uint32_t border; VkSampler s; } s_smp[SMP_MAX];
static int s_smp_n;
static int s_smp_last[4];

/* The sampler of stage t (SET_TEXTURE_FILTER, CONTROL0, the wrap modes); e:
 * the cache entry bound to it, or NULL. As the D3D11 backend's. */
static VkSampler sampler(const Stage *t, int bump_source, const TexEntry *e)
{
    static int point = -1;
    static float blend_bias = 1e9f;
    VkSamplerCreateInfo ci = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
    VkSamplerCustomBorderColorCreateInfoEXT cb =
        { VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_CREATE_INFO_EXT };
    uint32_t u = t->addr_u & 0xF, v = t->addr_v & 0xF, border;
    int mn, mg, mip, guest_mip, i, k = (int)(t - s_stage), cmp = s_stage_cmp[k];
    unsigned an;
    uint64_t key;
    struct nv2a_stage_lod lod;
    float lim = s_props.limits.maxSamplerLodBias;

    if (point < 0)
        point = recomp_env(RENV_D3D11_POINT) != NULL;
    if (blend_bias > 1e8f)
        blend_bias = nv2a_stage_blend_bias(recomp_env(RENV_PACK_MIP_BIAS));
    mn = !point && nv2a_tex_filter_linear(t->filter, 0);
    mg = !point && nv2a_tex_filter_linear(t->filter, 1);
    guest_mip = t->levels > 1 ? nv2a_tex_filter_mip(t->filter) : 0;
    lod = nv2a_stage_lod(guest_mip, t->lod_min, t->lod_max, e ? e->pack_scale : 1u,
                         e ? e->pack_levels : 1u, e && e->pack_blend, blend_bias);
    mip = lod.mip;
    an = s_has_aniso ? nv2a_stage_aniso(t, guest_mip, mn, bump_source) : 0;
    key = u | v << 4 | (uint64_t)mn << 8 | (uint64_t)mg << 9
        | (uint64_t)mip << 10 | (uint64_t)an << 35 | lod.key | (uint64_t)cmp << 52;
    if (guest_mip)
        key |= (uint64_t)(t->filter & 0x1FFFu) << 12
             | (uint64_t)t->lod_min << 25 | (uint64_t)t->lod_max << 29;
    border = (u == NV2A_ADDR_BORDER || v == NV2A_ADDR_BORDER) ? t->border : 0;
    i = s_smp_last[k];
    if (i < s_smp_n && s_smp[i].key == key && s_smp[i].border == border)
        return s_smp[i].s;
    for (i = 0; i < s_smp_n; i++)
        if (s_smp[i].key == key && s_smp[i].border == border) {
            s_smp_last[k] = i;
            return s_smp[i].s;
        }
    if (s_smp_n == SMP_MAX)
        return s_smp[0].s;
    ci.minFilter = mn || an ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    ci.magFilter = mg || an ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    ci.mipmapMode = mip == 2 || an ? VK_SAMPLER_MIPMAP_MODE_LINEAR
                                   : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    if (an) {
        ci.anisotropyEnable = VK_TRUE;
        ci.maxAnisotropy = (float)an < s_props.limits.maxSamplerAnisotropy
                         ? (float)an : s_props.limits.maxSamplerAnisotropy;
    }
    if (cmp) {
        ci.minFilter = mn ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        ci.magFilter = mg ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        ci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        ci.anisotropyEnable = VK_FALSE;
        ci.compareEnable = VK_TRUE;
        ci.compareOp = (VkCompareOp)(cmp - 1);      /* NEVER is 0 in both */
    }
    ci.addressModeU = address_mode(u);
    ci.addressModeV = address_mode(v);
    ci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    ci.mipLodBias = guest_mip ? nv2a_tex_lod_bias(t->filter) : lod.bias;
    if (ci.mipLodBias > lim) ci.mipLodBias = lim;
    if (ci.mipLodBias < -lim) ci.mipLodBias = -lim;
    ci.minLod = lod.min;
    ci.maxLod = lod.max;
    ci.borderColor = border == 0xFFFFFFFFu ? VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE
                   : border >> 24 >= 0x80 ? VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK
                                          : VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
    if (s_has_border && border && border != 0xFFFFFFFFu && border != 0xFF000000u) {
        nv2a_argb_to_float4(border, cb.customBorderColor.float32);
        ci.borderColor = VK_BORDER_COLOR_FLOAT_CUSTOM_EXT;
        ci.pNext = &cb;
    }
    if (vkCreateSampler(s_dev, &ci, NULL, &s_smp[s_smp_n].s) != VK_SUCCESS)
        return s_smp[0].s;
    s_smp[s_smp_n].key = key;
    s_smp[s_smp_n].border = border;
    s_smp_last[k] = s_smp_n;
    return s_smp[s_smp_n++].s;
}

/* ---- depth textures -------------------------------------------------------- */

/* The far plane, for a shadow map with no buffer behind it. */
static Img *depth_far(void)
{
    static Img *im;
    VkImageSubresourceRange r = { VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT,
                                  0, 1, 0, 1 };
    VkClearDepthStencilValue v = { 1.0f, 0 };
    if (!im && (im = img_make(IMG_DEPTH, s_zfmt, 1, 1, 1, 0)) != NULL) {
        rend_end();
        img_to(im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
               VK_ACCESS_2_TRANSFER_WRITE_BIT);
        vkCmdClearDepthStencilImage(cb(), im->img, im->layout, &v, 1, &r);
    }
    return im;
}

/* What a shadow-map stage t samples, its guest size and hor+ pad. */
static Img *depth_texture(const Stage *t, uint32_t *w, uint32_t *h, uint32_t *pad)
{
    const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    DepthTarget *d = NULL;
    int i;

    *w = t->width;
    *h = t->height;
    *pad = 0;
    for (i = 0; i < DT_MAX; i++) {
        DepthTarget *c = &s_dt[i];
        if (c->tex && !((c->zeta ^ t->offset) & 0x07FFFFFFu) && (!d || c->last_use > d->last_use))
            d = c;
    }
    /* No buffer, or the one of the pass drawing it. */
    if (!d || (!((d->zeta ^ v->zeta_offset) & 0x07FFFFFFu)
               && (v->depth_enable || (v->stencil_enable && ((g->format >> 4) & 0xF) == 2)))) {
        static int said;
        if (said++ < 4)
            fprintf(stderr, LOGP "depth texture 0x%08X (%ux%u): read as the far plane\n",
                    t->offset, t->width, t->height);
        return depth_far();
    }
    *w = d->w;
    *h = d->h;
    *pad = d->pad;
    return d->tex;
}

/* ---- pixel shaders --------------------------------------------------------- */

#define RC_MAX 512
typedef struct {
    uint32_t          hash;
    int               used, bad;
    uint64_t          last_use;
    NV2ACombinerState st;
    PsMod             ps;
} RcEntry;
static RcEntry  s_rc[RC_MAX];
static uint64_t s_rc_compiles;
static RcEntry *s_rc_last;

static uint32_t rc_hash(const NV2ACombinerState *st)
{
    const uint8_t *p = (const uint8_t *)st;
    uint32_t h = 0x811C9DC5u;
    size_t i;
    for (i = 0; i < sizeof *st; i++)
        h = (h ^ p[i]) * 0x01000193u;
    return h ? h : 1;
}


/* The basic pixel shader, and render.snap_2d's. NULL: not built. */
static PsMod *basic_ps(int snap)
{
    static const char src0[] = NV2A_HLSL_PS_BASIC, src1[] = NV2A_HLSL_PS_BASIC_SNAP;
    static PsMod m[2];
    static int tried[2];
    if (!tried[snap]) {
        tried[snap] = 1;
        if (!compile(snap ? "nv2a_ps_diffuse_snap" : "nv2a_ps_diffuse", snap ? src1 : src0, 1,
                     &m[snap]))
            m[snap].m = VK_NULL_HANDLE;
    }
    return m[snap].m ? &m[snap] : NULL;
}

/* NULL when the shader cannot be built. */
static PsMod *combiner_ps(const NV2ACombinerState *st)
{
    static char src[32768];
    uint32_t h = rc_hash(st);
    RcEntry *e = NULL, *lru = &s_rc[0];
    int i;

    for (i = 0; i < RC_MAX; i++) {
        RcEntry *c = &s_rc[i];
        if (!c->used) {
            e = c;      /* filled front to back: nothing after it */
            break;
        }
        if (c->hash == h && !memcmp(&c->st, st, sizeof *st)) {
            c->last_use = s_tick;
            s_rc_last = c;
            return c->bad ? NULL : &c->ps;
        }
        if (c->last_use < lru->last_use)
            lru = c;
    }
    if (!e) {
        /* A module may go once its pipelines are made. */
        e = lru;
        if (!e->bad)
            vkDestroyShaderModule(s_dev, e->ps.m, NULL);
    }
    memset(e, 0, sizeof *e);
    s_rc_last = e;
    e->used = 1;
    e->hash = h;
    e->st = *st;
    e->last_use = s_tick;
    s_rc_compiles++;
    if (d3d8_combiners_generate_hlsl(st, src, (int)sizeof src) < 0
            || !compile("nv2a_ps_combiner", src, 1, &e->ps)) {
        fprintf(stderr, LOGP "combiner shader %08X failed (%d stages)\n", h, st->num_stages);
        e->bad = 1;
        return NULL;
    }
    return &e->ps;
}

/* ---- render to texture ----------------------------------------------------- */

static RenderTarget s_self, s_win;      /* copies: the target being drawn into, a window */
static uint64_t     s_self_copies, s_win_copies;

static int copy_make(RenderTarget *c, UINT w, UINT h, UINT hw, UINT hh)
{
    if (c->tex && (c->w != w || c->h != h || c->hw != hw || c->hh != hh)) {
        img_free(c->tex);
        c->tex = NULL;
    }
    if (!c->tex && !(c->tex = img_make(IMG_TARGET, VK_FORMAT_B8G8R8A8_UNORM, hw, hh, 1, 0)))
        return 0;
    c->w = w;
    c->h = h;
    c->hw = hw;
    c->hh = hh;
    return 1;
}

static RenderTarget *rt_self_copy(RenderTarget *rt)
{
    if (!copy_make(&s_self, rt->w, rt->h, rt->hw, rt->hh))
        return NULL;
    img_copy(s_self.tex, 0, 0, rt->tex, 0, 0, rt->hw, rt->hh);
    s_self.offset = rt->offset;
    s_self.pad = rt->pad;
    s_self.squeeze = rt->squeeze;
    s_self.addr = rt->addr;
    s_self.last_draw = rt->last_draw;
    s_self.last_clear = rt->last_clear;
    s_self_copies++;
    return &s_self;
}

static RenderTarget *rt_window_copy(RenderTarget *rt, const Stage *t, UINT x, UINT y)
{
    UINT n = rt->n ? rt->n : 1u;
    UINT pad = nv2a_rt_window_pad(x, t->width, rt->w, rt->pad);
    UINT hw = (t->width + 2u * pad) * n, hh = t->height * n;
    UINT sx = (rt->pad + x - pad) * n, sy = y * n;

    if (sx >= rt->hw || sy >= rt->hh || !copy_make(&s_win, t->width, t->height, hw, hh))
        return NULL;
    img_copy(s_win.tex, 0, 0, rt->tex, sx, sy, sx + hw > rt->hw ? rt->hw - sx : hw,
             sy + hh > rt->hh ? rt->hh - sy : hh);
    s_win.offset = t->offset;
    s_win.addr = rt->addr + y * rt->pitch;
    s_win.pad = pad;
    s_win.squeeze = nv2a_rt_window_squeeze(x, t->width, rt->w, rt->squeeze);
    s_win.n = n;
    s_win.pitch = rt->pitch;
    s_win.fmt = rt->fmt;
    s_win.copy = pad != 0;
    s_win.copy_flip = (uint32_t)s_presents;
    s_win.last_draw = rt->last_draw;
    s_win.last_clear = rt->last_clear;
    s_win_copies++;
    return &s_win;
}

static int aspect_trace(void)
{
    static int on = -1;
    if (on < 0)
        on = recomp_env(RENV_ASPECT_TRACE) != NULL;
    return on;
}


static RenderTarget *rt_texture(const Stage *t)
{
    static int off = -1;
    RenderTarget *self = NULL;
    int i;

    if (off < 0)
        off = recomp_env(RENV_D3D11_NO_RTT) != NULL;   /* A/B: decode memory */
    if (off || !t->offset)
        return NULL;
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        /* Low 27 bits: the same memory through either window. A 16-bit
         * texture binds too: this backend writes nothing back, so one
         * decoded from the guest bytes under a 16-bit surface reads black. */
        if (!rt->tex || ((rt->addr ^ t->offset) & 0x07FFFFFFu))
            continue;
        if (!nv2a_rt_tex_reads(t->color, t->pitch, rt->fmt, rt->pitch)) {
            /* Decoded from guest memory instead, which this backend never
             * writes a target back to: that reads black. The format
             * word is the last draw's: reuse matches offset and size only. */
            if (aspect_trace() && nv2a_rt_reject_new(rt->fmt, rt->pitch, t->color, t->pitch))
                fprintf(stderr, "[aspect.rt-reject] flip %llu: target 0x%08X surface fmt %X"
                        " pitch %u, texture fmt %X pitch %u\n",
                        (unsigned long long)s_presents, rt->addr, rt->fmt, rt->pitch, t->color,
                        t->pitch);
            continue;
        }
        if (rt_drop_if_stale(rt, "bind"))
            continue;   /* the texture decodes from the title's bytes */
        if (rt == s_cur) {
            self = rt;
            continue;
        }
        return rt;
    }
    if (self)
        return rt_self_copy(self);
    /* No target starts at the texture: one may hold it as a window. */
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        uint32_t x, y;
        if (!rt->tex || !nv2a_rt_tex_window(t->offset, t->color, t->pitch, t->width, t->height,
                                            rt->addr, rt->fmt, rt->pitch, rt->w, rt->h, &x, &y))
            continue;
        if (rt_drop_if_stale(rt, "bind"))
            continue;
        return rt_window_copy(rt, t, x, y);
    }
    return NULL;
}


/* ---- hor+ placement and the pixel stage ------------------------------------ */

/* What setup_pixel binds, for the draw that follows it. */
static Img      *s_px_im[4];
static VkSampler s_px_smp[4];
static int       s_ps_w;        /* the combiners' W variant is bound */

struct aspect_batch {
    int two_d, full_w;
    int place;          /* nv2a_aspect_place */
    int guest_tex;      /* a stage samples a guest picture (nv2a_aspect_picture) */
    /* A small 3D program triangle batch on a padded target, or on an
     * unpadded one drawn at another size (nv2a_aspect_fill_scaled), which
     * setup_pixel checks for a screen quad (nv2a_aspect_screen_quad) once
     * it knows the stages; NULL d for any other. */
    const struct nv2a_pb_draw *d;
    const VsEntry *vs;
    const uint32_t *idx;
    uint32_t lo, count, nidx;
    float lo_x, hi_x;
    /* An untextured clear quad (aspect_quad), its box for
     * nv2a_aspect_fill_map. */
    int fill;
    float fill_box[4];
    int vary_z;         /* a program's 2D batch off one oPos.z (nv2a_aspect_gate) */
    unsigned bump_src;  /* setup_pixel's nv2a_bump_sources, for the dump's facts */
    int post_tex;       /* a full-width 2D pass whose picture nv2a_aspect_place_tex dropped */
    /* The batch, for the copy test (aspect_copy_tracks): any batch. */
    const struct nv2a_pb_draw *draw;
    uint32_t draw_lo, draw_count;
};


static void aspect_log_squeeze(uint32_t hash, const RenderTarget *rt, float f)
{
    static uint32_t said[16][2];
    static unsigned n;
    uint32_t key = (uint32_t)(f * 65536.0f);
    unsigned i;
    for (i = 0; i < n; i++)
        if (said[i][0] == rt->offset && said[i][1] == key)
            return;
    if (n >= 16)
        return;
    said[n][0] = rt->offset;
    said[n++][1] = key;
    fprintf(stderr, LOGP "aspect: squeeze, vs %08X flip %u: target 0x%08X %ux%u holds"
            " the wide frame, %.4f a side\n", hash, nv2a_pb_gpu_state()->flips, rt->offset,
            rt->w, rt->h, f);
}


static void aspect_log(uint32_t hash, uint32_t count, uint32_t ntri, float lo_x,
                       float hi_x, const RenderTarget *rt, int place, int lift, int wide)
{
    static const char *const names[] = { "centre", "stretch", "cover" };
    enum { SET = 4096 };
    static uint64_t set[SET];
    static unsigned used;
    const Stage *t0 = &s_stage[0];
    uint64_t key = ((uint64_t)hash << 32 | (t0->mode ? t0->offset : 0)) * 0x9E3779B97F4A7C15ull
                   + (uint64_t)(place | lift << 4 | wide << 5) + 1u;
    unsigned h = (unsigned)(key >> 52) & (SET - 1u);
    while (set[h] && set[h] != key)
        h = (h + 1u) & (SET - 1u);
    if (set[h] || used >= SET / 2u)
        return;
    set[h] = key;
    used++;
    fprintf(stderr, "[aspect.program] %08X flip %llu: %u vertices %u tris x %g..%g on %ux%u"
            " pad %u at 0x%08X pitch %u, stage 0 %s 0x%08X fmt %X %ux%u pitch %u -> %s%s%s\n", hash,
            (unsigned long long)s_presents, count, ntri, lo_x, hi_x, rt->w, rt->h, rt->pad,
            rt->addr, rt->pitch,
            !t0->mode || t0->mode == 4 ? "none" : s_stage_rt[0] ? "rt" : "tex", t0->offset,
            t0->color, t0->width, t0->height, t0->pitch, names[place], lift ? " lift" : "",
            wide ? " wide" : "");
}


static void aspect_log_post(uint32_t hash, const RenderTarget *rt, int place)
{
    static const char *const names[] = { "centre", "stretch", "cover" };
    enum { SET = 256 };
    static uint64_t set[SET];
    static unsigned used;
    uint64_t key = ((uint64_t)hash << 32 | rt->w << 16 | rt->h) * 0x9E3779B97F4A7C15ull + 1u;
    unsigned h = (unsigned)(key >> 56) & (SET - 1u);
    while (set[h] && set[h] != key)
        h = (h + 1u) & (SET - 1u);
    if (set[h] || used >= SET / 2u)
        return;
    set[h] = key;
    used++;
    fprintf(stderr, "[aspect.post] %08X flip %llu: picture beside a padded target on %ux%u"
            " pad %u at 0x%08X -> %s\n", hash, (unsigned long long)s_presents, rt->w, rt->h,
            rt->pad, rt->addr, names[place]);
}


static void aspect_log_fill(uint32_t hash, uint32_t count, const float box[4],
                            const RenderTarget *rt, int place)
{
    enum { SET = 64, PER = 4 };
    static uint32_t key[SET];
    static uint8_t seen[SET];
    static unsigned used;
    unsigned i;

    for (i = 0; i < used && key[i] != hash; i++)
        ;
    if (i == used) {
        if (used >= SET)
            return;
        key[used++] = hash;
    }
    if (seen[i] >= PER)
        return;
    seen[i]++;
    fprintf(stderr, "[aspect.fill] %08X flip %llu: %u vertices box %g,%g..%g,%g on %ux%u"
            " host %ux%u pad %u at 0x%08X: %s\n", hash, (unsigned long long)s_presents, count,
            box[0], box[1], box[2], box[3], rt->w, rt->h, rt->hw, rt->hh, rt->pad, rt->addr,
            nv2a_aspect_fill_applies(rt->pad, place) ? "mapped" : "kept");
}


static void aspect_log_flat(uint32_t hash, uint32_t count, float w, const RenderTarget *rt)
{
    enum { SET = 256 };
    static uint64_t set[SET];
    static unsigned used;
    union { float f; uint32_t u; } wb = { w };
    uint64_t key = ((uint64_t)hash << 32 | wb.u) * 0x9E3779B97F4A7C15ull + 1u;
    unsigned h = (unsigned)(key >> 56) & (SET - 1u);
    while (set[h] && set[h] != key)
        h = (h + 1u) & (SET - 1u);
    if (set[h] || used >= SET / 2u)
        return;
    set[h] = key;
    used++;
    fprintf(stderr, "[aspect.flat] %08X flip %llu: %u vertices at w %g on %ux%u pad %u at"
            " 0x%08X\n", hash, (unsigned long long)s_presents, count, w, rt->w, rt->h, rt->pad,
            rt->addr);
}


static int aspect_copy_tracks(const struct aspect_batch *hp, const struct nv2a_pb_vsh *v,
                              const RenderTarget *src, const Stage *t, unsigned k)
{
    float vf[NV2A_ASPECT_UV_MAX * NV2A_VS_MAX_INPUTS * 4];
    float xy[NV2A_ASPECT_UV_MAX][2], uv[NV2A_ASPECT_UV_MAX][2];
    int slot[NV2A_VS_MAX_INPUTS];
    const struct nv2a_pb_draw *d = hp->draw;
    uint32_t n = 0, step, j, m;
    unsigned nf4 = 0, i;
    int norm, ok;

    if (!src->copy || !src->pad || src->copy_flip != (uint32_t)s_presents || !d
            || !hp->draw_count)
        return 0;
    if (d->program) {
        if (!hp->vs)
            return 0;
        for (i = 0; i < NV2A_VS_MAX_INPUTS; i++)
            if (hp->vs->inputs & (1u << i))
                slot[nf4++] = (int)i;
    } else {
        slot[nf4++] = 0;
        slot[nf4++] = 9 + (int)k;
    }
    step = hp->draw_count > NV2A_ASPECT_UV_MAX ? hp->draw_count / NV2A_ASPECT_UV_MAX : 1;
    for (j = 0; j < hp->draw_count && n < NV2A_ASPECT_UV_MAX; j += step, n++)
        for (i = 0; i < nf4; i++)
            vtx_input(d, v, (unsigned)slot[i], hp->draw_lo + j, vf + ((size_t)n * nf4 + i) * 4u);
    m = nv2a_aspect_uv_sample(d->program ? (const uint32_t (*)[4])v->prog : NULL, v->start,
                              (float (*)[4])(uintptr_t)v->c, vf, nf4, slot, n, k, xy, uv,
                              NV2A_ASPECT_UV_MAX);
    /* A swizzled texture's coordinates are normalised, a linear one's are
     * texels (the NV2A's rect textures). */
    norm = nv2a_tex_size_from_format(t->color);
    ok = nv2a_aspect_uv_tracks((const float (*)[2])xy, (const float (*)[2])uv, m,
                               norm ? (float)t->width : 1.0f, norm ? (float)t->height : 1.0f,
                               src->w, src->h);
    if (aspect_trace() && m) {
        static int said;
        if (said++ < 64)
            fprintf(stderr, LOGP "aspect: vs %08X stage %u reads copy 0x%08X: %u verts,"
                    " xy (%.1f,%.1f) uv (%.3f,%.3f), xy (%.1f,%.1f) uv (%.3f,%.3f): %s\n",
                    hp->vs ? hp->vs->hash : 0u, k, src->offset, hp->draw_count, xy[0][0],
                    xy[0][1], uv[0][0], uv[0][1], xy[m - 1][0], xy[m - 1][1], uv[m - 1][0],
                    uv[m - 1][1], ok ? "tracks, stretched" : "does not track");
    }
    return ok;
}


static int aspect_quad(struct aspect_batch *hp, const struct nv2a_pb_vsh *v, RenderTarget *rt,
                       int quad, int padded_rt, unsigned bars)
{
    float vf[NV2A_ASPECT_QUAD_MAX * NV2A_VS_MAX_INPUTS * 4], xy[NV2A_ASPECT_QUAD_MAX][2];
    int slot[NV2A_VS_MAX_INPUTS];
    unsigned nf4 = 0, i;
    uint32_t k;

    for (i = 0; i < NV2A_VS_MAX_INPUTS; i++)
        if (hp->vs->inputs & (1u << i))
            slot[nf4++] = (int)i;
    for (k = 0; k < hp->count; k++)
        for (i = 0; i < nf4; i++)
            vtx_input(hp->d, v, (unsigned)slot[i], hp->lo + k, vf + ((size_t)k * nf4 + i) * 4u);
    if (!nv2a_aspect_screen_quad((const uint32_t (*)[4])v->prog, v->start,
                                 (float (*)[4])(uintptr_t)v->c, vf, nf4, slot, hp->count, xy,
                                 &hp->lo_x, &hp->hi_x))
        return 0;
    if (quad && nv2a_aspect_quad_span(hp->lo_x, hp->hi_x, rt->w)
        && nv2a_aspect_full_tris((const float (*)[2])xy, hp->idx, hp->nidx / 3u, rt->w)
        && (padded_rt
            || (hp->fill = nv2a_aspect_quad_fills((const float (*)[2])xy, hp->count, rt->w,
                                                  rt->h, hp->fill_box)))) {
        nv2a_aspect_bar_mark(rt->bar_flip,
                             nv2a_aspect_third((const float (*)[2])xy, hp->count, rt->h),
                             nv2a_pb_gpu_state()->flips);
        return 1;
    }
    return bars && nv2a_aspect_band((const float (*)[2])xy, hp->count, rt->w, rt->h, bars);
}


static int aspect_fill_quad(struct aspect_batch *hp, const struct nv2a_pb_vsh *v,
                            const RenderTarget *rt)
{
    float vf[NV2A_ASPECT_QUAD_MAX * NV2A_VS_MAX_INPUTS * 4];
    int slot[NV2A_VS_MAX_INPUTS];
    unsigned nf4 = 0, i;
    uint32_t k;
    int n;

    if (!hp->d || hp->two_d || hp->nidx < 3u || !hp->count || hp->count > NV2A_ASPECT_QUAD_MAX
            || !nv2a_aspect_fill_scaled(rt->pad, rt->w, rt->h, rt->hw, rt->hh))
        return 0;
    for (n = 0; n < 4; n++)
        if ((s_stage[n].mode && s_stage[n].mode != 4) || s_stage_rt[n])
            return 0;
    for (i = 0; i < NV2A_VS_MAX_INPUTS; i++)
        if (hp->vs->inputs & (1u << i))
            slot[nf4++] = (int)i;
    for (k = 0; k < hp->count; k++)
        for (i = 0; i < nf4; i++)
            vtx_input(hp->d, v, (unsigned)slot[i], hp->lo + k, vf + ((size_t)k * nf4 + i) * 4u);
    return nv2a_aspect_fill_quad((const uint32_t (*)[4])v->prog, v->start,
                                 (float (*)[4])(uintptr_t)v->c, vf, nf4, slot, hp->count,
                                 hp->idx, hp->nidx / 3u, rt->w, rt->h, hp->fill_box);
}


static float aspect_squeeze(const struct aspect_batch *hp, const struct nv2a_pb_vsh *v,
                            RenderTarget *rt, unsigned bump_src)
{
    float vf[NV2A_ASPECT_UV_MAX * NV2A_VS_MAX_INPUTS * 4];
    float bxy[NV2A_ASPECT_UV_MAX][2];
    int slot[NV2A_VS_MAX_INPUTS];
    struct nv2a_squeeze_stage st[4];
    const struct nv2a_pb_draw *d = hp->draw;
    float f;
    unsigned nf4 = 0, i;
    uint32_t k, count = hp->draw_count;
    int n, want = rt->squeeze > 0.0f, covers = 0;

    for (n = 0; n < 4 && !want; n++)
        want = s_stage_rt[n] && (s_stage_rt[n]->pad || s_stage_rt[n]->squeeze > 0.0f);
    if (!want || !d || !count || count > NV2A_ASPECT_UV_MAX || (d->program && !hp->vs))
        return 0.0f;
    if (d->program) {
        for (i = 0; i < NV2A_VS_MAX_INPUTS; i++)
            if (hp->vs->inputs & (1u << i))
                slot[nf4++] = (int)i;
    } else {
        /* Position and the four texcoords, as Metal's pass-through inputs
         * (nv2a_aspect_uv_sample finds them by slot). */
        slot[nf4++] = 0;
        for (i = 0; i < 4; i++)
            slot[nf4++] = 9 + (int)i;
    }
    for (k = 0; k < count; k++)
        for (i = 0; i < nf4; i++)
            vtx_input(d, v, (unsigned)slot[i], hp->draw_lo + k, vf + ((size_t)k * nf4 + i) * 4u);
    if (d->program) {
        /* A gate of its own: the program's cadence is the 2D test's. */
        struct nv2a_aspect_gate g = { .two_d = 1 };
        float lo, hi;
        covers = nv2a_aspect_scan(&g, (const uint32_t (*)[4])v->prog, v->start,
                                  (float (*)[4])(uintptr_t)v->c, vf, nf4, slot, count, bxy, &lo,
                                  &hi)
                 && nv2a_rt_squeeze_covers((const float (*)[2])bxy, count, rt->w, rt->h);
    } else {
        for (k = 0; k < count; k++) {
            bxy[k][0] = vf[(size_t)k * nf4 * 4u];
            bxy[k][1] = vf[(size_t)k * nf4 * 4u + 1];
        }
        covers = nv2a_rt_squeeze_covers((const float (*)[2])bxy, count, rt->w, rt->h);
    }
    for (n = 0; n < 4; n++) {
        const Stage *t = &s_stage[n];
        const RenderTarget *src = s_stage_rt[n];
        memset(&st[n], 0, sizeof st[n]);
        if (src) {
            float uxy[NV2A_ASPECT_UV_MAX][2], uv[NV2A_ASPECT_UV_MAX][2];
            uint32_t m = covers ? nv2a_aspect_uv_sample(
                                      d->program ? (const uint32_t (*)[4])v->prog : NULL,
                                      v->start, (float (*)[4])(uintptr_t)v->c, vf, nf4, slot,
                                      count, (unsigned)n, uxy, uv, NV2A_ASPECT_UV_MAX)
                                : 0u;
            /* As aspect_copy_tracks: a swizzled texture's coordinates are
             * normalised, a linear one's texels. */
            int norm = nv2a_tex_size_from_format(t->color);
            st[n].kind = NV2A_SQUEEZE_RT;
            st[n].w = src->w;
            st[n].h = src->h;
            st[n].pad = src->pad;
            st[n].squeeze = src->squeeze;
            st[n].spans = nv2a_rt_squeeze_spans((const float (*)[2])uv, m,
                                                norm ? (float)t->width : 1.0f,
                                                norm ? (float)t->height : 1.0f, t->width,
                                                t->height);
        } else if (t->mode && t->mode != 4
                   && nv2a_aspect_picture(t->width, rt->w, bump_src >> n & 1)) {
            st[n].kind = NV2A_SQUEEZE_PICTURE;
        }
    }
    f = nv2a_rt_squeeze_pass(st, rt->w, rt->pad, count, covers);
    if (f > 0.0f && aspect_trace())
        aspect_log_squeeze(hp->vs ? hp->vs->hash : 0u, rt, f);
    {
        const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
        rt->squeeze = nv2a_rt_squeeze_mark(
            rt->squeeze, f,
            covers && nv2a_blend_replaces((int)g->blend_enable, g->blend_sfactor,
                                          g->blend_dfactor, g->blend_equation));
    }
    return f;
}


/* The stages in mask, bound for the combiners' shader, as the 2D stock
 * textures the basic shader reads. */
static void stages_flat(unsigned mask)
{
    int n;
    for (n = 0; n < 4; n++)
        if (mask >> n & 1)
            s_px_im[n] = tex_bind(&s_stage[n], 0);
}


static int st_w_on(int w, const struct nv2a_pb_draw *d)
{
    struct nv2a_wdepth_consts wc;
    if (!w)
        return 0;
    nv2a_wdepth_consts_fill(nv2a_pb_vsh_state(), d->prim, nv2a_pb_gpu_state()->format,
                            nv2a_host_draw_scale(s_draw_n), &wc);
    ub_put(UB_PSW, &wc, sizeof wc, 0);
    return 1;
}

static PsMod *setup_pixel(struct aspect_batch *hp, const struct nv2a_pb_draw *d,
                                      int w, uint64_t *ct)
{
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    Img *srv[4];
    VkSampler smp[4];
    PsConsts pc;
    int n, textured = 0;
    unsigned bump_src;
    float squeeze = 0.0f;

    s_ps_w = 0;
    build_stages();
    stages_cube_rt();
    bump_src = nv2a_bump_sources(s_stage, v->rc_set && (v->rc_ctl & 0xFF),
                                 v->other_stage_input);
    hp->bump_src = bump_src;
    {
        static int bump_trace = -1;
        if (bump_trace < 0)
            bump_trace = recomp_env(RENV_BUMP_TRACE) != NULL;
        if (bump_trace && v->rc_set && (v->rc_ctl & 0xFF))
            nv2a_bump_trace(v, s_stage, nv2a_pb_gpu_state()->flips);
    }
    nv2a_ps_consts_fill(v, s_stage, &pc, nv2a_host_draw_scale(s_draw_n));
    /* The stage loop's views, while nothing they come from has moved: the
     * same decoded stages (s_stage_gen) in the same flip (tex_bind checks
     * the texels once a flip), no texture uploaded or freed and no render
     * target made, grown, dropped or reformatted since. Only a batch whose
     * stages all came from the texture cache is remembered: a render
     * target's view (and the self copy, made per draw) goes through
     * rt_texture every time. Most batches of a busy frame repeat the last
     * one's textures; the loop was ~2.4 ms a flip at 10k batches on the
     * Deck. */
    static struct {
        uint32_t stage_gen, rt_gen, tc_gen, pack_gen;
        uint64_t flip;
        int ok, textured, combiner;
        unsigned flat_mask, zero_mask;
        uint32_t yuk;   /* nv2a_ps_yuv_key: SET_CONTROL0 is no stage register */
        Img *srv[4];
        TexEntry *e[4];
        /* By value: stages_flat's 2D re-binds run after the loop and can
         * evict one of these entries, and the dump must not read a freed or
         * reused slot's hash. */
        uint64_t hash[4];
        uint32_t scale[4];
        const char *src[4];
    } lm;
    /* A combiner draw binds cube maps as cubes, the basic shader as face 0. */
    int combiner = v->rc_set && (v->rc_ctl & 0xFF);
    unsigned flat_mask = 0;   /* stages bound as cubes, or black for no read:
                               * the basic shader wants their 2D texture */
    unsigned zero_mask = 0;   /* dot stages that read no texture */
    uint32_t rt_gen0 = s_rt_gen;   /* what cube_rt was decided against */
    /* Signed channels go up biased only for a combiner draw, whose key
     * reads them back; sraw: the signed stages bound as the stock bytes
     * (a render target, a pack entry, a fallback). */
    uint32_t sgk = combiner ? nv2a_ps_signed_key(s_stage) : 0;
    /* YUV stages go up raw only for a CRYCB_TO_RGB combiner draw, whose
     * shader converts its output (csc); a fallback shader re-binds them
     * converted, as it does the biased ones. */
    uint32_t yuk = combiner ? nv2a_ps_yuv_key(s_stage, v->control0) : 0;
    unsigned yraw = 0;
    unsigned sraw = 0;
    unsigned sbias = 0;   /* bound biased: a fallback shader re-binds them */
    int lhit = memo_on() && lm.ok && lm.combiner == combiner && lm.yuk == yuk
              && lm.stage_gen == s_stage_gen && lm.rt_gen == s_rt_gen
              && lm.tc_gen == s_tc_gen && lm.pack_gen == nv2a_tex_pack_gen()
              && lm.flip == nv2a_pb_gpu_state()->flips;
    s_stage_fail = 0;
    if (lhit) {
        for (n = 0; n < 4; n++) {
            srv[n] = lm.srv[n];
            s_stage_rt[n] = NULL;
            s_stage_cmp[n] = 0;   /* a remembered draw has no shadow-map stage */
            s_stage_src[n] = lm.src[n];
            if (lm.e[n])
                lm.e[n]->used = ++s_tc_clock;   /* the LRU sees the use */
            smp[n] = sampler(&s_stage[n], bump_src >> n & 1, lm.e[n]);
        }
        textured = lm.textured;
        flat_mask = lm.flat_mask;
        zero_mask = lm.zero_mask;
        s_loop_hits++;
    }
    for (n = 0; !lhit && n < 4; n++) {
        const Stage *t = &s_stage[n];
        /* A cube map's faces are decoded from guest memory: one over a
         * live target is not bound as a cube (cube_rt) and reads the
         * target as 2D. Only the combiners' shader declares one; the
         * basic shader samples face 0. A dot stage that reads no texture
         * gets black, as on Metal: nothing to decode. */
        uint32_t ps_mode = nv2a_stage_ps_mode(t, n);
        int zero = combiner && t->mode && t->mode != 4 && !nv2a_texmode_samples((int)ps_mode);
        int cube = combiner && nv2a_stage_cube_bind(t, ps_mode);
        /* A shadow-map stage: only the combiners' shader does the compare
         * (fs_basic samples the guest bytes, as the CPU path does). */
        int depth = combiner && t->mode && t->mode != 4 && !cube && !zero && ps_mode == 1u
                    && nv2a_tex_depth_bits(t->color) != 0;
        RenderTarget *src = (t->mode && t->mode != 4 && !cube && !zero && !depth)
                            ? rt_texture(t) : NULL;
        lm.e[n] = NULL;
        lm.hash[n] = 0;
        lm.scale[n] = 1u;
        s_stage_rt[n] = src;
        s_stage_cmp[n] = 0;
        s_stage_src[n] = !t->mode ? "none" : t->mode == 4 ? "passthru" : "cache";
        if (depth) {
            uint32_t dw, dh, dpad;
            srv[n] = depth_texture(t, &dw, &dh, &dpad);
            if (!srv[n])
                s_stage_fail = 1;
            s_stage_src[n] = "depth-target";
            s_stage_cmp[n] = 1 + (int)nv2a_shadow_func_host(v->shadow_func);
            nv2a_ps_consts_rt(&pc, n, t, dw, dh);
            if (dpad) {
                /* Hor+: the map was drawn into a padded buffer, its guest
                 * columns between the pads, as a padded render target's
                 * (the loop below; tex_scale.w, rt_offset). */
                float sc, off;
                nv2a_rt_guest_read(dw, dpad, &sc, &off);
                pc.tex_scale[n][0] *= sc;
                pc.tex_scale[n][3] = off;
            }
            textured = 1;
        } else if (src) {
            s_stage_src[n] = src == &s_self ? "render-target(self copy)"
                             : src == &s_win ? "render-target(window copy)"
                                             : "render-target";
            nv2a_ps_consts_rt(&pc, n, t, src->w, src->h);
            if (nv2a_rt_no_alpha(nv2a_tex_linear_twin(t->color)))
                pc.alpha_only[n] = 2;
            srv[n] = src->tex;
            s_rtt_binds++;
            textured = 1;
        } else if (zero) {
            srv[n] = s_black;
            s_stage_src[n] = "none(dot)";
            flat_mask |= 1u << n;
            zero_mask |= 1u << n;
        } else if (cube && s_cube_live[n]) {
            srv[n] = cube_img();
            if (!srv[n])
                srv[n] = s_black_cube;
            if (nv2a_rt_no_alpha(nv2a_tex_linear_twin(t->color)))
                pc.alpha_only[n] = 2;
            s_stage_src[n] = "render-target(cube)";
            flat_mask |= 1u << n;
            textured = 1;
        } else if (t->mode && t->mode != 4) {
            s_tex_sgn = (int)(sgk >> (4 * n) & 0xFu) | (yuk >> n & 1u ? NV2A_TEX_YUV_RAW : 0);
            srv[n] = tex_bind(t, cube);
            s_tex_sgn = 0;
            flat_mask |= (unsigned)cube << n;
            lm.e[n] = s_tex_last;
            if (lm.e[n]) {
                lm.hash[n] = lm.e[n]->hash;
                lm.scale[n] = lm.e[n]->pack_scale;
            }
            if (srv[n] == s_magenta) s_stage_src[n] = "MAGENTA(undecoded)";
            else if (srv[n] == s_black || srv[n] == s_black_cube)
                s_stage_src[n] = "BLACK(too large/failed)";
            textured = 1;
        } else {
            srv[n] = s_black;
        }
        smp[n] = sampler(t, bump_src >> n & 1, lm.e[n]);
    }
    s_draw_painted = textured && s_stage[0].mode && !s_stage_rt[0] && lm.e[0] && lm.e[0]->painted;
    for (n = 0; n < 4; n++) {
        if (sgk >> (4 * n) & 0xFu) {
            if (lm.e[n] && lm.e[n]->biased && !s_stage_rt[n])
                sbias |= 1u << n;
            else
                sraw |= 1u << n;
        }
        if (lm.e[n] && (lm.e[n]->sgn & NV2A_TEX_YUV_RAW) && !s_stage_rt[n])
            yraw |= 1u << n;
    }
    sbias |= yraw;
    if (!lhit) {
        /* Taken after the loop: tex_bind's own uploads moved the counters. */
        lm.ok = !s_stage_rt[0] && !s_stage_rt[1] && !s_stage_rt[2] && !s_stage_rt[3]
                && !s_stage_cmp[0] && !s_stage_cmp[1] && !s_stage_cmp[2] && !s_stage_cmp[3];
        /* Nor one that got a fallback view: tex_bind gives black for a
         * failed re-upload only once, then the entry's old view for the
         * rest of the flip, which a remembered black would hide. */
        for (n = 0; n < 4; n++)
            if (s_stage[n].mode && s_stage[n].mode != 4 && !(zero_mask >> n & 1)
                && (srv[n] == s_black || srv[n] == s_magenta
                    || srv[n] == s_black_cube))
                lm.ok = 0;
        /* Nor one whose loop dropped a stale target (rt_texture): cube_rt
         * was decided with it live, so a later draw, seeing it gone, keys
         * a cube shader the remembered 2D view would not match. */
        if (s_rt_gen != rt_gen0)
            lm.ok = 0;
        /* Nor one that reads the reflections: their faces are drawn again. */
        if (s_cube_live[0] || s_cube_live[1] || s_cube_live[2] || s_cube_live[3])
            lm.ok = 0;
        lm.stage_gen = s_stage_gen;
        lm.rt_gen = s_rt_gen;
        lm.tc_gen = s_tc_gen;
        lm.pack_gen = nv2a_tex_pack_gen();
        lm.flip = nv2a_pb_gpu_state()->flips;
        lm.textured = textured;
        lm.combiner = combiner;
        lm.yuk = yuk;
        lm.flat_mask = flat_mask;
        lm.zero_mask = zero_mask;
        memcpy(lm.srv, srv, sizeof srv);
        memcpy(lm.src, s_stage_src, sizeof lm.src);
    }
    nv2a_pb_cost_mark(ct, NV2A_COST_PX_STAGES);
    hp->place = NV2A_PLACE_CENTRE;
    hp->post_tex = 0;
    if (s_cur && s_cur->pad) {
        int guest_tex = 0, flat_rt = 0, padded_rt = 0, copy_rt = 0, untex = 1;
        for (n = 0; n < 4; n++) {
            if (s_stage[n].mode && s_stage[n].mode != 4)
                untex = 0;
            if (s_stage[n].mode && s_stage[n].mode != 4 && !s_stage_rt[n]
                && nv2a_aspect_picture(s_stage[n].width, s_cur->w, bump_src >> n & 1))
                guest_tex = 1;
            if (s_stage_rt[n] && !s_stage_rt[n]->pad && !s_stage_rt[n]->squeeze)
                flat_rt = 1;
            else if (s_stage_rt[n])
                padded_rt = 1;
        }
        hp->guest_tex = guest_tex;
        /* A perspective screen quad over padded targets, or over nothing
         * and the whole frame (a clear by drawing), is a full-width pass
         * too (nv2a_aspect_screen_quad, nv2a_aspect_quad_ok) and marks its
         * third as holding a bar; one drawn without depth in such a third is
         * stretched as a piece of a letterbox band (nv2a_aspect_band), as
         * in metal_on_draw. */
        if (hp->d && !hp->two_d) {
            int quad = nv2a_aspect_quad_ok(padded_rt, flat_rt, guest_tex, untex);
            unsigned bars = v->depth_enable || flat_rt || guest_tex
                                ? 0u
                                : nv2a_aspect_bars(s_cur->bar_flip, nv2a_pb_gpu_state()->flips);
            if ((quad || bars) && aspect_quad(hp, v, s_cur, quad, padded_rt, bars))
                hp->two_d = hp->full_w = 1;
        }
        /* A square target is a reflection, glow or shadow map, never a
         * movie: display.movie applies to the frame only. */
        hp->place = nv2a_aspect_place(hp->two_d, hp->full_w,
                                      nv2a_aspect_place_tex(guest_tex, padded_rt), flat_rt,
                                      s_cur->w == s_cur->h ? NV2A_MOVIE_BLACK
                                                           : nv2a_host_opts()->movie_mode);
        if (hp->two_d && hp->place == NV2A_PLACE_CENTRE)
            for (n = 0; n < 4 && !copy_rt; n++)
                copy_rt = s_stage_rt[n]
                          && aspect_copy_tracks(hp, v, s_stage_rt[n], &s_stage[n], (unsigned)n);
        hp->place = nv2a_aspect_place_copy(hp->place, hp->two_d, copy_rt);
        hp->post_tex = hp->two_d && hp->full_w && guest_tex && padded_rt;
    } else if (s_cur) {
        squeeze = aspect_squeeze(hp, v, s_cur, bump_src);
        /* render.scale: a perspective clear quad over an unpadded target
         * drawn at another size is mapped edge to edge as well
         * (nv2a_aspect_fill_quad, nv2a_aspect_fill_map), as in
         * metal_on_draw. */
        hp->fill = aspect_fill_quad(hp, v, s_cur);
    }
    if (s_cur && nv2a_snap_2d_on(s_cur->n)) {
        /* render.snap_2d: a centred 2D batch samples guest textures at its
         * guest pixels' 1x points (nv2a_uv_snap), as metal_on_draw; but
         * not a render target's or a texture pack's. */
        unsigned keep = 0;
        for (n = 0; n < 4; n++)
            if (s_stage_rt[n] || nv2a_snap_pack_aside(lm.scale[n]))
                keep |= 1u << n;
        nv2a_ps_consts_snap(&pc, s_stage, keep, s_cur->n,
                            nv2a_snap_flat2d(hp->two_d && !hp->vary_z, hp->place));
    }
    /* A batch sampling a padded target the stock way reads it whole, pads
     * and all, which is what a stretched pass wants, short of a square's
     * overscan (nv2a_rt_stretch_read). Any other reads its
     * guest columns (nv2a_rt_guest_read; tex_scale.w, rt_offset), on an
     * unpadded target too: Burnout 3's 640x464 frame has no pad, but the
     * squares it samples do. */
    for (n = 0; n < 4; n++) {
        const RenderTarget *src = s_stage_rt[n];
        float sc, off;
        /* A squeeze pass reads its sources whole; a squeezed target is
         * read whole by a stretch or by a batch into a squeezed target
         * (nv2a_rt_squeeze_remap), its middle by anything else. */
        if (!src || squeeze > 0.0f)
            continue;
        if (!src->pad) {
            if (!nv2a_rt_squeeze_remap(src->squeeze, s_cur ? s_cur->squeeze : 0.0f,
                                       hp->place == NV2A_PLACE_STRETCH
                                           || hp->place == NV2A_PLACE_COVER))
                continue;
            nv2a_rt_squeeze_read(src->squeeze, &sc, &off);
        } else if (hp->place != NV2A_PLACE_STRETCH && hp->place != NV2A_PLACE_COVER)
            nv2a_rt_guest_read(src->w, src->pad, &sc, &off);
        /* Not a square's overscan: a stretch spans the ratio's pad. */
        else if (!nv2a_rt_stretch_read(src->w, src->h, src->pad, &sc, &off))
            continue;
        pc.tex_scale[n][0] *= sc;
        pc.tex_scale[n][3] = off;
    }
    nv2a_pb_cost_mark(ct, NV2A_COST_PX_ASPECT);
    ub_put(UB_PS, &pc, sizeof pc, 0);
    memcpy(s_px_im, srv, sizeof srv);
    memcpy(s_px_smp, smp, sizeof smp);
    if (textured)
        s_draws_tex++;
    nv2a_pb_cost_mark(ct, NV2A_COST_PX_BIND);

    if (v->rc_set && (v->rc_ctl & 0xFF)) {
        NV2ACombinerState st;
        static NV2ACombinerState last_rc;     /* memo.r's state */
        PsMod *ps;
        struct nv2a_ps_key_var var;
        /* The registers and modes that make the state: the same as the last
         * batch's give the same state and so the same shader. 2D textures,
         * cube maps where a stage binds one, and the texture shader's
         * dependent reads (BUMPENVMAP and the dot-product family,
         * OTHER_STAGE_INPUT naming the input stage); other sampling modes
         * read 2D at (s, t), as the CPU path does (nv2a_ps_stage_key). */
        static struct {
            uint32_t r[39];
            int      key_ok, ps_ok;   /* s_last_rc is r's state; ps is its shader */
            PsMod *ps;
            RcEntry *e;
            uint64_t compiles;
        } memo;
        uint32_t key[NV2A_PS_KEY_WORDS];
        int hit;
        var.w = w;
        var.mag = 0;
        var.hex = 0;
        var.yraw = yraw != 0;
        var.sraw = sraw;
        nv2a_ps_key_build(key, v, s_stage, &var);
        hit = memo_on() && memo.key_ok && !memcmp(memo.r, key, sizeof key);
        if (!hit) {
            nv2a_ps_key_state(key, &st);
            if (st.csc)
                nv2a_csc_note("vulkan", v->control0, yraw, v->rc_fcw0, v->rc_fcw1);
            last_rc = st;
            memcpy(memo.r, key, sizeof key);
            memo.key_ok = 1;
            memo.ps_ok = 0;
        }
        /* A compile since may have evicted the entry remembered. */
        if (hit && memo.ps_ok && memo.compiles == s_rc_compiles) {
            memo.e->last_use = s_tick;   /* as combiner_ps's hit does */
            ps = memo.ps;
        } else {
            ps = combiner_ps(&last_rc);
            memo.ps = ps;
            memo.e = s_rc_last;
            memo.compiles = s_rc_compiles;
            memo.ps_ok = 1;
        }
        if (ps && (!w || st_w_on(w, d))) {
            s_ps_w = w;
            return ps;
        }
        if (ps) {
            /* No W constants (a failed Map): the stock variant, with the
             * stock z and the hardware bias, rather than the W shader
             * reading a stale b1. */
            static NV2ACombinerState st0;
            st0 = last_rc;
            st0.w_depth = 0;
            ps = combiner_ps(&st0);
            if (ps)
                return ps;
        }
        /* No combiners' shader (no HLSL, a compile failure): the basic
         * shader reads a signed stage as the stock bytes, as Metal's. */
        stages_flat(flat_mask | sbias);
    }
    if (nv2a_snap_2d_on(nv2a_host_render_scale())) {
        PsMod *ps = basic_ps(1);
        if (ps)
            return ps;
    }
    return basic_ps(0);
}


static int aspect_flat(const struct nv2a_pb_draw *d, const struct nv2a_pb_vsh *v,
                       const VsEntry *vs, const RenderTarget *rt, uint32_t lo, uint32_t count)
{
    /* nv2a_aspect_flat's sample (nv2a_aspect_flat_step), gathered here;
     * at most NV2A_ASPECT_FLAT_MAX vertices, which the helper then takes
     * at step 1, so both backends run the same vertices. */
    static float vf[NV2A_ASPECT_FLAT_MAX * NV2A_VS_MAX_INPUTS * 4];
    int slot[NV2A_VS_MAX_INPUTS];
    uint32_t step = nv2a_aspect_flat_step(count), j, n = 0;
    unsigned nf4 = 0, i;
    float w;

    if (!count)
        return 0;
    for (i = 0; i < NV2A_VS_MAX_INPUTS; i++)
        if (vs->inputs & (1u << i))
            slot[nf4++] = (int)i;
    for (i = 0; i < nf4; i++)
        vtx_input(d, v, (unsigned)slot[i], lo, vf + (size_t)i * 4u);
    /* The first vertex alone rules out the world's batches. */
    if (!nv2a_aspect_flat((const uint32_t (*)[4])v->prog, v->start,
                          (float (*)[4])(uintptr_t)v->c, vf, nf4, slot, 1, NULL))
        return 0;
    for (j = 0; j < count && n < NV2A_ASPECT_FLAT_MAX; j += step, n++)
        for (i = 0; i < nf4; i++)
            vtx_input(d, v, (unsigned)slot[i], lo + j, vf + ((size_t)n * nf4 + i) * 4u);
    if (!nv2a_aspect_flat((const uint32_t (*)[4])v->prog, v->start,
                          (float (*)[4])(uintptr_t)v->c, vf, nf4, slot, n, &w))
        return 0;
    if (aspect_trace())
        aspect_log_flat(vs->hash, count, w, rt);
    return 1;
}


static VkRect2D s_scissor;

/* The pixels->NDC mapping and the scissor for one placement. */
static void set_vp(const struct nv2a_pb_vsh *v, const struct nv2a_pb_gpu *g,
                   const RenderTarget *rt, int place, int two_d, int lift,
                   const uint32_t cb[4], const float *fill_box)
{
    struct nv2a_vp_consts vc;
    VkRect2D sr;
    uint32_t hb[4];
    uint8_t vp[80];
    int hud = 0;

    nv2a_vp_consts_fill(v, g->format, rt->w, rt->h, rt->pad, &vc);
    nv2a_aspect_map(&vc, rt->w, rt->h, rt->pad, place);
    /* A small boxed view of the HUD (the race's corner map) goes out to the
     * picture's edge with the elements around it, box and all. */
    if (place == NV2A_PLACE_CENTRE && nv2a_aspect_hud_on(rt->w, rt->h)
            && (cb[2] - cb[0]) * 3u <= rt->w)
        hud = nv2a_hud_shift(rt->w, rt->h, rt->pad,
                             cb[2] * 3u <= rt->w ? NV2A_HUD_LEFT
                             : cb[0] * 3u >= rt->w * 2u ? NV2A_HUD_RIGHT : NV2A_HUD_NONE);
    vc.c[4] += (float)hud * vc.c[0];
    nv2a_vp_tie_fill(&vc, rt->hw, rt->hh);
    if (fill_box && nv2a_aspect_fill_applies(rt->pad, place))
        nv2a_aspect_fill_map(&vc, fill_box, rt->w, rt->h);
    vc.u[7] = s_ps_w ? 1u : 0u;   /* spec_ctl.w: the epilogue's W mode */
    memcpy(vp, vc.c, sizeof vc.c);
    memcpy(vp + sizeof vc.c, vc.u, sizeof vc.u);
    ub_put(UB_VP, vp, sizeof vp, 0);
    nv2a_aspect_box(cb, rt->w, rt->h, rt->pad, rt->n, place, two_d, lift, hb);
    if (hud) {
        /* |hud| <= pad, so the 4:3 box moves inside the target. */
        hb[0] = (uint32_t)((int)(cb[0] + rt->pad) + hud) * rt->n;
        hb[2] = (uint32_t)((int)(cb[2] + rt->pad) + hud) * rt->n;
    }
    /* All but a movie, which has its own setting (display.movie). */
    if (rt->pad && !nv2a_host_wide() && !(two_d && place != NV2A_PLACE_CENTRE)) {
        uint32_t lo = rt->pad * rt->n, hi = (rt->pad + rt->w) * rt->n;
        hb[0] = hb[0] < lo ? lo : hb[0];
        hb[2] = hb[2] > hi ? hi : hb[2];
    }
    sr.offset.x = (int32_t)(hb[0] < rt->hw ? hb[0] : rt->hw);
    sr.offset.y = (int32_t)(hb[1] < rt->hh ? hb[1] : rt->hh);
    hb[2] = hb[2] < rt->hw ? hb[2] : rt->hw;
    hb[3] = hb[3] < rt->hh ? hb[3] : rt->hh;
    sr.extent.width = hb[2] > (uint32_t)sr.offset.x ? hb[2] - (uint32_t)sr.offset.x : 0;
    sr.extent.height = hb[3] > (uint32_t)sr.offset.y ? hb[3] - (uint32_t)sr.offset.y : 0;
    s_scissor = sr;
}


/* ---- pipelines ------------------------------------------------------------- */

enum { PIPE_DRAW, PIPE_PRESENT, PIPE_OVERLAY };
typedef struct {
    uint32_t vs, ps;            /* PsMod.id */
    uint32_t blend[5];          /* on, src, dst, op, write mask */
    uint8_t  fmt[16];           /* VkFormat per ATTR slot, 0 unread */
    uint8_t  topo, depth, kind, pad;
} PipeKey;

#define PIPE_MAX 4096
static struct { PipeKey key; VkPipeline p; int used; } s_pipe[PIPE_MAX];
static int                   s_pipe_n;
static VkPipelineLayout      s_layout;
static VkPipelineCache       s_pcache;
static size_t                s_pcache_saved;

static uint32_t blend_op(uint32_t eq)
{
    switch (eq) {
    case 0x800A: return VK_BLEND_OP_SUBTRACT;
    case 0x800B:
    case 0xF005: return VK_BLEND_OP_REVERSE_SUBTRACT;
    case 0x8007: return VK_BLEND_OP_MIN;
    case 0x8008: return VK_BLEND_OP_MAX;
    default:     return VK_BLEND_OP_ADD;
    }
}

static VkBlendFactor blend_factor(uint32_t gl, int alpha)
{
    static const uint8_t map[NV2A_BF_UNKNOWN + 1] = {
        VK_BLEND_FACTOR_ZERO, VK_BLEND_FACTOR_ONE,
        VK_BLEND_FACTOR_SRC_COLOR, VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR,
        VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
        VK_BLEND_FACTOR_DST_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA,
        VK_BLEND_FACTOR_DST_COLOR, VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR,
        VK_BLEND_FACTOR_SRC_ALPHA_SATURATE,
        /* the alpha pair too: nv2a_blend_constant puts the right value in */
        VK_BLEND_FACTOR_CONSTANT_COLOR, VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR,
        VK_BLEND_FACTOR_CONSTANT_COLOR, VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR,
        VK_BLEND_FACTOR_ONE,
    };
    uint32_t bf = nv2a_blend_from_gl(gl);
    return (VkBlendFactor)map[alpha ? nv2a_blend_for_alpha(bf) : bf];
}

static VkPipeline pipe_make(const PipeKey *k, const PsMod *vs, const PsMod *ps)
{
    static const VkDynamicState dyn[] = {
        VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_CULL_MODE,
        VK_DYNAMIC_STATE_FRONT_FACE, VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE,
        VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE, VK_DYNAMIC_STATE_DEPTH_BIAS,
        VK_DYNAMIC_STATE_BLEND_CONSTANTS, VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
        VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,
        VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE, VK_DYNAMIC_STATE_STENCIL_OP,
        VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK, VK_DYNAMIC_STATE_STENCIL_WRITE_MASK,
        VK_DYNAMIC_STATE_STENCIL_REFERENCE,
    };
    VkPipelineShaderStageCreateInfo st[2] = {
        { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO },
        { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO } };
    VkVertexInputBindingDescription b[16];
    VkVertexInputAttributeDescription a[16];
    VkPipelineVertexInputStateCreateInfo vi =
        { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
    VkPipelineInputAssemblyStateCreateInfo ia =
        { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
    VkPipelineViewportStateCreateInfo vp =
        { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
    VkPipelineRasterizationStateCreateInfo rs =
        { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
    VkPipelineMultisampleStateCreateInfo ms =
        { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
    VkPipelineDepthStencilStateCreateInfo ds =
        { VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };
    VkPipelineColorBlendAttachmentState ba;
    VkPipelineColorBlendStateCreateInfo bs =
        { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
    VkPipelineDynamicStateCreateInfo dy =
        { VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };
    VkPipelineRenderingCreateInfo ri = { VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO };
    VkGraphicsPipelineCreateInfo ci = { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
    VkFormat cf = VK_FORMAT_B8G8R8A8_UNORM;
    VkPipeline p = VK_NULL_HANDLE;
    double t0 = d3d11_host_now_ms();
    uint32_t n = 0, i;
    VkResult r;

    st[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    st[0].module = vs->m;
    st[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    st[1].module = ps->m;
    st[0].pName = st[1].pName = "main";
    memset(b, 0, sizeof b);
    memset(a, 0, sizeof a);
    if (k->kind == PIPE_OVERLAY) {
        static const VkFormat f[3] = { VK_FORMAT_R32G32_SFLOAT, VK_FORMAT_R32G32_SFLOAT,
                                       VK_FORMAT_R8G8B8A8_UNORM };
        for (; n < 3; n++) {
            a[n].location = n;
            a[n].format = f[n];
            a[n].offset = n * 8;
        }
        vi.vertexBindingDescriptionCount = 1;
    } else {
        for (i = 0; i < 16; i++)
            if (k->fmt[i]) {
                b[n].binding = a[n].binding = a[n].location = i;
                a[n].format = (VkFormat)k->fmt[i];
                n++;
            }
        vi.vertexBindingDescriptionCount = n;
    }
    vi.pVertexBindingDescriptions = b;
    vi.vertexAttributeDescriptionCount = n;
    vi.pVertexAttributeDescriptions = a;
    ia.topology = k->topo == NV2A_TOPO_POINTS ? VK_PRIMITIVE_TOPOLOGY_POINT_LIST
                : k->topo == NV2A_TOPO_LINES  ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST
                                              : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    vp.viewportCount = vp.scissorCount = 1;
    rs.lineWidth = 1.0f;
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    memset(&ba, 0, sizeof ba);
    ba.blendEnable = k->blend[0];
    ba.srcColorBlendFactor = (VkBlendFactor)(k->blend[1] & 0xFF);
    ba.srcAlphaBlendFactor = (VkBlendFactor)(k->blend[1] >> 8);
    ba.dstColorBlendFactor = (VkBlendFactor)(k->blend[2] & 0xFF);
    ba.dstAlphaBlendFactor = (VkBlendFactor)(k->blend[2] >> 8);
    ba.colorBlendOp = ba.alphaBlendOp = (VkBlendOp)k->blend[3];
    ba.colorWriteMask = k->blend[4];
    bs.attachmentCount = 1;
    bs.pAttachments = &ba;
    dy.dynamicStateCount = sizeof dyn / sizeof dyn[0];
    dy.pDynamicStates = dyn;
    ri.colorAttachmentCount = 1;
    ri.pColorAttachmentFormats = &cf;
    if (k->depth)
        ri.depthAttachmentFormat = ri.stencilAttachmentFormat = s_zfmt;
    ci.pNext = &ri;
    ci.stageCount = 2;
    ci.pStages = st;
    ci.pVertexInputState = &vi;
    ci.pInputAssemblyState = &ia;
    ci.pViewportState = &vp;
    ci.pRasterizationState = &rs;
    ci.pMultisampleState = &ms;
    ci.pDepthStencilState = &ds;
    ci.pColorBlendState = &bs;
    ci.pDynamicState = &dy;
    ci.layout = s_layout;
    r = vkCreateGraphicsPipelines(s_dev, s_pcache, 1, &ci, NULL, &p);
    if (r != VK_SUCCESS)
        fprintf(stderr, LOGP "pipeline (vs %u ps %u): %d\n", k->vs, k->ps, (int)r);
    s_pipes_made++;
    s_pipe_ms += d3d11_host_now_ms() - t0;
    return r == VK_SUCCESS ? p : VK_NULL_HANDLE;
}

/* The pipeline for k, made the first time it is asked for. A failed one
 * stays VK_NULL_HANDLE: its batches are skipped. */
static VkPipeline pipeline(const PipeKey *k, const PsMod *vs, const PsMod *ps)
{
    static int last = -1;
    const uint32_t *w = (const uint32_t *)k;
    uint32_t h = 0x811C9DC5u, i;

    if (last >= 0 && !memcmp(&s_pipe[last].key, k, sizeof *k))
        return s_pipe[last].p;
    for (i = 0; i < sizeof *k / 4; i++)
        h = (h ^ w[i]) * 0x01000193u;
    h ^= h >> 15;
    for (i = h % PIPE_MAX; s_pipe[i].used; i = (i + 1) % PIPE_MAX)
        if (!memcmp(&s_pipe[i].key, k, sizeof *k)) {
            last = (int)i;
            return s_pipe[i].p;
        }
    if (s_pipe_n >= PIPE_MAX - 1) {
        static int said;
        if (!said++)
            fprintf(stderr, LOGP "%d pipelines in use: later ones are not drawn\n", s_pipe_n);
        return VK_NULL_HANDLE;
    }
    s_pipe[i].key = *k;
    s_pipe[i].used = 1;
    s_pipe[i].p = pipe_make(k, vs, ps);
    s_pipe_n++;
    last = (int)i;
    return s_pipe[i].p;
}

_Static_assert(sizeof(PipeKey) == 48, "PipeKey is hashed and compared as bytes");

static int pcache_path(char *out, size_t n)
{
    char dir[1024];
    cache_dir(dir, sizeof dir);
    if (!s_shc.dir[0] || !dir[0])
        return 0;
    /* Beside the SPIR-V folder, not in it: shader_cache prunes its own. */
    snprintf(out, n, "%s-pipelines.bin", dir);
    return 1;
}

static void pcache_load(void)
{
    VkPipelineCacheCreateInfo ci = { VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO };
    char path[1100];
    void *p = NULL;
    size_t n = 0;
    FILE *f;

    if (pcache_path(path, sizeof path) && (f = fopen(path, "rb")) != NULL) {
        fseek(f, 0, SEEK_END);
        n = (size_t)ftell(f);
        fseek(f, 0, SEEK_SET);
        /* The driver checks its own header and ignores another's data. */
        if (n > 32 && n < (256u << 20) && (p = malloc(n)) != NULL && fread(p, 1, n, f) != n)
            n = 0;
        fclose(f);
    }
    ci.initialDataSize = p ? n : 0;
    ci.pInitialData = p;
    if (vkCreatePipelineCache(s_dev, &ci, NULL, &s_pcache) != VK_SUCCESS)
        s_pcache = VK_NULL_HANDLE;
    s_pcache_saved = p ? n : 0;
    free(p);
}

/* Now and then, when pipelines were added: written aside and renamed, so a
 * process that ends midway leaves the old file. */
static void pcache_save(void)
{
    static uint64_t made;
    char path[1100], tmp[1160];
    size_t n = 0;
    void *p;
    FILE *f;
    int ok;

    if (made == s_pipes_made || !s_pcache || !pcache_path(path, sizeof path))
        return;
    made = s_pipes_made;
    if (vkGetPipelineCacheData(s_dev, s_pcache, &n, NULL) != VK_SUCCESS || !n
            || n == s_pcache_saved || !(p = malloc(n)))
        return;
    snprintf(tmp, sizeof tmp, "%s.%lu.tmp", path, (unsigned long)GetCurrentProcessId());
    if (vkGetPipelineCacheData(s_dev, s_pcache, &n, p) == VK_SUCCESS
            && (f = fopen(tmp, "wb")) != NULL) {
        ok = fwrite(p, 1, n, f) == n;
        ok = !fclose(f) && ok;
#if defined(_WIN32)
        ok = ok && MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING);
#else
        ok = ok && rename(tmp, path) == 0;
#endif
        if (ok)
            s_pcache_saved = n;
        else
            remove(tmp);
    }
    free(p);
}

/* ---- visibility tests ------------------------------------------------------
 *
 * One title query is the sum of up to OCC_PIECES Vulkan ones: a query cannot
 * leave the pass it began in, so a piece opens at the first draw and closes
 * with the pass, at a clear, or at the test's end. Pieces are reset from the
 * CPU, first come first served, once the GPU is past them. */
#define OCC_PIECES 32
#define OCC_SLOTS  4096
#define OCC_POOL   (NV2A_OCC_PENDING * 3 + NV2A_OCC_SEG)
typedef struct { uint16_t at[OCC_PIECES]; int n, over; uint64_t batch; } OccQ;
static OccQ        s_occ_q[OCC_POOL], *s_occ_pool[OCC_POOL], *s_occ_cur;
static int         s_occ_pool_n, s_occ_made, s_occ_open;
static VkQueryPool s_qpool;
static struct { uint16_t at; uint64_t batch; } s_qfree[OCC_SLOTS];  /* a ring */
static uint32_t    s_qhead, s_qcount;
static struct nv2a_occ s_occ;

static void query_cut(void)
{
    if (s_occ_open) {
        vkCmdEndQuery(s_slot[s_slot_i].main, s_qpool, s_occ_cur->at[s_occ_cur->n - 1]);
        s_occ_open = 0;
    }
}

/* Before a draw, inside its pass. */
static void query_draw(void)
{
    OccQ *q = s_occ_cur;
    uint16_t at;
    if (!q || s_occ_open)
        return;
    if (q->n == OCC_PIECES || !s_qcount
            || (s_qfree[s_qhead].batch > s_done && s_qfree[s_qhead].batch > batch_done())) {
        q->over = 1;        /* counts as seen */
        return;
    }
    at = s_qfree[s_qhead].at;
    s_qhead = (s_qhead + 1) % OCC_SLOTS;
    s_qcount--;
    vkResetQueryPool(s_dev, s_qpool, at, 1);
    q->at[q->n++] = at;
    q->batch = s_batch;
    vkCmdBeginQuery(cb(), s_qpool, at, VK_QUERY_CONTROL_PRECISE_BIT);
    s_occ_open = 1;
}

static uint64_t occ_now_us(void *ctx)
{
    (void)ctx;
    return d3d11_host_now_us();
}

static void *occ_get(void *ctx)
{
    OccQ *q;
    (void)ctx;
    if (s_occ_pool_n)
        q = s_occ_pool[--s_occ_pool_n];
    else if (s_occ_made < OCC_POOL)
        q = &s_occ_q[s_occ_made++];
    else
        return NULL;
    q->n = q->over = 0;
    q->batch = 0;
    return q;
}

static void occ_put(void *ctx, void *qv)
{
    OccQ *q = (OccQ *)qv;
    (void)ctx;
    if (!q)
        return;
    while (q->n) {
        uint32_t i = (s_qhead + s_qcount++) % OCC_SLOTS;
        s_qfree[i].at = q->at[--q->n];
        s_qfree[i].batch = q->batch;
    }
    s_occ_pool[s_occ_pool_n++] = q;
}

static void occ_begin(void *ctx, void *q)
{
    (void)ctx;
    query_cut();
    s_occ_cur = (OccQ *)q;
}

static void occ_end(void *ctx, void *q)
{
    (void)ctx;
    (void)q;
    query_cut();
    s_occ_cur = NULL;
}

static void occ_push(const OccQ *q)
{
    if (q->n && q->batch == s_batch && s_open) {
        submit(VK_NULL_HANDLE, VK_NULL_HANDLE);
        s_flushes++;
    }
}

static int occ_result(void *ctx, void *qv, int flush, uint64_t *count)
{
    OccQ *q = (OccQ *)qv;
    uint64_t v, sum = q->over ? 0x10000 : 0;
    int i;
    (void)ctx;
    if (flush)
        occ_push(q);
    if (q->n && q->batch > s_done && q->batch > batch_done())
        return 0;
    for (i = 0; i < q->n; i++) {
        if (vkGetQueryPoolResults(s_dev, s_qpool, q->at[i], 1, sizeof v, &v, sizeof v,
                                  VK_QUERY_RESULT_64_BIT) != VK_SUCCESS)
            return 0;
        sum += v;
    }
    *count = sum;
    return 1;
}

static int occ_wait(void *ctx, void *qv, uint64_t us)
{
    const OccQ *q = (const OccQ *)qv;
    (void)ctx;
    occ_push(q);
    return !q->n || batch_wait(q->batch, us * 1000u);
}

static const struct nv2a_occ_ops s_occ_ops = {
    occ_get, occ_put, occ_begin, occ_end, occ_result, occ_now_us, NULL, occ_wait
};

static int occ_mode(void)       /* 0 defer, 1 sync, 2 fixed */
{
    static int mode = -1;
    if (mode < 0) {
        const char *e = recomp_env(RENV_D3D11_OCC);
        mode = !e ? 0 : !_stricmp(e, "sync") ? 1 : !_stricmp(e, "fixed") ? 2 : 0;
    }
    return mode;
}

static uint64_t occ_env_us(recomp_env_id id, uint64_t def)
{
    long v = recomp_env_int(id, (long)def);
    return v > 0 ? (uint64_t)v : 0;
}


static int occ_ready_on(void)
{
    if (occ_mode() == 2 || !init())
        return 0;
    if (!s_occ.ops) {
        nv2a_occ_init(&s_occ, &s_occ_ops, (uint8_t *)xbox_GetMemoryOffset());
        nv2a_occ_set_delay(&s_occ, occ_env_us(RENV_OCC_DELAY_US, 0));
        nv2a_occ_set_settle(&s_occ, occ_env_us(RENV_OCC_SETTLE_US,
                                               NV2A_OCC_SETTLE_US_HOST));
        nv2a_occ_set_trace(&s_occ, recomp_env(RENV_ZPASS_TRACE) != NULL);
        nv2a_occ_set_spin(&s_occ, recomp_env(RENV_OCC_SETTLE_SPIN) != NULL);
        nv2a_occ_set_boolean(&s_occ, recomp_env(RENV_OCC_BOOL) != NULL);
    }
    return 1;
}


static void vk_on_zpass(int enable)
{
    if (occ_ready_on())
        nv2a_occ_zpass(&s_occ, enable);
}

static void vk_on_zpass_clear(void)
{
    if (occ_ready_on())
        nv2a_occ_zpass_clear(&s_occ);
}

static int vk_on_report(uint32_t va)
{
    if (!occ_ready_on())
        return 0;
    nv2a_occ_report(&s_occ, va, occ_mode() == 1);
    return 1;
}

static void vk_on_poll(void)
{
    if ((s_occ.npend || s_occ.nret) && s_dev)
        nv2a_occ_settle(&s_occ);
}

static int vk_on_report_pending(void)
{
    if (!s_occ.npend || !s_dev)
        return 0;
    nv2a_occ_poll(&s_occ, 1);
    return s_occ.npend;
}

static int vk_merge_placed(int program)
{
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    const VsEntry *vs;
    int n, i, rt = 0;

    if (!program || !v->depth_enable || !init())
        return 0;
    vs = vertex_shader(program);
    if (!vs)
        return 0;
    build_stages();
    for (n = 0; n < 4 && !rt; n++) {
        const Stage *t = &s_stage[n];
        if (!t->mode || t->mode == 4 || !t->offset)
            continue;
        for (i = 0; i < RT_MAX && !rt; i++)
            rt = s_rt[i].tex && !((s_rt[i].addr ^ t->offset) & 0x07FFFFFFu);
    }
    return nv2a_merge_placed(program, v->depth_enable, &vs->hp, rt);
}


/* ---- drawing --------------------------------------------------------------- */

/* The descriptors that changed since the last draw of this batch. ub: the
 * uniform buffers the shaders read, as a mask of bindings. */
static void push_descs(unsigned ub, Img *const *im, const VkSampler *smp, int nim)
{
    VkWriteDescriptorSet w[UB_N + 8];
    VkDescriptorImageInfo ii[8];
    uint32_t n = 0;
    int k;

    memset(w, 0, sizeof w);
    for (k = 0; k < UB_N; k++)
        if (ub >> k & 1 && memcmp(&s_sc.ub[k], &s_ub[k].bi, sizeof s_ub[k].bi)) {
            s_sc.ub[k] = s_ub[k].bi;
            w[n].dstBinding = (uint32_t)k;
            w[n].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            w[n++].pBufferInfo = &s_ub[k].bi;
        }
    for (k = 0; k < nim; k++) {
        if (s_sc.view[k] != im[k]->view || s_sc.layout[k] != im[k]->layout) {
            s_sc.view[k] = ii[k].imageView = im[k]->view;
            s_sc.layout[k] = ii[k].imageLayout = im[k]->layout;
            ii[k].sampler = VK_NULL_HANDLE;
            w[n].dstBinding = VK_DXC_PS_T + (uint32_t)k;
            w[n].descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
            w[n++].pImageInfo = &ii[k];
        }
        if (smp && s_sc.smp[k] != smp[k]) {
            s_sc.smp[k] = ii[4 + k].sampler = smp[k];
            ii[4 + k].imageView = VK_NULL_HANDLE;
            ii[4 + k].imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            w[n].dstBinding = VK_DXC_PS_S + (uint32_t)k;
            w[n].descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER;
            w[n++].pImageInfo = &ii[4 + k];
        }
    }
    for (k = 0; k < (int)n; k++) {
        w[k].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        w[k].descriptorCount = 1;
    }
    if (n)
        vkCmdPushDescriptorSetKHR(cb(), VK_PIPELINE_BIND_POINT_GRAPHICS, s_layout, 0, n, w);
}

static void set_pipe(VkPipeline p)
{
    if (s_sc.pipe != p) {
        s_sc.pipe = p;
        vkCmdBindPipeline(cb(), VK_PIPELINE_BIND_POINT_GRAPHICS, p);
    }
}

/* The viewport over a w x h image, y down as D3D has it. */
static void set_view(float x, float y, float w, float h, const VkRect2D *sr)
{
    VkViewport vp = { x, y + h, w, -h, 0.0f, 1.0f };
    if (memcmp(&s_sc.vp, &vp, sizeof vp)) {
        s_sc.vp = vp;
        vkCmdSetViewport(cb(), 0, 1, &vp);
    }
    if (memcmp(&s_sc.sr, sr, sizeof *sr)) {
        s_sc.sr = *sr;
        vkCmdSetScissor(cb(), 0, 1, sr);
    }
}

/* Every dynamic state the draw path leaves: depth and stencil (none when
 * both are 0), culling, the bias. */
static void set_state(int depth, int stencil, int cull, int ccw, float zb, float zs)
{
    static const uint8_t sops[8] = {
        VK_STENCIL_OP_KEEP, VK_STENCIL_OP_ZERO, VK_STENCIL_OP_REPLACE,
        VK_STENCIL_OP_INCREMENT_AND_CLAMP, VK_STENCIL_OP_DECREMENT_AND_CLAMP,
        VK_STENCIL_OP_INVERT, VK_STENCIL_OP_INCREMENT_AND_WRAP, VK_STENCIL_OP_DECREMENT_AND_WRAP };
    const VkStencilFaceFlags both = VK_STENCIL_FACE_FRONT_AND_BACK;
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    VkCommandBuffer c = cb();
    int32_t zw = depth && v->depth_mask;
    int32_t zf = depth ? (int32_t)nv2a_cmp_from_gl(v->depth_func) : VK_COMPARE_OP_ALWAYS;
    int32_t bias_on = zb != 0.0f || zs != 0.0f;

#define SET(f, val, call) if (s_sc.f != (int32_t)(val)) { s_sc.f = (int32_t)(val); call; }
    SET(cull, cull, vkCmdSetCullMode(c, cull == 0 ? VK_CULL_MODE_NONE : cull == 1
                                     ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_FRONT_BIT))
    SET(front, ccw, vkCmdSetFrontFace(c, ccw ? VK_FRONT_FACE_COUNTER_CLOCKWISE
                                             : VK_FRONT_FACE_CLOCKWISE))
    SET(zt, depth != 0, vkCmdSetDepthTestEnable(c, depth != 0))
    SET(zw, zw, vkCmdSetDepthWriteEnable(c, (VkBool32)zw))
    SET(zf, zf, vkCmdSetDepthCompareOp(c, (VkCompareOp)zf))
    SET(st, stencil != 0, vkCmdSetStencilTestEnable(c, stencil != 0))
    {
        uint32_t o0 = stencil ? nv2a_stencil_op_from_gl(v->stencil_op[0]) & 7u : 0;
        uint32_t o1 = stencil ? nv2a_stencil_op_from_gl(v->stencil_op[1]) & 7u : 0;
        uint32_t o2 = stencil ? nv2a_stencil_op_from_gl(v->stencil_op[2]) & 7u : 0;
        uint32_t f = stencil ? v->stencil_func & 7u : 7u;
        uint32_t rm = stencil ? v->stencil_rmask & 0xFFu : 0, wm = stencil ? v->stencil_wmask & 0xFFu : 0;
        uint32_t ref = stencil ? v->stencil_ref & 0xFFu : 0;
        SET(sop, o0 | o1 << 4 | o2 << 8 | f << 12,
            vkCmdSetStencilOp(c, both, (VkStencilOp)sops[o0], (VkStencilOp)sops[o2],
                              (VkStencilOp)sops[o1], (VkCompareOp)f))
        SET(srm, rm, vkCmdSetStencilCompareMask(c, both, rm))
        SET(swm, wm, vkCmdSetStencilWriteMask(c, both, wm))
        SET(sref, ref, vkCmdSetStencilReference(c, both, ref))
    }
    SET(bias_on, bias_on, vkCmdSetDepthBiasEnable(c, (VkBool32)bias_on))
#undef SET
    if (s_sc.bias[0] != zb || s_sc.bias[1] != zs) {     /* NaN, unknown, is unequal */
        s_sc.bias[0] = zb;
        s_sc.bias[1] = zs;
        vkCmdSetDepthBias(c, zb, 0.0f, zs);
    }
}

static void set_blend_constant(const float bf[4])
{
    if (memcmp(s_sc.bf, bf, sizeof s_sc.bf)) {
        memcpy(s_sc.bf, bf, sizeof s_sc.bf);
        vkCmdSetBlendConstants(cb(), bf);
    }
}

typedef struct TwFrame TwFrame;     /* nv2a_pb_vk_tween.h */
static TwFrame *tw_rec(const RenderTarget *rt);
static Img *tw_snap(Img *im);
static Img *tw_cube(uint32_t n);
static void tw_draw(TwFrame *f, const RenderTarget *rt, Img *d, Img *const *im,
                    const VkSampler *smp, unsigned ubs, const VkBuffer *vb,
                    const VkDeviceSize *off, const VkDeviceSize *stride, VkBuffer ib,
                    uint32_t first, uint32_t nidx, uint32_t count, const uint32_t key[4],
                    int mvp, const uint8_t *src, uint32_t src_n, uint32_t src_stride,
                    uint32_t src_pos, uint32_t own, VkDeviceSize src_at);

static void vk_on_draw(const struct nv2a_pb_draw *d)
{
    /* As Metal's: at most three list entries per index, grown to the
     * largest batch so far rather than sized to NV_MAX_INDICES. */
    static uint32_t *idx;
    static uint32_t idx_cap;
    static float (*hxy)[2];        /* hor+: a 2D batch's vertex x, y (full width) */
    static uint32_t hxy_cap;
    static float *hvf;             /* hor+: a program batch's inputs, for the scan */
    static size_t hvf_cap;
    const struct nv2a_pb_gpu *g = nv2a_pb_gpu_state();
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    struct aspect_batch hp = {0, 0, NV2A_PLACE_CENTRE, 0, NULL};
    int have_x = 0, tris = 0, flat = 0, lift = 0, wide = 0, scan;
    float lo_x = 0, hi_x = 0;      /* hor+: a 2D batch's x range, surface pixels */
    enum nv2a_topology topo;
    VkBuffer vbs[NV2A_VS_MAX_INPUTS], ib;
    VkDeviceSize strides[NV2A_VS_MAX_INPUTS], offs[NV2A_VS_MAX_INPUTS], at, at_ib;
    RenderTarget *rt;
    VsEntry *vs;
    int w_on;
    uint8_t fmts[16];
    uint32_t lo = 0xFFFF, hi = 0, count, nidx, i, k;
    void *p;
    uint64_t ct = nv2a_pb_cost_start();   /* RECOMP_TRACE=pb_cost */
    /* tw_draw: the stream slot 0 is in, when the title wrote it inline */
    const uint8_t *tw_src = NULL;
    uint32_t tw_src_n = 0, tw_src_pos = 0, tw_own = 0;
    VkDeviceSize tw_src_at = 0;

    if (!init())
        return;
    /* A mod's batch filter (nv2a_backend_common.h); Metal asks it at the
     * same point. Nothing without the enhancements layer. */
    if (nv2a_batch_skip(d, g, v))
        return;
    rt = surface();
    vs = vertex_shader(d->program);
    if (!rt || !vs || !d->idx_count) {
        s_draws_skipped++;
        skip_note(!rt ? "no render target" : !vs ? "no vertex shader" : "no indices", d);
        return;
    }
    if (face_rests(rt)) {
        s_draws_culled++;
        return;
    }
    s_draw_n = rt->n;
    if (s_occ.ops)
        nv2a_occ_target_scale(&s_occ, rt->n);
    for (i = 0; i < d->idx_count; i++) {
        if (d->idx[i] < lo) lo = d->idx[i];
        if (d->idx[i] > hi) hi = d->idx[i];
    }
    count = hi - lo + 1;
    if (d->idx_count * 3u > idx_cap) {
        uint32_t *grown = (uint32_t *)realloc(idx, (size_t)d->idx_count * 12u);
        if (!grown) {
            s_draws_skipped++;
            skip_note("index buffer", d);
            return;
        }
        idx = grown;
        idx_cap = d->idx_count * 3u;
    }
    nidx = nv2a_prim_to_list(d->prim, d->idx, d->idx_count, lo, idx, &topo);
    w_on = nv2a_w_depth_on(v, d->program != 0, v->rc_set && (v->rc_ctl & 0xFF));
    if (!nidx) {
        s_draws_skipped++;
        skip_note("no indices after conversion", d);
        return;
    }
    /* CULL_FACE FRONT_AND_BACK drops every triangle. */
    if (v->cull_enable && v->cull_face == 0x408 && topo == NV2A_TOPO_TRIANGLES) {
        s_draws_culled++;
        return;
    }
    nv2a_pb_cost_mark(&ct, NV2A_COST_SETUP);

    /* Streams: each one the shader reads. One in a format the input
     * assembler reads natively is copied as it is: vertices lo..hi of its
     * buffer in one block, shared by every stream interleaved in it (same
     * stride, within one stride of each other), bound at their own offsets.
     * The rest go as float4 per vertex, or one float4 at stride 0: a
     * stride-0 array's one element (every vertex reads it, as fetch_attr
     * does), or the current SET_VERTEX_DATA value if disabled. */
    memset(vbs, 0, sizeof vbs);
    memset(strides, 0, sizeof strides);
    memset(offs, 0, sizeof offs);
    memset(fmts, 0, sizeof fmts);
    for (i = 0; i < NV2A_VS_MAX_INPUTS; i++) {
        const VertexAttr *a = &d->attr[i];
        int on = a->size && a->stride;
        UINT bytes = on ? count * 16u : 16u, esz;
        float *f;

        if (!(vs->inputs & (1u << i)) || fmts[i])
            continue;
        if (on && (d->inline_data || a->offset) && !(a->stride & 3)
                && native_format(a, &esz)) {
            uint32_t lo_off = a->offset, hi_end = a->offset + esz, group = 0, j;
            const uint8_t *base = d->inline_data
                ? (const uint8_t *)d->inline_buf
                : (const uint8_t *)xbox_GetMemoryOffset();
            for (j = i; j < NV2A_VS_MAX_INPUTS; j++) {
                const VertexAttr *b = &d->attr[j];
                UINT bsz;
                if (!(vs->inputs & (1u << j)) || fmts[j] || !b->size
                        || b->stride != a->stride || !native_format(b, &bsz)
                        || (!d->inline_data && !b->offset)
                        || (b->offset > a->offset ? b->offset - a->offset
                                                  : a->offset - b->offset) >= a->stride)
                    continue;
                group |= 1u << j;
                if (b->offset < lo_off) lo_off = b->offset;
                if (b->offset + bsz > hi_end) hi_end = b->offset + bsz;
            }
            bytes = (count - 1u) * a->stride + (hi_end - lo_off);
            if (!d->inline_data
                    || (size_t)lo_off + (size_t)lo * a->stride + bytes <= d->inline_bytes) {
                uint8_t *dst = (uint8_t *)arena(bytes, 16, &ib, &at);
                if (!dst) {
                    s_draws_skipped++;
                    skip_note("vertex buffer full", d);
                    return;
                }
                memcpy(dst, base + lo_off + (size_t)lo * a->stride, bytes);
                if (!i && d->inline_data && d->prim == 8) {
                    tw_src = base + lo_off + (size_t)lo * a->stride;
                    tw_src_n = bytes;
                    tw_src_pos = a->offset - lo_off;
                    tw_own = group;
                    tw_src_at = at;
                }
                for (j = i; j < NV2A_VS_MAX_INPUTS; j++) {
                    if (!(group & (1u << j)))
                        continue;
                    fmts[j] = (uint8_t)native_format(&d->attr[j], &esz);
                    offs[j] = at + (d->attr[j].offset - lo_off);
                    strides[j] = a->stride;
                    vbs[j] = ib;
                }
                s_vb_native += bytes;
                continue;
            }
            bytes = count * 16u;
        }
        fmts[i] = (uint8_t)VK_FORMAT_R32G32B32A32_SFLOAT;
        f = (float *)arena(bytes, 16, &ib, &at);
        if (!f) {
            s_draws_skipped++;
            skip_note("vertex buffer full", d);
            return;
        }
        offs[i] = at;
        if (on) {
            vtx_input_run(d, v, i, lo, count, f, 4);
            strides[i] = 16;
        } else {
            if (!a->size || !fetch(d, a, 0, f))
                memcpy(f, v->inl[i], 16);
            strides[i] = 0;
        }
        s_vb_expanded += bytes;
        vbs[i] = ib;
    }
    nv2a_pb_cost_mark(&ct, NV2A_COST_STREAMS);
    if (!(p = arena(nidx * 4u, 16, &ib, &at_ib))) {
        s_draws_skipped++;
        skip_note("index memory", d);
        return;
    }
    memcpy(p, idx, nidx * 4u);
    nv2a_pb_cost_mark(&ct, NV2A_COST_IB);

    /* Hor+: which batches are 2D, and their x range (nv2a_aspect_place
     * decides from it), as metal_on_draw does. A pass-through batch is 2D,
     * its positions in surface pixels; a program batch is 2D when its own
     * output is orthographic (nv2a_aspect_scan). Its inputs are gathered
     * as float4 only when the gate is due to run it. With render.snap_2d
     * above render scale 1 the 2D test runs without hor+ too: a 2D batch's
     * stages sample at their 1x points (nv2a_snap_flat2d). */
    scan = rt->pad || nv2a_snap_2d_on(rt->n);
    tris = rt->pad && topo == NV2A_TOPO_TRIANGLES;
    if (tris && count > hxy_cap) {
        float (*grown)[2] = (float (*)[2])realloc(hxy, (size_t)count * sizeof *hxy);
        if (grown) {
            hxy = grown;
            hxy_cap = count;
        } else {
            tris = 0;
        }
    }
    if (rt->pad && !d->program && (vs->inputs & 1u)) {
        for (k = 0; k < count; k++) {
            float o[4];
            vtx_input(d, v, 0, lo + k, o);
            if (!k || o[0] < lo_x) lo_x = o[0];
            if (!k || o[0] > hi_x) hi_x = o[0];
            if (tris) {
                hxy[k][0] = o[0];
                hxy[k][1] = o[1];
            }
        }
        hp.two_d = have_x = 1;
    } else if (!rt->pad && scan && !d->program) {
        hp.two_d = 1;
    } else if (scan && d->program && nv2a_aspect_due(&vs->hp)
               && !nv2a_aspect_volume(v->depth_enable, v->depth_mask, v->depth_func,
                                      (int)g->blend_enable, g->blend_dfactor, g->color_keep)) {
        int slot[NV2A_VS_MAX_INPUTS];
        unsigned nf4 = 0;
        for (i = 0; i < NV2A_VS_MAX_INPUTS; i++)
            if (vs->inputs & (1u << i))
                slot[nf4++] = (int)i;
        if ((size_t)count * nf4 * 4u > hvf_cap) {
            float *grown = (float *)realloc(hvf, (size_t)count * nf4 * 16u);
            if (grown) {
                hvf = grown;
                hvf_cap = (size_t)count * nf4 * 4u;
            }
        }
        if ((size_t)count * nf4 * 4u <= hvf_cap) {
            for (i = 0; i < nf4; i++)
                vtx_input_run(d, v, (unsigned)slot[i], lo, count, hvf + i * 4u, (size_t)nf4 * 4u);
            hp.two_d = have_x = nv2a_aspect_scan(&vs->hp, (const uint32_t (*)[4])v->prog,
                                                 v->start, (float (*)[4])(uintptr_t)v->c,
                                                 hvf, nf4, slot, count, NULL,
                                                 &lo_x, &hi_x);
            hp.vary_z = have_x && vs->hp.vary_z;
            /* Full-width bounds: every vertex, for the per-triangle test
             * (a 2D program is scanned every batch, so the gate passes). */
            if (have_x && tris && nv2a_aspect_full_width(lo_x, hi_x, rt->w))
                nv2a_aspect_scan(&vs->hp, (const uint32_t (*)[4])v->prog, v->start,
                                 (float (*)[4])(uintptr_t)v->c, hvf, nf4, slot, count, hxy,
                                 &lo_x, &hi_x);
        }
    } else if (scan && d->program) {
        /* not due: count the batch so the gate's cadence holds */
        nv2a_aspect_scan(&vs->hp, NULL, 0, NULL, NULL, 0, NULL, 0, NULL, &lo_x, &hi_x);
    }
    hp.draw = d;
    hp.vs = vs;
    hp.draw_lo = lo;
    hp.draw_count = count;
    if (have_x)
        hp.full_w = nv2a_aspect_full(lo_x, hi_x, tris ? (const float (*)[2])hxy : NULL,
                                     tris ? idx : NULL, nidx / 3u, rt->w, rt->h, &wide);
    else if ((rt->pad || nv2a_aspect_fill_scaled(rt->pad, rt->w, rt->h, rt->hw, rt->hh))
             && d->program && topo == NV2A_TOPO_TRIANGLES
             && count <= NV2A_ASPECT_QUAD_MAX) {
        hp.d = d;
        hp.vs = vs;
        hp.idx = idx;
        hp.lo = lo;
        hp.count = count;
        hp.nidx = nidx;
    }

    nv2a_pb_cost_mark(&ct, NV2A_COST_ASPECT);

    /* c[192]; the pixels->NDC mapping waits for the placement. */
    if (d->program)
        ub_put(UB_CONSTS, v->c, sizeof v->c, nv2a_pb_vsh_consts_gen() + 1u);
    nv2a_pb_cost_mark(&ct, NV2A_COST_CONSTS);

    {
        Img *dimg = NULL, *tw_im[4];
        TwFrame *tw;
        PsMod *ps;
        PipeKey key;
        VkPipeline pipe;
        uint32_t cb4[4];
        float bf[4], zb = 0.0f, zs = 0.0f;
        int use_s = v->stencil_enable && ((g->format >> 4) & 0xF) == 2, use_z, mixed, cull = 0;

        if (!nv2a_draw_box(g, rt->w, rt->h, cb4)) {
            s_draws_skipped++;
            skip_note("empty clip box", d);
            return;
        }
        use_z = v->depth_enable != 0;
        if (use_z || use_s) {
            DepthTarget *dt = depth_target(rt->w, rt->h);
            if (dt) {
                dimg = dt->tex;
                s_draws_z++;
                rt->zeta = dt->zeta;
                rt->has_zeta = 1;
            } else {
                use_z = use_s = 0;
            }
        }
        s_cur = rt;
        nv2a_pb_cost_mark(&ct, NV2A_COST_BIND);
        ps = setup_pixel(&hp, d, w_on, &ct);
        if (s_stage_fail || !ps) {
            s_draws_skipped++;
            s_cur = NULL;
            return;
        }
        nv2a_pb_cost_mark(&ct, NV2A_COST_PIXEL);
        if (hp.place != NV2A_PLACE_CENTRE)
            s_draws_stretch++;
        if (hp.two_d && !have_x) {
            lo_x = hp.lo_x;     /* a screen quad (aspect_quad) */
            hi_x = hp.hi_x;
        }
        /* A flat near layer, a HUD mod's lifted 2D, a glow: nv2a_pb_d3d11.c. */
        flat = rt->pad && d->program && !hp.two_d && !v->depth_enable
               && aspect_flat(d, v, vs, rt, lo, count);
        lift = rt->pad && nv2a_aspect_hud_lift(rt->w, rt->h, hp.two_d, flat, hp.full_w,
                                               have_x ? lo_x : 0.0f,
                                               have_x ? hi_x : (float)rt->w);
        if (rt->pad && hp.two_d && have_x) {
            int guest_any = 0, rt_tex = 0;
            for (i = 0; i < 4; i++)
                if (s_stage_rt[i])
                    rt_tex = 1;
                else if (s_stage[i].mode && s_stage[i].mode != 4)
                    guest_any = 1;
            if (nv2a_aspect_glow(hp.two_d, have_x, lo_x, hi_x, rt->w, count, guest_any, rt_tex,
                                 (int)g->blend_enable, g->blend_dfactor,
                                 v->depth_enable && !v->depth_mask)) {
                hp.place = NV2A_PLACE_CENTRE;
                lift = 1;
            }
        }
        if (aspect_trace()) {
            if (hp.two_d && rt->pad)
                aspect_log(vs->hash, count, nidx / 3u, lo_x, hi_x, rt, hp.place, lift, wide);
            if (hp.post_tex)
                aspect_log_post(vs->hash, rt, hp.place);
            if (hp.fill)
                aspect_log_fill(vs->hash, count, hp.fill_box, rt, hp.place);
        }
        set_vp(v, g, rt, hp.place, hp.two_d || flat, lift, cb4, hp.fill ? hp.fill_box : NULL);
        nv2a_pb_cost_mark(&ct, NV2A_COST_PLACE);

        /* Everything that may end the pass comes before it is opened. */
        tw = tw_rec(rt);
        for (i = 0; i < 4; i++) {
            tw_im[i] = !tw ? NULL : s_px_im[i]->depth ? NULL
                     : s_px_im[i] == s_cube.im ? tw_cube(s_cube.im->w) : tw_snap(s_px_im[i]);
            img_sampled(s_px_im[i]);
        }
        dimg = pass_open(rt, dimg);

        memset(&key, 0, sizeof key);
        key.vs = vs->vs.id;
        key.ps = ps->id;
        key.topo = (uint8_t)topo;
        key.depth = dimg != NULL;
        memcpy(key.fmt, fmts, sizeof key.fmt);
        /* A cut-out by the alpha test alone has hard edges; the painter's
         * pictures have soft ones, which take a blend. */
        if (!g->blend_enable && s_draw_painted) {
            key.blend[0] = 1;
            key.blend[1] = VK_BLEND_FACTOR_SRC_ALPHA | VK_BLEND_FACTOR_ONE << 8;
            key.blend[2] = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA | VK_BLEND_FACTOR_ZERO << 8;
            key.blend[3] = VK_BLEND_OP_ADD;
        } else if (g->blend_enable) {
            key.blend[0] = 1;
            key.blend[1] = blend_factor(g->blend_sfactor, 0)
                         | (uint32_t)blend_factor(g->blend_sfactor, 1) << 8;
            key.blend[2] = blend_factor(g->blend_dfactor, 0)
                         | (uint32_t)blend_factor(g->blend_dfactor, 1) << 8;
            key.blend[3] = blend_op(g->blend_equation);
        }
        if (!is_zonly(rt))      /* SET_COLOR_MASK, inverted */
            key.blend[4] = (g->color_keep & 0x00FF0000u ? 0 : VK_COLOR_COMPONENT_R_BIT)
                         | (g->color_keep & 0x0000FF00u ? 0 : VK_COLOR_COMPONENT_G_BIT)
                         | (g->color_keep & 0x000000FFu ? 0 : VK_COLOR_COMPONENT_B_BIT)
                         | (g->color_keep & 0xFF000000u ? 0 : VK_COLOR_COMPONENT_A_BIT);
        if (!(pipe = pipeline(&key, &vs->vs, ps))) {
            s_draws_skipped++;
            s_cur = NULL;
            return;
        }
        if (v->cull_enable)
            cull = v->cull_face == 0x405 ? 1 : v->cull_face == 0x404 ? 2 : 0;
        if (!s_ps_w) {
            nv2a_depth_bias(v, d->prim, g->format, nv2a_host_draw_scale(s_draw_n), &zb, &zs);
            /* whole units, as D3D11's integer DepthBias */
            zb = (float)(int)(zb < 0.0f ? zb - 0.5f : zb + 0.5f);
        }
        s_draws_bconst += (uint64_t)nv2a_blend_constant(g->blend_enable, g->blend_sfactor,
                                                        g->blend_dfactor, g->blend_color, bf,
                                                        &mixed);
        set_pipe(pipe);
        set_state(use_z, use_s, cull, v->front_face != 0x900, zb, zs);
        set_blend_constant(bf);
        set_view(0, 0, (float)rt->hw, (float)rt->hh, &s_scissor);
        push_descs((d->program ? 1u << UB_CONSTS : 0u) | 1u << UB_VP | 1u << UB_PS
                   | (s_ps_w ? 1u << UB_PSW : 0u), s_px_im, s_px_smp, 4);
        {   /* the slots in use, in runs */
            uint32_t a = 0, b;
            while (a < NV2A_VS_MAX_INPUTS) {
                if (!vbs[a]) {
                    a++;
                    continue;
                }
                for (b = a; b < NV2A_VS_MAX_INPUTS && vbs[b]; b++)
                    ;
                vkCmdBindVertexBuffers2(cb(), a, b - a, vbs + a, offs + a, NULL, strides + a);
                a = b;
            }
        }
        if (s_sc.ib != ib) {
            s_sc.ib = ib;
            vkCmdBindIndexBuffer(cb(), ib, 0, VK_INDEX_TYPE_UINT32);
        }
        query_draw();
        vkCmdDrawIndexed(cb(), nidx, 1, (uint32_t)(at_ib / 4u), 0, 0);
        if (tw) {
            const uint32_t id[4] = {
                vs->hash, d->inline_data ? 0 : d->attr[0].offset + lo * d->attr[0].stride,
                d->inline_data ? s_stage[0].offset : nidx, d->inline_data ? d->attr[0].stride : count };
            tw_draw(tw, rt, dimg, tw_im, s_px_smp,
                    (d->program ? 1u << UB_CONSTS : 0u) | 1u << UB_VP | 1u << UB_PS
                    | (s_ps_w ? 1u << UB_PSW : 0u), vbs, offs, strides, ib,
                    (uint32_t)(at_ib / 4u), nidx, count, id, d->program ? vs->mvp : 0,
                    tw_src, tw_src_n, d->attr[0].stride, tw_src_pos, tw_own, tw_src_at);
        }
        nv2a_pb_cost_mark(&ct, NV2A_COST_DRAW);
    }
    rt->last_draw = ++s_seq;
    s_cur = NULL;
    s_draw_n = 0;
    s_draws += d->batches;
    if (d->program)
        s_draws_prog += d->batches;
}


/* ---- the swapchain --------------------------------------------------------- */

#define SWAP_MAX 8
static VkSurfaceKHR   s_surf;
static VkSwapchainKHR s_swap;
static VkImage        s_sw_img[SWAP_MAX];
static VkImageView    s_sw_view[SWAP_MAX];
static VkSemaphore    s_sw_done[SWAP_MAX];      /* drawn, per image */
static uint32_t       s_sw_n, s_back_w, s_back_h;
static int            s_sw_read;                /* its images can be copied (dump_screen) */
static int            s_sw_sync = -1;           /* the vsync it was made for */
static VkSemaphore    s_acq[SLOTS];             /* acquired, per frame */
static uint64_t       s_acq_batch[SLOTS];
static uint32_t       s_frame;
static int            s_sync_stock;

static int swap_make(int sync)
{
    static int said_mode = -1;
    VkSurfaceCapabilitiesKHR sc;
    VkSwapchainCreateInfoKHR ci = { VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR };
    VkPresentModeKHR modes[16], mode = VK_PRESENT_MODE_FIFO_KHR;
    VkSwapchainKHR old = s_swap;
    uint32_t n = 16, i;
    int mailbox = 0, immediate = 0;
    VkResult r;

    if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(s_phys, s_surf, &sc) != VK_SUCCESS)
        return 0;
    if (sc.currentExtent.width == 0xFFFFFFFFu) {
        UINT cw, ch;
        d3d11_host_client_size(&cw, &ch);
        sc.currentExtent.width = cw;
        sc.currentExtent.height = ch;
    }
    if (!sc.currentExtent.width || !sc.currentExtent.height)
        return 0;               /* minimised */
    vkGetPhysicalDeviceSurfacePresentModesKHR(s_phys, s_surf, &n, modes);
    for (i = 0; i < n; i++) {
        mailbox |= modes[i] == VK_PRESENT_MODE_MAILBOX_KHR;
        immediate |= modes[i] == VK_PRESENT_MODE_IMMEDIATE_KHR;
    }
    if (!sync)      /* no wait for the display, and no tearing where possible */
        mode = mailbox ? VK_PRESENT_MODE_MAILBOX_KHR
             : immediate ? VK_PRESENT_MODE_IMMEDIATE_KHR : mode;
    ci.surface = s_surf;
    ci.minImageCount = sc.minImageCount > 3 ? sc.minImageCount : 3;
    if (sc.maxImageCount && ci.minImageCount > sc.maxImageCount)
        ci.minImageCount = sc.maxImageCount;
    ci.imageFormat = VK_FORMAT_B8G8R8A8_UNORM;
    ci.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    ci.imageExtent = sc.currentExtent;
    ci.imageArrayLayers = 1;
    ci.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT
                  | (sc.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT);
    s_sw_read = (sc.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) != 0;
    ci.preTransform = sc.currentTransform;
    ci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    ci.presentMode = mode;
    ci.clipped = VK_TRUE;
    ci.oldSwapchain = old;
    vkDeviceWaitIdle(s_dev);
    r = vkCreateSwapchainKHR(s_dev, &ci, NULL, &s_swap);
    for (i = 0; i < s_sw_n; i++) {
        vkDestroyImageView(s_dev, s_sw_view[i], NULL);
        vkDestroySemaphore(s_dev, s_sw_done[i], NULL);
    }
    s_sw_n = 0;
    if (old)
        vkDestroySwapchainKHR(s_dev, old, NULL);
    if (r != VK_SUCCESS) {
        static int said;
        s_swap = VK_NULL_HANDLE;
        if (!said++)
            fprintf(stderr, LOGP "swapchain %ux%u: %d\n", ci.imageExtent.width,
                    ci.imageExtent.height, (int)r);
        return 0;
    }
    n = SWAP_MAX;
    r = vkGetSwapchainImagesKHR(s_dev, s_swap, &n, s_sw_img);
    for (i = 0; i < n && r >= 0; i++) {
        VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
        VkSemaphoreCreateInfo si = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
        vi.image = s_sw_img[i];
        vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vi.format = ci.imageFormat;
        vi.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        vi.subresourceRange.levelCount = vi.subresourceRange.layerCount = 1;
        vkCreateImageView(s_dev, &vi, NULL, &s_sw_view[i]);
        vkCreateSemaphore(s_dev, &si, NULL, &s_sw_done[i]);
    }
    s_sw_n = n;
    s_back_w = ci.imageExtent.width;
    s_back_h = ci.imageExtent.height;
    s_sw_sync = sync;
    if (said_mode != (int)mode) {
        said_mode = (int)mode;
        fprintf(stderr, LOGP "swapchain %ux%u, %u images, %s\n", s_back_w, s_back_h, n,
                mode == VK_PRESENT_MODE_FIFO_KHR ? "waits for the display (vsync)"
                : mode == VK_PRESENT_MODE_MAILBOX_KHR ? "newest frame at each refresh"
                                                      : "immediate");
    }
    return 1;
}

/* ---- start-up -------------------------------------------------------------- */

static int has_ext(const VkExtensionProperties *e, uint32_t n, const char *name)
{
    while (n--)
        if (!strcmp(e[n].extensionName, name))
            return 1;
    return 0;
}

/* The instance and the device; no window yet. 0 (logged): this PC cannot
 * run this backend. */
static int device_up(void)
{
#if defined(_WIN32)
    HMODULE m = LoadLibraryA("vulkan-1.dll");
    PFN_vkGetInstanceProcAddr gipa = m
        ? (PFN_vkGetInstanceProcAddr)(void (*)(void))GetProcAddress(m, "vkGetInstanceProcAddr")
        : NULL;
    static const char *const iext[] = { "VK_KHR_surface", "VK_KHR_win32_surface" };
#else
    /* The loader SDL opened with the presenter's Vulkan window. */
    PFN_vkGetInstanceProcAddr gipa =
        (PFN_vkGetInstanceProcAddr)(void (*)(void))SDL_Vulkan_GetVkGetInstanceProcAddr();
    Uint32 niext = 0;
    const char *const *iext = SDL_Vulkan_GetInstanceExtensions(&niext);
#endif
    PFN_vkCreateInstance create;
    PFN_vkEnumerateInstanceVersion iver;
    VkApplicationInfo ai = { VK_STRUCTURE_TYPE_APPLICATION_INFO };
    VkInstanceCreateInfo ii = { VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
    const char *dext[8], *layer = "VK_LAYER_KHRONOS_validation";
    VkPhysicalDevice pd[16];
    VkExtensionProperties *ex = NULL;
    uint32_t n = 16, i, nex = 0, nd = 0, ver = VK_API_VERSION_1_0;
    int best = -1, pick = -1;
    const float prio[2] = { 1.0f, 1.0f };
    VkQueueFamilyProperties q[32];
    uint32_t nq = 0;
    VkDeviceQueueCreateInfo qi = { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
    VkDeviceCreateInfo di = { VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
    VkPhysicalDeviceFeatures2 have = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    VkPhysicalDeviceVulkan12Features h12 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES };
    VkPhysicalDeviceVulkan13Features h13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkPhysicalDeviceCustomBorderColorFeaturesEXT hb =
        { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT };
    VkPhysicalDeviceMaintenance5FeaturesKHR hm =
        { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_FEATURES_KHR };
    VkPhysicalDeviceFeatures2 use = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    VkPhysicalDeviceVulkan12Features u12 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES };
    VkPhysicalDeviceVulkan13Features u13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkResult r;

    if (!gipa) {
        fprintf(stderr, LOGP "no Vulkan loader\n");
        return 0;
    }
    iver = (PFN_vkEnumerateInstanceVersion)gipa(NULL, "vkEnumerateInstanceVersion");
    if (iver)
        iver(&ver);
    if (ver < VK_API_VERSION_1_3) {
        fprintf(stderr, LOGP "the Vulkan loader is %u.%u, 1.3 is needed\n",
                VK_API_VERSION_MAJOR(ver), VK_API_VERSION_MINOR(ver));
        return 0;
    }
    create = (PFN_vkCreateInstance)gipa(NULL, "vkCreateInstance");
    ai.pApplicationName = "xboxrecomp";
    ai.apiVersion = VK_API_VERSION_1_3;
    ii.pApplicationInfo = &ai;
#if defined(_WIN32)
    ii.enabledExtensionCount = 2;
#else
    ii.enabledExtensionCount = iext ? niext : 0;
#endif
    ii.ppEnabledExtensionNames = iext;
    ii.enabledLayerCount = recomp_env(RENV_D3D11_VERBOSE) ? 1 : 0;   /* when installed */
    ii.ppEnabledLayerNames = &layer;
    r = create(&ii, NULL, &s_inst);
    if (r == VK_ERROR_LAYER_NOT_PRESENT) {
        ii.enabledLayerCount = 0;
        r = create(&ii, NULL, &s_inst);
    }
    if (r != VK_SUCCESS) {
        fprintf(stderr, LOGP "vkCreateInstance: %d\n", (int)r);
        return 0;
    }
#define X(f) if (!(f = (PFN_##f)gipa(s_inst, #f))) { \
        fprintf(stderr, LOGP "no " #f "\n"); return 0; }
    VK_INSTANCE_FNS(X)
#undef X
    vkEnumeratePhysicalDevices(s_inst, &n, pd);
    for (i = 0; i < n; i++) {
        VkQueueFamilyProperties q[16];
        uint32_t nq = 16, k;
        int score;
        vkGetPhysicalDeviceProperties(pd[i], &s_props);
        if (s_props.apiVersion < VK_API_VERSION_1_3)
            continue;
        score = s_props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 3
              : s_props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 2 : 1;
        vkGetPhysicalDeviceQueueFamilyProperties(pd[i], &nq, q);
        for (k = 0; k < nq; k++)
            if (q[k].queueFlags & VK_QUEUE_GRAPHICS_BIT
                    && VK_CAN_PRESENT(pd[i], k))
                break;
        if (k < nq && score > best) {
            best = score;
            pick = (int)i;
            s_qfam = k;
        }
    }
    if (pick < 0) {
        fprintf(stderr, LOGP "no Vulkan 1.3 graphics device\n");
        return 0;
    }
    s_phys = pd[pick];
    vkGetPhysicalDeviceProperties(s_phys, &s_props);
    vkGetPhysicalDeviceMemoryProperties(s_phys, &s_memp);
    vkEnumerateDeviceExtensionProperties(s_phys, NULL, &nex, NULL);
    ex = (VkExtensionProperties *)calloc(nex + 1, sizeof *ex);
    if (!ex)
        return 0;
    vkEnumerateDeviceExtensionProperties(s_phys, NULL, &nex, ex);
    have.pNext = &h12;
    h12.pNext = &h13;
    if (has_ext(ex, nex, "VK_EXT_custom_border_color")) {
        hb.pNext = have.pNext;
        have.pNext = &hb;
    }
    if (has_ext(ex, nex, "VK_KHR_maintenance5")) {
        hm.pNext = have.pNext;
        have.pNext = &hm;
    }
    vkGetPhysicalDeviceFeatures2(s_phys, &have);
    if (!has_ext(ex, nex, "VK_KHR_push_descriptor") || !has_ext(ex, nex, "VK_KHR_swapchain")
            || !h12.timelineSemaphore || !h12.hostQueryReset || !h12.scalarBlockLayout
            || !h13.dynamicRendering || !h13.synchronization2
            || !h13.shaderDemoteToHelperInvocation) {
        fprintf(stderr, LOGP "%s: a needed feature is missing (push %d, swapchain %d, timeline %d,"
                " query reset %d, scalar %d, rendering %d, sync2 %d, demote %d)\n",
                s_props.deviceName, has_ext(ex, nex, "VK_KHR_push_descriptor"),
                has_ext(ex, nex, "VK_KHR_swapchain"), (int)h12.timelineSemaphore,
                (int)h12.hostQueryReset, (int)h12.scalarBlockLayout, (int)h13.dynamicRendering,
                (int)h13.synchronization2, (int)h13.shaderDemoteToHelperInvocation);
        free(ex);
        return 0;
    }
    dext[nd++] = "VK_KHR_swapchain";
    dext[nd++] = "VK_KHR_push_descriptor";
    use.pNext = &u12;
    u12.pNext = &u13;
    u12.timelineSemaphore = u12.hostQueryReset = u12.scalarBlockLayout = VK_TRUE;
    u13.dynamicRendering = u13.synchronization2 = u13.shaderDemoteToHelperInvocation = VK_TRUE;
    use.features.samplerAnisotropy = s_has_aniso = (int)have.features.samplerAnisotropy;
    use.features.textureCompressionBC = s_has_bc = (int)have.features.textureCompressionBC;
    use.features.occlusionQueryPrecise = have.features.occlusionQueryPrecise;
    s_has_border = hb.customBorderColors && hb.customBorderColorWithoutFormat;
    if (s_has_border) {
        dext[nd++] = "VK_EXT_custom_border_color";
        hb.pNext = use.pNext;
        use.pNext = &hb;
    }
    if (hm.maintenance5) {          /* a point's size is 1 where none is written */
        dext[nd++] = "VK_KHR_maintenance5";
        hm.pNext = use.pNext;
        use.pNext = &hm;
    }
    free(ex);
    qi.queueFamilyIndex = s_qfam;
    /* A second queue of the family to present from (nv2a_pb_vk_tween.h):
     * waiting for the display then holds no submit up. */
    vkGetPhysicalDeviceQueueFamilyProperties(s_phys, &nq, NULL);
    nq = nq > 32 ? 32 : nq;
    vkGetPhysicalDeviceQueueFamilyProperties(s_phys, &nq, q);
    qi.queueCount = s_qfam < nq && q[s_qfam].queueCount > 1 ? 2 : 1;
    qi.pQueuePriorities = prio;
    di.pNext = &use;
    di.queueCreateInfoCount = 1;
    di.pQueueCreateInfos = &qi;
    di.enabledExtensionCount = nd;
    di.ppEnabledExtensionNames = dext;
    r = vkCreateDevice(s_phys, &di, NULL, &s_dev);
    if (r != VK_SUCCESS) {
        fprintf(stderr, LOGP "vkCreateDevice: %d\n", (int)r);
        s_dev = VK_NULL_HANDLE;
        return 0;
    }
#define X(f) if (!(f = (PFN_##f)vkGetDeviceProcAddr(s_dev, #f))) { \
        fprintf(stderr, LOGP "no " #f "\n"); s_dev = VK_NULL_HANDLE; return 0; }
    VK_DEVICE_FNS(X)
#undef X
    vkGetDeviceQueue(s_dev, s_qfam, 0, &s_queue);
    s_pqueue = s_queue;
    if (qi.queueCount > 1)
        vkGetDeviceQueue(s_dev, s_qfam, 1, &s_pqueue);
    fprintf(stderr, LOGP "%s, Vulkan %u.%u.%u\n", s_props.deviceName,
            VK_API_VERSION_MAJOR(s_props.apiVersion), VK_API_VERSION_MINOR(s_props.apiVersion),
            VK_API_VERSION_PATCH(s_props.apiVersion));
    return 1;
}

static int objects_up(void)
{
    VkSemaphoreTypeCreateInfo ti = { VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO };
    VkSemaphoreCreateInfo si = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    VkDescriptorSetLayoutBinding b[UB_N + 8];
    VkDescriptorSetLayoutCreateInfo li = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
    VkPipelineLayoutCreateInfo pi = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
    VkQueryPoolCreateInfo qi = { VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO };
    VkDescriptorSetLayout dl;
    uint32_t n = 0, i;

    ti.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE;
    si.pNext = &ti;
    if (vkCreateSemaphore(s_dev, &si, NULL, &s_tl) != VK_SUCCESS)
        return 0;
    si.pNext = NULL;
    for (i = 0; i < SLOTS; i++) {
        VkCommandPoolCreateInfo ci = { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
        VkCommandBufferAllocateInfo ai = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
        VkCommandBuffer two[2];
        ci.queueFamilyIndex = s_qfam;
        ci.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
        if (vkCreateCommandPool(s_dev, &ci, NULL, &s_slot[i].pool) != VK_SUCCESS)
            return 0;
        ai.commandPool = s_slot[i].pool;
        ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        ai.commandBufferCount = 2;
        if (vkAllocateCommandBuffers(s_dev, &ai, two) != VK_SUCCESS
                || vkCreateSemaphore(s_dev, &si, NULL, &s_acq[i]) != VK_SUCCESS)
            return 0;
        s_slot[i].up = two[0];
        s_slot[i].main = two[1];
    }
    memset(b, 0, sizeof b);
    for (i = 0; i < UB_N; i++) {
        if (i > UB_VP && i < UB_PS)
            continue;
        b[n].binding = i;
        b[n].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        b[n++].stageFlags = i < UB_PS ? VK_SHADER_STAGE_VERTEX_BIT : VK_SHADER_STAGE_FRAGMENT_BIT;
    }
    for (i = 0; i < 8; i++) {
        b[n].binding = i < 4 ? VK_DXC_PS_T + i : VK_DXC_PS_S + i - 4;
        b[n].descriptorType = i < 4 ? VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE
                                    : VK_DESCRIPTOR_TYPE_SAMPLER;
        b[n++].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    }
    for (i = 0; i < n; i++)
        b[i].descriptorCount = 1;
    li.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
    li.bindingCount = n;
    li.pBindings = b;
    if (vkCreateDescriptorSetLayout(s_dev, &li, NULL, &dl) != VK_SUCCESS)
        return 0;
    pi.setLayoutCount = 1;
    pi.pSetLayouts = &dl;
    if (vkCreatePipelineLayout(s_dev, &pi, NULL, &s_layout) != VK_SUCCESS)
        return 0;
    qi.queryType = VK_QUERY_TYPE_OCCLUSION;
    qi.queryCount = OCC_SLOTS;
    if (vkCreateQueryPool(s_dev, &qi, NULL, &s_qpool) != VK_SUCCESS)
        return 0;
    for (i = 0; i < OCC_SLOTS; i++)
        s_qfree[i].at = (uint16_t)i;
    s_qcount = OCC_SLOTS;
    s_black = solid_texture(0xFF000000u, 0);
    s_magenta = solid_texture(0xFFFF00FFu, 0);
    s_black_cube = solid_texture(0xFF000000u, 1);
    return s_black && s_magenta && s_black_cube && basic_ps(0) != NULL;
}

static int init(void)
{
    static int tried;
#if defined(_WIN32)
    VkWin32SurfaceCreateInfoKHR wi = { VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR };
#endif
    VkBool32 ok = VK_FALSE;
    unsigned w = nv2a_host_window_w(640, 480, 1), h = 480;
    int full = nv2a_host_opts()->fullscreen;

    if (tried)
        return !s_failed;
    tried = 1;
    s_failed = 1;
    if (full) {
        d3d11_host_screen_size(&w, &h);
        if (!w || !h) {
            w = nv2a_host_window_w(640, 480, 1);
            h = 480;
            full = 0;
        }
    }
    if (!d3d11_host_window_open(full, w, h))
        return 0;
    s_failed = 0;       /* img_read and the uploads check it */
    s_sync_stock = nv2a_host_vsync_stock(recomp_env(RENV_PRESENT_VSYNC), 0);
    s_max_dim = s_props.limits.maxImageDimension2D < 16384u
              ? s_props.limits.maxImageDimension2D : 16384u;
    nv2a_host_set_max_dim(s_max_dim);
#if defined(_WIN32)
    wi.hinstance = GetModuleHandleW(NULL);
    wi.hwnd = (HWND)d3d11_host_window();
#endif
    if (
#if defined(_WIN32)
        vkCreateWin32SurfaceKHR(s_inst, &wi, NULL, &s_surf) != VK_SUCCESS
#else
        !SDL_Vulkan_CreateSurface((SDL_Window *)d3d11_host_window(), s_inst, NULL, &s_surf)
#endif
            || vkGetPhysicalDeviceSurfaceSupportKHR(s_phys, s_qfam, s_surf, &ok) != VK_SUCCESS
            || !ok) {
        fprintf(stderr, LOGP "the window cannot be presented to\n");
        s_failed = 1;
        return 0;
    }
    shader_cache_setup();
    pcache_load();
    if (!objects_up()) {
        fprintf(stderr, LOGP "start-up failed: nothing will be drawn\n");
        s_failed = 1;
        return 0;
    }
    d3d11_host_ready();
    fprintf(stderr, LOGP "device up: window %ux%u, %zu bytes of pipeline cache\n", w, h,
            s_pcache_saved);
    return 1;
}

/* ---- flip ------------------------------------------------------------------ */

static UINT s_shown_w, s_shown_h;

/* w x h BGRA pixels as an image (img_dump.h), alpha dropped. */
static int write_bmp32(const char *path, const uint8_t *px, size_t pitch, UINT w, UINT h)
{
    int ok = img_dump_write(path, px, pitch, w, h, 4, 0);

    /* A PNG is still being deflated here; its bytes are reserved, so the
     * file lands (img_dump.h). */
    if (ok)
        fprintf(stderr, LOGP "dumped %s%s\n", path,
                strstr(path, ".png") ? " (queued)" : "");
    else
        fprintf(stderr, LOGP "dump %s: not written (an error or the dump budget)\n", path);
    return ok;
}


static void dump_img(Img *im, const char *path)
{
    uint32_t *px = im ? img_read(im, 0, 0, im->w, im->h) : NULL;
    if (px)
        write_bmp32(path, (const uint8_t *)px, (size_t)im->w * 4u, im->w, im->h);
    free(px);
}

#ifdef XBOXRECOMP_ENHANCE
/* rt's frame, cw x ch guest pixels, at guest size (nv2a_cap_take). */
static int dump_guest_frame(RenderTarget *rt, UINT cw, UINT ch, const char *path)
{
    unsigned n = rt->n ? rt->n : 1;
    uint32_t *px, *out;
    int ok = 0;

    if (!rt->tex || !cw || !ch || (rt->pad + cw) * n > rt->hw || ch * n > rt->hh
            || !(px = img_read(rt->tex, rt->pad * n, 0, cw * n, ch * n)))
        return 0;
    if (n == 1) {
        ok = write_bmp32(path, (const uint8_t *)px, cw * 4u, cw, ch);
    } else if ((out = (uint32_t *)malloc((size_t)cw * ch * 4u)) != NULL) {
        nv2a_downscale_box32((const uint8_t *)px, (size_t)cw * n * 4u, cw, ch, n,
                             (uint8_t *)out, cw * 4u);
        ok = write_bmp32(path, (const uint8_t *)out, (size_t)cw * 4u, cw, ch);
        free(out);
    }
    free(px);
    return ok;
}
#endif

/* RECOMP_D3D11_DUMP and fb_dump_at, as the D3D11 backend names the files:
 * always the frame's target, at host size, before scaling and the ramp. */
static void dump_frame(void)
{
    static const char *prefix;
    static int checked;
    char path[MAX_PATH];
    size_t n;
    int dir;

    if (!checked) {
        checked = 1;
        prefix = recomp_env(RENV_D3D11_DUMP);
    }
#ifdef XBOXRECOMP_ENHANCE
    if (nv2a_cap_pending()) {
        char cpath[NV2A_CAP_PATH];
        int slot = nv2a_cap_take(nv2a_pb_flips(), cpath, sizeof cpath);
        if (slot >= 0)
            nv2a_cap_done(slot, s_drawn && dump_guest_frame(s_drawn, s_shown_w, s_shown_h,
                                                            cpath));
    }
#endif
    if (!prefix || !s_drawn)
        return;
    n = strlen(prefix);
    dir = n && (prefix[n - 1] == '/' || prefix[n - 1] == '\\');
    if ((s_presents % 60) == 1) {
        snprintf(path, sizeof path, "%s%s%04u%s", prefix, dir ? "frame_" : "",
                 (unsigned)(s_presents / 60), img_dump_ext());
        dump_img(s_drawn->tex, path);
    }
    if (nv2a_pb_dump_at_listed((uint32_t)s_presents)) {
        snprintf(path, sizeof path, "%sflip_%05u%s", prefix,
                 (unsigned)s_presents, img_dump_ext());
        dump_img(s_drawn->tex, path);
    }
}

static RenderTarget *present_target(uint32_t surface_offset)
{
    const struct nv2a_pb_present *p = nv2a_pb_present_state();
    int i;

    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        if (rt->tex && surface_offset && rt->offset == surface_offset
                && (!p->offset || rt->pitch == p->pitch))
            return rt;
    }
    /* The frame on screen stays, even when it is the pick's offset at
     * another pitch (a field buffer for a frame): a NULL here would present
     * an undefined back buffer. present_extent matches the pitch too, so it
     * neither grows nor crops that target as if it were the pick. */
    return s_drawn;
}


/* The last picture, for the image this one launches. Called from the guest
 * thread inside the launch: the title has waited for the GPU to go idle, so
 * the ack thread has nothing left to record. */
static uint32_t *launch_picture(struct xbox_launch_picture *p)
{
    RenderTarget *rt = s_drawn;
    uint32_t *px;
    if (!rt || !rt->tex || is_zonly(rt) || !(px = img_read(rt->tex, 0, 0, rt->hw, rt->hh)))
        return NULL;
    p->w = rt->w;
    p->h = rt->h;
    p->pad = rt->pad;
    p->n = rt->n ? rt->n : 1u;
    p->hw = rt->hw;
    p->hh = rt->hh;
    return px;
}

/* A frame the CPU wrote (the Bink movies). */
static uint64_t s_cpu_frames;

static int present_cpu_frame(RenderTarget *rt)
{
    static uint32_t *buf;
    static size_t buf_n;
    const uint8_t *mem = (const uint8_t *)xbox_GetMemoryOffset();
    uint32_t surf, bpp, x, y, stride_px, rows;
    const uint8_t *src;
    size_t need;
    unsigned n;
    static int said;

    if (!rt || !rt->tex || !rt->pitch || !alias_check_on() || is_zonly(rt))
        return 0;
    if (rt->own.draw_flip == (uint32_t)s_presents)
        return 0;                               /* drawn this flip: the GPU's */
    surf = rt->fmt & 0xFu;
    bpp = nv2a_surf_color_bytes(rt->fmt);
    if ((bpp != 2 && bpp != 4) || ((rt->fmt >> 8) & 0xFu) == 2u)
        return 0;                               /* swizzled or 8-bit: not a frame */
    if (rt->pitch < rt->w * bpp)
        return 0;
    if (!nv2a_rt_own_stale(&rt->own, mem, rt->addr, rt->pitch, rt->h, (uint32_t)s_presents))
        return 0;
    n = rt->n ? rt->n : 1u;
    stride_px = rt->hw;
    need = (size_t)rt->hw * rt->hh;
    if (need > buf_n) {
        uint32_t *nb = (uint32_t *)realloc(buf, need * 4);
        if (!nb)
            return 0;
        buf = nb;
        buf_n = need;
    }
    /* The rows inside the window the address lies in, as rt_own_hash
     * clamps them (nv2a_backend_common.c). */
    {
        uint64_t top = rt->addr >= NV2A_RT_CONTIG_BASE
                           ? (uint64_t)NV2A_RT_CONTIG_BASE + NV2A_RT_CONTIG_SIZE
                     : rt->addr < NV2A_RT_WINDOW ? NV2A_RT_WINDOW : 0x100000000ull;
        rows = (uint32_t)((top - rt->addr) / rt->pitch);
        if (rows > rt->h)
            rows = rt->h;
    }
    src = mem + rt->addr;
    /* The hor+ pads go black with it: they hold the scene drawn before, which
     * would stand beside a movie. */
    if (rt->pad)
        for (need = 0; need < (size_t)rt->hw * rt->hh; need++)
            buf[need] = 0xFF000000u;
    for (y = 0; y < rows && y * n < rt->hh; y++) {
        const uint8_t *row = src + (size_t)y * rt->pitch;
        uint32_t *out = buf + (size_t)y * n * stride_px + (size_t)rt->pad * n;
        for (x = 0; x < rt->w && (rt->pad + x) * n < rt->hw; x++) {
            uint32_t c;
            if (bpp == 4) {
                c = ((const uint32_t *)row)[x] | 0xFF000000u;
            } else {
                uint32_t v = ((const uint16_t *)row)[x], r, g, bl;
                if (surf == 0x3) {                      /* R5G6B5 */
                    r = (v >> 11) & 31; g = (v >> 5) & 63; bl = v & 31;
                    r = (r << 3) | (r >> 2); g = (g << 2) | (g >> 4);
                } else {                                /* X1R5G5B5 */
                    r = (v >> 10) & 31; g = (v >> 5) & 31; bl = v & 31;
                    r = (r << 3) | (r >> 2); g = (g << 3) | (g >> 2);
                }
                bl = (bl << 3) | (bl >> 2);
                c = 0xFF000000u | (r << 16) | (g << 8) | bl;
            }
            if (n == 1) {
                out[x] = c;
            } else {
                unsigned i, j;
                for (j = 0; j < n; j++)
                    for (i = 0; i < n; i++)
                        out[(size_t)j * stride_px + x * n + i] = c;
            }
        }
    }
    img_write(rt->tex, buf, stride_px, rt->pad ? rt->hw : rt->w * n < rt->hw ? rt->w * n : rt->hw,
              rt->h * n < rt->hh ? rt->h * n : rt->hh);
    nv2a_rt_own_reset(&rt->own, mem, rt->addr, rt->pitch, rt->h, (uint32_t)s_presents);
    s_cpu_frames++;
    if (!said++)
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u frame written by the CPU (no draw"
                " this flip): its guest bytes go on screen\n", rt->offset, rt->w, rt->h);
    return 1;
}


static void present_extent(RenderTarget *rt, UINT *w, UINT *h)
{
    const struct nv2a_pb_present *p = nv2a_pb_present_state();
    /* The walker publishes the display mode's frame, which a title that only
     * ever drew this buffer at a smaller clip has no target that big for:
     * grow it (as a larger clip would) rather than show less than the CPU
     * path, which reads the whole frame from guest memory. A failed grow
     * shows what there is. */
    if (p->offset && p->offset == rt->offset && p->pitch == rt->pitch && p->w && p->h
            && (p->w > rt->w || p->h > rt->h))
        rt_grow(rt, rt->w > p->w ? rt->w : p->w, rt->h > p->h ? rt->h : p->h);
    *w = rt->w;
    *h = rt->h;
    if (p->offset && p->offset == rt->offset && p->pitch == rt->pitch && p->w && p->h) {
        if (p->w < *w) *w = p->w;
        if (p->h < *h) *h = p->h;
    }
}


/* The present pass: the frame's share uv of t0, through the gamma ramp in
 * t1 (256 x 1; the identity when the title set none). */
static const char s_full_vs[] =
    "struct VO { float4 p : SV_Position; float2 q : TEXCOORD0;\n"
    "            nointerpolation float4 u : TEXCOORD1; nointerpolation float4 g : TEXCOORD2; };\n"
    "cbuffer C : register(b0) { float4 uv_scale; float4 grid; };\n"
    "VO main(uint i : SV_VertexID) {\n"
    "    VO o;\n"
    "    o.q = float2((i << 1) & 2, i & 2);\n"
    "    o.p = float4(o.q * float2(2, -2) + float2(-1, 1), 0, 1);\n"
    "    o.u = uv_scale;\n"
    "    o.g = grid;\n"
    "    return o;\n"
    "}\n";
/* grid: render.size's pixels under the picture when it is shown larger than
 * they are, else 0; z the PG_ bits. */
enum { PG_LINEAR = 1, PG_BOX = 2, PG_DITHER = 4 };
static const char s_full_ps[] =
    "Texture2D t0 : register(t0); Texture2D<float4> lut : register(t1);\n"
    "SamplerState s0 : register(s0);\n"
    "float3 at(float2 q, float2 s, float4 u, bool box) {\n"
    "    if (!box) return t0.SampleLevel(s0, q * u.xy + u.zw, 0).rgb;\n"
    "    float3 c = 0;\n"
    "    for (int i = 0; i < 4; i++)\n"
    "        c += t0.SampleLevel(s0, (q + s * (float2(i & 1, i >> 1) * 0.5 - 0.25)) * u.xy + u.zw, 0).rgb;\n"
    "    return c * 0.25;\n"
    "}\n"
    "float ramp(float v, int c) {\n"
    "    int k = (int)v;\n"
    "    return lerp(lut.Load(int3(k, 0, 0))[c], lut.Load(int3(min(k + 1, 255), 0, 0))[c], v - k);\n"
    "}\n"
    "float4 main(float4 p : SV_Position, float2 q : TEXCOORD0, nointerpolation float4 u : TEXCOORD1,\n"
    "            nointerpolation float4 g : TEXCOORD2) : SV_Target {\n"
    "    int m = (int)g.z;\n"
    "    bool box = (m & 2) != 0;\n"
    "    float2 s = fwidth(q);\n"
    "    float3 c;\n"
    "    if (g.x > 0) {\n"
    "        s = 1 / g.xy;\n"
    "        if (m & 1) {\n"
    "            float2 f = q * g.xy - 0.5, i = floor(f), w = f - i;\n"
    "            float2 a = (max(i, 0) + 0.5) * s, b = (min(i + 1, g.xy - 1) + 0.5) * s;\n"
    "            c = lerp(lerp(at(a, s, u, box), at(float2(b.x, a.y), s, u, box), w.x),\n"
    "                     lerp(at(float2(a.x, b.y), s, u, box), at(b, s, u, box), w.x), w.y);\n"
    "        } else\n"
    "            c = at((floor(q * g.xy) + 0.5) * s, s, u, box);\n"
    "    } else\n"
    "        c = at(q, s, u, box);\n"
    "    c = saturate(c) * 255.0;\n"
    /* what 8 bits would drop between two steps of the curve, as a fine
     * pattern: a lifted sky has no rings */
    "    float n = (m & 4) ? (frac(52.9829189 * frac(dot(floor(p.xy), float2(0.06711056, 0.00583715)))) - 0.5) * 0.98 : 0;\n"
    "    return float4(float3(ramp(c.r, 0), ramp(c.g, 1), ramp(c.b, 2)) + n / 255.0, 1);\n"
    "}\n";
static PsMod     s_full[2];
static VkSampler s_full_smp[2];     /* point, linear */
static Img      *s_lut;
static uint8_t   s_ramp[3][256];
static int       s_ramped;          /* s_ramp is not the identity */

#if defined(XBOXRECOMP_VK_POSIX) && !defined(XBOXRECOMP_DXVK_NATIVE)
/* The title's gamma ramp, which nv2a_pb_d3d11.c keeps where it is built. */
static uint8_t       s_gamma_pend[3][256];
static volatile LONG s_gamma_gen;            /* bumped by each new ramp */

void xbox_PresentGammaRamp(const uint8_t ramp[3][256])
{
    if (s_gamma_gen && !memcmp(s_gamma_pend, ramp, sizeof s_gamma_pend))
        return;
    memcpy(s_gamma_pend, ramp, sizeof s_gamma_pend);
    InterlockedIncrement(&s_gamma_gen);
}

int nv2a_pb_gamma_ramp(uint8_t out[3][256])
{
    LONG gen = s_gamma_gen;
    memcpy(out, s_gamma_pend, sizeof s_gamma_pend);
    return (int)gen;
}
#else
int nv2a_pb_gamma_ramp(uint8_t out[3][256]);    /* nv2a_pb_d3d11.c: xbox_PresentGammaRamp */
#endif

static int present_ready(void)
{
    static int state;
    static int gen = -1, bright = 100, gamma = 100;
    int b = nv2a_host_brightness(), y = nv2a_host_gamma();
    uint8_t ramp[3][256];
    uint32_t px[256];
    VkBufferImageCopy r;
    int g, i, k;

    if (!state) {
        state = -1;
        if (!compile("nv2a_present_vs", s_full_vs, 0, &s_full[0])
                || !compile("nv2a_present_ps", s_full_ps, 1, &s_full[1]))
            return 0;
        for (k = 0; k < 2; k++) {
            VkSamplerCreateInfo ci = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
            ci.minFilter = ci.magFilter = k ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
            ci.addressModeU = ci.addressModeV = ci.addressModeW =
                VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
            if (vkCreateSampler(s_dev, &ci, NULL, &s_full_smp[k]) != VK_SUCCESS)
                return 0;
        }
        if (!(s_lut = img_make(IMG_TEX, VK_FORMAT_R8G8B8A8_UNORM, 256, 1, 1, 0)))
            return 0;
        state = 1;
    }
    if (state < 0)
        return 0;
    g = nv2a_pb_gamma_ramp(ramp);
    if (g != gen || b != bright || y != gamma) {
        int same = 1;
        for (i = 0; i < 256; i++) {
            for (k = 0; k < 3; k++)
                s_ramp[k][i] = nv2a_brightness_ramp(g ? ramp[k][i] : (uint8_t)i, b, y);
            same &= s_ramp[0][i] == i && s_ramp[1][i] == i && s_ramp[2][i] == i;
            px[i] = s_ramp[0][i] | (uint32_t)s_ramp[1][i] << 8 | (uint32_t)s_ramp[2][i] << 16
                  | 0xFF000000u;
        }
        up_region(&r, 0, 0, 0, 256, 1);
        if (img_upload(s_lut, px, sizeof px, &r, 1, 1)) {
            gen = g;
            bright = b;
            gamma = y;
            s_ramped = !same;
        }
    }
    return 1;
}

/* Where the frame goes in the back buffer, which part of it (uv: scale,
 * offset), and whether it is filtered. */
static void present_place(uint32_t w, uint32_t shown_h, uint32_t hw, uint32_t hh, unsigned n,
                          uint32_t pad, uint32_t shown_w, int overscan, int filter,
                          struct nv2a_rect *r, float uv[8], int *linear)
{
    struct nv2a_crop c;
    unsigned vw, vh;
    int whole;
    (void)w;
    nv2a_present_crop((shown_w + 2u * pad) * n, shown_h * n, hw, hh, n, pad,
                      (unsigned)overscan, filter, &c);
    whole = nv2a_present_rect(c.fit_w, c.fit_h, s_back_w, s_back_h, filter, r);
    uv[0] = c.u_scale;
    uv[1] = c.v_scale;
    uv[2] = c.u_off;
    uv[3] = c.v_off;
    uv[4] = uv[5] = uv[7] = 0.0f;
    uv[6] = s_ramped ? PG_DITHER : 0;
    if (nv2a_host_size_get(&vw, &vh)) {
        struct nv2a_rect o, q;
        int up;
        /* the chosen size on the screen, and the picture in it */
        nv2a_present_rect(vw, vh, s_back_w, s_back_h,
                          filter == NV2A_PRESENT_INTEGER ? filter : NV2A_PRESENT_LINEAR, &o);
        nv2a_present_rect(c.fit_w, c.fit_h, vw, vh, NV2A_PRESENT_LINEAR, &q);
        if (vw - (unsigned)q.w <= vw / 200u + 2u && vh - (unsigned)q.h <= vh / 200u + 2u) {
            q.x = q.y = 0;              /* whole guest columns, a rounding */
            q.w = (int32_t)vw;
            q.h = (int32_t)vh;
        }
        r->x = o.x + (int32_t)((int64_t)q.x * o.w / (int32_t)vw);
        r->y = o.y + (int32_t)((int64_t)q.y * o.h / (int32_t)vh);
        r->w = (int32_t)((int64_t)q.w * o.w / (int32_t)vw);
        r->h = (int32_t)((int64_t)q.h * o.h / (int32_t)vh);
        up = r->w > q.w;
        if (up) {
            uv[4] = (float)q.w;
            uv[5] = (float)q.h;
            if (filter == NV2A_PRESENT_LINEAR || r->w % q.w || r->h % q.h)
                uv[6] += PG_LINEAR;
        }
        if (c.fit_h * 2u > (uint32_t)(up ? q.h : r->h) * 3u)
            uv[6] += PG_BOX;
        nv2a_overlay_set_picture(r->x, r->y, r->w, r->h);
        *linear = 1;
        return;
    }
    /* Hor+ pads by whole guest columns, so a 16:9 frame at 3x is 2562 wide
     * on a 2560 screen. Its rows match: show it 1:1 and cut the odd columns
     * instead of squeezing every pixel. */
    if (c.fit_h == s_back_h && c.fit_w > s_back_w && c.fit_w - s_back_w <= 2u * n) {
        uv[2] += uv[0] * (float)((c.fit_w - s_back_w) / 2u) / (float)c.fit_w;
        uv[0] *= (float)s_back_w / (float)c.fit_w;
        r->x = r->y = 0;
        r->w = (int32_t)s_back_w;
        r->h = (int32_t)s_back_h;
    } else if (c.fit_h > s_back_h) {
        filter = NV2A_PRESENT_LINEAR;       /* shrunk: nearest would skip rows */
    }
    nv2a_overlay_set_picture(r->x, r->y, r->w, r->h);
    *linear = filter == NV2A_PRESENT_LINEAR || (filter == NV2A_PRESENT_INTEGER && !whole);
}

static void present_key(PipeKey *k)
{
    memset(k, 0, sizeof *k);
    k->kind = PIPE_PRESENT;
    k->vs = s_full[0].id;
    k->ps = s_full[1].id;
    k->blend[4] = 0xF;
}

static void present_draw(RenderTarget *rt)
{
    const struct nv2a_host_opts *eo = nv2a_host_opts();
    struct nv2a_rect r;
    PipeKey k;
    VkRect2D sr;
    VkPipeline p;
    Img *im[2] = { rt->tex, s_lut };
    VkSampler smp[2];
    float uv[8];
    int linear;

    present_place(rt->w, s_shown_h, rt->hw, rt->hh, rt->n, rt->pad, s_shown_w,
                  (int)eo->overscan, eo->present_filter, &r, uv, &linear);
    memset(&sr, 0, sizeof sr);
    sr.extent.width = s_back_w;
    sr.extent.height = s_back_h;
    ub_put(UB_FULL, uv, sizeof uv, 0);
    present_key(&k);
    if (!(p = pipeline(&k, &s_full[0], &s_full[1])))
        return;
    smp[0] = smp[1] = s_full_smp[linear];
    set_pipe(p);
    set_view((float)r.x, (float)r.y, (float)r.w, (float)r.h, &sr);
    push_descs(1u << UB_FULL, im, smp, 2);
    vkCmdDraw(cb(), 3, 1, 0, 0);
}

#ifdef XBOXRECOMP_ENHANCE
/* ---- the overlay (nv2a_overlay.h) ------------------------------------------ */

static const char s_ovl_vs[] =
    "cbuffer C : register(b0) { float4 xf; };\n"
    "struct VI { float2 p : POSITION; float2 t : TEXCOORD0; float4 c : COLOR0; };\n"
    "struct VO { float4 p : SV_Position; float2 t : TEXCOORD0; float4 c : COLOR0; };\n"
    "VO main(VI i) {\n"
    "    VO o;\n"
    "    o.p = float4(i.p * xf.xy + xf.zw, 0, 1);\n"
    "    o.t = i.t;\n"
    "    o.c = i.c;\n"
    "    return o;\n"
    "}\n";
static const char s_ovl_ps[] =
    "Texture2D t : register(t0);\n"
    "SamplerState s : register(s0);\n"
    "struct VO { float4 p : SV_Position; float2 t : TEXCOORD0; float4 c : COLOR0; };\n"
    "float4 main(VO i) : SV_Target { return t.Sample(s, i.t) * i.c; }\n";
static PsMod    s_ovl[2];
static Img     *s_ovl_img[1 + NV2A_OVL_IMAGES];
static uint64_t s_ovl_gen[1 + NV2A_OVL_IMAGES];

/* Texture k of the overlay (0 the atlas), made again when its gen moves. */
static Img *ovl_texture(uint16_t k)
{
    const uint32_t *px;
    uint32_t w, h;
    uint64_t gen;
    VkBufferImageCopy r;

    if (k == 0) {
        const struct nv2a_ovl_atlas *a = nv2a_overlay_atlas();
        if (!a)
            return NULL;
        px = a->px, w = a->w, h = a->h, gen = a->gen;
    } else {
        const struct nv2a_ovl_image *im = k <= NV2A_OVL_IMAGES ? nv2a_overlay_image(k) : NULL;
        if (!im || !im->px)
            return NULL;
        px = im->px, w = im->w, h = im->h, gen = im->gen;
    }
    if (s_ovl_img[k] && s_ovl_gen[k] == gen)
        return s_ovl_img[k];
    img_free(s_ovl_img[k]);
    s_ovl_gen[k] = gen;
    up_region(&r, 0, 0, 0, w, h);
    s_ovl_img[k] = img_make(IMG_TEX, VK_FORMAT_R8G8B8A8_UNORM, w, h, 1, 0);
    if (s_ovl_img[k] && !img_upload(s_ovl_img[k], px, (size_t)w * h * 4u, &r, 1, 1)) {
        img_free(s_ovl_img[k]);
        s_ovl_img[k] = NULL;
    }
    return s_ovl_img[k];
}

/* Before the present pass: the poll, and the textures the lists use. */
static int ovl_prepare(const struct nv2a_ovl_list **ls)
{
    static int state;
    UINT vw, vh;
    int n, i;
    uint32_t c;

    if (!nv2a_overlay_armed())
        return 0;
    nv2a_overlay_set_presenter("Vulkan");
    nv2a_overlay_set_placement(0, 0, (int32_t)s_back_w, (int32_t)s_back_h);
    d3d11_host_client_size(&vw, &vh);
    if (vw && vh && (vw != s_back_w || vh != s_back_h))
        nv2a_overlay_set_view(0, 0, (int)vw, (int)vh, (int)s_back_w, (int)s_back_h);
    else
        nv2a_overlay_set_view(0, 0, 0, 0, 0, 0);
    nv2a_overlay_set_compositor(0, 0);
    nv2a_overlay_poll(d3d11_host_ticks_ms());
    if (!nv2a_overlay_visible() || !(n = nv2a_overlay_lists(ls)))
        return 0;
    if (!state)
        state = compile("nv2a_overlay_vs", s_ovl_vs, 0, &s_ovl[0])
             && compile("nv2a_overlay_ps", s_ovl_ps, 1, &s_ovl[1]) ? 1 : -1;
    if (state < 0)
        return 0;
    for (i = 0; i < n; i++)
        for (c = 0; c < ls[i]->ncmd; c++) {
            Img *im = ls[i]->cmd[c].count ? ovl_texture(ls[i]->cmd[c].tex) : NULL;
            if (im)
                img_sampled(im);
        }
    return n;
}

static void ovl_key(PipeKey *k)
{
    memset(k, 0, sizeof *k);
    k->kind = PIPE_OVERLAY;
    k->vs = s_ovl[0].id;
    k->ps = s_ovl[1].id;
    k->blend[0] = 1;        /* premultiplied alpha */
    k->blend[1] = VK_BLEND_FACTOR_ONE | VK_BLEND_FACTOR_ONE << 8;
    k->blend[2] = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA | VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA << 8;
    k->blend[3] = VK_BLEND_OP_ADD;
    k->blend[4] = 0xF;
}

/* A command's scissor in the back buffer; 0 when nothing of it is there. */
static int ovl_clip(const struct nv2a_ovl_cmd *q, float sx, float sy, VkRect2D *sr)
{
    float x0 = q->clip[0] * sx, y0 = q->clip[1] * sy;
    float x1 = x0 + q->clip[2] * sx + 0.999f, y1 = y0 + q->clip[3] * sy + 0.999f;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > (float)s_back_w) x1 = (float)s_back_w;
    if (y1 > (float)s_back_h) y1 = (float)s_back_h;
    if (x1 <= x0 || y1 <= y0)
        return 0;
    sr->offset.x = (int32_t)x0;
    sr->offset.y = (int32_t)y0;
    sr->extent.width = (uint32_t)x1 - (uint32_t)x0;
    sr->extent.height = (uint32_t)y1 - (uint32_t)y0;
    return sr->extent.width && sr->extent.height;
}

static void ovl_draw(const struct nv2a_ovl_list *const *ls, int n)
{
    PipeKey k;
    VkPipeline p;
    int i;
    uint32_t c;

    ovl_key(&k);
    if (!n || !(p = pipeline(&k, &s_ovl[0], &s_ovl[1])))
        return;
    set_pipe(p);
    for (i = 0; i < n; i++) {
        const struct nv2a_ovl_list *l = ls[i];
        float sx = l->out_w ? (float)s_back_w / (float)l->out_w : 1.0f;
        float sy = l->out_h ? (float)s_back_h / (float)l->out_h : 1.0f;
        float xf[4] = { sx * 2.0f / (float)s_back_w, -sy * 2.0f / (float)s_back_h, -1.0f, 1.0f };
        VkDeviceSize stride = sizeof *l->vtx, voff, ioff, zero = 0;
        VkBuffer vb, ib;
        void *pv, *pi;
        (void)zero;
        if (!l->nvtx || !l->nidx
                || !(pv = arena(l->nvtx * (uint32_t)sizeof *l->vtx, 16, &vb, &voff)))
            continue;
        memcpy(pv, l->vtx, l->nvtx * sizeof *l->vtx);
        if (!(pi = arena(l->nidx * (uint32_t)sizeof *l->idx, 16, &ib, &ioff)))
            continue;
        memcpy(pi, l->idx, l->nidx * sizeof *l->idx);
        ub_put(UB_FULL, xf, sizeof xf, 0);
        vkCmdBindVertexBuffers2(cb(), 0, 1, &vb, &voff, NULL, &stride);
        vkCmdBindIndexBuffer(cb(), ib, ioff, VK_INDEX_TYPE_UINT16);
        s_sc.ib = VK_NULL_HANDLE;
        for (c = 0; c < l->ncmd; c++) {
            const struct nv2a_ovl_cmd *q = &l->cmd[c];
            Img *im = q->count ? ovl_texture(q->tex) : NULL;
            VkRect2D sr;
            if (!im || !ovl_clip(q, sx, sy, &sr))
                continue;
            set_view(0, 0, (float)s_back_w, (float)s_back_h, &sr);
            push_descs(1u << UB_FULL, &im, &s_full_smp[1], 1);
            vkCmdDrawIndexed(cb(), q->count, 1, q->first, 0, 0);
        }
    }
}
#endif

/* RECOMP_D3D11_DUMP: beside each frame_NNNN, <prefix>screen_NNNN is the
 * window's image, scaled, through the ramp and with the overlay. A window
 * photographed by another program is black while the display sleeps. */
static int dump_screen(uint32_t idx, VkSemaphore wait)
{
    static const char *prefix;
    static int checked;
    char path[MAX_PATH];
    uint32_t *px;
    Img im;

    if (!checked) {
        checked = 1;
        prefix = recomp_env(RENV_D3D11_DUMP);
    }
    if (!prefix || !s_sw_read || s_presents % 60 != 1)
        return 0;
    submit(wait, VK_NULL_HANDLE);
    memset(&im, 0, sizeof im);
    im.img = s_sw_img[idx];
    im.w = s_back_w;
    im.h = s_back_h;
    im.levels = im.layers = 1;
    im.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    im.st = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
    im.acc = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    px = img_read(&im, 0, 0, im.w, im.h);
    if (px) {
        snprintf(path, sizeof path, "%sscreen_%04u%s", prefix, (unsigned)(s_presents / 60),
                 img_dump_ext());
        write_bmp32(path, (const uint8_t *)px, (size_t)im.w * 4u, im.w, im.h);
    }
    free(px);
    img_to(&im, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
           VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
    return 1;
}

static void swap_barrier(VkImage im, int to_present)
{
    VkImageMemoryBarrier2 b = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
    VkDependencyInfo di = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
    b.srcStageMask = b.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
    b.srcAccessMask = to_present ? VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT : 0;
    b.dstAccessMask = to_present ? 0 : VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    b.oldLayout = to_present ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED;
    b.newLayout = to_present ? VK_IMAGE_LAYOUT_PRESENT_SRC_KHR
                             : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = im;
    b.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    b.subresourceRange.levelCount = b.subresourceRange.layerCount = 1;
    di.imageMemoryBarrierCount = 1;
    di.pImageMemoryBarriers = &b;
    vkCmdPipelineBarrier2(cb(), &di);
}

/* The frame and the overlay on screen, and the batch submitted. */
static void present(void)
{
    const struct nv2a_ovl_list *ls[NV2A_OVL_COUNT];
    VkPresentInfoKHR pi = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
    uint32_t idx = 0, f = s_frame % SLOTS;
    UINT cw = 0, ch = 0;
    int sync = nv2a_host_vsync(s_sync_stock), novl = 0, tries;
    VkResult r = VK_ERROR_OUT_OF_DATE_KHR;

    d3d11_host_client_size(&cw, &ch);
    /* Its last wait is over: the semaphore is free again. */
    batch_wait(s_acq_batch[f], UINT64_MAX);
    for (tries = 0; tries < 2; tries++) {
        if (!s_swap || sync != s_sw_sync || r == VK_SUBOPTIMAL_KHR
                || (cw && ch && (cw != s_back_w || ch != s_back_h))) {
            /* the recorded frame first: the old swapchain waits for it */
            submit(VK_NULL_HANDLE, VK_NULL_HANDLE);
            if (!cw || !ch || !swap_make(sync))
                return;
            cw = s_back_w;
            ch = s_back_h;
        }
        s_at = "vkAcquireNextImageKHR";
        r = vkAcquireNextImageKHR(s_dev, s_swap, UINT64_MAX, s_acq[f], VK_NULL_HANDLE, &idx);
        s_at = "";
        if (r == VK_SUCCESS || r == VK_SUBOPTIMAL_KHR)
            break;
        vkDeviceWaitIdle(s_dev);
        s_sw_sync = -1;         /* made again */
    }
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) {
        submit(VK_NULL_HANDLE, VK_NULL_HANDLE);
        return;
    }
#ifdef XBOXRECOMP_ENHANCE
    novl = ovl_prepare(ls);
#endif
    if (!present_ready())
        s_lut = NULL;
    if (s_drawn && s_lut) {
        img_sampled(s_drawn->tex);
        img_sampled(s_lut);
    }
    rend_end();
    swap_barrier(s_sw_img[idx], 0);
    rend_begin(NULL, NULL, s_sw_view[idx], s_back_w, s_back_h, 1);
    {
        static const float one[4] = { 1, 1, 1, 1 };
        set_state(0, 0, 0, 0, 0.0f, 0.0f);
        set_blend_constant(one);
    }
    if (s_drawn && s_lut)
        present_draw(s_drawn);
#ifdef XBOXRECOMP_ENHANCE
    if (s_lut)
        ovl_draw(ls, novl);
#endif
    rend_end();
    novl = dump_screen(idx, s_acq[f]);
    swap_barrier(s_sw_img[idx], 1);
    s_acq_batch[f] = s_batch;
    submit(novl ? VK_NULL_HANDLE : s_acq[f], s_sw_done[idx]);
    s_frame++;
    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &s_sw_done[idx];
    pi.swapchainCount = 1;
    pi.pSwapchains = &s_swap;
    pi.pImageIndices = &idx;
    if (s_failed)
        return;
    d3d11_host_present_begin();
    s_at = "vkQueuePresentKHR";
    r = vkQueuePresentKHR(s_queue, &pi);
    s_at = "";
    if (r < 0 && r != VK_ERROR_OUT_OF_DATE_KHR) {
        static int said;
        if (!said++)
            fprintf(stderr, LOGP "vkQueuePresentKHR: %d\n", (int)r);
    }
    d3d11_host_present_end();
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        s_sw_sync = -1;
    /* At most two frames ahead of the GPU. */
    if (s_frame > 2)
        batch_wait(s_acq_batch[(s_frame - 3) % SLOTS], UINT64_MAX);
}

/* No frame for 10 s: say where the renderer stands and leave a small dump of
 * every thread's stack beside the exe. Once a run; the game goes on. */
static DWORD WINAPI hang_thread(void *arg)
{
#if defined(_WIN32)
    typedef BOOL (WINAPI *dump_fn)(HANDLE, DWORD, HANDLE, int, void *, void *, void *);
#endif
    unsigned long long last = 0;
    int still = 0;
    (void)arg;
    for (;;) {
        unsigned long long now = s_presents;
        Sleep(1000);
        still = now == last ? still + 1 : 0;
        last = now;
        if (still < 10)
            continue;
        fprintf(stderr, LOGP "no frame for 10 s after present #%llu, batch %llu, done %llu,"
                " %s%s\n", now, (unsigned long long)s_batch, (unsigned long long)s_done,
                *s_at ? s_at : "not in a Vulkan wait", s_failed ? ", stopped by an error" : "");
#if defined(_WIN32)
        {
            char path[MAX_PATH + 32], *cut;
            DWORD n = GetModuleFileNameA(NULL, path, MAX_PATH);
            HMODULE m = LoadLibraryA("dbghelp.dll");
            dump_fn fn = m ? (dump_fn)(void (*)(void))GetProcAddress(m, "MiniDumpWriteDump") : NULL;
            if (fn && n && n < MAX_PATH && (cut = strrchr(path, '\\')) != NULL) {
                HANDLE h;
                strcpy(cut + 1, "TDOverdrive_freeze.dmp");
                h = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
                if (h != INVALID_HANDLE_VALUE) {
                    fn(GetCurrentProcess(), GetCurrentProcessId(), h, 0, NULL, NULL, NULL);
                    CloseHandle(h);
                }
            }
        }
#endif
        return 0;
    }
}

#include "nv2a_pb_vk_tween.h"

static void vk_flip(uint32_t surface_offset)
{
    if (!init())
        return;
    if (!s_presents) {
        HANDLE h = CreateThread(NULL, 0, hang_thread, NULL, 0, NULL);
        if (h)
            CloseHandle(h);
    }
    d3d11_host_pump();
    d3d11_host_title();
    if (s_occ.ops)
        nv2a_occ_poll(&s_occ, 0);
    s_drawn = present_target(surface_offset);
    present_cpu_frame(s_drawn);
    if (s_drawn) {
        nv2a_aspect_frame_publish(s_drawn->w, s_drawn->h);
        present_extent(s_drawn, &s_shown_w, &s_shown_h);
    }
    s_presents++;
    dump_frame();
    if (nv2a_host_fps() == NV2A_FPS_GUEST)
        tw_stop();
    else
        tw_start();
    if (s_tw.on) {
        tw_flip();
        tw_begin();
    } else {
        present();
        nv2a_stats_add(NV2A_STAT_PRESENTS, 1);
        nv2a_host_shown();
    }
    trash_empty();
    if (s_occ.ops)
        nv2a_occ_flip(&s_occ);
    if (s_presents == 1 || s_presents % 300 == 0) {
        gp_report();
        fprintf(stderr, LOGP "present #%llu: surface 0x%08X, %llu clears, %llu draws, %llu"
                " skipped, %llu culled, %llu passes, %llu texture uploads, %llu render-target"
                " textures, %llu CPU frames, %llu mid-frame submits, %llu stale drops,"
                " %llu MB of memory, %.0f frames shown a second\n", (unsigned long long)s_presents,
                s_drawn ? s_drawn->offset : 0, (unsigned long long)s_clears,
                (unsigned long long)s_draws, (unsigned long long)s_draws_skipped,
                (unsigned long long)s_draws_culled, (unsigned long long)s_passes,
                (unsigned long long)s_tex_uploads, (unsigned long long)s_rtt_binds,
                (unsigned long long)s_cpu_frames, (unsigned long long)s_flushes,
                (unsigned long long)s_stale_drops, (unsigned long long)(s_mem_bytes >> 20),
                nv2a_host_shown_rate());
        fprintf(stderr, LOGP "shaders: %u compiled (%.1f ms), %u from the cache (%.1f ms);"
                " %llu pipelines (%.1f ms)\n", s_sh_compiled, s_sh_compile_ms, s_sh_cached,
                s_sh_cached_ms, (unsigned long long)s_pipes_made, s_pipe_ms);
        fprintf(stderr, LOGP "draws: %llu by program, %llu textured, %llu with depth, %llu"
                " blend constant, %llu stretched 2D; vertex bytes %llu native, %llu expanded;"
                " textures: %llu with mips, %llu hashed again, %llu changed, %llu stage hits;"
                " targets: %llu grown, %llu self copies, %llu window copies; %llu depth clears,"
                " %llu partial; blits: %llu gpu, %llu guest, %llu read back\n",
                (unsigned long long)s_draws_prog, (unsigned long long)s_draws_tex,
                (unsigned long long)s_draws_z, (unsigned long long)s_draws_bconst,
                (unsigned long long)s_draws_stretch, (unsigned long long)s_vb_native,
                (unsigned long long)s_vb_expanded, (unsigned long long)s_tex_mip_uploads,
                (unsigned long long)s_tex_rehash, (unsigned long long)s_tex_changed,
                (unsigned long long)s_loop_hits, (unsigned long long)s_grows,
                (unsigned long long)s_self_copies, (unsigned long long)s_win_copies,
                (unsigned long long)s_zclears, (unsigned long long)s_partial_clears,
                (unsigned long long)s_blits_gpu, (unsigned long long)s_blits_guest,
                (unsigned long long)s_blit_writebacks);
    }
    if (s_presents % 300 == 0)
        pcache_save();
}

/* render.scale changed: targets and depth buffers are made again. */
static void scale_drop(void)
{
    RenderTarget keep;
    int i, had = s_drawn && s_drawn->tex && !is_zonly(s_drawn);
    if (had)
        keep = *s_drawn;
    for (i = 0; i < RT_MAX; i++)
        if (s_rt[i].tex)
            rt_release(&s_rt[i]);
    for (i = 0; i < ZONLY_MAX; i++)
        if (s_zonly[i].tex)
            rt_release(&s_zonly[i]);
    for (i = 0; i < DT_MAX; i++) {
        img_free(s_dt[i].tex);
        memset(&s_dt[i], 0, sizeof s_dt[i]);
    }
    s_cur = NULL;
    s_draw_n = 0;
    memset(s_stage_rt, 0, sizeof s_stage_rt);
    if (s_occ.ops) {
        nv2a_occ_settle(&s_occ);
        nv2a_occ_set_scale(&s_occ, nv2a_host_render_scale());
    }
    /* The one on screen comes back empty: a movie's frames are written by the
     * CPU, no draw would make their target again and the rest of it would be
     * black. The hash is the last frame's, so the next one is taken. */
    if (had && s_rt[0].tex == NULL) {
        RenderTarget *rt = &s_rt[0];
        *rt = keep;
        rt->tex = NULL;
        rt->pad = nv2a_host_pad(rt->w, rt->h);
        rt->n = nv2a_host_size(rt->w + 2u * rt->pad, rt->h, nv2a_host_render_scale(),
                               s_max_dim, &rt->hw, &rt->hh);
        if ((rt->tex = target_img(rt->hw, rt->hh, "render target", rt->n)) != NULL) {
            s_drawn = rt;
            /* The race's loading screen draws over the menu's last picture
             * in every buffer: this one too, or it flickers. */
            rt->full = launch_seed(rt);
        } else {
            memset(rt, 0, sizeof *rt);
        }
        s_rt_gen++;
    }
    fprintf(stderr, LOGP "render.scale=%u from this flip: targets dropped\n",
            nv2a_host_render_scale());
}

static void vk_on_flip(uint32_t surface_offset, uint32_t pitch)
{
    unsigned changed, cw = 0, ch = 0;
    (void)pitch;
    vk_flip(surface_offset);
    if (s_dev && !s_failed)
        gt_flip();
    changed = nv2a_host_opts_apply();
    if (!s_dev || s_failed)
        return;
    if (!nv2a_host_size_get(&cw, &ch))
        d3d11_host_client_size(&cw, &ch);
    changed |= nv2a_host_aspect_follow(cw, ch);
    changed |= nv2a_host_scale_follow(cw, ch);
    if (changed & NV2A_OPT_SCALE)
        scale_drop();
    if (changed & NV2A_OPT_FULLSCREEN)
        d3d11_host_fullscreen(nv2a_host_opts()->fullscreen, 0, 0, 0,
                              nv2a_host_window_w(640, 480, 1), 480);
}

/* ---- the 2D engine (nv2a_pb_d3d11.c has the rules) ------------------------- */

static void blit_tex_stale(uint32_t addr, uint32_t bytes)
{
    uint32_t n = tex_cache_n(), lo = addr & 0x07FFFFFFu, hi = lo + bytes, i;
    for (i = 0; i < n; i++) {
        TexEntry *c = &s_tc[i];
        uint32_t clo = c->offset & 0x07FFFFFFu;
        /* No extent is kept: the largest the entry could span, a 32-bit
         * texture with its mips, rehashes a few too many at worst. */
        uint64_t cb = c->pitch ? (uint64_t)c->pitch * c->height
                               : (uint64_t)c->width * c->height * 4u * (c->levels > 1 ? 2u : 1u);
        if (c->cube)
            cb *= 6u;
        if (c->live && clo < hi && lo < clo + cb)
            c->gen = nv2a_pb_gpu_state()->flips - 1u;
    }
    s_tc_gen++;   /* setup_pixel's stage memo goes through tex_bind again */
}


/* x, y, w x h guest pixels of rt into its guest surface. Waits for the GPU. */
static int blit_write_back(RenderTarget *rt, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
{
    static uint32_t *row;
    static uint32_t row_cap;
    uint32_t *px;
    uint32_t n = rt->n ? rt->n : 1, r;
    uint32_t bpp = nv2a_surf_color_bytes(rt->fmt);
    uint8_t *dst = (uint8_t *)xbox_GetMemoryOffset() + rt->addr;

    if (!rt->tex || !w || !h || x + w > rt->w || y + h > rt->h
            || !nv2a_surf_pack_row(rt->fmt, NULL, 0, NULL)
            || rt->pitch < rt->w * bpp || (rt->pad + rt->w) * n > rt->hw || rt->h * n > rt->hh)
        return 0;
    if (row_cap < w) {
        uint32_t *nr = (uint32_t *)realloc(row, (size_t)w * 4u);
        if (!nr)
            return 0;
        row = nr;
        row_cap = w;
    }
    px = img_read(rt->tex, (rt->pad + x) * n, y * n, w * n, h * n);
    if (!px)
        return 0;
    for (r = 0; r < h; r++) {
        const uint8_t *in = (const uint8_t *)px + (size_t)r * n * w * n * 4u;
        if (n > 1) {
            nv2a_downscale_box32(in, w * n * 4u, w, 1, n, (uint8_t *)row, w * 4u);
            in = (const uint8_t *)row;
        }
        nv2a_surf_pack_row(rt->fmt, in, w, dst + (size_t)(y + r) * rt->pitch + (size_t)x * bpp);
    }
    free(px);
    blit_tex_stale(rt->addr + y * rt->pitch, rt->pitch * h);
    if (alias_check_on())
        nv2a_rt_own_reset(&rt->own, (const uint8_t *)xbox_GetMemoryOffset(), rt->addr,
                          rt->pitch, rt->h, (uint32_t)s_presents);
    s_blit_writebacks++;
    return 1;
}


static void blit_retire(RenderTarget *rt, const char *why)
{
    if (rt_drop_if_stale(rt, why))
        return;
    if (rt->full)
        blit_write_back(rt, 0, 0, rt->w, rt->h);
    else if (rt->last_draw && s_blit_dropped++ < 20)
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target drawn in part, its pixels"
                " lost (%s): a 2D blit writes over it\n", rt->offset, rt->w, rt->h, why);
    if (s_retired++ < 20)
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target retired (%s): a 2D blit"
                " writes over it\n", rt->offset, rt->w, rt->h, why);
    rt_release(rt);
}


static int blit_gpu(const struct nv2a_pb_blit *b, RenderTarget *src)
{
    RenderTarget *dst = NULL, *free_rt = NULL, *lru = NULL;
    uint32_t box[6];
    int i, whole;

    /* The source rectangle names the target's pixels only at its pitch. The
     * destination may have another (a copy into a wider surface): the twin
     * takes the destination's pitch, so its guest span and any write-back
     * are the blit's. */
    if (b->operation != NV09F_OP_SRCCOPY || b->src_pitch != src->pitch
            || b->dst_pitch < src->w * b->bpp || b->bpp != nv2a_surf_color_bytes(src->fmt)
            || nv2a_rt_overlap(b->src, src->pitch * src->h, b->dst, b->dst_pitch * src->h)
            || !nv2a_2d_host_box(b, src->w, src->h, src->pad, src->n, src->hw, src->hh, box))
        return 0;
    whole = !b->in_x && !b->in_y && !b->out_x && !b->out_y && b->w == src->w && b->h == src->h;
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        if (rt->tex && !((rt->addr ^ b->dst) & 0x07FFFFFFu) && rt->w == src->w
                && rt->h == src->h && rt->hw == src->hw && rt->hh == src->hh
                && rt->pad == src->pad && rt->n == src->n && rt->pitch == b->dst_pitch
                && rt->fmt == src->fmt && !rt_drop_if_stale(rt, "blit")) {
            dst = rt;
            break;
        }
    }
    /* A partial copy lands in what the destination held: with no twin to
     * hold that, guest memory has it. */
    if (!dst && !whole)
        return 0;
    /* No two live targets share memory (surface()'s rule): what else lies
     * over the destination is written back, then retired. */
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        if (rt != dst && rt != src && rt->tex
                && nv2a_rt_overlap(rt->addr, rt->pitch * rt->h, b->dst, b->dst_pitch * src->h))
            blit_retire(rt, "overlap");
    }
    if (!dst) {
        for (i = 0; i < RT_MAX; i++) {
            RenderTarget *rt = &s_rt[i];
            if (!rt->tex && !free_rt)
                free_rt = rt;
            if (rt != src && (!lru || rt->last_use < lru->last_use))
                lru = rt;
        }
        if (!free_rt) {
            free_rt = lru;
            blit_retire(free_rt, "evict");
        }
        if (!(free_rt->tex = target_img(src->hw, src->hh, "blit copy", src->n)))
            return 0;
        s_rt_gen++;
        dst = free_rt;
        dst->offset = b->dst_offset;
        dst->addr = b->dst;
        dst->w = src->w;
        dst->h = src->h;
        dst->hw = src->hw;
        dst->hh = src->hh;
        dst->pad = src->pad;
        dst->n = src->n;
        dst->pitch = b->dst_pitch;
        dst->fmt = src->fmt;
        dst->full = src->full;   /* a whole copy: as covered as its source */
        fprintf(stderr, LOGP "surface 0x%08X: %ux%u render target (%ux%u host), the 2D"
                " blit copy of 0x%08X\n", dst->offset, dst->w, dst->h, dst->hw, dst->hh,
                src->offset);
    }
    img_copy(dst->tex, box[2], box[3], src->tex, box[0], box[1], box[4], box[5]);
    s_tick++;
    dst->last_use = s_tick;
    dst->last_draw = ++s_seq;
    dst->copy = 1;
    dst->copy_flip = (uint32_t)s_presents;
    /* Hor+: a whole copy holds the source's squeezed frame, as it holds its
     * pads (Metal's blit_gpu); a partial one lands in what the twin held,
     * which keeps its own. */
    if (whole)
        dst->squeeze = src->squeeze;
    /* Not marked drawn: the twin owns its guest bytes as of now, and a title
     * write after the blit, in this flip or later, makes it stale, so a
     * write-back never lands over that write (as Metal's rt_own_reset). */
    if (alias_check_on() && dst->pitch)
        nv2a_rt_own_reset(&dst->own, (const uint8_t *)xbox_GetMemoryOffset(), dst->addr,
                          dst->pitch, dst->h, (uint32_t)s_presents);
    return 1;
}


static void vk_on_blit(const struct nv2a_pb_blit *b)
{
    RenderTarget *src = NULL;
    uint64_t span = (uint64_t)(b->out_y + b->h) * b->dst_pitch;
    int i;

    if (!init()) {
        nv2a_pb_blit_guest(b);
        return;
    }
    for (i = 0; i < RT_MAX && !src; i++) {
        RenderTarget *rt = &s_rt[i];
        if (rt->tex && !((rt->addr ^ b->src) & 0x07FFFFFFu) && !rt_drop_if_stale(rt, "blit"))
            src = rt;
    }
    if (src && blit_gpu(b, src)) {
        s_blits_gpu++;
        return;
    }
    /* The rectangle the blit reads, not the whole target: the rest of a
     * target drawn in part is black, not the guest's. Read at another pitch,
     * the blit's bytes are not one rectangle of the target: the whole of a
     * full one, else nothing. */
    if (src && !(b->src_pitch == src->pitch
                     ? blit_write_back(src, b->in_x, b->in_y, b->w, b->h)
                     : src->full && blit_write_back(src, 0, 0, src->w, src->h)))
        src = NULL;   /* the guest bytes are all there is (the log says so) */
    for (i = 0; i < RT_MAX; i++) {
        RenderTarget *rt = &s_rt[i];
        if (rt->tex && rt != src
                && nv2a_rt_overlap(rt->addr, rt->pitch * rt->h, b->dst, (uint32_t)span))
            blit_retire(rt, "overlap");   /* a partial blit keeps the rest */
    }
    nv2a_pb_blit_guest(b);
    blit_tex_stale(b->dst, (uint32_t)span);
    s_blits_guest++;
    {
        static int said;
        if (!said++)
            fprintf(stderr, LOGP "2D blit 0x%08X -> 0x%08X %ux%u in guest memory%s\n",
                    b->src_offset, b->dst_offset, b->w, b->h,
                    src ? " (the source target written back)" : "");
    }
}


/* ---- registration ---------------------------------------------------------- */

/* The host's work bracket (d3d11_host.h) round every entry. */
#define WORK_VOID(name, params, args)                                         \
    static void name##_w params                                               \
    {                                                                         \
        d3d11_host_work_begin();                                              \
        name args;                                                            \
        d3d11_host_work_end();                                                \
    }
#define WORK_INT(name, params, args)                                          \
    static int name##_w params                                                \
    {                                                                         \
        int r;                                                                \
        d3d11_host_work_begin();                                              \
        r = name args;                                                        \
        d3d11_host_work_end();                                                \
        return r;                                                             \
    }
WORK_VOID(vk_on_clear, (uint32_t param), (param))
WORK_VOID(vk_on_zclear, (uint32_t param), (param))
WORK_VOID(vk_on_draw, (const struct nv2a_pb_draw *d), (d))
WORK_VOID(vk_on_flip, (uint32_t surface, uint32_t pitch), (surface, pitch))
WORK_VOID(vk_on_zpass, (int enable), (enable))
WORK_VOID(vk_on_zpass_clear, (void), ())
WORK_INT(vk_on_report, (uint32_t va), (va))
WORK_VOID(vk_on_poll, (void), ())
WORK_INT(vk_on_report_pending, (void), ())
WORK_INT(vk_merge_placed, (int program), (program))
WORK_VOID(vk_on_blit, (const struct nv2a_pb_blit *b), (b))
#undef WORK_VOID
#undef WORK_INT


static const struct nv2a_pb_backend s_vk_backend = {
    vk_on_clear_w,
    vk_on_zclear_w,
    vk_on_draw_w,
    vk_on_flip_w,
    vk_on_zpass_w,
    vk_on_zpass_clear_w,
    vk_on_report_w,
    vk_on_poll_w,
    0,                  /* writes_back */
    NULL,               /* sync_guest */
    1,                  /* merge_draws */
    vk_merge_placed_w,
    vk_on_blit_w,
    vk_on_report_pending_w,
};

/* RECOMP_PB_BACKEND=vulkan routes the executor here. A PC that cannot run
 * it goes on with the D3D11 backend, registered after this one. */
void nv2a_pb_vk_register_from_env(void)
{
    if (!pb_backend_is("vulkan"))
        return;
    if (!vk_dxc_load() || !device_up()) {
#if !defined(_WIN32)
        /* No other renderer in this build to fall back on. */
        fprintf(stderr, LOGP "not available here: this build cannot draw without it\n");
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Vulkan 1.3 is needed",
            "The game draws with Vulkan 1.3, and this computer's graphics driver or the"
            " libdxcompiler.so beside the game could not be used.", NULL);
        fflush(NULL);
        _exit(1);
#endif
        fprintf(stderr, LOGP "not available here: drawing with Direct3D 11 instead\n");
        recomp_env_set(RENV_PB_BACKEND, "d3d11");
        return;
    }
    nv2a_pb_set_backend(&s_vk_backend);
    g_xbox_launch_picture = launch_picture;
    nv2a_host_fps_able_set(1);
    fprintf(stderr, LOGP "RECOMP_PB_BACKEND=vulkan: executor draws through Vulkan\n");
}

#endif /* XBOXRECOMP_WIN_SDL3 || XBOXRECOMP_VK_POSIX */
