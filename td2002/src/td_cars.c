/* See td_cars.h. The menus and the opponents use a half size copy of each
 * car, made by dropping texels: thin lines are dotted and small lettering is
 * broken. The archive holds the full size one beside it, so that is what gets
 * redrawn, under the palette the game has bound. The game itself still loads
 * what it always did. */
#define TD_CARS_TABLES
#include "td_cars.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nv2a_backend_common.h"
#include "nv2a_tex_redraw.h"

static char s_archive[1024];

struct bits { const uint8_t *in; size_t n, at; uint32_t buf; int held; };

static uint32_t take(struct bits *b, int k)
{
    uint32_t v;

    while (b->held < k) {
        b->buf |= (uint32_t)(b->at < b->n ? b->in[b->at] : 0) << b->held;
        b->at++;
        b->held += 8;
    }
    v = b->buf & ((1u << k) - 1);
    b->buf >>= k;
    b->held -= k;
    return v;
}

/* The game's packing, SNK0 (its sub_00051AE0): deflate-like blocks, each
 * after its 286 code lengths, with fixed 5 bit distance codes. */
static uint8_t *unpack(const uint8_t *in, size_t n, uint32_t *size)
{
    static const uint16_t len[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59,
                                      67, 83, 99, 115, 131, 163, 195, 227, 258 };
    static const uint16_t dist[30] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513,
                                       769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
    struct bits b = { in, n, 16, 0, 0 };
    uint32_t total, o = 0;
    uint8_t *out;

    if (n < 16 || memcmp(in, "SNK0", 4))
        return NULL;
    memcpy(&total, in + 12, 4);
    if (total > 0x400000u || (out = malloc(total)) == NULL)
        return NULL;
    while (o < total) {
        uint8_t l[286];
        uint16_t sym[286], cnt[16] = { 0 }, at[16];
        int i;

        for (i = 0; i < 286; i += 2) {
            uint32_t v = take(&b, 8);
            l[i] = (uint8_t)(v >> 4);
            l[i + 1] = v & 15;
        }
        for (i = 0; i < 286; i++)
            cnt[l[i]]++;
        for (cnt[0] = 0, at[1] = 0, i = 1; i < 15; i++)
            at[i + 1] = (uint16_t)(at[i] + cnt[i]);
        for (i = 0; i < 286; i++)
            if (l[i])
                sym[at[l[i]]++] = (uint16_t)i;
        for (;;) {
            int code = 0, first = 0, base = 0, s = -1, k;
            uint32_t c, d;

            for (k = 1; k < 16; k++) {
                code |= (int)take(&b, 1);
                if (code - cnt[k] < first) {
                    s = sym[base + code - first];
                    break;
                }
                base += cnt[k];
                first = (first + cnt[k]) << 1;
                code <<= 1;
            }
            if (s < 0 || b.at > n + 8)
                goto bad;
            if (s == 256)
                break;
            if (s < 256) {
                if (o >= total)
                    goto bad;
                out[o++] = (uint8_t)s;
                continue;
            }
            s -= 257;
            c = len[s] + take(&b, s < 8 || s == 28 ? 0 : (s - 4) / 4);
            k = (int)take(&b, 5);
            if (k > 29)
                goto bad;
            d = dist[k] + take(&b, k < 4 ? 0 : (k - 2) / 2);
            if (d > o || c > total - o)
                goto bad;
            for (; c; c--, o++)
                out[o] = out[o - d];
        }
    }
    *size = total;
    return out;
bad:
    free(out);
    return NULL;
}

static uint8_t *entry(int n, uint32_t *size)
{
    FILE *f = fopen(s_archive, "rb");
    uint32_t at[2];
    uint8_t *raw = NULL, *out = NULL;

    if (f && !fseek(f, 64 + 64 * n + 56, SEEK_SET) && fread(at, 4, 2, f) == 2 && at[1] < 0x400000u
            && !fseek(f, (long)at[0], SEEK_SET) && (raw = malloc(at[1])) != NULL
            && fread(raw, 1, at[1], f) == at[1])
        out = unpack(raw, at[1], size);
    free(raw);
    if (f)
        fclose(f);
    return out;
}

/* Runs in a worker. The body, the 512 texel one, is under the paint's
 * palette; the others come with their own. */
static uint32_t *full_size(uint64_t plane, const uint32_t *bound, int *pw, int *ph)
{
    unsigned lo = 0, hi = sizeof k_full / sizeof k_full[0];
    uint32_t size, count, fmt, at = 0x600, i, *px;
    uint8_t *b;
    int w = 0, h = 0, x, y;

    while (lo < hi) {
        unsigned m = (lo + hi) / 2;
        if (k_full[m].plane < plane)
            lo = m + 1;
        else
            hi = m;
    }
    if (lo == sizeof k_full / sizeof k_full[0] || k_full[lo].plane != plane
            || (b = entry(k_full[lo].entry, &size)) == NULL)
        return NULL;
    memcpy(&count, b + 0x10, 4);
    px = NULL;
    for (i = 0; i < count && i <= k_full[lo].texture && 0x248 + 0x54 * i <= size; i++) {
        at += i ? 1024 + (uint32_t)(w * h) : 0;
        memcpy(&fmt, b + 0x244 + 0x54 * i, 4);
        w = 1 << (fmt >> 20 & 15);
        h = 1 << (fmt >> 24 & 15);
    }
    if (i == k_full[lo].texture + 1u && w <= 512 && h <= 512 && at + 1024 + (uint32_t)(w * h) <= size
            && nv2a_tex_redraw_wants(nv2a_tex_hash(b + at + 1024, (uint32_t)(w * h), NV2A_TEX_HASH_SEED))
            && (px = malloc((size_t)w * (size_t)h * 4)) != NULL) {
        uint32_t pal[256];

        memcpy(pal, w == 512 ? (const void *)bound : b + at, sizeof pal);
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) {
                uint32_t v = 0, k, p = 0;
                for (k = 1; (int)k < w || (int)k < h; k <<= 1) {
                    if ((int)k < w) v |= ((uint32_t)x & k ? 1u : 0u) << p++;
                    if ((int)k < h) v |= ((uint32_t)y & k ? 1u : 0u) << p++;
                }
                px[y * w + x] = pal[b[at + 1024 + v]];
            }
        *pw = w;
        *ph = h;
    }
    free(b);
    return px;
}

void td_cars_init(const char *archive, int scale)
{
    snprintf(s_archive, sizeof s_archive, "%s", archive);
    nv2a_tex_redraw_source(full_size, scale);
    nv2a_tex_redraw_planes(k_planes, sizeof k_planes / sizeof k_planes[0]);
}
