/* See td_hud.h. The renderer hands over each texture it is about to use by the
 * hash of its index plane; one that is listed in td_hud_data.h is drawn here,
 * in a worker, from the shapes in that table. */
#include "td_hud.h"

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { FILL, STROKE, ROAD };              /* ROAD: two colours, parted by the race's route */
enum { SOLID, LINEAR, ELLIPSE, BOX };     /* what a paint's position is measured along */

struct stop { float at; uint32_t argb; };
struct paint { uint8_t kind; float g[4]; uint16_t stop, stops; };
struct path { uint32_t at; uint16_t n; };
/* The paths' points times (sx, sy) plus (tx, ty), in texels of the picture.
 * atop: blended over what is there and only there; else it takes its place. */
struct op { uint8_t kind, atop, open; uint16_t paint, path, paths; float width, sx, sy, tx, ty; };
struct pic { uint16_t op, ops; uint32_t back; };
struct tex { uint64_t plane; uint16_t w, h, pic; int16_t x, y; uint16_t path, paths; int16_t on, off; };

#include "td_hud_data.h"

#define ROUTE 0xFEE0C61Eu
#define OTHER_ROAD 0xFE453D09u
#define SUB 16                            /* scan lines in a pixel; exact along a line */
#define BAND 32                           /* rows drawn at a time */

struct edge { float x, dx, y0, y1; int dir; };
struct cross { float x; int dir; };
struct draw {
    struct edge *e;
    int n, cap, bad;
    int w, h;
    float scale;
    float ox, oy;
};

static void edge(struct draw *d, float x0, float y0, float x1, float y1)
{
    struct edge *e;
    if (y0 == y1 || (y0 <= 0 && y1 <= 0) || (y0 >= (float)d->h && y1 >= (float)d->h)
            || (x0 >= (float)d->w && x1 >= (float)d->w))
        return;
    if (d->n == d->cap) {
        int cap = d->cap ? d->cap * 2 : 1024;
        if ((e = realloc(d->e, (size_t)cap * sizeof *e)) == NULL) { d->bad = 1; return; }
        d->e = e;
        d->cap = cap;
    }
    e = &d->e[d->n++];
    e->dir = y0 < y1 ? 1 : -1;
    e->dx = (x1 - x0) / (y1 - y0);
    e->y0 = y0 < y1 ? y0 : y1;
    e->y1 = y0 < y1 ? y1 : y0;
    e->x = y0 < y1 ? x0 : x1;
}

static void place(const struct draw *d, const struct op *o, const int16_t *p, float *x, float *y)
{
    *x = ((float)p[0] * HUD_UNIT * o->sx + o->tx - d->ox) * d->scale;
    *y = ((float)p[1] * HUD_UNIT * o->sy + o->ty - d->oy) * d->scale;
}

static void paths(struct draw *d, const struct op *o, unsigned first, unsigned count)
{
    unsigned i, k;
    for (i = first; i < first + count; i++) {
        const int16_t *p = k_pt + 2 * k_path[i].at;
        unsigned n = k_path[i].n;
        float x0, y0, x1, y1;
        place(d, o, p + 2 * (n - 1), &x0, &y0);
        for (k = 0; k < n; k++, x0 = x1, y0 = y1) {
            place(d, o, p + 2 * k, &x1, &y1);
            edge(d, x0, y0, x1, y1);
        }
    }
}

/* Each piece of the line is a box, each point a disc, all wound one way. */
static void strokes(struct draw *d, const struct op *o)
{
    float r = o->width * 0.5f * d->scale;
    unsigned i, k, j, m = r < 4 ? 16 : r < 24 ? 32 : 64;
    for (i = o->path; i < (unsigned)o->path + o->paths; i++) {
        const int16_t *p = k_pt + 2 * k_path[i].at;
        unsigned n = k_path[i].n;
        float x0, y0, x1, y1;
        place(d, o, p + 2 * (n - 1), &x0, &y0);
        for (k = 0; k < n; k++, x0 = x1, y0 = y1) {
            float dx, dy, l, a, b;
            place(d, o, p + 2 * k, &x1, &y1);
            if ((x0 > (float)d->w + r && x1 > (float)d->w + r)
                    || (y0 < -r && y1 < -r) || (y0 > (float)d->h + r && y1 > (float)d->h + r)
                    || (x0 < -r && x1 < -r))
                continue;             /* its whole shape is off the picture */
            dx = x1 - x0;
            dy = y1 - y0;
            l = sqrtf(dx * dx + dy * dy);
            if (l > 0 && !(o->open && !k)) {
                dx *= r / l;
                dy *= r / l;
                edge(d, x0 - dy, y0 + dx, x0 + dy, y0 - dx);
                edge(d, x0 + dy, y0 - dx, x1 + dy, y1 - dx);
                edge(d, x1 + dy, y1 - dx, x1 - dy, y1 + dx);
                edge(d, x1 - dy, y1 + dx, x0 - dy, y0 + dx);
            }
            if (o->open && (!k || k == n - 1))
                continue;             /* a line's ends are square */
            for (a = x1 + r, b = y1, j = 1; j <= m; j++) {
                float t = (float)j * 6.2831853f / (float)m, u = x1 + r * cosf(t), v = y1 + r * sinf(t);
                edge(d, a, b, u, v);
                a = u;
                b = v;
            }
        }
    }
}

static int by_top(const void *a, const void *b)
{
    float p = ((const struct edge *)a)->y0, q = ((const struct edge *)b)->y0;
    return p < q ? -1 : p > q;
}

static void span(float *row, int w, float a, float b)
{
    int i, j;
    if (a < 0) a = 0;
    if (b > (float)w) b = (float)w;
    if (b <= a) return;
    i = (int)a;
    j = (int)b;
    if (i == j) { row[i] += b - a; return; }
    row[i] += (float)(i + 1) - a;
    for (i++; i < j; i++) row[i] += 1;
    if (j < w) row[j] += b - (float)j;
}

/* The share of each pixel the edges enclose, rows y0 to y1. */
static void cover(struct draw *d, int y0, int y1, float *out, struct cross *c)
{
    int y, s, i, k, n, x;
    memset(out, 0, (size_t)(y1 - y0) * (size_t)d->w * sizeof *out);
    for (y = y0; y < y1; y++) {
        float *row = out + (size_t)(y - y0) * (size_t)d->w;
        int any = 0;
        for (s = 0; s < SUB; s++) {
            float at = (float)y + ((float)s + 0.5f) / SUB;
            int wind = 0;
            for (n = i = 0; i < d->n && d->e[i].y0 <= at; i++) {
                struct cross v;
                if (d->e[i].y1 <= at) continue;
                v.x = d->e[i].x + (at - d->e[i].y0) * d->e[i].dx;
                v.dir = d->e[i].dir;
                for (k = n++; k > 0 && c[k - 1].x > v.x; k--) c[k] = c[k - 1];
                c[k] = v;
            }
            for (i = 0; i < n; i++) {
                int was = wind;
                wind += c[i].dir;
                if (was) span(row, d->w, c[i - 1].x, c[i].x);
            }
            /* What closes past the right edge was left out. */
            if (wind) span(row, d->w, c[n - 1].x, (float)d->w);
            any |= n;
        }
        if (any)
            for (x = 0; x < d->w; x++) row[x] *= 1.0f / SUB;
    }
}

static void colour(const struct paint *p, float x, float y, float *c)
{
    const struct stop *s = k_stop + p->stop;
    const float *g = p->g;
    float t = 0, u, v;
    int i, k;
    if (p->kind == LINEAR) {
        u = g[2] - g[0];
        v = g[3] - g[1];
        t = ((x - g[0]) * u + (y - g[1]) * v) / (u * u + v * v);
    } else if (p->kind == ELLIPSE) {
        u = (x - g[0]) / g[2];
        v = (y - g[1]) / g[3];
        t = sqrtf(u * u + v * v);
    } else if (p->kind == BOX) {
        u = x < g[0] ? g[0] - x : x > g[2] ? x - g[2] : 0;
        v = y < g[1] ? g[1] - y : y > g[3] ? y - g[3] : 0;
        t = sqrtf(u * u + v * v);
    }
    for (i = 0; i < p->stops - 1 && t > s[i + 1].at; i++) {}
    u = i == p->stops - 1 || t <= s[i].at ? 0 : (t - s[i].at) / (s[i + 1].at - s[i].at);
    if (i == p->stops - 1) u = 0;
    for (k = 0; k < 4; k++) {
        float a = (float)(s[i].argb >> (24 - 8 * k) & 255), b = u > 0 ? (float)(s[i + 1].argb >> (24 - 8 * k) & 255) : a;
        c[k] = a + (b - a) * u;
    }
}

/* argb with alpha first, the rest times alpha. */
static void put(float *px, const float *c, float cov, int atop)
{
    float a = c[0] / 255.0f;
    int k;
    if (atop) {
        cov *= a;
        for (k = 1; k < 4; k++) px[k] += (c[k] * px[0] / 255.0f - px[k]) * cov;
        return;
    }
    px[0] += (c[0] - px[0]) * cov;
    for (k = 1; k < 4; k++) px[k] += (c[k] * a - px[k]) * cov;
}

static uint32_t pack(const float *c, uint32_t back)
{
    uint32_t v;
    int k;
    if (c[0] < 0.5f) return back;
    v = (uint32_t)(c[0] + 0.5f) << 24;
    for (k = 1; k < 4; k++) {
        float f = c[k] * 255.0f / c[0] + 0.5f;
        v |= (uint32_t)(f > 255 ? 255 : f) << (24 - 8 * k);
    }
    return v;
}

/* A see-through texel takes the colour of its neighbours: the picture is
 * filtered with the colour and the alpha apart. */
static void bleed(uint32_t *p, int w, int h)
{
    int x, y, a, b;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            uint32_t *v = p + (size_t)y * (size_t)w + x, n = 0, r = 0, g = 0, c = 0;
            if (*v >> 24) continue;
            for (b = y ? -1 : 0; b <= (y < h - 1); b++)
                for (a = x ? -1 : 0; a <= (x < w - 1); a++) {
                    uint32_t q = v[(ptrdiff_t)b * w + a], k = q >> 24;
                    n += k;
                    r += (q >> 16 & 255) * k;
                    g += (q >> 8 & 255) * k;
                    c += (q & 255) * k;
                }
            if (n) *v = r / n << 16 | g / n << 8 | c / n;
        }
}

/* The first of a plane's entries. */
static const struct tex *find(uint64_t plane)
{
    unsigned lo = 0, hi = sizeof k_tex / sizeof k_tex[0];
    while (lo < hi) {
        unsigned m = (lo + hi) / 2;
        if (k_tex[m].plane < plane) lo = m + 1; else hi = m;
    }
    return lo < sizeof k_tex / sizeof k_tex[0] && k_tex[lo].plane == plane ? &k_tex[lo] : NULL;
}

/* Races share the map's tiles and swap two colours of the palette. */
static const struct tex *find_with(uint64_t plane, const uint32_t *palette)
{
    const struct tex *t = find(plane), *end = k_tex + sizeof k_tex / sizeof k_tex[0];
    for (; t && t < end && t->plane == plane; t++)
        if ((t->on < 0 || palette[t->on] == ROUTE) && (t->off < 0 || palette[t->off] == OTHER_ROAD))
            return t;
    return NULL;
}

/* w * scale by h * scale texels. */
static int td_hud_draw(const struct tex *t, int scale, uint32_t *out)
{
    const struct pic *pic = &k_pic[t->pic];
    int W = t->w * scale, H = t->h * scale, i, x, y, b, ok = 1, most = 1;
    struct draw *d = calloc(pic->ops + 1u, sizeof *d);
    float *px = malloc((size_t)W * BAND * 4 * sizeof *px), *cov = malloc((size_t)W * BAND * sizeof *cov),
          *way = malloc((size_t)W * BAND * sizeof *way);
    struct cross *c = NULL;
    if (!d || !px || !cov || !way) ok = 0;
    for (i = 0; ok && i <= pic->ops; i++) {
        struct op whole = { .sx = 1, .sy = 1 };
        const struct op *o = i < pic->ops ? &k_op[pic->op + i] : &whole;
        d[i].w = W;
        d[i].h = H;
        d[i].scale = (float)scale;
        d[i].ox = t->x;
        d[i].oy = t->y;
        if (t->paths) {
            /* The game shows a map tile from the middle of its first texel to
             * the middle of its last: the roads would jump by a texel from
             * tile to tile. The whole tile goes into what is shown. */
            d[i].scale = (float)scale * 63 / 64;
            d[i].ox -= 0.5f * 64 / 63;
            d[i].oy -= 0.5f * 64 / 63;
        }
        if (i == pic->ops) paths(&d[i], o, t->path, t->paths);    /* the route */
        else if (o->kind == STROKE) strokes(&d[i], o);
        else paths(&d[i], o, o->path, o->paths);
        qsort(d[i].e, (size_t)d[i].n, sizeof *d[i].e, by_top);
        if (d[i].n > most) most = d[i].n;
        if (d[i].bad) ok = 0;
    }
    if (ok && (c = malloc((size_t)most * sizeof *c)) == NULL) ok = 0;
    for (b = 0; ok && b < H; b += BAND) {
        int e = b + BAND < H ? b + BAND : H;
        memset(px, 0, (size_t)W * BAND * 4 * sizeof *px);
        for (i = 0; i < pic->ops; i++) {
            const struct op *o = &k_op[pic->op + i];
            const struct paint *p = &k_paint[o->paint];
            float c0[4], c1[4], cc[4], top = 1e9f, end = -1e9f;
            int k;
            for (k = 0; k < d[i].n; k++) {
                if (d[i].e[k].y0 < top) top = d[i].e[k].y0;
                if (d[i].e[k].y1 > end) end = d[i].e[k].y1;
            }
            if (top >= (float)e || end <= (float)b) continue;
            cover(&d[i], b, e, cov, c);
            if (o->kind == ROAD) cover(&d[pic->ops], b, e, way, c);
            colour(p, 0, 0, c0);
            if (o->kind == ROAD) colour(p + 1, 0, 0, c1);
            for (y = b; y < e; y++)
                for (x = 0; x < W; x++) {
                    size_t q = (size_t)(y - b) * (size_t)W + (size_t)x;
                    if (cov[q] < 1.0f / 512) continue;
                    if (cov[q] > 1) cov[q] = 1;
                    if (o->kind == ROAD) {
                        for (k = 0; k < 4; k++) cc[k] = c0[k] + (c1[k] - c0[k]) * way[q];
                        put(px + 4 * q, cc, cov[q], o->atop);
                    } else {
                        if (p->kind != SOLID)
                            colour(p, ((float)x + 0.5f) / (float)scale + t->x, ((float)y + 0.5f) / (float)scale + t->y, c0);
                        put(px + 4 * q, c0, cov[q], o->atop);
                    }
                }
        }
        for (i = 0; i < (e - b) * W; i++) out[(size_t)b * (size_t)W + (size_t)i] = pack(px + 4 * i, pic->back);
    }
    for (i = 0; d && i <= pic->ops; i++) free(d[i].e);
    free(d); free(px); free(cov); free(way); free(c);
    if (ok) bleed(out, W, H);
    return ok;
}

#ifdef TD_HUD_TOOL
/* td_hud <n> <scale> <file>: texture n of the table, for make_hud.py. */
#include <stdio.h>
#include <time.h>
int main(int argc, char **argv)
{
    int i;
    for (i = 1; i + 2 < argc; i += 3) {
        const struct tex *t = &k_tex[atoi(argv[i])];
        int s = atoi(argv[i + 1]);
        size_t n = (size_t)(t->w * s) * (size_t)(t->h * s);
        uint32_t *out = malloc(n * 4);
        FILE *f = fopen(argv[i + 2], "wb");
        clock_t c = clock();
        if (!find(t->plane) || !td_hud_draw(t, s, out)) return 1;
        printf("%s %dx%d %ld ms\n", argv[i], t->w * s, t->h * s, (long)(clock() - c) * 1000 / CLOCKS_PER_SEC);
        fwrite(out, 4, n, f);
        fclose(f);
        free(out);
    }
    return 0;
}
#else
#include "nv2a_backend_common.h"
#include "nv2a_tex_redraw.h"

static int wants(uint64_t plane, int w, int h)
{
    const struct tex *t = find(plane);
    /* The map comes closest to the eye. */
    return t && t->w == w && t->h == h ? w == 64 ? 8 : 4 : 0;
}

static int paint(uint64_t plane, const uint32_t *palette, int scale, uint32_t *out)
{
    const struct tex *t = find_with(plane, palette);
    return t && td_hud_draw(t, scale, out);
}

void td_hud_init(void)
{
    nv2a_tex_redraw_painter(wants, paint);
}
#endif
