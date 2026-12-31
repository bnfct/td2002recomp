/* Redraws a low resolution, hand-pixelled texture at a multiple of its size.
 *
 * Pixels whose colours differ are parted by contours that run on the pixel
 * grid. Each contour is traced, its stairs are replaced by the line or curve
 * they stand for (never more than half a pixel away), and every source pixel
 * is then drawn as the small polygon its moved borders enclose. Inside a
 * shape colours blend smoothly; across a contour they never mix. */
#include "nv2a_tex_redraw.h"

#include <math.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <pthread.h>
#include <unistd.h>
#endif

enum { AA = 4 };

typedef struct { float x, y; } pt;

typedef struct {
    int w, h, scale;
    const uint32_t *px;
    uint8_t *on;            /* contour on an edge: 2 * (y * (w + 1) + x) + d */
    pt *mid;                /* the edge's middle after smoothing */
    pt *corner;             /* two per grid corner; the second for a split one */
    uint8_t *kind;          /* per grid corner, CK_* */
    int32_t *link;          /* two per edge: the next edge at each end, or -1 */
    uint8_t *seen;
    float *busy;            /* per pixel: 0 drawn by its contours, 1 by the soft way */
    float *flow;            /* three per pixel: the direction its detail runs in */
} redraw;

enum { CK_PLAIN, CK_PASS, CK_PIN, CK_JOIN_TL_BR, CK_JOIN_TR_BL, CK_TEE };
/* d 0: horizontal edge, above pixel (x, y); d 1: vertical, left of it */
#define EDGE(r, x, y, d) (2 * ((y) * ((r)->w + 1) + (x)) + (d))
#define CORNER(r, x, y) ((y) * ((r)->w + 1) + (x))

static int iabs(int v) { return v < 0 ? -v : v; }
static int ch(uint32_t c, int s) { return (int)(c >> s & 255); }

static int contrast(uint32_t a, uint32_t b)
{
    int r = iabs(ch(a, 16) - ch(b, 16)), g = iabs(ch(a, 8) - ch(b, 8)), l = iabs(ch(a, 0) - ch(b, 0));
    int m = r > g ? r : g, al = iabs(ch(a, 24) - ch(b, 24)) / 4;
    if (l > m) m = l;
    return m > al ? m : al;
}

/* What still counts as shading: more in the light, where a step shows less. */
static int slack(uint32_t a, uint32_t b)
{
    int m = 0, s;
    for (s = 0; s < 24; s += 8) {
        if (ch(a, s) > m) m = ch(a, s);
        if (ch(b, s) > m) m = ch(b, s);
    }
    return 7 + m / 24;
}

static int alike(uint32_t a, uint32_t b) { return a == b || contrast(a, b) <= slack(a, b); }

static uint32_t at(const redraw *r, int x, int y)
{
    x = x < 0 ? 0 : x >= r->w ? r->w - 1 : x;
    y = y < 0 ? 0 : y >= r->h ? r->h - 1 : y;
    return r->px[y * r->w + x];
}

static pt grid_mid(const redraw *r, int e)
{
    int c = e >> 1, x = c % (r->w + 1), y = c / (r->w + 1);
    pt p = { (float)x, (float)y };
    if (e & 1) p.y += .5f; else p.x += .5f;
    return p;
}

/* At a grid corner where two diagonal pairs cross, the pair that is rarer
 * around it is the line and stays joined; the common one is the ground. */
static int rarer(redraw *r, int x, int y, uint32_t a, uint32_t b)
{
    int i, j, na = 0, nb = 0;
    for (j = y - 4; j < y + 4; j++)
        for (i = x - 4; i < x + 4; i++) {
            uint32_t c = at(r, i, j);
            na += alike(c, a);
            nb += alike(c, b);
        }
    if (4 * iabs(na - nb) < na + nb && x < r->w && y < r->h) r->busy[y * r->w + x] = 1.f;
    return na <= nb;
}

static void tie(redraw *r, int a, int enda, int b, int endb)
{
    r->link[2 * a + enda] = b;
    r->link[2 * b + endb] = a;
}

static void corners(redraw *r)
{
    int x, y, k;
    for (y = 0; y <= r->h; y++)
        for (x = 0; x <= r->w; x++) {
            /* up, down, left, right, and which end of that edge is here */
            int e[4] = { y > 0 ? EDGE(r, x, y - 1, 1) : -1, y < r->h ? EDGE(r, x, y, 1) : -1,
                         x > 0 ? EDGE(r, x - 1, y, 0) : -1, x < r->w ? EDGE(r, x, y, 0) : -1 };
            static const int end[4] = { 1, 0, 1, 0 };
            int c = CORNER(r, x, y), n = 0, a[4];
            for (k = 0; k < 4; k++)
                if (e[k] >= 0 && r->on[e[k]]) a[n++] = k;
            r->corner[2 * c].x = r->corner[2 * c + 1].x = (float)x;
            r->corner[2 * c].y = r->corner[2 * c + 1].y = (float)y;
            r->kind[c] = n ? CK_PIN : CK_PLAIN;
            if (n == 2) {
                r->kind[c] = CK_PASS;
                tie(r, e[a[0]], end[a[0]], e[a[1]], end[a[1]]);
            } else if (n == 3) {
                uint32_t tl = at(r, x - 1, y - 1), tr = at(r, x, y - 1), bl = at(r, x - 1, y), br = at(r, x, y);
                int s[4] = { contrast(tl, tr), contrast(bl, br), contrast(tl, bl), contrast(tr, br) }, low = 0;
                for (k = 1; k < 3; k++)
                    if (s[a[k]] < s[a[low]]) low = k;
                r->kind[c] = CK_TEE;
                tie(r, e[a[(low + 1) % 3]], end[a[(low + 1) % 3]], e[a[(low + 2) % 3]], end[a[(low + 2) % 3]]);
            } else if (n == 4) {
                uint32_t tl = at(r, x - 1, y - 1), tr = at(r, x, y - 1), bl = at(r, x - 1, y), br = at(r, x, y);
                int p = alike(tl, br), q = alike(tr, bl);
                if (p && q) { p = rarer(r, x, y, tl, tr); q = !p; }
                if (p) {
                    r->kind[c] = CK_JOIN_TL_BR;
                    tie(r, e[0], 1, e[3], 0);           /* round the top right pixel */
                    tie(r, e[2], 1, e[1], 0);           /* round the bottom left one */
                } else if (q) {
                    r->kind[c] = CK_JOIN_TR_BL;
                    tie(r, e[0], 1, e[2], 1);
                    tie(r, e[3], 0, e[1], 0);
                }
            }
        }
}

/* The one pixel step at end s of run k and the way it goes, or 0. */
static int step(const pt *o, const uint8_t *dir, const int *run, int nr, int closed, int k, int s)
{
    int k1 = s ? k + 1 : k - 1, k2 = s ? k + 2 : k - 2;
    float d;
    if (closed) { k1 = (k1 + nr) % nr; k2 = (k2 + nr) % nr; }
    if (k1 < 0 || k2 < 0 || k1 >= nr || k2 >= nr || run[k1 + 1] - run[k1] != 1) return 0;
    d = dir[run[k]] ? o[run[k2]].x - o[run[k]].x : o[run[k2]].y - o[run[k]].y;
    if (!s) d = -d;
    return d > 0.f ? 1 : d < 0.f ? -1 : 0;
}

/* Which way run k goes along its axis, 0 for a single edge. */
static int heading(const pt *o, const uint8_t *dir, const int *run, int k)
{
    int a = run[k], b = run[k + 1] - 1;
    if (a == b) return 0;
    return (dir[a] ? o[b].y > o[a].y : o[b].x > o[a].x) ? 1 : -1;
}

/* One contour: o[] are its edges' middles on the grid, p[] the result. */
static void smooth(const pt *o, const uint8_t *dir, int n, int closed, pt *p, pt *t, int *run)
{
    int i, k, nr = 0, na = 0, pass;
    float *ax = (float *)t;                              /* anchors: index along the contour */
    if (n < 2) { if (n) p[0] = o[0]; return; }
    for (i = 0; i < n; i++)
        if (!i || dir[i] != dir[i - 1] || (o[i].x != o[i - 1].x && o[i].y != o[i - 1].y)) run[nr++] = i;
    run[nr] = n;
    /* The middle of a step's tread lies on the line the stairs stand for; a
     * tread much longer than its neighbour is straight up to near its end. */
    if (!closed) ax[na++] = -.5f;
    for (k = 0; k < nr; k++) {
        float a = (float)run[k] - .5f, len = (float)(run[k + 1] - run[k]), d[2];
        int s;
        if (len == 1.f) { ax[na++] = a + .5f; continue; }
        for (s = 0; s < 2; s++) {
            int s1 = s ? k + 1 : k - 1, s2 = s ? k + 2 : k - 2;
            float m = 1.f;
            if (closed) { s1 = (s1 + nr) % nr; s2 = (s2 + nr) % nr; }
            if (s1 < 0 || s1 >= nr) { d[s] = 0.f; continue; }
            if (run[s1 + 1] - run[s1] == 1 && s2 >= 0 && s2 < nr) {
                m = (float)(run[s2 + 1] - run[s2]);
                /* back the way it came: the end of a thin line, not a step */
                if (heading(o, dir, run, k) * heading(o, dir, run, s2) < 0) m = 1.f;
                /* one step alone is a step, not a slope */
                if (m > 8.f && len > 8.f) {
                    int here = step(o, dir, run, nr, closed, k, s);
                    if (step(o, dir, run, nr, closed, k, !s) != here && step(o, dir, run, nr, closed, s2, s) != here) m = 6.f;
                }
            }
            m *= .5f;
            d[s] = m < len * .5f ? m : len * .5f;
        }
        if (d[0] + d[1] >= len - .01f) ax[na++] = a + len * .5f;
        else {
            if (d[0] > 0.f || closed) ax[na++] = a + d[0];
            if (d[1] > 0.f || closed) ax[na++] = a + len - d[1];
        }
    }
    if (!closed) ax[na++] = (float)n - .5f;
    /* o[] at a fractional index: a point on the grid contour */
    #define ON(v, out) do { float f_ = (v); int i_ = (int)floorf(f_); float u_ = f_ - (float)i_; pt a_, b_; \
        if (closed) { a_ = o[((i_ % n) + n) % n]; b_ = o[(((i_ + 1) % n) + n) % n]; } \
        else if (i_ < 0) { a_.x = 2 * o[0].x - o[1].x; a_.y = 2 * o[0].y - o[1].y; b_ = o[0]; \
            if (dir[0] != dir[1]) { a_ = o[0]; if (dir[0]) a_.y += o[1].y > o[0].y ? -1.f : 1.f; else a_.x += o[1].x > o[0].x ? -1.f : 1.f; } } \
        else if (i_ >= n - 1) { a_ = o[n - 1]; b_.x = 2 * o[n - 1].x - o[n - 2].x; b_.y = 2 * o[n - 1].y - o[n - 2].y; \
            if (dir[n - 1] != dir[n - 2]) { b_ = a_; if (dir[n - 1]) b_.y += o[n - 2].y > a_.y ? -1.f : 1.f; else b_.x += o[n - 2].x > a_.x ? -1.f : 1.f; } } \
        else { a_ = o[i_]; b_ = o[i_ + 1]; } \
        (out).x = a_.x + (b_.x - a_.x) * u_; (out).y = a_.y + (b_.y - a_.y) * u_; } while (0)
    for (i = 0, k = 0; i < n; i++) {
        float v = (float)i, a, b, u;
        pt A, B;
        while (k < na && ax[k] <= v) k++;
        if (k == 0) { a = closed ? ax[na - 1] - (float)n : ax[0]; b = ax[0]; }
        else if (k == na) { a = ax[na - 1]; b = closed ? ax[0] + (float)n : ax[na - 1]; }
        else { a = ax[k - 1]; b = ax[k]; }
        ON(a, A);
        ON(b, B);
        u = b > a ? (v - a) / (b - a) : 0.f;
        p[i].x = A.x + (B.x - A.x) * u;
        p[i].y = A.y + (B.y - A.y) * u;
    }
    /* Round the joints between the straight pieces, shrinking nothing. */
    {
        pt first, last;
        ON(-.5f, first);
        ON((float)n - .5f, last);
        for (pass = 0; pass < 200; pass++) {
            float f = pass & 1 ? -.52f : .5f;
            for (i = 0; i < n; i++) {
                pt a = i ? p[i - 1] : closed ? p[n - 1] : first, b = i + 1 < n ? p[i + 1] : closed ? p[0] : last;
                t[i].x = p[i].x + f * ((a.x + b.x) * .5f - p[i].x);
                t[i].y = p[i].y + f * ((a.y + b.y) * .5f - p[i].y);
            }
            for (i = 0; i < n; i++) {
                float dx = t[i].x - o[i].x, dy = t[i].y - o[i].y;
                dx = dx > .5f ? .5f : dx < -.5f ? -.5f : dx;
                dy = dy > .5f ? .5f : dy < -.5f ? -.5f : dy;
                p[i].x = o[i].x + dx;
                p[i].y = o[i].y + dy;
            }
        }
    }
    #undef ON
}

static int other_end(const redraw *r, int e, int from) { return r->link[2 * e] == from ? 1 : 0; }

static int straight(const redraw *r, int e, int end, int want)
{
    int n = 1, d = e & 1;
    while (n < want) {
        int f = r->link[2 * e + end];
        if (f < 0 || (f & 1) != d) break;
        end = other_end(r, f, e);
        e = f;
        n++;
    }
    return n;
}

/* A right angle between two sides is meant as one; stairs have a side of one pixel. */
static void sharp_corners(redraw *r)
{
    int e, end, cut = 0, n = 2 * (r->w + 1) * (r->h + 1);
    int *list = malloc(sizeof *list * 2 * (size_t)n);
    if (!list) return;
    for (e = 0; e < n; e++)
        for (end = 0; end < 2 && r->on[e]; end++) {
            int f = r->link[2 * e + end], fe, a, b;
            if (f <= e || (f & 1) == (e & 1)) continue;
            fe = r->link[2 * f] == e ? 0 : 1;
            a = straight(r, e, !end, 3);
            b = straight(r, f, !fe, 3);
            if (a >= 2 && b >= 2 && a + b >= 5) {
                list[cut++] = 2 * e + end;
                list[cut++] = 2 * f + fe;
            }
        }
    while (cut) r->link[list[--cut]] = -1;
    free(list);
}

static int contours(redraw *r)
{
    int n = 2 * (r->w + 1) * (r->h + 1), e, turn;
    int *id = malloc(sizeof *id * (size_t)n), *run = malloc(sizeof *run * ((size_t)n + 1));
    pt *o = malloc(sizeof *o * (size_t)n), *p = malloc(sizeof *p * (size_t)n), *t = malloc(sizeof *t * ((size_t)n + 4));
    uint8_t *dir = malloc((size_t)n);
    int ok = id && run && o && p && t && dir;
    for (turn = 0; ok && turn < 2; turn++)               /* open contours first, then rings */
        for (e = 0; e < n; e++) {
            int m = 0, c = e, end, i, closed = 0;
            if (!r->on[e] || r->seen[e]) continue;
            if (!turn && r->link[2 * e] >= 0 && r->link[2 * e + 1] >= 0) continue;
            end = r->link[2 * e] >= 0 ? 0 : 1;
            for (;;) {
                int f;
                r->seen[c] = 1;
                id[m++] = c;
                f = r->link[2 * c + end];
                if (f < 0) break;
                if (r->seen[f]) { closed = f == e && m > 2; break; }
                end = other_end(r, f, c);
                c = f;
            }
            if (closed) {                                /* start a ring at a turn */
                int s = 0;
                while (s < m && (id[s] & 1) == (id[(s + m - 1) % m] & 1)) s++;
                for (i = 0; i < m; i++) run[i] = id[(i + s) % m];
                memcpy(id, run, sizeof *id * (size_t)m);
            }
            for (i = 0; i < m; i++) { o[i] = grid_mid(r, id[i]); dir[i] = (uint8_t)(id[i] & 1); }
            smooth(o, dir, m, closed, p, t, run);
            for (i = 0; i < m; i++) r->mid[id[i]] = p[i];
        }
    free(id); free(run); free(o); free(p); free(t); free(dir);
    return ok;
}

static void place_corners(redraw *r)
{
    int x, y;
    for (y = 0; y <= r->h; y++)
        for (x = 0; x <= r->w; x++) {
            int c = CORNER(r, x, y), k, got = 0;
            int e[4] = { y > 0 ? EDGE(r, x, y - 1, 1) : -1, x < r->w ? EDGE(r, x, y, 0) : -1,
                         y < r->h ? EDGE(r, x, y, 1) : -1, x > 0 ? EDGE(r, x - 1, y, 0) : -1 };
            static const int end[4] = { 1, 0, 0, 1 };
            if (r->kind[c] == CK_PLAIN || r->kind[c] == CK_PIN) continue;
            for (k = 0; k < 4; k++) {
                int f;
                if (e[k] < 0 || !r->on[e[k]]) continue;
                f = r->link[2 * e[k] + end[k]];
                if (f < 0 || got >= 2) continue;
                if (r->kind[c] != CK_JOIN_TL_BR && r->kind[c] != CK_JOIN_TR_BL) {
                    r->corner[2 * c].x = r->corner[2 * c + 1].x = (r->mid[e[k]].x + r->mid[f].x) * .5f;
                    r->corner[2 * c].y = r->corner[2 * c + 1].y = (r->mid[e[k]].y + r->mid[f].y) * .5f;
                    break;
                }
                /* split: [0] is the point by the upper edge, [1] by the lower */
                if (k == 0 || k == 2) {
                    r->corner[2 * c + (k == 2)].x = (r->mid[e[k]].x + r->mid[f].x) * .5f;
                    r->corner[2 * c + (k == 2)].y = (r->mid[e[k]].y + r->mid[f].y) * .5f;
                }
            }
        }
}

/* The polygon of pixel (x, y), clockwise; 0 when it is still its square. */
static int cell(const redraw *r, int x, int y, pt *q)
{
    int n = 0, moved = 0, k;
    static const int cx[4] = { 0, 1, 1, 0 }, cy[4] = { 0, 0, 1, 1 };
    for (k = 0; k < 4; k++) {
        int c = CORNER(r, x + cx[k], y + cy[k]), e = k == 0 ? EDGE(r, x, y, 0) : k == 1 ? EDGE(r, x + 1, y, 1) : k == 2 ? EDGE(r, x, y + 1, 0) : EDGE(r, x, y, 1);
        const pt *v = r->corner + 2 * c;
        int kd = r->kind[c];
        /* k: 0 this corner is the pixel's top left, so the pixel is its bottom right */
        if (kd == CK_JOIN_TL_BR) {                       /* [0] top right side, [1] bottom left side */
            if (k == 0) { q[n++] = v[1]; q[n++] = v[0]; }
            else if (k == 2) { q[n++] = v[0]; q[n++] = v[1]; }
            else q[n++] = k == 3 ? v[0] : v[1];
        } else if (kd == CK_JOIN_TR_BL) {                /* [0] top left side, [1] bottom right side */
            if (k == 1) { q[n++] = v[0]; q[n++] = v[1]; }
            else if (k == 3) { q[n++] = v[1]; q[n++] = v[0]; }
            else q[n++] = k == 2 ? v[0] : v[1];
        } else q[n++] = v[0];
        moved |= kd != CK_PLAIN;
        if (r->on[e]) { q[n++] = r->mid[e]; moved = 1; }
    }
    return moved ? n : 0;
}

/* Which of the 5x5 pixels round (x, y) belong to the same shading. */
static uint32_t together(const redraw *r, int x, int y)
{
    int stack[25], n = 0;
    uint32_t mask = 1u << 12, own = at(r, x, y);
    stack[n++] = 12;
    while (n) {
        int s = stack[--n], sx = s % 5 - 2, sy = s / 5 - 2, dx, dy;
        for (dy = -1; dy <= 1; dy++)
            for (dx = -1; dx <= 1; dx++) {
                int tx = sx + dx, ty = sy + dy, b = (ty + 2) * 5 + tx + 2, X = x + sx, Y = y + sy, joined;
                if ((!dx && !dy) || tx < -2 || tx > 2 || ty < -2 || ty > 2 || (mask >> b & 1)) continue;
                if (X + dx < 0 || Y + dy < 0 || X + dx >= r->w || Y + dy >= r->h) continue;
                if (dx && dy) {
                    int kd = r->kind[CORNER(r, X + (dx > 0), Y + (dy > 0))];
                    joined = kd == (dx == dy ? CK_JOIN_TL_BR : CK_JOIN_TR_BL);
                } else if (dx) joined = !r->on[EDGE(r, X + (dx > 0), Y, 1)];
                else joined = !r->on[EDGE(r, X, Y + (dy > 0), 0)];
                if (!joined || contrast(own, at(r, X + dx, Y + dy)) > 3 * slack(own, own)) continue;
                mask |= 1u << b;
                stack[n++] = b;
            }
    }
    return mask;
}

static void shade(const redraw *r, int x, int y, uint32_t mask, float sx, float sy, float *out)
{
    int cx = (int)floorf(sx), cy = (int)floorf(sy), i, j, s;
    float fx = sx - (float)cx - .5f, fy = sy - (float)cy - .5f, sum = 0.f, c[4] = { 0, 0, 0, 0 };
    float wx[3] = { .5f * (.5f - fx) * (.5f - fx), .75f - fx * fx, .5f * (.5f + fx) * (.5f + fx) };
    float wy[3] = { .5f * (.5f - fy) * (.5f - fy), .75f - fy * fy, .5f * (.5f + fy) * (.5f + fy) };
    for (j = -1; j <= 1; j++)
        for (i = -1; i <= 1; i++) {
            int dx = cx + i - x, dy = cy + j - y;
            float w;
            uint32_t v;
            if (dx < -2 || dx > 2 || dy < -2 || dy > 2 || !(mask >> ((dy + 2) * 5 + dx + 2) & 1)) continue;
            w = wx[i + 1] * wy[j + 1];
            v = at(r, x + dx, y + dy);
            for (s = 0; s < 4; s++) c[s] += w * (float)ch(v, 8 * s);
            sum += w;
        }
    if (sum < 1e-4f) {
        uint32_t v = at(r, x, y);
        for (s = 0; s < 4; s++) out[s] = (float)ch(v, 8 * s);
    } else for (s = 0; s < 4; s++) out[s] = c[s] / sum;
}

/* Detail finer than a contour can stand for: specks, meshes, lettering that
 * was softened when it was drawn. Contours would harden each of its pixels. */
static int root(int *up, int i)
{
    while (up[i] != i) i = up[i] = up[up[i]];
    return i;
}

/* Edges in straight runs of six or more: strips and borders, never busy. */
static uint8_t *long_runs(const redraw *r)
{
    int d, a, b, na, nb;
    uint8_t *l = calloc(2 * (size_t)(r->w + 1) * (size_t)(r->h + 1), 1);
    for (d = 0; l && d < 2; d++) {
        na = d ? r->w : r->h;
        nb = d ? r->h : r->w;
        for (a = 0; a <= na; a++) {
            int from = 0;
            for (b = 0; b <= nb; b++) {
                #define E(q) (d ? EDGE(r, a, q, 1) : EDGE(r, q, a, 0))
                if (b < nb && r->on[E(b)]) continue;
                if (b - from >= 6) for (; from < b; from++) l[E(from)] = 1;
                from = b + 1;
                #undef E
            }
        }
    }
    return l;
}

static int find_busy(redraw *r)
{
    int w = r->w, h = r->h, n = w * h, x, y, i, j;
    int *up = malloc(sizeof *up * (size_t)n), *size = calloc((size_t)n, sizeof *size);
    float *f = calloc((size_t)n, sizeof *f);
    int *box = malloc(sizeof *box * 4 * (size_t)n);      /* each area's left, right, top, bottom */
    uint8_t *lng = long_runs(r);
    if (!up || !size || !f || !lng || !box) { free(up); free(size); free(f); free(lng); free(box); return 0; }
    for (i = 0; i < n; i++) up[i] = i;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            i = y * w + x;
            if (x && !r->on[EDGE(r, x, y, 1)]) up[root(up, i)] = root(up, i - 1);
            if (y && !r->on[EDGE(r, x, y, 0)]) up[root(up, i)] = root(up, i - w);
            if (x && y) {
                int kd = r->kind[CORNER(r, x, y)];
                if (kd == CK_JOIN_TL_BR) up[root(up, i)] = root(up, i - w - 1);
                if (kd == CK_JOIN_TR_BL) up[root(up, i - 1)] = root(up, i - w);
            }
        }
    for (i = 0; i < n; i++) { box[4 * i] = w; box[4 * i + 1] = -1; box[4 * i + 2] = h; box[4 * i + 3] = -1; }
    for (i = 0; i < n; i++) {
        int *b = box + 4 * root(up, i);
        size[root(up, i)]++;
        x = i % w; y = i / w;
        if (x < b[0]) b[0] = x;
        if (x > b[1]) b[1] = x;
        if (y < b[2]) b[2] = y;
        if (y > b[3]) b[3] = y;
    }
    for (i = 0; i < n; i++) {                            /* a small upright rectangle is a shape, no speck */
        int *b = box + 4 * i, W = b[1] - b[0] + 1, H = b[3] - b[2] + 1;
        if (up[i] == i && W >= 2 && H >= 2 && W * H >= 10 && W * H == size[i]) size[i] = n;
    }
    for (i = 0; i < n; i++) {
        int s = size[root(up, i)];
        f[i] = r->busy[i] + (s <= 3 ? 1.f : s <= 6 ? .5f : s <= 24 ? .25f : 0.f);
    }
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            float v = 0.f, d;
            int k;
            for (j = -2; j <= 2; j++)
                for (i = -2; i <= 2; i++)
                    if (x + i >= 0 && x + i < w && y + j >= 0 && y + j < h) v += f[(y + j) * w + x + i] * (i * i + j * j > 5 ? .5f : 1.f);
            v = (v - 1.5f) / 2.f;
            for (k = 0, j = -2; j <= 2; j++)
                for (i = -2; i <= 2; i++) {
                    if (x + i < 0 || x + i >= w || y + j < 0 || y + j >= h) continue;
                    if (i > -2) k += r->on[EDGE(r, x + i, y + j, 1)] && !lng[EDGE(r, x + i, y + j, 1)];
                    if (j > -2) k += r->on[EDGE(r, x + i, y + j, 0)] && !lng[EDGE(r, x + i, y + j, 0)];
                }
            d = ((float)k - 15.f) / 5.f;                 /* of 40 */
            if (d > v) v = d;
            r->busy[y * w + x] = v < 0.f ? 0.f : v > 1.f ? 1.f : v;
        }
    free(up); free(size); free(f); free(lng); free(box);
    return 1;
}

static int find_flow(redraw *r)
{
    int w = r->w, h = r->h, x, y, i, j, k, s;
    float *g = calloc(3 * (size_t)w * h, sizeof *g);
    if (!g) return 0;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            float *o = g + 3 * (y * w + x);
            for (s = 0; s < 24; s += 8) {
                #define V(a, b) (float)ch(at(r, x + (a), y + (b)), s)
                float gx = V(1, -1) + 2 * V(1, 0) + V(1, 1) - V(-1, -1) - 2 * V(-1, 0) - V(-1, 1);
                float gy = V(-1, 1) + 2 * V(0, 1) + V(1, 1) - V(-1, -1) - 2 * V(0, -1) - V(1, -1);
                float mesh = V(0, 0) + V(1, 1) - V(1, 0) - V(0, 1);
                #undef V
                mesh *= 8 * mesh;                        /* a chequer has no direction */
                o[0] += gx * gx + mesh; o[1] += gx * gy; o[2] += gy * gy + mesh;
            }
        }
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
            for (j = -1; j <= 1; j++)
                for (i = -1; i <= 1; i++)
                    if (x + i >= 0 && x + i < w && y + j >= 0 && y + j < h)
                        for (k = 0; k < 3; k++) r->flow[3 * (y * w + x) + k] += g[3 * ((y + j) * w + x + i) + k] * (float)((2 - i * i) * (2 - j * j));
    free(g);
    return 1;
}

/* A kernel stretched along the detail and narrow across it, with a slight
 * overshoot that keeps lines as strong as they were. */
static void soft(const redraw *r, float sx, float sy, float *out)
{
    float ux = sx - .5f, uy = sy - .5f, t[3] = { 0, 0, 0 }, c[4] = { 0, 0, 0, 0 }, lo[4], hi[4], sum = 0.f, l, d, along, across, nx, ny;
    int x = (int)floorf(ux), y = (int)floorf(uy), i, j, k, s;
    float fx = ux - (float)x, fy = uy - (float)y;
    for (s = 0; s < 4; s++) { lo[s] = 255.f; hi[s] = 0.f; }
    for (j = 0; j < 2; j++)
        for (i = 0; i < 2; i++) {
            int X = x + i, Y = y + j;
            float w = (i ? fx : 1 - fx) * (j ? fy : 1 - fy);
            uint32_t v = at(r, X, Y);
            X = X < 0 ? 0 : X >= r->w ? r->w - 1 : X;
            Y = Y < 0 ? 0 : Y >= r->h ? r->h - 1 : Y;
            for (k = 0; k < 3; k++) t[k] += w * r->flow[3 * (Y * r->w + X) + k];
            for (s = 0; s < 4; s++) {
                float a = (float)ch(v, 8 * s);
                if (a < lo[s]) lo[s] = a;
                if (a > hi[s]) hi[s] = a;
            }
        }
    d = sqrtf((t[0] - t[2]) * (t[0] - t[2]) + 4 * t[1] * t[1]);
    l = t[0] + t[2] > 1.f ? d / (t[0] + t[2]) : 0.f;     /* 0 no direction, 1 a clean edge */
    along = 1.f / (1.f + 1.4f * l);                      /* squared distances shrink along it */
    across = 1.f + .3f * l;
    {   /* the unit vector across the edge */
        float a = .5f * atan2f(2 * t[1], t[0] - t[2]);
        nx = cosf(a);
        ny = sinf(a);
    }
    for (j = -2; j <= 3; j++)
        for (i = -2; i <= 3; i++) {
            float dx = (float)i - fx, dy = (float)j - fy, p = (dx * nx + dy * ny) * across, q = (-dx * ny + dy * nx) * along;
            float z = p * p + q * q, w;
            uint32_t v;
            if (z >= 4.f) continue;
            w = (25.f / 16.f * (.4f * z - 1.f) * (.4f * z - 1.f) - 9.f / 16.f) * (.25f * z - 1.f) * (.25f * z - 1.f);       /* near Lanczos 2 */
            v = at(r, x + i, y + j);
            for (s = 0; s < 4; s++) c[s] += w * (float)ch(v, 8 * s);
            sum += w;
        }
    for (s = 0; s < 4; s++) {
        float a = c[s] / sum;
        out[s] = a < lo[s] ? lo[s] : a > hi[s] ? hi[s] : a;
    }
}

static float busy_at(const redraw *r, float sx, float sy)
{
    float ux = sx - .5f, uy = sy - .5f, v = 0.f;
    int x = (int)floorf(ux), y = (int)floorf(uy), i, j;
    float fx = ux - (float)x, fy = uy - (float)y;
    for (j = 0; j < 2; j++)
        for (i = 0; i < 2; i++) {
            int X = x + i, Y = y + j;
            X = X < 0 ? 0 : X >= r->w ? r->w - 1 : X;
            Y = Y < 0 ? 0 : Y >= r->h ? r->h - 1 : Y;
            v += (i ? fx : 1 - fx) * (j ? fy : 1 - fy) * r->busy[Y * r->w + X];
        }
    return v;
}

/* Whether (x, y) and the eight round it are one plain colour. */
static int plain(const redraw *r, int x, int y)
{
    uint32_t v = at(r, x, y);
    int i, j;
    for (j = -1; j <= 1; j++)
        for (i = -1; i <= 1; i++)
            if (at(r, x + i, y + j) != v) return 0;
    return 1;
}

/* acc: a ring of 3 * scale rows of (b, g, r, a, weight). A cell reaches at
 * most half a source pixel into its neighbours. */
static void draw_row(const redraw *r, int y, float *acc)
{
    int k = r->scale, W = r->w * k, H = r->h * k, x, X, Y, s;
    for (x = 0; x < r->w; x++) {
        pt q[16];
        int n = cell(r, x, y, q), i;
        int flat = !n && plain(r, x, y);
        uint32_t mask = flat ? 0 : together(r, x, y);
        float c[4], x0 = (float)x, x1 = x0 + 1, y0 = (float)y, y1 = y0 + 1;
        if (flat)
            for (s = 0; s < 4; s++) c[s] = (float)ch(at(r, x, y), 8 * s);
        for (i = 0; i < n; i++) {
            if (q[i].x < x0) x0 = q[i].x;
            if (q[i].x > x1) x1 = q[i].x;
            if (q[i].y < y0) y0 = q[i].y;
            if (q[i].y > y1) y1 = q[i].y;
        }
        for (Y = (int)floorf(y0 * k); Y < (int)ceilf(y1 * k); Y++) {
            uint8_t hit[256];
            int X0 = (int)floorf(x0 * k), X1 = (int)ceilf(x1 * k), a;
            if (Y < 0 || Y >= H) continue;
            if (X0 < 0) X0 = 0;
            if (X1 > W) X1 = W;
            memset(hit, n ? 0 : AA * AA, (size_t)(X1 - X0));
            for (a = 0; n && a < AA; a++) {
                float sy = ((float)Y + ((float)a + .5f) / AA) / (float)k, cut[16];
                int m = 0, j;
                for (i = 0; i < n; i++) {
                    pt p = q[i], t = q[(i + 1) % n];
                    if ((p.y <= sy) == (t.y <= sy)) continue;
                    cut[m++] = p.x + (sy - p.y) * (t.x - p.x) / (t.y - p.y);
                }
                for (i = 1; i < m; i++)
                    for (j = i; j && cut[j] < cut[j - 1]; j--) { float z = cut[j]; cut[j] = cut[j - 1]; cut[j - 1] = z; }
                for (i = 0; i + 1 < m; i += 2) {
                    int u = (int)ceilf(cut[i] * k * AA - .5f), v = (int)ceilf(cut[i + 1] * k * AA - .5f);
                    for (; u < v; u++) if (u / AA >= X0 && u / AA < X1 && u >= 0) hit[u / AA - X0]++;
                }
            }
            for (X = X0; X < X1; X++) {
                float *o = acc + 5 * ((size_t)(Y % (3 * k)) * W + X), w = hit[X - X0];
                if (!w) continue;
                if (!flat) shade(r, x, y, mask, ((float)X + .5f) / k, ((float)Y + .5f) / k, c);
                for (s = 0; s < 4; s++) o[s] += w * c[s];
                o[4] += w;
            }
        }
    }
}

/* Source row y's output rows, once rows y - 1 to y + 1 are drawn. */
static void finish_row(const redraw *r, int y, float *acc, uint32_t *out)
{
    int k = r->scale, W = r->w * k, x, X, Y, i, j, s;
    for (x = 0; x < r->w; x++) {
        int soften = 0;
        for (j = y - 1; j <= y + 1; j++)
            for (i = x - 1; i <= x + 1; i++)
                if (i >= 0 && j >= 0 && i < r->w && j < r->h && r->busy[j * r->w + i] > 0.f) soften = 1;
        for (Y = y * k; Y < (y + 1) * k; Y++)
            for (X = x * k; X < (x + 1) * k; X++) {
                float *a = acc + 5 * ((size_t)(Y % (3 * k)) * W + X), c[4], sx = ((float)X + .5f) / (float)k, sy = ((float)Y + .5f) / (float)k;
                float w = a[4], b = soften ? busy_at(r, sx, sy) : 0.f;
                uint32_t v = 0, own = at(r, x, y);
                for (s = 0; s < 4; s++) c[s] = w > 0.f ? a[s] / w : (float)ch(own, 8 * s);
                if (b > 0.f) {
                    float d[4];
                    soft(r, sx, sy, d);
                    for (s = 0; s < 4; s++) c[s] += (d[s] - c[s]) * b;
                }
                for (s = 0; s < 4; s++) v |= (uint32_t)(int)(c[s] + .5f) << (8 * s);
                out[(size_t)Y * W + X] = v;
            }
    }
    for (Y = y * k; Y < (y + 1) * k; Y++)
        memset(acc + 5 * ((size_t)(Y % (3 * k)) * W), 0, 5 * sizeof *acc * (size_t)W);
}

int nv2a_tex_redraw(const uint32_t *px, int w, int h, int scale, uint32_t *out)
{
    redraw r = { w, h, scale, px, 0, 0, 0, 0, 0, 0, 0, 0 };
    size_t nc = (size_t)(w + 1) * (size_t)(h + 1), ne = 2 * nc, n = (size_t)w * (size_t)h;
    float *acc = calloc((size_t)(w * scale) * 3 * (size_t)scale, 5 * sizeof *acc);
    int x, y, ok = 0;
    r.on = calloc(ne, 1);
    r.seen = calloc(ne, 1);
    r.kind = calloc(nc, 1);
    r.mid = calloc(ne, sizeof *r.mid);
    r.corner = calloc(2 * nc, sizeof *r.corner);
    r.link = malloc(2 * ne * sizeof *r.link);
    r.busy = calloc(n, sizeof *r.busy);
    r.flow = calloc(3 * n, sizeof *r.flow);
    if (acc && r.busy && r.flow && r.on && r.seen && r.kind && r.mid && r.corner && r.link) {
        memset(r.link, 0xFF, 2 * ne * sizeof *r.link);
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) {
                if (y && !alike(px[y * w + x], px[(y - 1) * w + x])) r.on[EDGE(&r, x, y, 0)] = 1;
                if (x && !alike(px[y * w + x], px[y * w + x - 1])) r.on[EDGE(&r, x, y, 1)] = 1;
            }
        corners(&r);
        sharp_corners(&r);
        ok = find_busy(&r) && find_flow(&r) && contours(&r);
    }
    if (ok) {
        place_corners(&r);
        for (y = 0; y < h; y++) {
            draw_row(&r, y, acc);
            if (y) finish_row(&r, y - 1, acc, out);
        }
        finish_row(&r, h - 1, acc, out);
    }
    free(acc); free(r.on); free(r.seen); free(r.kind); free(r.mid); free(r.corner); free(r.link);
    free(r.busy); free(r.flow);
    return ok;
}

/* ---- In the background ------------------------------------------------
 *
 * A renderer asks for a texture by its full hash (indices and palette). The
 * first time it gets nothing and hands over the decoded texels; a worker
 * draws them and the renderer finds the result at a later flip. Results stay
 * for a while, so a car seen again, or a paint tried again, is there at once. */

enum { JOBS = 96, WORKERS = 3 };
enum { J_FREE, J_WAIT, J_WORK, J_DONE, J_FAILED };
#define KEEP_BYTES ((size_t)96 << 20)

typedef struct {
    uint64_t hash, plane, used;
    int state, w, h, scale;
    uint32_t pal[256];
    uint32_t *in, *out;
    size_t bytes;
} job;

static job s_job[JOBS];
static uint64_t s_clock;
static int s_workers;
static const uint64_t *s_plane;
static unsigned s_planes;
static nv2a_tex_redraw_source_fn s_source;
static int s_source_scale;
static nv2a_tex_redraw_wants_fn s_wants;
static nv2a_tex_redraw_paint_fn s_paint;
static atomic_uint s_drawn;

#if defined(_WIN32)
static SRWLOCK s_mu = SRWLOCK_INIT;
static CONDITION_VARIABLE s_go = CONDITION_VARIABLE_INIT;
#define LOCK() AcquireSRWLockExclusive(&s_mu)
#define UNLOCK() ReleaseSRWLockExclusive(&s_mu)
#define WAIT() SleepConditionVariableSRW(&s_go, &s_mu, INFINITE, 0)
#define WAKE() WakeConditionVariable(&s_go)
#else
static pthread_mutex_t s_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t s_go = PTHREAD_COND_INITIALIZER;
#define LOCK() pthread_mutex_lock(&s_mu)
#define UNLOCK() pthread_mutex_unlock(&s_mu)
#define WAIT() pthread_cond_wait(&s_go, &s_mu)
#define WAKE() pthread_cond_signal(&s_go)
#endif

void nv2a_tex_redraw_source(nv2a_tex_redraw_source_fn fn, int scale)
{
    s_source = fn;
    s_source_scale = scale;
}

void nv2a_tex_redraw_painter(nv2a_tex_redraw_wants_fn wants, nv2a_tex_redraw_paint_fn paint)
{
    s_wants = wants;
    s_paint = paint;
}

int nv2a_tex_redraw_has_painter(void) { return s_wants != NULL; }
int nv2a_tex_redraw_paints(uint64_t plane, int w, int h) { return s_wants ? s_wants(plane, w, h) : 0; }

void nv2a_tex_redraw_planes(const uint64_t *sorted, unsigned n)
{
    s_plane = sorted;
    s_planes = n;
}

int nv2a_tex_redraw_wants(uint64_t plane)
{
    unsigned lo = 0, hi = s_planes;
    while (lo < hi) {
        unsigned m = (lo + hi) / 2;
        if (s_plane[m] < plane) lo = m + 1; else hi = m;
    }
    return lo < s_planes && s_plane[lo] == plane;
}

unsigned nv2a_tex_redraw_planes_n(void) { return s_planes; }
unsigned nv2a_tex_redraw_drawn(void) { return atomic_load_explicit(&s_drawn, memory_order_acquire); }

/* Every level is the mean of four texels of the one above. */
static void levels(uint32_t *p, int w, int h, int n)
{
    int l, x, y, s;
    for (l = 1; l < n; l++) {
        uint32_t *q = p + (size_t)w * (size_t)h;
        for (y = 0; y < h / 2; y++)
            for (x = 0; x < w / 2; x++) {
                const uint32_t *a = p + (size_t)(2 * y) * (size_t)w + 2 * x, *b = a + w;
                uint32_t v = 0;
                for (s = 0; s < 32; s += 8)
                    v |= (((a[0] >> s & 255) + (a[1] >> s & 255) + (b[0] >> s & 255) + (b[1] >> s & 255) + 2) / 4) << s;
                q[(size_t)y * (size_t)(w / 2) + x] = v;
            }
        p = q;
        w /= 2;
        h /= 2;
    }
}

/* The same for a picture with see-through parts, whose colour must not count. */
static void levels_alpha(uint32_t *p, int w, int h, int n)
{
    int l, x, y, s, i;
    for (l = 1; l < n; l++) {
        uint32_t *q = p + (size_t)w * (size_t)h;
        for (y = 0; y < h / 2; y++)
            for (x = 0; x < w / 2; x++) {
                const uint32_t *a = p + (size_t)(2 * y) * (size_t)w + 2 * x;
                uint32_t t[4] = { a[0], a[1], a[w], a[w + 1] }, sum = 0, v;
                if (t[0] == t[1] && t[0] == t[2] && t[0] == t[3]) v = t[0];
                else {
                    for (i = 0; i < 4; i++) sum += t[i] >> 24;
                    v = (sum + 2) / 4 << 24;
                    for (s = 0; s < 24; s += 8) {
                        uint32_t c = 0;
                        for (i = 0; i < 4; i++) c += (t[i] >> s & 255) * (sum ? t[i] >> 24 : 1);
                        v |= (c + (sum ? sum : 4) / 2) / (sum ? sum : 4) << s;
                    }
                }
                q[(size_t)y * (size_t)(w / 2) + x] = v;
            }
        p = q;
        w /= 2;
        h /= 2;
    }
}

static void work(void)
{
    LOCK();
    for (;;) {
        job *j = NULL;
        int i, w, h, ok, k = NV2A_TEX_REDRAW_SCALE, scale = k, W, H;
        size_t bytes = 0;
        uint32_t *in, *out, *better, pal[256];
        uint64_t plane;
        for (i = 0; i < JOBS; i++)
            if (s_job[i].state == J_WAIT && (!j || s_job[i].used < j->used)) j = &s_job[i];
        if (!j) { WAIT(); continue; }
        j->state = J_WORK;
        in = j->in;
        w = j->w;
        h = j->h;
        plane = j->plane;
        memcpy(pal, j->pal, sizeof pal);
        UNLOCK();
        if ((i = nv2a_tex_redraw_paints(plane, w, h)) > 0) {
            int l;
            scale = i;
            for (l = 0; l < NV2A_TEX_REDRAW_LEVELS; l++)
                bytes += (size_t)(w * scale >> l) * (size_t)(h * scale >> l) * 4;
            out = malloc(bytes);
            ok = out && s_paint(plane, pal, scale, out);
            if (ok) levels_alpha(out, w * scale, h * scale, NV2A_TEX_REDRAW_LEVELS);
            goto drawn;
        }
        better = s_source ? s_source(plane, pal, &W, &H) : NULL;
        if (better) {
            if (W >= w && H >= h && W % w == 0 && W / w == H / h && s_source_scale % (W / w) == 0) {
                scale = s_source_scale;
                k = scale / (W / w);
                free(in);
                in = better;
                w = W;
                h = H;
            } else free(better);
        }
        for (i = 0; i < NV2A_TEX_REDRAW_LEVELS; i++)
            bytes += (size_t)(w * k >> i) * (size_t)(h * k >> i) * 4;
        out = malloc(bytes);
        ok = out && nv2a_tex_redraw(in, w, h, k, out);
        if (ok) levels(out, w * k, h * k, NV2A_TEX_REDRAW_LEVELS);
drawn:
        if (!ok) { free(out); out = NULL; bytes = 0; }
        free(in);
        LOCK();
        j->in = NULL;
        j->out = out;
        j->bytes = bytes;
        j->scale = scale;
        j->used = ++s_clock;
        j->state = ok ? J_DONE : J_FAILED;
        atomic_fetch_add_explicit(&s_drawn, 1, memory_order_release);
    }
}

#if defined(_WIN32)
static DWORD WINAPI worker(LPVOID arg) { (void)arg; work(); return 0; }
#else
static void *worker(void *arg) { (void)arg; work(); return NULL; }
#endif

static void start(void)
{
    int n, i;
#if defined(_WIN32)
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    n = (int)si.dwNumberOfProcessors;
#else
    n = (int)sysconf(_SC_NPROCESSORS_ONLN);
#endif
    n = n < 3 ? 1 : n / 2 < WORKERS ? n / 2 : WORKERS;
    for (i = 0; i < n; i++) {
#if defined(_WIN32)
        HANDLE t = CreateThread(NULL, 0, worker, NULL, 0, NULL);
        if (!t) break;
        SetThreadPriority(t, THREAD_PRIORITY_BELOW_NORMAL);
        CloseHandle(t);
#else
        pthread_t t;
        if (pthread_create(&t, NULL, worker, NULL)) break;
        pthread_detach(t);
#endif
        s_workers++;
    }
}

static job *find(uint64_t hash)
{
    int i;
    for (i = 0; i < JOBS; i++)
        if (s_job[i].state != J_FREE && s_job[i].hash == hash) return &s_job[i];
    return NULL;
}

int nv2a_tex_redraw_ready(uint64_t hash)
{
    job *j;
    int r;
    LOCK();
    j = find(hash);
    r = j && j->state == J_DONE;
    UNLOCK();
    return r;
}

const uint32_t *nv2a_tex_redraw_get(uint64_t hash, int *scale)
{
    const uint32_t *p = NULL;
    job *j;
    LOCK();
    j = find(hash);
    if (j && j->state == J_DONE) {
        j->used = ++s_clock;
        p = j->out;
        *scale = j->scale;
    }
    UNLOCK();
    return p;
}

/* Results leave here and in no worker, so the pointer from _get stays good
 * until the renderer's next _submit. */
int nv2a_tex_redraw_submit(uint64_t hash, uint64_t plane, const uint32_t *palette,
                           const uint32_t *px, int w, int h)
{
    size_t n = (size_t)w * (size_t)h * 4, held = 0;
    int i, ok = 0;
    job *j;
    LOCK();
    if (!s_workers) start();
    j = find(hash);
    if (j) ok = j->state != J_FAILED;
    else if (s_workers) {
        job *slot = NULL, *old;
        for (i = 0; i < JOBS; i++) held += s_job[i].bytes;
        for (;;) {
            old = NULL;
            slot = NULL;
            for (i = 0; i < JOBS; i++) {
                if (s_job[i].state == J_FREE) slot = &s_job[i];
                if ((s_job[i].state == J_DONE || s_job[i].state == J_FAILED) && (!old || s_job[i].used < old->used)) old = &s_job[i];
            }
            if ((slot && held <= KEEP_BYTES) || !old) break;
            held -= old->bytes;
            free(old->out);
            memset(old, 0, sizeof *old);
        }
        if (slot && (slot->in = malloc(n)) != NULL) {
            memcpy(slot->in, px, n);
            slot->hash = hash;
            slot->plane = plane;
            memcpy(slot->pal, palette, sizeof slot->pal);
            slot->w = w;
            slot->h = h;
            slot->used = ++s_clock;
            slot->state = J_WAIT;
            WAKE();
            ok = 1;
        }
    }
    UNLOCK();
    return ok;
}
