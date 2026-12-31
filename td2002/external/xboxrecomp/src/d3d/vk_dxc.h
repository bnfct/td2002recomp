/* vk_dxc.h - HLSL to SPIR-V for the Vulkan backend, through Microsoft's
 * DirectX Shader Compiler (dxcompiler.dll, loaded at run time). */
#ifndef VK_DXC_H
#define VK_DXC_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

/* The SPIR-V binding of each HLSL register (b, t, s), by stage. */
#define VK_DXC_VS_B 0
#define VK_DXC_PS_B 4
#define VK_DXC_PS_T 8
#define VK_DXC_PS_S 16

/* Finds a dxcompiler.dll that can write SPIR-V: beside the exe, then on the
 * search path. 0: none (logged). */
int vk_dxc_load(void);
/* What a cached module depends on beside its source: the DLL and the flags. */
const char *vk_dxc_id(void);
/* src (as the D3D11 backend compiles it) as a malloc'd SPIR-V module, NULL on
 * failure (logged). ps: a pixel shader, else a vertex shader. */
void *vk_dxc_compile(const char *what, const char *src, int ps, size_t *len);

#ifdef __cplusplus
}
#endif
#endif
