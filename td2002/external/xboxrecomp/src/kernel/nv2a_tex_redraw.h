/* Low resolution, hand-pixelled textures drawn again at a multiple of their
 * size, from the game's own texels while it runs: nothing is shipped or
 * written to disk. The host names the textures by their index planes. */
#ifndef NV2A_TEX_REDRAW_H
#define NV2A_TEX_REDRAW_H

#include <stdint.h>

#define NV2A_TEX_REDRAW_SCALE  4
#define NV2A_TEX_REDRAW_LEVELS 4

/* px: w * h A8R8G8B8 texels; out: (w * scale) * (h * scale) of them.
 * Returns 0 when memory ran out, with out untouched. */
int nv2a_tex_redraw(const uint32_t *px, int w, int h, int scale, uint32_t *out);

/* The index planes (nv2a_stage_plane_hash) to redraw, sorted; kept, not copied. */
void nv2a_tex_redraw_planes(const uint64_t *sorted, unsigned n);
unsigned nv2a_tex_redraw_planes_n(void);
int nv2a_tex_redraw_wants(uint64_t plane);

/* A host that has a better original of some textures: returns its texels
 * (malloc), under the 256 colours bound, or NULL. Called in a worker. Those
 * are drawn at `scale` times the guest's size (a multiple of the original's). */
typedef uint32_t *(*nv2a_tex_redraw_source_fn)(uint64_t plane, const uint32_t *palette, int *w, int *h);
void nv2a_tex_redraw_source(nv2a_tex_redraw_source_fn fn, int scale);

/* A host that draws some textures itself, whatever the settings say about the
 * others. wants: how many times the guest's size, 0 for one that is not its
 * own. paint: that many texels under the 256 colours bound, in a worker; 0
 * leaves the guest's. */
typedef int (*nv2a_tex_redraw_wants_fn)(uint64_t plane, int w, int h);
typedef int (*nv2a_tex_redraw_paint_fn)(uint64_t plane, const uint32_t *palette, int scale, uint32_t *out);
void nv2a_tex_redraw_painter(nv2a_tex_redraw_wants_fn wants, nv2a_tex_redraw_paint_fn paint);
int nv2a_tex_redraw_paints(uint64_t plane, int w, int h);
int nv2a_tex_redraw_has_painter(void);

/* By the texture's full hash, from the renderer's thread. _get returns the
 * levels one after another, or NULL until a worker has drawn them; the
 * pointer is good until the next _submit; *scale is its size over the
 * guest's. _submit copies px and the palette, and returns 0
 * when there will be no result. _drawn counts finished textures. */
const uint32_t *nv2a_tex_redraw_get(uint64_t hash, int *scale);
int nv2a_tex_redraw_submit(uint64_t hash, uint64_t plane, const uint32_t *palette,
                           const uint32_t *px, int w, int h);
int nv2a_tex_redraw_ready(uint64_t hash);
unsigned nv2a_tex_redraw_drawn(void);

#endif
