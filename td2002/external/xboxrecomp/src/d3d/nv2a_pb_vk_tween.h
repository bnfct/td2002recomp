/**
 * Frames between the guest's (present.fps), for nv2a_pb_vk.c only.
 *
 * The title keeps its own rate: nothing here runs guest code, touches guest
 * memory or changes when a flip is acknowledged. While the walker draws a
 * guest frame the commands that build the picture on screen are kept (tw_draw,
 * tw_clear: pipelines, states, the buffers in the upload chunks), and at the
 * flip they are handed to a thread that owns the swapchain. It has the last
 * two guest frames, A and B, and until the next one comes draws B again as
 * often as the display (or the player's cap) asks, each time with the camera
 * and the objects a little further on their way from where A had them to
 * where B has them. The last such picture is B itself.
 *
 * What moves is read from the vertex programs' constants. A program that
 * writes oPos from four dp4 with c[72..75] (every 3D program of the XDK's
 * convention this title uses) has its composite matrix there; under a
 * perspective projection it splits into the projection's scales and a rigid
 * object-to-view transform (tw_pose). From the objects both frames drew:
 *
 *   the camera   the view-to-view transform most of them agree on (the world
 *                stands still), one for each viewport drawn through
 *   an object    its place in A's view space, the camera's motion taken out.
 *                It turns about its own origin (a slerp: a wheel stays round
 *                at any speed) and its origin goes in a straight line
 *   the rest     the other constants of a batch found in both frames go
 *                straight from A's to B's
 *   sprites      quads the title writes in world space every frame (smoke,
 *                lights) are paired one by one and their corners moved
 *
 *   the screen   quads the title places itself (the HUD, the sun and the
 *                lights' glows) are paired in the order it lists them
 *
 * A batch new in B stands still in the world, which is right for scenery
 * coming into view. A camera cut is not blended: B is shown at once. A frame
 * with no such 3D in it, or one the CPU or a copy wrote into, is shown as a
 * copy of the finished picture.
 *
 * A cube map the title draws itself (the cars' reflections: s_cube) is drawn
 * again too, its six faces like six small pictures of their own (face[]), for
 * the same moment. The other targets (a shadow) are not: a batch that samples
 * one reads a copy of what it held at that draw.
 *
 * Threads: the walker (the ack thread) fills a TwFrame and never waits for
 * the presenter, but when it stops it; a frame no slot is free for is not
 * shown. The queue takes one caller at a time (s_qlock). Chunks and images a
 * kept frame names are not used again before the presenter is done with it
 * (tw_retired).
 */

static unsigned long s_tw_first, s_tw_count, s_tw_shot_n;
#define TW_FRAMES 6
#define TW_SLOTS  3         /* pictures on their way through the GPU */
#define TW_BLOCK  (1u << 20)
#define TW_SNAPS  64
#define TW_CAMS   8
#define TW_VPC    192

enum { TW_CLEAR, TW_DRAW };

typedef struct {
    double q[4], t[3];      /* object to view: v = R(q) p s + t */
    double s, sx, sy, a, b; /* clip x = sx v.x, y = sy v.y, z = a v.z + b, w = v.z */
} TwPose;

typedef struct {
    int kind, depth;
    unsigned cube;          /* the stages that read the cube map */
    Img *zimg;
    /* a clear */
    VkClearAttachment att;
    VkClearRect rect;
    /* a draw */
    VkPipeline pipe;
    VkViewport vp;
    VkRect2D sr;
    float bf[4], bias[2];
    int32_t cull, front, zt, zw, zf, st, sref, srm, swm, sop, bias_on;
    unsigned ubs;           /* the uniform buffers it reads, by binding */
    VkDescriptorBufferInfo ub[VK_DXC_PS_B + 2];
    VkImageView view[4];
    VkImageLayout layout[4];
    VkSampler smp[4];
    VkBuffer vb[NV2A_VS_MAX_INPUTS], ib;
    VkDeviceSize off[NV2A_VS_MAX_INPUTS], stride[NV2A_VS_MAX_INPUTS];
    uint32_t vbs, first, nidx, count;
    uint32_t key[4];
    const float (*c)[4];    /* the program's constants */
    int mvp;                /* placed by c[72..75] */
    int flat;               /* quads placed on the screen by the title */
    /* sprites: the block slots `own` read, as the title wrote it */
    const uint8_t *src;
    uint32_t src_n, src_stride, src_pos, own;
    VkDeviceSize src_at;
    /* worked out against the frame before (tw_match) */
    int posed, cam, moved;
    TwPose p1;
    double q0[4], q1[4], t0[3], t1[3], sx0, sy0;
    const float (*c0)[4];
    uint8_t *row;           /* rows of c that differ from c0 */
    uint32_t nrow;
    int spin;               /* TW_SPIN_*: rows that turn instead */
    double wq[4];           /* A's object-to-world to B's */
    float (*dv)[3];         /* each vertex's way back to A */
    int next;               /* the next op of the same key, tw_match only */
} TwOp;

typedef struct { double q[4], p[3]; double rx, ry; int ok; } TwCam;

typedef struct TwFrame {
    struct TwFrame *root;   /* a face's: the frame whose blocks it uses */
    struct TwFrame *face;   /* the cube map's six, drawn in this frame */
    int cubes;              /* a draw on screen reads it */
    uint64_t serial;
    int busy;               /* the walker's: filled and not retired */
    int replay;
    TwOp *op;
    int n, cap;
    uint8_t *blk[64];
    int nblk, cur;
    uint32_t at;
    const float (*lastc)[4];
    uint32_t lastgen;
    Img *flat;              /* the finished picture, when not drawn again */
    Img *col, *dep, *lut;
    uint32_t w, h, pad, scale, hw, hh, sw, sh;
    VkPipeline pipe, ovl;
    struct nv2a_ovl_list ls[8];
    Img **limg[8];
    int nls;
    int filter, overscan;
    double ms;
    /* tw_match */
    int matched;            /* 1: moves from the frame before; 0: shown as it is */
    TwCam cam[TW_CAMS];
    int ncam;
} TwFrame;

static struct {
    int on;                 /* the thread runs and owns the swapchain */
    int broken;             /* this guest frame was written to by more than draws */
    TwFrame f[TW_FRAMES], *rec;
    uint64_t serial;
    struct { Img *src, *im; uint32_t ver; uint64_t used; } snap[TW_SNAPS];
    Img *col, *dep, *flat[TW_FRAMES];
    Img *cube, *fcol, *fdep;    /* the cube map of the picture being drawn */
    HANDLE thread, timer;
    SRWLOCK lock;           /* q, nq, quit */
    CONDITION_VARIABLE cv;
    TwFrame *q[TW_FRAMES];
    int nq, quit;
    volatile LONG64 retired; /* every frame up to this serial is done with */
    VkQueue pq;
} s_tw = { .lock = SRWLOCK_INIT, .cv = CONDITION_VARIABLE_INIT };

static int s_tw_ends;       /* a third field, "ends": each frame at 0, which should
                             * look like the frame before it at 1, then at 1 */

/* ---- the walker's side ----------------------------------------------------- */

static void *tw_alloc(TwFrame *f, uint32_t n)
{
    void *p;
    if (f->root)
        f = f->root;
    n = (n + 15u) & ~15u;
    if (n > TW_BLOCK)
        return NULL;
    if (!f->nblk || f->at + n > TW_BLOCK) {
        if (f->nblk && f->cur + 1 < f->nblk) {
            f->cur++;
        } else {
            if (f->nblk == 64 || !(f->blk[f->nblk] = (uint8_t *)malloc(TW_BLOCK)))
                return NULL;
            f->cur = f->nblk++;
        }
        f->at = 0;
    }
    p = f->blk[f->cur] + f->at;
    f->at += n;
    return p;
}

static uint64_t tw_serial(void) { return s_tw.on ? s_tw.serial : 0; }
static void tw_broken(void) { s_tw.broken = 1; }

static uint64_t tw_retired(void)
{
    return s_tw.serial ? (uint64_t)InterlockedCompareExchange64(&s_tw.retired, 0, 0)
                       : UINT64_MAX;
}

/* The frame being kept, for batches of the picture on screen: its size is
 * the one test there is before the flip says which target that was. */
static TwFrame *tw_rec(const RenderTarget *rt)
{
    if (s_tw.rec && s_tw.rec->face && s_cube.stride && rt->w == s_cube.w && rt->h == s_cube.w
            && rt->addr >= s_cube.addr && !((rt->addr - s_cube.addr) % s_cube.stride)
            && (rt->addr - s_cube.addr) / s_cube.stride < 6u && !is_zonly(rt)) {
        TwFrame *f = &s_tw.rec->face[(rt->addr - s_cube.addr) / s_cube.stride];
        f->w = rt->w;
        f->h = rt->h;
        f->pad = rt->pad;
        f->scale = rt->n;
        f->hw = rt->hw;
        f->hh = rt->hh;
        return f;
    }
    if (s_tw.rec && !s_drawn)
        s_tw.broken = 1;        /* lost in mid-frame: what follows (the HUD) has
                                 * nowhere to go, so the finished picture is shown */
    if (!s_tw.rec || !s_drawn || rt->w != s_drawn->w || rt->h != s_drawn->h
            || rt->hw != s_drawn->hw || is_zonly(rt))
        return NULL;
    return s_tw.rec;
}

static TwOp *tw_op(TwFrame *f, const RenderTarget *rt, Img *d, int kind)
{
    TwOp *o;
    if (f->n == f->cap) {
        int cap = f->cap ? f->cap * 2 : 512;
        o = (TwOp *)realloc(f->op, (size_t)cap * sizeof *o);
        if (!o) {
            s_tw.broken = 1;
            return NULL;
        }
        f->op = o;
        f->cap = cap;
    }
    o = &f->op[f->n++];
    memset(o, 0, sizeof *o);
    o->kind = kind;
    o->depth = d != NULL;
    o->zimg = d;
    o->next = (int)rt->offset;      /* tw_flip keeps the shown target's */
    return o;
}

static void tw_clear(const RenderTarget *rt, Img *d, const VkClearAttachment *a,
                     const VkClearRect *r)
{
    TwFrame *f = tw_rec(rt);
    TwOp *o = f ? tw_op(f, rt, d, TW_CLEAR) : NULL;
    if (o) {
        o->att = *a;
        o->rect = *r;
    }
}

/* Outside a pass, before a draw that samples im: a target's contents now. */
static Img *tw_snap(Img *im)
{
    uint64_t done = tw_retired();
    int i, k = -1;
    if (!im->target)
        return im;
    for (i = 0; i < TW_SNAPS; i++) {
        if (s_tw.snap[i].src == im && s_tw.snap[i].ver == im->ver && s_tw.snap[i].im) {
            s_tw.snap[i].used = s_tw.serial;
            return s_tw.snap[i].im;
        }
        if (s_tw.snap[i].used <= done
                && (k < 0 || (s_tw.snap[i].im && s_tw.snap[i].im->w == im->w
                              && s_tw.snap[i].im->h == im->h && s_tw.snap[i].im->fmt == im->fmt)))
            k = i;
    }
    if (k < 0)
        return NULL;
    if (s_tw.snap[k].im && (s_tw.snap[k].im->w != im->w || s_tw.snap[k].im->h != im->h
                            || s_tw.snap[k].im->fmt != im->fmt)) {
        img_free(s_tw.snap[k].im);
        s_tw.snap[k].im = NULL;
    }
    if (!s_tw.snap[k].im && !(s_tw.snap[k].im = img_make(IMG_TEX, im->fmt, im->w, im->h, 1, 0)))
        return NULL;
    i = s_tw.broken;
    img_copy(s_tw.snap[k].im, 0, 0, im, 0, 0, im->w, im->h);
    s_tw.broken = i;
    img_sampled(s_tw.snap[k].im);
    s_tw.snap[k].src = im;
    s_tw.snap[k].ver = im->ver;
    s_tw.snap[k].used = s_tw.serial;
    return s_tw.snap[k].im;
}

/* Outside a pass, before a draw that samples the cube map: the presenter's. */
static Img *tw_cube(uint32_t n)
{
    static const VkClearColorValue black = { { 0, 0, 0, 1 } };
    VkImageSubresourceRange all = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 6 };
    if (s_tw.cube && s_tw.cube->w != n) {
        img_free(s_tw.cube);
        s_tw.cube = NULL;
    }
    if (!s_tw.cube && (s_tw.cube = img_make(IMG_TEX, VK_FORMAT_B8G8R8A8_UNORM, n, n, 1, 1))) {
        img_to(s_tw.cube, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
               VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
        vkCmdClearColorImage(cb(), s_tw.cube->img, s_tw.cube->layout, &black, 1, &all);
        img_sampled(s_tw.cube);
    }
    return s_tw.cube;
}

/* The draw just recorded in the main command buffer, from the state it left
 * in s_sc. */
static void tw_draw(TwFrame *f, const RenderTarget *rt, Img *d, Img *const *im,
                    const VkSampler *smp, unsigned ubs, const VkBuffer *vb,
                    const VkDeviceSize *off, const VkDeviceSize *stride, VkBuffer ib,
                    uint32_t first, uint32_t nidx, uint32_t count, const uint32_t key[4],
                    int mvp, const uint8_t *src, uint32_t src_n, uint32_t src_stride,
                    uint32_t src_pos, uint32_t own, VkDeviceSize src_at)
{
    const struct nv2a_pb_vsh *v = nv2a_pb_vsh_state();
    TwOp *o = tw_op(f, rt, d, TW_DRAW);
    int i;

    if (!o)
        return;
    o->pipe = s_sc.pipe;
    o->vp = s_sc.vp;
    o->sr = s_sc.sr;
    memcpy(o->bf, s_sc.bf, sizeof o->bf);
    memcpy(o->bias, s_sc.bias, sizeof o->bias);
    o->cull = s_sc.cull;
    o->front = s_sc.front;
    o->zt = s_sc.zt;
    o->zw = s_sc.zw;
    o->zf = s_sc.zf;
    o->st = s_sc.st;
    o->sref = s_sc.sref;
    o->srm = s_sc.srm;
    o->swm = s_sc.swm;
    o->sop = s_sc.sop;
    o->bias_on = s_sc.bias_on;
    o->ubs = ubs;
    for (i = 0; i < UB_N; i++)
        if (ubs >> i & 1)
            o->ub[i] = s_ub[i].bi;
    for (i = 0; i < 4; i++) {
        if (!im[i]) {
            s_tw.broken = 1;
            return;
        }
        if (im[i] == s_tw.cube)
            o->cube |= 1u << i;
        o->view[i] = im[i]->view;
        o->layout[i] = im[i]->layout;
        o->smp[i] = smp[i];
    }
    for (i = 0; i < NV2A_VS_MAX_INPUTS; i++)
        if (vb[i]) {
            o->vbs |= 1u << i;
            o->vb[i] = vb[i];
            o->off[i] = off[i];
            o->stride[i] = stride[i];
        }
    o->ib = ib;
    o->first = first;
    o->nidx = nidx;
    o->count = count;
    memcpy(o->key, key, sizeof o->key);
    if (!(ubs >> UB_CONSTS & 1))
        return;
    if (!f->lastc || f->lastgen != nv2a_pb_vsh_consts_gen()) {
        float (*c)[4] = (float (*)[4])tw_alloc(f, sizeof v->c);
        if (!c) {
            s_tw.broken = 1;
            return;
        }
        memcpy(c, v->c, sizeof v->c);
        f->lastc = (const float (*)[4])c;
        f->lastgen = nv2a_pb_vsh_consts_gen();
    }
    o->c = f->lastc;
    o->mvp = mvp == 1;
    o->flat = mvp == 2 && src;
    if (src && mvp) {
        uint8_t *p = (uint8_t *)tw_alloc(f, src_n);
        if (p) {
            memcpy(p, src, src_n);
            o->src = p;
            o->src_n = src_n;
            o->src_stride = src_stride;
            o->src_pos = src_pos;
            o->own = own;
            o->src_at = src_at;
        }
    }
}

/* A free slot to keep the next guest frame in. */
static void tw_begin(void)
{
    uint64_t done = tw_retired();
    int i;
    s_tw.rec = NULL;
    s_tw.broken = 0;
    s_tw.serial++;
    for (i = 0; i < TW_FRAMES; i++)
        if (!s_tw.f[i].busy || s_tw.f[i].serial <= done) {
            TwFrame *f = &s_tw.f[i];
            f->busy = 0;
            f->serial = s_tw.serial;
            f->n = f->cur = 0;
            f->at = 0;
            f->lastc = NULL;
            if (!f->face)
                f->face = (TwFrame *)calloc(6, sizeof *f->face);
            for (i = 0; f->face && i < 6; i++) {
                f->face[i].root = f;
                f->face[i].n = 0;
                f->face[i].lastc = NULL;
            }
            s_tw.rec = f;
            return;
        }
}

/* ---- transforms ------------------------------------------------------------ */

static double tw_dot(const double *a, const double *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void tw_qnorm(double *q)
{
    double n = sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    int i;
    for (i = 0; i < 4; i++)
        q[i] /= n;
}

/* a then... the product: R(a b) = R(a) R(b). w first. */
static void tw_qmul(const double *a, const double *b, double *o)
{
    double r[4];
    r[0] = a[0] * b[0] - a[1] * b[1] - a[2] * b[2] - a[3] * b[3];
    r[1] = a[0] * b[1] + a[1] * b[0] + a[2] * b[3] - a[3] * b[2];
    r[2] = a[0] * b[2] - a[1] * b[3] + a[2] * b[0] + a[3] * b[1];
    r[3] = a[0] * b[3] + a[1] * b[2] - a[2] * b[1] + a[3] * b[0];
    memcpy(o, r, sizeof r);
}

static void tw_qconj(const double *a, double *o)
{
    o[0] = a[0];
    o[1] = -a[1];
    o[2] = -a[2];
    o[3] = -a[3];
}

static void tw_qmat(const double *q, double m[3][3])
{
    double w = q[0], x = q[1], y = q[2], z = q[3];
    m[0][0] = 1 - 2 * (y * y + z * z);
    m[0][1] = 2 * (x * y - w * z);
    m[0][2] = 2 * (x * z + w * y);
    m[1][0] = 2 * (x * y + w * z);
    m[1][1] = 1 - 2 * (x * x + z * z);
    m[1][2] = 2 * (y * z - w * x);
    m[2][0] = 2 * (x * z - w * y);
    m[2][1] = 2 * (y * z + w * x);
    m[2][2] = 1 - 2 * (x * x + y * y);
}

static void tw_qrot(const double *q, const double *v, double *o)
{
    double m[3][3], r[3];
    int i;
    tw_qmat(q, m);
    for (i = 0; i < 3; i++)
        r[i] = tw_dot(m[i], v);
    memcpy(o, r, sizeof r);
}

static void tw_matq(double m[3][3], double *q)
{
    double tr = m[0][0] + m[1][1] + m[2][2], s;
    if (tr > 0) {
        s = sqrt(tr + 1) * 2;
        q[0] = s / 4;
        q[1] = (m[2][1] - m[1][2]) / s;
        q[2] = (m[0][2] - m[2][0]) / s;
        q[3] = (m[1][0] - m[0][1]) / s;
    } else if (m[0][0] > m[1][1] && m[0][0] > m[2][2]) {
        s = sqrt(1 + m[0][0] - m[1][1] - m[2][2]) * 2;
        q[0] = (m[2][1] - m[1][2]) / s;
        q[1] = s / 4;
        q[2] = (m[0][1] + m[1][0]) / s;
        q[3] = (m[0][2] + m[2][0]) / s;
    } else if (m[1][1] > m[2][2]) {
        s = sqrt(1 + m[1][1] - m[0][0] - m[2][2]) * 2;
        q[0] = (m[0][2] - m[2][0]) / s;
        q[1] = (m[0][1] + m[1][0]) / s;
        q[2] = s / 4;
        q[3] = (m[1][2] + m[2][1]) / s;
    } else {
        s = sqrt(1 + m[2][2] - m[0][0] - m[1][1]) * 2;
        q[0] = (m[1][0] - m[0][1]) / s;
        q[1] = (m[0][2] + m[2][0]) / s;
        q[2] = (m[1][2] + m[2][1]) / s;
        q[3] = s / 4;
    }
    tw_qnorm(q);
}

static void tw_slerp(const double *a, const double *b, double t, double *o)
{
    double c = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3], g = 1, u, v, th;
    int i;
    if (c < 0) {
        c = -c;
        g = -1;
    }
    if (c > 0.99999) {
        u = 1 - t;
        v = t;
    } else {
        th = acos(c);
        u = sin((1 - t) * th) / sin(th);
        v = sin(t * th) / sin(th);
    }
    for (i = 0; i < 4; i++)
        o[i] = u * a[i] + v * g * b[i];
    tw_qnorm(o);
}

/* The angle between two turns, radians. */
static double tw_angle(const double *a, const double *b)
{
    double d[4], c[4];
    tw_qconj(a, c);
    tw_qmul(c, b, d);
    return 2 * atan2(sqrt(d[1] * d[1] + d[2] * d[2] + d[3] * d[3]), fabs(d[0]));
}

/* c[72..75] split; 0 when it is no perspective view of a rigid object. */
static int tw_pose(const float (*c)[4], TwPose *p)
{
    double r[4][3], nx, ny, m[3][3], cr[3];
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 3; k++)
            r[i][k] = c[72 + i][k];
    p->s = sqrt(tw_dot(r[3], r[3]));
    nx = sqrt(tw_dot(r[0], r[0]));
    ny = sqrt(tw_dot(r[1], r[1]));
    if (!(p->s > 1e-6 && nx > 1e-6 && ny > 1e-6 && p->s < 1e6 && nx < 1e6 && ny < 1e6))
        return 0;
    for (k = 0; k < 3; k++) {
        m[0][k] = r[0][k] / nx;
        m[1][k] = r[1][k] / ny;
        m[2][k] = r[3][k] / p->s;
    }
    if (fabs(tw_dot(m[0], m[1])) > 0.01 || fabs(tw_dot(m[0], m[2])) > 0.01
            || fabs(tw_dot(m[1], m[2])) > 0.01)
        return 0;
    p->a = tw_dot(r[2], r[3]) / (p->s * p->s);
    for (k = 0; k < 3; k++)
        if (fabs(r[2][k] - p->a * r[3][k]) > 1e-3 * p->s * (1 + fabs(p->a)))
            return 0;
    p->sx = nx / p->s;
    p->sy = ny / p->s;
    cr[0] = m[0][1] * m[1][2] - m[0][2] * m[1][1];
    cr[1] = m[0][2] * m[1][0] - m[0][0] * m[1][2];
    cr[2] = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    if (tw_dot(cr, m[2]) < 0) {     /* a mirroring: the turn takes none */
        p->sy = -p->sy;
        for (k = 0; k < 3; k++)
            m[1][k] = -m[1][k];
    }
    tw_matq(m, p->q);
    p->t[0] = c[72][3] / p->sx;
    p->t[1] = c[73][3] / p->sy;
    p->t[2] = c[75][3];
    p->b = c[74][3] - p->a * c[75][3];
    return isfinite(p->t[0]) && isfinite(p->t[1]) && isfinite(p->t[2]) && isfinite(p->b);
}

/* ---- one frame against the one before --------------------------------------- */

#define TW_NEAR  14.0       /* the farthest an object goes in a guest frame, feet */
#define TW_WITH  1.5        /* what keeps this close to its place in the view goes with it */
#define TW_LATE  45.0       /* ms: past a gap this long the new frame is shown at once */
#define TW_CUT_T 30.0       /* a camera that goes or turns farther was cut */
#define TW_CUT_R 0.45

/* The view-to-view transform of object pose a -> b. */
static void tw_rel(const TwPose *a, const TwPose *b, double *q, double *t)
{
    double c[4], r[3];
    int k;
    tw_qconj(a->q, c);
    tw_qmul(b->q, c, q);
    tw_qrot(q, a->t, r);
    for (k = 0; k < 3; k++)
        t[k] = b->t[k] - r[k];
}

/* The same viewport: c[58], c[59] (its scale and offset) and the scissor. */
static int tw_same_view(const TwOp *a, const TwOp *b)
{
    return !memcmp(a->c[58], b->c[58], 32) && !memcmp(&a->sr, &b->sr, sizeof a->sr);
}

static double tw_dist(const double *a, const double *b)
{
    double d[3] = { a[0] - b[0], a[1] - b[1], a[2] - b[2] };
    return sqrt(tw_dot(d, d));
}

/* The quads of a sprite batch, each with the one it was in A. */
static void tw_sprites(TwFrame *f, TwOp *o, const TwOp *p)
{
    uint32_t nq = o->count / 4u, mq = p->count / 4u, i, k, j, n = 0, at = 0;
    float (*d)[3];
    double mean[3] = { 0, 0, 0 }, dev = 0;
    int order = nq == mq;

#define TW_V(op, v) ((const float *)(const void *)((op)->src + (size_t)(v) * (op)->src_stride \
                                                   + (op)->src_pos))
#define TW_LIMIT(op) ((size_t)(op)->count * (op)->src_stride <= (op)->src_n + (op)->src_stride)
    if (!nq || !mq || o->count & 3u || p->count & 3u || o->src_stride != p->src_stride
            || o->src_pos != p->src_pos || o->src_pos + 12u > o->src_stride
            || !TW_LIMIT(o) || !TW_LIMIT(p)
            || !(d = (float (*)[3])tw_alloc(f, o->count * 12u)))
        return;
    memset(d, 0, o->count * 12u);
    if (order) {        /* all moved about alike: the same quads in order */
        for (i = 0; i < nq; i++)
            for (j = 0; j < 3; j++)
                mean[j] += (TW_V(p, i * 4)[j] - TW_V(o, i * 4)[j]) / nq;
        for (i = 0; i < nq; i++) {
            double e[3];
            for (j = 0; j < 3; j++)
                e[j] = TW_V(p, i * 4)[j] - TW_V(o, i * 4)[j] - mean[j];
            if (sqrt(tw_dot(e, e)) > dev)
                dev = sqrt(tw_dot(e, e));
        }
        order = dev < 1.0 && sqrt(tw_dot(mean, mean)) < TW_NEAR;
    }
    for (i = 0; i < nq; i++) {
        uint32_t best = i;
        double bd = 1e9;
        if (!order) {
            /* the nearest within reach of the next few in the list: puffs keep
             * their order, old ones leave and new ones come */
            for (k = at; k < mq && k < at + 13; k++) {
                const float *a = TW_V(o, i * 4), *b = TW_V(p, k * 4);
                const float *a2 = TW_V(o, i * 4 + 2), *b2 = TW_V(p, k * 4 + 2);
                double e = fabs(a[0] - b[0]) + fabs(a[1] - b[1]) + fabs(a[2] - b[2])
                         + fabs(a2[0] - b2[0]) + fabs(a2[1] - b2[1]) + fabs(a2[2] - b2[2]);
                if (e < bd) {
                    bd = e;
                    best = k;
                }
            }
            if (bd > 6.0)
                continue;
            at = best + 1;
        }
        for (k = 0; k < 4; k++)
            for (j = 0; j < 3; j++) {
                d[i * 4 + k][j] = TW_V(p, best * 4 + k)[j] - TW_V(o, i * 4 + k)[j];
                n += d[i * 4 + k][j] != 0;
            }
    }
    if (n)
        o->dv = d;
}

/* Quads on the screen, each of B's with the one of A's it was. The title keeps
 * its puffs and lamps in slots and writes the live ones in slot order, so the
 * two lists are lined up as wholes: some leave, some come, the order stays.
 * By the nearest alone a dense column of smoke pairs each puff with one that
 * was beside it, and the column shakes between guest frames. What the order
 * leaves over (a lamp that changed its place in the list) then goes to the
 * nearest that also finds it the nearest. */
#define TW_REACH 80.0       /* guest pixels in a guest frame */
#define TW_QUADS 1024       /* the most in one batch, */
#define TW_ASIDE 32         /* how far apart in the lists a pair can be */
#define TW_BAND  16         /* and how far in step with the others */
#define TW_FLATS 1024       /* batches of a frame lined up the same way */

/* The colour's byte that changed most: a puff's fades with its age, a new one
 * in an old one's slot starts over. */
static double tw_flat_tint(const float *a, const float *b)
{
    const uint8_t *x = (const uint8_t *)(a + 3), *y = (const uint8_t *)(b + 3);
    int k, m = 0;
    for (k = 0; k < 4; k++)
        if (abs(x[k] - y[k]) > m)
            m = abs(x[k] - y[k]);
    return m;
}

/* How unlike o's quad i and p's quad k are, `by` being the way the batch goes
 * from o to p. TW_REACH and above: not the same one. */
static double tw_flat_cost(const TwOp *o, uint32_t i, const TwOp *p, uint32_t k,
                           const double *by, double cx, double cy)
{
    const float *a = TW_V(o, i * 4), *a2 = TW_V(o, i * 4 + 2);
    const float *b = TW_V(p, k * 4), *b2 = TW_V(p, k * 4 + 2);
    double ax = a2[0] - a[0], ay = a2[1] - a[1], bx = b2[0] - b[0], by_ = b2[1] - b[1];
    double mx = (a[0] + a2[0]) / 2.0, my = (a[1] + a2[1]) / 2.0;
    double go = fabs((b[0] + b2[0]) / 2.0 - mx - by[0]) + fabs((b[1] + b2[1]) / 2.0 - my - by[1]);
    double sa, lim, e;
    /* what goes by close to the side moves far, mostly out of the picture */
    sa = fabs(ax) + fabs(ay);
    lim = TW_REACH + 0.2 * (fabs(mx - cx) + fabs(my - cy)) + 0.5 * sa;
    /* right before the eye it grows by half in a frame */
    if (sa > 400)
        lim += 1.5 * (sa - 400);
    if (!(go < lim))
        return 1e9;
    e = go + 2 * fabs(hypot(ax, ay) - hypot(bx, by_)) + 0.5 * (fabs(ax - bx) + fabs(ay - by_));
    e *= TW_REACH / lim;
    if (o->src_stride == 24 && !o->src_pos)     /* x y z colour u v */
        e += tw_flat_tint(a, b);
    return e;
}

/* Two lists of n and m lined up in order for the least cost in all; pick[i]:
 * i's partner in the second, or -1. */
typedef double (*TwCostFn)(const void *u, int i, int k);
static int tw_lineup(int n, int m, TwCostFn fn, const void *u, int16_t *pick)
{
    enum { W = 2 * TW_BAND + 1 };
    static uint8_t way[TW_QUADS + 1][W];        /* the presenter's thread only */
    static double row[2][W + 2];
    const double gap = TW_REACH / 2;
    int i, k, b;

    memset(pick, 0xFF, (size_t)n * sizeof *pick);
    if (n > TW_QUADS || abs(n - m) > TW_BAND)
        return 0;
    /* row[i & 1][b + 1] is for the first i and the first k = i + b - TW_BAND */
    for (i = 0; i <= n; i++) {
        double *r = row[i & 1], *q = row[~i & 1];
        r[0] = r[W + 1] = 1e18;
        for (b = 0; b < W; b++) {
            double best = 1e18, e;
            int w = 0;
            k = i + b - TW_BAND;
            if (k >= 0 && k <= m) {
                if (!i && !k)
                    best = 0;
                if (i && k && q[b + 1] < 1e17 && (e = fn(u, i - 1, k - 1)) < TW_REACH
                        && q[b + 1] + e < best) {
                    best = q[b + 1] + e;
                    w = 1;
                }
                if (i && q[b + 2] + gap < best) {
                    best = q[b + 2] + gap;
                    w = 2;
                }
                if (k && r[b] + gap < best) {
                    best = r[b] + gap;
                    w = 3;
                }
            }
            r[b + 1] = best;
            way[i][b] = (uint8_t)w;
        }
    }
    for (i = n, k = m; i > 0 || k > 0;) {
        int w = way[i][k - i + TW_BAND];
        if (w == 1)
            pick[--i] = (int16_t)--k;
        else if (w == 2)
            i--;
        else if (w == 3)
            k--;
        else
            break;
    }
    return 1;
}

typedef struct { const TwOp *o, *p; double by[2], cx, cy; } TwFlatPair;

static double tw_flat_fn(const void *u, int i, int k)
{
    const TwFlatPair *q = (const TwFlatPair *)u;
    return tw_flat_cost(q->o, (uint32_t)i, q->p, (uint32_t)k, q->by, q->cx, q->cy) + 0.05 * abs(k - i);
}

static int tw_cmpd(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static void tw_flat(TwFrame *f, TwOp *o, const TwOp *p)
{
    static int16_t pick[TW_QUADS], back[TW_QUADS];      /* the presenter's thread only */
    static double cost[TW_QUADS], mid[2][TW_QUADS];
    int nq = (int)(o->count / 4u), mq = (int)(p->count / 4u), i, k, j, v, n = 0, pass, more = 1;
    int got = 0;
    TwFlatPair u = { o, p, { 0, 0 }, f->w * 0.5, f->h * 0.5 };
    float (*d)[3];

    if (nq > TW_QUADS || mq > TW_QUADS || !(d = (float (*)[3])tw_alloc(f, o->count * 12u)))
        return;
    memset(d, 0, o->count * 12u);
    /* again without the way they all went, when that was far */
    for (pass = 0; pass < 2; pass++) {
        if (!tw_lineup(nq, mq, tw_flat_fn, &u, pick) || pass || nq < 3)
            break;
        for (i = got = 0; i < nq; i++)
            if (pick[i] >= 0) {
                for (j = 0; j < 2; j++)
                    mid[j][got] = (TW_V(p, pick[i] * 4)[j] + TW_V(p, pick[i] * 4 + 2)[j]
                                   - TW_V(o, i * 4)[j] - TW_V(o, i * 4 + 2)[j]) / 2.0;
                got++;
            }
        if (got < 3)
            break;
        for (j = 0; j < 2; j++) {
            qsort(mid[j], (size_t)got, sizeof mid[j][0], tw_cmpd);
            u.by[j] = mid[j][got / 2];
        }
        if (fabs(u.by[0]) + fabs(u.by[1]) < 2)
            break;
    }
    memset(back, 0xFF, (size_t)mq * sizeof *back);
    for (i = 0; i < nq; i++)
        if (pick[i] >= 0)
            back[pick[i]] = (int16_t)i;
    /* back[k] >= 0: taken. A quad whose choice preferred another one looks
     * again among those left. */
    for (pass = 0; pass < 4 && more; pass++) {
        static int16_t want[TW_QUADS];
        more = 0;
        memset(want, 0xFF, (size_t)mq * sizeof *want);
        for (i = 0; i < nq; i++) {
            double e, bd = TW_REACH;
            int best = -1;
            if (pick[i] >= 0)
                continue;
            for (k = i > TW_ASIDE ? i - TW_ASIDE : 0; k < mq && k <= i + TW_ASIDE; k++)
                if (back[k] < 0 && (e = tw_flat_fn(&u, i, k)) < bd) {
                    bd = e;
                    best = k;
                }
            if (best < 0)
                continue;
            if (want[best] < 0 || bd < cost[best]) {
                more |= want[best] >= 0;
                want[best] = (int16_t)i;
                cost[best] = bd;
            } else {
                more = 1;
            }
        }
        for (k = 0; k < mq; k++)
            if (want[k] >= 0) {
                back[k] = want[k];
                pick[want[k]] = (int16_t)k;
            }
    }
    for (i = got = 0; i < nq; i++)
        for (v = 0; pick[i] >= 0 && v < 4; v++) {
            got += !v;
            for (j = 0; j < 3; j++) {
                d[i * 4 + v][j] = TW_V(p, pick[i] * 4 + v)[j] - TW_V(o, i * 4 + v)[j];
                n += d[i * 4 + v][j] != 0;
            }
        }
    /* A new puff goes along with the one next to it: standing still in a
     * column that moves across the picture it would jump. */
    for (i = 0; nq >= 8 && got * 2 >= nq && i < nq; i++) {
        const float *a = TW_V(o, i * 4), *a2 = TW_V(o, i * 4 + 2);
        double bd = 40 + 0.5 * (fabs(a2[0] - a[0]) + fabs(a2[1] - a[1])), e;
        int best = -1;
        if (pick[i] >= 0 || bd > 240)
            continue;
        for (k = 0; k < nq; k++) {
            const float *b = TW_V(o, k * 4), *b2 = TW_V(o, k * 4 + 2);
            if (pick[k] < 0)
                continue;
            e = (fabs(a[0] + a2[0] - b[0] - b2[0]) + fabs(a[1] + a2[1] - b[1] - b2[1])) / 2;
            if (e < bd) {
                bd = e;
                best = k;
            }
        }
        for (v = 0; best >= 0 && v < 4; v++)
            for (j = 0; j < 3; j++)
                d[i * 4 + v][j] = (d[best * 4][j] + d[best * 4 + 2][j]) / 2;
    }
    if (n)
        o->dv = d;
}

static int tw_flat_ok(const TwOp *o)
{
    return o->flat && o->src && o->count >= 4 && !(o->count & 3u)
        && o->src_pos + 12u <= o->src_stride && TW_LIMIT(o);
}

typedef struct { const TwFrame *f, *a; const int16_t *fi, *ai; } TwFlatLists;

/* Two batches: a few quads of the one against those about the same place in
 * the other. */
static double tw_flats_fn(const void *u, int x, int y)
{
    const TwFlatLists *l = (const TwFlatLists *)u;
    const TwOp *o = &l->f->op[l->fi[x]], *p = &l->a->op[l->ai[y]];
    static const double still[2] = { 0, 0 };
    int nq = (int)(o->count / 4u), mq = (int)(p->count / 4u), i, k, s, ns = nq < 6 ? nq : 6;
    double all = 0;

    if (memcmp(p->key, o->key, sizeof o->key) || p->src_stride != o->src_stride
            || p->src_pos != o->src_pos || memcmp(&p->vp, &o->vp, sizeof o->vp))
        return 1e9;
    for (s = 0; s < ns; s++) {
        double best = TW_REACH * 1.5, e;
        i = ns < 2 ? 0 : s * (nq - 1) / (ns - 1);
        for (k = i > 3 ? i - 3 : 0; k < mq && k <= i + 3; k++)
            if ((e = tw_flat_cost(o, (uint32_t)i, p, (uint32_t)k, still, l->f->w * 0.5, l->f->h * 0.5)) < best)
                best = e;
        all += best / ns;
    }
    return all + 2 * abs(nq - mq);
}

/* The screen's own batches, after the world's: used[] is shared. */
static void tw_flats(TwFrame *f, const TwFrame *a, uint8_t *used)
{
    static int16_t fi[TW_FLATS], ai[TW_FLATS], pick[TW_FLATS];  /* the presenter's thread only */
    TwFlatLists l = { f, a, fi, ai };
    int i, j, n = 0, m = 0;

    for (i = 0; i < f->n && n < TW_FLATS; i++)
        if (f->op[i].kind == TW_DRAW && tw_flat_ok(&f->op[i]))
            fi[n++] = (int16_t)i;
    for (j = 0; j < a->n && m < TW_FLATS; j++)
        if (a->op[j].kind == TW_DRAW && !used[j] && tw_flat_ok(&a->op[j]))
            ai[m++] = (int16_t)j;
    tw_lineup(n, m, tw_flats_fn, &l, pick);
    for (i = 0; i < n; i++)
        if (pick[i] >= 0)
            used[ai[pick[i]]] = 1;
    for (i = 0; i < n; i++) {       /* those that changed places */
        double best = TW_REACH, e;
        int hit = -1;
        if (pick[i] >= 0)
            continue;
        for (j = i > 40 ? i - 40 : 0; j < m && j <= i + 40; j++)
            if (!used[ai[j]] && (e = tw_flats_fn(&l, i, j)) < best) {
                best = e;
                hit = j;
            }
        if (hit >= 0) {
            used[ai[hit]] = 1;
            pick[i] = (int16_t)hit;
        }
    }
    for (i = 0; i < n; i++)
        if (pick[i] >= 0)
            tw_flat(f, &f->op[fi[i]], &a->op[ai[pick[i]]]);
}

/* The rows this title's programs give a meaning a straight line would break:
 *
 *   c[61]           the sun's direction, in the object's own space for wheels
 *                   and scenery: it turns against the object (halfway through
 *                   a straight line a fast wheel's light would be gone)
 *   c[88..90]       object to world, for normals and reflections: it turns
 *   c[168..174]     the three lamps nearest to a car: a falloff each, then
 *                   position and colour in pairs. A lamp changes its place in
 *                   the list as the car passes, or leaves it for another one.
 *                   Lamps stand still, so the list is B's then
 *   c[54..55]       the plane a part leans from: another part's when it jumps */
enum { TW_SPIN_LIGHT = 1, TW_SPIN_DIR = 2, TW_SPIN_WORLD = 4 };

static double tw_rowd(const float *a, const float *b)
{
    double x = (double)a[0] - b[0], y = (double)a[1] - b[1], z = (double)a[2] - b[2];
    return sqrt(x * x + y * y + z * z);
}

/* The light of row 61 at t, from the turn the object still has to make. */
static void tw_light(const TwOp *o, double t, double *l)
{
    double q[4], qi[4], d[4], b[3] = { o->c[61][0], o->c[61][1], o->c[61][2] };
    tw_slerp(o->q0, o->q1, t, q);
    tw_qconj(q, qi);
    tw_qmul(qi, o->q1, d);
    tw_qrot(d, b, l);
}

/* c[88..90] of a and b as rotations: the turn between them, or 0. */
static int tw_world(const float (*a)[4], const float (*b)[4], double *q)
{
    double m[3][3], sa = 0, sb = 0, det;
    int i, k, j;
    for (i = 0; i < 3; i++)
        for (k = 0; k < 3; k++) {
            sa += (double)a[88 + i][k] * a[88 + i][k];
            sb += (double)b[88 + i][k] * b[88 + i][k];
        }
    if (!(sa > 1e-6) || !(fabs(sb / sa - 1) < 0.02))
        return 0;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            for (m[i][j] = 0, k = 0; k < 3; k++)
                m[i][j] += b[88 + i][k] * a[88 + j][k] * 3.0 / sa;
    det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
        - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
        + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
    for (i = 0; i < 3; i++) {
        double n = m[i][0] * m[i][0] + m[i][1] * m[i][1] + m[i][2] * m[i][2];
        if (!(fabs(n - 1) < 0.02))
            return 0;
    }
    if (!(fabs(det - 1) < 0.03))
        return 0;
    tw_matq(m, q);
    return 1;
}

/* The constants besides the matrix: which rows of b's differ from a's. */
static void tw_rows(TwFrame *f, TwOp *o, const TwOp *p)
{
    int i, k, lamps = 0, lean;
    o->nrow = 0;
    o->spin = 0;
    if (o->c == p->c || !(o->row = (uint8_t *)tw_alloc(f, TW_VPC)))
        return;
    for (i = 169; i <= 173; i += 2)
        lamps |= !(tw_rowd(o->c[i], p->c[i]) < 2);
    lean = !(tw_rowd(o->c[54], p->c[54]) < 1);
    if (memcmp(o->c[61], p->c[61], 12)) {
        double l[3], d[3], n;
        tw_light(o, 0, l);
        for (k = 0; k < 3; k++)
            d[k] = l[k] - p->c[61][k];
        n = sqrt(tw_dot(l, l));
        if (n > 0.5 && n < 1.5)
            o->spin |= sqrt(tw_dot(d, d)) < 0.15 ? TW_SPIN_LIGHT : TW_SPIN_DIR;
    }
    if (memcmp(o->c[88], p->c[88], 48) && tw_world(p->c, o->c, o->wq))
        o->spin |= TW_SPIN_WORLD;
    for (i = 0; i < TW_VPC; i++) {
        if ((i >= 72 && i < 76) || !memcmp(o->c[i], p->c[i], 16))
            continue;
        if ((lamps && i >= 168 && i <= 174) || (lean && (i == 54 || i == 55))
                || (o->spin & (TW_SPIN_LIGHT | TW_SPIN_DIR) && i == 61)
                || (o->spin & TW_SPIN_WORLD && i >= 88 && i <= 90))
            continue;
        for (k = 0; k < 4; k++) {
            float a = p->c[i][k], b = o->c[i][k];
            /* a texture offset that went round */
            if (!isfinite(a) || !isfinite(b)
                    || (i == 32 && fabsf(a) <= 1 && fabsf(b) <= 1 && fabsf(a - b) > 0.5f))
                break;
        }
        if (k == 4)
            o->row[o->nrow++] = (uint8_t)i;
    }
    if (o->nrow || o->spin)
        o->c0 = p->c;
}

static double tw_cdiff(const TwOp *a, const TwOp *b)
{
    double e = 0;
    int i, k;
    for (i = 1; i < 71; i++)
        if (memcmp(a->c[i], b->c[i], 16))
            for (k = 0; k < 4; k++) {
                double d = fabs((double)a->c[i][k] - b->c[i][k]);
                e += d < 1 ? d : 1;
            }
    return e;
}

static uint32_t tw_hash(const uint32_t *k)
{
    uint32_t h = 0x811C9DC5u;
    int i;
    for (i = 0; i < 4; i++)
        h = (h ^ k[i]) * 0x01000193u;
    return (h ^ h >> 15) & 1023u;
}

/* How B's draws come out of A's. On the presenter's thread, once per frame. */
static void tw_match(TwFrame *f, TwFrame *a)
{
    static int head[1024];
    static uint8_t used[8192];
    int i, j, k;

    f->matched = 0;
    f->ncam = 0;
    if (!a || !a->replay || !f->replay || a->w != f->w || a->h != f->h || a->pad != f->pad
            || a->hw != f->hw || a->n > (int)sizeof used)
        return;
    memset(head, 0xFF, sizeof head);
    memset(used, 0, (size_t)a->n);
    for (i = a->n - 1; i >= 0; i--) {
        TwOp *o = &a->op[i];
        o->next = -1;
        if (o->kind == TW_DRAW && o->mvp && (o->posed || (o->posed = tw_pose(o->c, &o->p1)))) {
            uint32_t h = tw_hash(o->key);
            o->next = head[h];
            head[h] = i;
        }
    }
    /* The cameras: for each viewport the transform most batches found once
     * in A and once in B agree on. */
    {
        static struct { int op, view; double q[4], t[3], rx, ry; } v[256];
        int nv = 0, view[TW_CAMS], m;
        for (i = 0; i < f->n; i++) {
            TwOp *o = &f->op[i];
            int hit = -1, more = 0;
            o->cam = -1;
            o->posed = o->kind == TW_DRAW && o->mvp && tw_pose(o->c, &o->p1);
            if (!o->posed)
                continue;
            for (k = 0; k < f->ncam && !tw_same_view(o, &f->op[view[k]]); k++)
                ;
            if (k == f->ncam) {
                if (k == TW_CAMS)
                    continue;
                view[f->ncam++] = i;
                memset(&f->cam[k], 0, sizeof f->cam[k]);
            }
            o->cam = k;
            for (j = head[tw_hash(o->key)]; j >= 0; j = a->op[j].next)
                if (!memcmp(a->op[j].key, o->key, sizeof o->key)
                        && tw_same_view(o, &a->op[j])) {
                    hit = j;
                    more++;
                }
            if (more == 1 && nv < 256) {
                v[nv].op = i;
                v[nv].view = k;
                v[nv].rx = a->op[hit].p1.sx / o->p1.sx;
                v[nv].ry = a->op[hit].p1.sy / o->p1.sy;
                tw_rel(&a->op[hit].p1, &o->p1, v[nv].q, v[nv].t);
                nv++;
            }
        }
        for (k = 0; k < f->ncam; k++) {
            int best = 0, at = -1;
            for (i = 0; i < nv; i++) {
                if (v[i].view != k)
                    continue;
                for (m = 0, j = 0; j < nv; j++)
                    m += v[j].view == k && tw_dist(v[i].t, v[j].t) < 0.15
                         && tw_angle(v[i].q, v[j].q) < 2e-3;
                if (m > best) {
                    best = m;
                    at = i;
                }
            }
            if (at < 0)
                continue;
            {
                TwCam *c = &f->cam[k];
                double qc[4], neg[3];
                static const double id[4] = { 1, 0, 0, 0 };
                memcpy(c->q, v[at].q, sizeof c->q);
                c->rx = v[at].rx;
                c->ry = v[at].ry;
                tw_qconj(c->q, qc);
                for (m = 0; m < 3; m++)
                    neg[m] = -v[at].t[m];
                tw_qrot(qc, neg, c->p);         /* where B's eye is in A's view */
                c->ok = sqrt(tw_dot(c->p, c->p)) < TW_CUT_T && tw_angle(id, c->q) < TW_CUT_R;
            }
        }
    }
    for (i = 0; i < f->n; i++) {
        TwOp *o = &f->op[i];
        const TwCam *c = o->cam >= 0 ? &f->cam[o->cam] : NULL;
        double qc[4], r[3], best = 1e9;
        int hit = -1, many = 0;

        o->moved = 0;
        o->c0 = NULL;
        o->dv = NULL;
        o->nrow = 0;
        o->spin = 0;
        if (!o->posed || !c || !c->ok)
            continue;
        /* its place in A's view space, the camera's motion taken out */
        tw_qconj(c->q, qc);
        tw_qmul(qc, o->p1.q, o->q1);
        tw_qrot(qc, o->p1.t, r);
        for (k = 0; k < 3; k++)
            o->t1[k] = r[k] + c->p[k];
        memcpy(o->q0, o->q1, sizeof o->q0);
        memcpy(o->t0, o->t1, sizeof o->t0);
        o->sx0 = o->p1.sx * c->rx;
        o->sy0 = o->p1.sy * c->ry;
        o->moved = 1;
        for (j = head[tw_hash(o->key)]; j >= 0; j = a->op[j].next)
            many += !used[j] && !memcmp(a->op[j].key, o->key, sizeof o->key);
        for (j = head[tw_hash(o->key)]; j >= 0; j = a->op[j].next) {
            const TwOp *p = &a->op[j];
            double e;
            if (used[j] || memcmp(p->key, o->key, sizeof o->key) || !tw_same_view(o, p)
                    || (p->p1.sy < 0) != (o->p1.sy < 0))
                continue;
            e = tw_dist(p->p1.t, o->t1);
            /* or it goes with the camera (the sky, the player's car), which
             * can be farther than that when a frame came late */
            if ((e > TW_NEAR && tw_dist(p->p1.t, o->p1.t) > TW_WITH) || fabs(p->p1.s / o->p1.s - 1) > 0.05)
                continue;
            if (many > 1) {
                e += tw_angle(p->p1.q, o->q1);
                if (e < best)
                    e += 0.5 * tw_cdiff(p, o);
            }
            if (e < best) {
                best = e;
                hit = j;
            }
        }
        if (hit < 0)
            continue;
        used[hit] = 1;
        {
            const TwOp *p = &a->op[hit];
            /* what stands still does so exactly */
            if (tw_dist(p->p1.t, o->t1) > 0.004 + 2e-5 * sqrt(tw_dot(o->t1, o->t1))
                    || tw_angle(p->p1.q, o->q1) > 4e-4) {
                memcpy(o->q0, p->p1.q, sizeof o->q0);
                memcpy(o->t0, p->p1.t, sizeof o->t0);
            }
            o->sx0 = p->p1.sx;
            o->sy0 = p->p1.sy;
            tw_rows(f, o, p);
            if (o->src && p->src)
                tw_sprites(f, o, p);
        }
    }
    for (k = 0; k < f->ncam; k++)
        f->matched |= f->cam[k].ok;
    if (f->matched)
        tw_flats(f, a, used);
}

/* o's constants at t (0: A's, 1: B's). */
static void tw_consts(const TwFrame *f, const TwOp *o, double t, float (*c)[4])
{
    const TwCam *cam = &f->cam[o->cam];
    static const double id[4] = { 1, 0, 0, 0 };
    double qo[4], qc[4], q[4], v[3], tr[3], m[3][3], sx, sy, s = o->p1.s;
    uint32_t i;
    int k;

    memcpy(c, o->c, TW_VPC * 16u);
    for (i = 0; i < o->nrow; i++) {
        const float *x = o->c0[o->row[i]], *y = o->c[o->row[i]];
        for (k = 0; k < 4; k++)
            c[o->row[i]][k] = x[k] + (y[k] - x[k]) * (float)t;
    }
    if (o->spin & TW_SPIN_LIGHT) {
        tw_light(o, t, v);
        for (k = 0; k < 3; k++)
            c[61][k] = (float)v[k];
    } else if (o->spin & TW_SPIN_DIR) {
        double n0 = 0, n = 0;
        for (k = 0; k < 3; k++) {
            v[k] = o->c0[61][k] + ((double)o->c[61][k] - o->c0[61][k]) * t;
            n += v[k] * v[k];
            n0 += (double)o->c[61][k] * o->c[61][k];
        }
        for (k = 0; k < 3; k++)
            c[61][k] = n > 1e-3 ? (float)(v[k] * sqrt(n0 / n)) : o->c[61][k];
    }
    if (o->spin & TW_SPIN_WORLD) {      /* c = turn(t) * A's, the origin straight */
        tw_slerp(id, o->wq, t, q);
        for (k = 0; k < 3; k++) {
            double x[3] = { o->c0[88][k], o->c0[89][k], o->c0[90][k] };
            tw_qrot(q, x, v);
            c[88][k] = (float)v[0];
            c[89][k] = (float)v[1];
            c[90][k] = (float)v[2];
        }
        for (k = 88; k < 91; k++)
            c[k][3] = (float)(o->c0[k][3] + ((double)o->c[k][3] - o->c0[k][3]) * t);
    }
    tw_slerp(o->q0, o->q1, t, qo);
    tw_slerp(id, cam->q, t, qc);
    for (k = 0; k < 3; k++)
        v[k] = o->t0[k] + (o->t1[k] - o->t0[k]) * t - cam->p[k] * t;
    tw_qmul(qc, qo, q);
    tw_qrot(qc, v, tr);
    tw_qmat(q, m);
    sx = o->sx0 + (o->p1.sx - o->sx0) * t;
    sy = o->sy0 + (o->p1.sy - o->sy0) * t;
    for (k = 0; k < 3; k++) {
        c[72][k] = (float)(sx * s * m[0][k]);
        c[73][k] = (float)(sy * s * m[1][k]);
        c[74][k] = (float)(o->p1.a * s * m[2][k]);
        c[75][k] = (float)(s * m[2][k]);
    }
    c[72][3] = (float)(sx * tr[0]);
    c[73][3] = (float)(sy * tr[1]);
    c[74][3] = (float)(o->p1.a * tr[2] + o->p1.b);
    c[75][3] = (float)tr[2];
}

/* ---- the presenter's side --------------------------------------------------- */

/* A picture's commands and the memory it writes: uniform buffers, sprites. */
typedef struct {
    VkCommandPool pool;
    VkCommandBuffer cb;
    VkSemaphore acq;
    Chunk up;
    uint32_t at;
    uint64_t val;           /* on s_tw_tl when the GPU is done with it */
    uint64_t serial;        /* the newest frame it drew from */
} TwSlot;
static TwSlot      s_tw_slot[TW_SLOTS];
static VkSemaphore s_tw_tl;
static uint64_t    s_tw_val, s_tw_shown;

static int tw_wait(uint64_t v)
{
    VkSemaphoreWaitInfo wi = { VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO };
    wi.semaphoreCount = 1;
    wi.pSemaphores = &s_tw_tl;
    wi.pValues = &v;
    return !v || vkWaitSemaphores(s_dev, &wi, 2000000000ull) == VK_SUCCESS;
}

static void *tw_up(TwSlot *s, uint32_t n, VkBuffer *b, VkDeviceSize *off)
{
    uint32_t al = (uint32_t)s_props.limits.minUniformBufferOffsetAlignment;
    void *p;
    if (al < 64)
        al = 64;
    s->at = (s->at + al - 1) / al * al;
    if (s->at + n > s->up.size)
        return NULL;
    p = s->up.p + s->at;
    *b = s->up.buf;
    *off = s->at;
    s->at += n;
    return p;
}

static void tw_barrier(VkCommandBuffer c, VkImage im, int depth, VkImageLayout from,
                       VkImageLayout to, VkPipelineStageFlags2 ss, VkAccessFlags2 sa,
                       VkPipelineStageFlags2 ds, VkAccessFlags2 da)
{
    VkImageMemoryBarrier2 b = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
    VkDependencyInfo di = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
    b.srcStageMask = ss;
    b.srcAccessMask = sa;
    b.dstStageMask = ds;
    b.dstAccessMask = da;
    b.oldLayout = from;
    b.newLayout = to;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = im;
    b.subresourceRange.aspectMask = depth
        ? VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    b.subresourceRange.levelCount = b.subresourceRange.layerCount = 1;
    di.imageMemoryBarrierCount = 1;
    di.pImageMemoryBarriers = &b;
    vkCmdPipelineBarrier2(c, &di);
}

static void tw_pass(VkCommandBuffer c, VkImageView col, VkImageView dep, uint32_t w, uint32_t h,
                    int clear)
{
    VkRenderingAttachmentInfo ca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingAttachmentInfo da = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingInfo ri = { VK_STRUCTURE_TYPE_RENDERING_INFO };
    ca.imageView = col;
    ca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    ca.loadOp = clear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
    ca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    ca.clearValue.color.float32[3] = 1.0f;
    ri.renderArea.extent.width = w;
    ri.renderArea.extent.height = h;
    ri.layerCount = 1;
    ri.colorAttachmentCount = 1;
    ri.pColorAttachments = &ca;
    if (dep) {
        da.imageView = dep;
        da.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        da.loadOp = ca.loadOp;
        da.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        da.clearValue.depthStencil.depth = 1.0f;
        ri.pDepthAttachment = ri.pStencilAttachment = &da;
    }
    vkCmdBeginRendering(c, &ri);
}

/* f's picture at t into f->col. */
static void tw_replay(TwSlot *s, const TwFrame *f, double t)
{
    static const VkStencilOp sops[8] = {
        VK_STENCIL_OP_KEEP, VK_STENCIL_OP_ZERO, VK_STENCIL_OP_REPLACE,
        VK_STENCIL_OP_INCREMENT_AND_CLAMP, VK_STENCIL_OP_DECREMENT_AND_CLAMP,
        VK_STENCIL_OP_INVERT, VK_STENCIL_OP_INCREMENT_AND_WRAP, VK_STENCIL_OP_DECREMENT_AND_WRAP };
    const VkStencilFaceFlags both = VK_STENCIL_FACE_FRONT_AND_BACK;
    VkCommandBuffer c = s->cb;
    const TwOp *l = NULL;               /* the last draw, whose state stands */
    VkDescriptorBufferInfo ub[UB_N];
    int i, k, depth = 1, open = 0;

    memset(ub, 0xFF, sizeof ub);
    tw_barrier(c, f->col->img, 0, VK_IMAGE_LAYOUT_UNDEFINED,
               VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
               VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT
               | VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
    tw_barrier(c, f->dep->img, 1, VK_IMAGE_LAYOUT_UNDEFINED,
               VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
               VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
               VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
               VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT
               | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
               VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT
               | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
    for (i = 0; i < f->n; i++) {
        const TwOp *o = &f->op[i];
        VkWriteDescriptorSet w[UB_N + 8];
        VkDescriptorImageInfo ii[8];
        VkDescriptorBufferInfo now[UB_N];
        VkBuffer vb[NV2A_VS_MAX_INPUTS];
        VkDeviceSize off[NV2A_VS_MAX_INPUTS];
        uint32_t n = 0, a, b;

        if (!open || depth != o->depth) {
            VkMemoryBarrier2 mb = { VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 };
            VkDependencyInfo di = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
            if (open) {
                vkCmdEndRendering(c);
                mb.srcStageMask = mb.dstStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
                mb.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
                mb.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
                di.memoryBarrierCount = 1;
                di.pMemoryBarriers = &mb;
                vkCmdPipelineBarrier2(c, &di);
            } else {                    /* both cleared, whoever comes first */
                tw_pass(c, f->col->att, f->dep->att, f->hw, f->hh, 1);
                if (!o->depth)
                    vkCmdEndRendering(c);
            }
            if (open || !o->depth)
                tw_pass(c, f->col->att, o->depth ? f->dep->att : VK_NULL_HANDLE, f->hw, f->hh, 0);
            open = 1;
            depth = o->depth;
        }
        if (o->kind == TW_CLEAR) {
            vkCmdClearAttachments(c, 1, &o->att, 1, &o->rect);
            continue;
        }
        if (!l || l->pipe != o->pipe)
            vkCmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, o->pipe);
        if (!l || memcmp(&l->vp, &o->vp, sizeof o->vp))
            vkCmdSetViewport(c, 0, 1, &o->vp);
        if (!l || memcmp(&l->sr, &o->sr, sizeof o->sr)) {
            VkRect2D sr = o->sr;
            if (f->root && f->hw > f->hh) {     /* only the face, not the wide view's sides */
                int32_t x0 = (int32_t)(f->hw - f->hh) / 2, x1 = x0 + (int32_t)f->hh;
                int32_t e = sr.offset.x + (int32_t)sr.extent.width;
                sr.offset.x = sr.offset.x > x0 ? sr.offset.x : x0;
                e = e < x1 ? e : x1;
                sr.extent.width = e > sr.offset.x ? (uint32_t)(e - sr.offset.x) : 0;
            }
            vkCmdSetScissor(c, 0, 1, &sr);
        }
        if (!l || memcmp(l->bf, o->bf, sizeof o->bf))
            vkCmdSetBlendConstants(c, o->bf);
        if (!l || memcmp(l->bias, o->bias, sizeof o->bias) || l->bias_on != o->bias_on) {
            vkCmdSetDepthBiasEnable(c, (VkBool32)o->bias_on);
            vkCmdSetDepthBias(c, o->bias[0], 0.0f, o->bias[1]);
        }
        if (!l || l->cull != o->cull)
            vkCmdSetCullMode(c, o->cull == 0 ? VK_CULL_MODE_NONE : o->cull == 1
                                ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_FRONT_BIT);
        if (!l || l->front != o->front)
            vkCmdSetFrontFace(c, o->front ? VK_FRONT_FACE_COUNTER_CLOCKWISE
                                          : VK_FRONT_FACE_CLOCKWISE);
        if (!l || l->zt != o->zt)
            vkCmdSetDepthTestEnable(c, (VkBool32)o->zt);
        if (!l || l->zw != o->zw)
            vkCmdSetDepthWriteEnable(c, (VkBool32)o->zw);
        if (!l || l->zf != o->zf)
            vkCmdSetDepthCompareOp(c, (VkCompareOp)o->zf);
        if (!l || l->st != o->st)
            vkCmdSetStencilTestEnable(c, (VkBool32)o->st);
        if (!l || l->sop != o->sop || l->srm != o->srm || l->swm != o->swm || l->sref != o->sref) {
            vkCmdSetStencilOp(c, both, sops[o->sop & 7], sops[o->sop >> 8 & 7],
                              sops[o->sop >> 4 & 7], (VkCompareOp)(o->sop >> 12 & 7));
            vkCmdSetStencilCompareMask(c, both, (uint32_t)o->srm);
            vkCmdSetStencilWriteMask(c, both, (uint32_t)o->swm);
            vkCmdSetStencilReference(c, both, (uint32_t)o->sref);
        }
        memcpy(now, o->ub, sizeof now);
        memcpy(vb, o->vb, sizeof vb);
        memcpy(off, o->off, sizeof off);
        if (t < 1 && f->matched && (o->moved || o->dv)) {
            void *p = !o->moved ? NULL : tw_up(s, TW_VPC * 16u, &now[UB_CONSTS].buffer, &now[UB_CONSTS].offset);
            if (p) {
                float tmp[TW_VPC][4];
                tw_consts(f, o, t, tmp);
                memcpy(p, tmp, sizeof tmp);
            } else if (o->moved) {
                now[UB_CONSTS] = o->ub[UB_CONSTS];
            }
            if (o->dv) {
                VkBuffer nb;
                VkDeviceSize at;
                uint8_t *q = (uint8_t *)tw_up(s, o->src_n, &nb, &at);
                float back = (float)(1 - t);
                if (q) {
                    memcpy(q, o->src, o->src_n);
                    for (a = 0; a < o->count; a++) {
                        const float *x = TW_V(o, a);
                        float *y = (float *)(void *)(q + (size_t)a * o->src_stride + o->src_pos);
                        for (k = 0; k < 3; k++)
                            y[k] = x[k] + o->dv[a][k] * back;
                    }
                    for (k = 0; k < NV2A_VS_MAX_INPUTS; k++)
                        if (o->own >> k & 1) {
                            vb[k] = nb;
                            off[k] = at + (o->off[k] - o->src_at);
                        }
                }
            }
        }
        memset(w, 0, sizeof w);
        for (k = 0; k < UB_N; k++)
            if (o->ubs >> k & 1 && memcmp(&ub[k], &now[k], sizeof ub[k])) {
                ub[k] = now[k];
                w[n].dstBinding = (uint32_t)k;
                w[n].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
                w[n++].pBufferInfo = &now[k];
            }
        for (k = 0; k < 4; k++) {
            if (!l || l->view[k] != o->view[k] || l->layout[k] != o->layout[k]) {
                ii[k].imageView = o->view[k];
                ii[k].imageLayout = o->layout[k];
                ii[k].sampler = VK_NULL_HANDLE;
                w[n].dstBinding = VK_DXC_PS_T + (uint32_t)k;
                w[n].descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
                w[n++].pImageInfo = &ii[k];
            }
            if (!l || l->smp[k] != o->smp[k]) {
                ii[4 + k].imageView = VK_NULL_HANDLE;
                ii[4 + k].imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
                ii[4 + k].sampler = o->smp[k];
                w[n].dstBinding = VK_DXC_PS_S + (uint32_t)k;
                w[n].descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER;
                w[n++].pImageInfo = &ii[4 + k];
            }
        }
        for (a = 0; a < n; a++) {
            w[a].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            w[a].descriptorCount = 1;
        }
        if (n)
            vkCmdPushDescriptorSetKHR(c, VK_PIPELINE_BIND_POINT_GRAPHICS, s_layout, 0, n, w);
        for (a = 0; a < NV2A_VS_MAX_INPUTS; a = b) {
            b = a + 1;
            if (!(o->vbs >> a & 1))
                continue;
            while (b < NV2A_VS_MAX_INPUTS && o->vbs >> b & 1)
                b++;
            vkCmdBindVertexBuffers2(c, a, b - a, vb + a, off + a, NULL, o->stride + a);
        }
        if (!l || l->ib != o->ib)
            vkCmdBindIndexBuffer(c, o->ib, 0, VK_INDEX_TYPE_UINT32);
        vkCmdDrawIndexed(c, o->nidx, 1, o->first, 0, 0);
        l = o;
    }
    if (open)
        vkCmdEndRendering(c);
    tw_barrier(c, f->col->img, 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
               VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
               VK_ACCESS_2_SHADER_SAMPLED_READ_BIT);
}
#undef TW_V

/* The cube map at t: each face drawn again and copied into its layer. */
static void tw_faces(TwSlot *s, const TwFrame *f, double t)
{
    int k;
    for (k = 0; k < 6; k++) {
        const TwFrame *a = &f->face[k];
        VkImageMemoryBarrier2 b[2];
        VkDependencyInfo di = { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
        VkImageCopy r;
        if (!a->replay || a->hh != s_tw.cube->w)
            continue;
        tw_replay(s, a, t);
        memset(b, 0, sizeof b);
        b[0].sType = b[1].sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
        b[0].srcQueueFamilyIndex = b[0].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b[0].subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        b[0].subresourceRange.levelCount = b[0].subresourceRange.layerCount = 1;
        b[1] = b[0];
        b[0].image = a->col->img;
        b[0].srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
        b[0].srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
        b[0].dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        b[0].dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT;
        b[0].oldLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        b[0].newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        b[1].image = s_tw.cube->img;
        b[1].subresourceRange.baseArrayLayer = (uint32_t)k;
        b[1].srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        b[1].dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        b[1].dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
        b[1].oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        b[1].newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        di.imageMemoryBarrierCount = 2;
        di.pImageMemoryBarriers = b;
        vkCmdPipelineBarrier2(s->cb, &di);
        memset(&r, 0, sizeof r);
        r.srcSubresource.aspectMask = r.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        r.srcSubresource.layerCount = r.dstSubresource.layerCount = 1;
        r.dstSubresource.baseArrayLayer = (uint32_t)k;
        r.srcOffset.x = (int32_t)(a->hw - a->hh) / 2;
        r.extent.width = r.extent.height = a->hh;
        r.extent.depth = 1;
        vkCmdCopyImage(s->cb, a->col->img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, s_tw.cube->img,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        b[1].srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        b[1].srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
        b[1].dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        b[1].dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
        b[1].oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        b[1].newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        di.imageMemoryBarrierCount = 1;
        di.pImageMemoryBarriers = &b[1];
        vkCmdPipelineBarrier2(s->cb, &di);
    }
}

static void tw_desc(VkCommandBuffer c, const void *u, uint32_t n, TwSlot *s, Img *const *im,
                    int nim, VkSampler smp)
{
    VkWriteDescriptorSet w[5];
    VkDescriptorImageInfo ii[4];
    VkDescriptorBufferInfo bi;
    void *p = tw_up(s, n, &bi.buffer, &bi.offset);
    uint32_t k, m = 0;
    if (!p)
        return;
    memcpy(p, u, n);
    bi.range = n;
    memset(w, 0, sizeof w);
    w[m].dstBinding = UB_FULL;
    w[m].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    w[m++].pBufferInfo = &bi;
    for (k = 0; k < (uint32_t)nim; k++) {
        ii[k].imageView = im[k]->view;
        ii[k].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        ii[k].sampler = VK_NULL_HANDLE;
        ii[2 + k].imageView = VK_NULL_HANDLE;
        ii[2 + k].imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        ii[2 + k].sampler = smp;
        w[m].dstBinding = VK_DXC_PS_T + k;
        w[m].descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
        w[m++].pImageInfo = &ii[k];
        w[m].dstBinding = VK_DXC_PS_S + k;
        w[m].descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER;
        w[m++].pImageInfo = &ii[2 + k];
    }
    for (k = 0; k < m; k++) {
        w[k].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        w[k].descriptorCount = 1;
    }
    vkCmdPushDescriptorSetKHR(c, VK_PIPELINE_BIND_POINT_GRAPHICS, s_layout, 0, m, w);
}

static void tw_plain_state(VkCommandBuffer c)
{
    static const float one[4] = { 1, 1, 1, 1 };
    const VkStencilFaceFlags both = VK_STENCIL_FACE_FRONT_AND_BACK;
    vkCmdSetCullMode(c, VK_CULL_MODE_NONE);
    vkCmdSetFrontFace(c, VK_FRONT_FACE_CLOCKWISE);
    vkCmdSetDepthTestEnable(c, VK_FALSE);
    vkCmdSetDepthWriteEnable(c, VK_FALSE);
    vkCmdSetDepthCompareOp(c, VK_COMPARE_OP_ALWAYS);
    vkCmdSetStencilTestEnable(c, VK_FALSE);
    vkCmdSetStencilOp(c, both, VK_STENCIL_OP_KEEP, VK_STENCIL_OP_KEEP, VK_STENCIL_OP_KEEP,
                      VK_COMPARE_OP_ALWAYS);
    vkCmdSetStencilCompareMask(c, both, 0);
    vkCmdSetStencilWriteMask(c, both, 0);
    vkCmdSetStencilReference(c, both, 0);
    vkCmdSetDepthBiasEnable(c, VK_FALSE);
    vkCmdSetDepthBias(c, 0, 0, 0);
    vkCmdSetBlendConstants(c, one);
}

/* The picture and the overlay onto the swapchain image: present_draw and
 * ovl_draw, from what the flip left in f. */
static void tw_compose(TwSlot *s, const TwFrame *f, uint32_t idx)
{
    VkCommandBuffer c = s->cb;
    Img *im[2] = { f->replay ? f->col : f->flat, f->lut };
    int i;

    tw_barrier(c, s_sw_img[idx], 0, VK_IMAGE_LAYOUT_UNDEFINED,
               VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, 0,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
    tw_pass(c, s_sw_view[idx], VK_NULL_HANDLE, s_back_w, s_back_h, 1);
    tw_plain_state(c);
    if (im[0] && f->pipe) {
        struct nv2a_rect r;
        VkRect2D sr;
        VkViewport vp;
        float uv[8];
        int linear;
        present_place(f->w, f->sh, f->hw, f->hh, f->scale, f->pad, f->sw, f->overscan,
                      f->filter, &r, uv, &linear);
        memset(&sr, 0, sizeof sr);
        sr.extent.width = s_back_w;
        sr.extent.height = s_back_h;
        vp.x = (float)r.x;
        vp.y = (float)r.y + (float)r.h;
        vp.width = (float)r.w;
        vp.height = -(float)r.h;
        vp.minDepth = 0;
        vp.maxDepth = 1;
        vkCmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, f->pipe);
        vkCmdSetViewport(c, 0, 1, &vp);
        vkCmdSetScissor(c, 0, 1, &sr);
        tw_desc(c, uv, sizeof uv, s, im, 2, s_full_smp[linear]);
        vkCmdDraw(c, 3, 1, 0, 0);
    }
    if (f->ovl)
        vkCmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, f->ovl);
    for (i = 0; f->ovl && i < f->nls; i++) {
        const struct nv2a_ovl_list *l = &f->ls[i];
        float sx = l->out_w ? (float)s_back_w / (float)l->out_w : 1.0f;
        float sy = l->out_h ? (float)s_back_h / (float)l->out_h : 1.0f;
        float xf[4] = { sx * 2.0f / (float)s_back_w, -sy * 2.0f / (float)s_back_h, -1.0f, 1.0f };
        VkDeviceSize stride = sizeof *l->vtx, voff, ioff;
        VkViewport vp = { 0, (float)s_back_h, (float)s_back_w, -(float)s_back_h, 0, 1 };
        VkBuffer vb, ib;
        void *pv = tw_up(s, l->nvtx * (uint32_t)sizeof *l->vtx, &vb, &voff);
        void *pi = pv ? tw_up(s, l->nidx * (uint32_t)sizeof *l->idx, &ib, &ioff) : NULL;
        uint32_t k;
        if (!pi)
            continue;
        memcpy(pv, l->vtx, l->nvtx * sizeof *l->vtx);
        memcpy(pi, l->idx, l->nidx * sizeof *l->idx);
        vkCmdBindVertexBuffers2(c, 0, 1, &vb, &voff, NULL, &stride);
        vkCmdBindIndexBuffer(c, ib, ioff, VK_INDEX_TYPE_UINT16);
        vkCmdSetViewport(c, 0, 1, &vp);
        for (k = 0; k < l->ncmd; k++) {
            VkRect2D sr;
            if (!f->limg[i][k] || !ovl_clip(&l->cmd[k], sx, sy, &sr))
                continue;
            vkCmdSetScissor(c, 0, 1, &sr);
            tw_desc(c, xf, sizeof xf, s, &f->limg[i][k], 1, s_full_smp[1]);
            vkCmdDrawIndexed(c, l->cmd[k].count, 1, l->cmd[k].first, 0, 0);
        }
    }
    vkCmdEndRendering(c);
}

/* RECOMP_DEBUG=d3d11_dump: the pictures the display gets. The first of
 * every 60 guest frames, as without this thread, and with
 * RECOMP_DEBUG=tween_dump=first:count that many in a row from a picture. */
static Chunk s_tw_shot;

static int tw_shot_wanted(const TwFrame *f, char *path, size_t n)
{
    static uint64_t last;
    const char *prefix = recomp_env(RENV_D3D11_DUMP);
    if (!prefix || !s_sw_read)
        return 0;
    if (s_tw_count) {
        if (f->serial < s_tw_first || s_tw_shot_n >= s_tw_count)
            return 0;
        snprintf(path, n, "%stween_%04lu%s", prefix, s_tw_shot_n++, img_dump_ext());
        return 1;
    }
    if (f->serial / 60 == last)
        return 0;
    last = f->serial / 60;
    snprintf(path, n, "%sscreen_%04u%s", prefix, (unsigned)last, img_dump_ext());
    return 1;
}

static void tw_shot_copy(VkCommandBuffer c, uint32_t idx)
{
    VkBufferImageCopy r;
    uint32_t bytes = s_back_w * s_back_h * 4u;
    if (s_tw_shot.size < bytes) {
        if (s_tw_shot.buf) {
            vkDestroyBuffer(s_dev, s_tw_shot.buf, NULL);
            vkFreeMemory(s_dev, s_tw_shot.mem, NULL);
        }
        if (!buf_make(bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
                      | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, &s_tw_shot))
            return;
    }
    memset(&r, 0, sizeof r);
    r.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r.imageSubresource.layerCount = 1;
    r.imageExtent.width = s_back_w;
    r.imageExtent.height = s_back_h;
    r.imageExtent.depth = 1;
    tw_barrier(c, s_sw_img[idx], 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
               VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
               VK_ACCESS_2_TRANSFER_READ_BIT);
    vkCmdCopyImageToBuffer(c, s_sw_img[idx], VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           s_tw_shot.buf, 1, &r);
    tw_barrier(c, s_sw_img[idx], 0, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
               VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, 0,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
}

/* The display's refresh, Hz. */
static double tw_refresh(void)
{
#if !defined(_WIN32)
    double hz = xbox_FramebufferWindowSwapHz();
    return hz > 1 ? hz : 60.0;
#else
    MONITORINFOEXW mi;
    DEVMODEW dm;
    memset(&mi, 0, sizeof mi);
    memset(&dm, 0, sizeof dm);
    mi.cbSize = sizeof mi;
    dm.dmSize = sizeof dm;
    if (GetMonitorInfoW(MonitorFromWindow((HWND)d3d11_host_window(), MONITOR_DEFAULTTONEAREST),
                        (MONITORINFO *)&mi)
            && EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)
            && dm.dmDisplayFrequency > 1)
        return (double)dm.dmDisplayFrequency;
    return 60.0;
#endif
}

static void tw_sleep_until(double ms)
{
    double left = ms - d3d11_host_now_ms();
#if !defined(_WIN32)
    if (left > 0.05)
        vkp_sleep_ms(left);
#else
    LARGE_INTEGER due;
    if (left <= 0.05)
        return;
    due.QuadPart = -(LONGLONG)(left * 10000.0);
    if (s_tw.timer && SetWaitableTimer(s_tw.timer, &due, 0, NULL, NULL, FALSE))
        WaitForSingleObject(s_tw.timer, 100);
    else
        Sleep((DWORD)left);
#endif
}

static double s_tw_mark;            /* the clock t is read from, past the acquire */

/* One picture: f at the point `tof` gives for now. 0 when none came out. */
static int tw_show(TwFrame *f, double (*tof)(const TwFrame *))
{
    TwSlot *s = &s_tw_slot[s_tw_shown % TW_SLOTS];
    VkCommandBufferBeginInfo bi = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    VkCommandBufferSubmitInfo ci = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO };
    VkSemaphoreSubmitInfo w = { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO }, g[2];
    VkSubmitInfo2 si = { VK_STRUCTURE_TYPE_SUBMIT_INFO_2 };
    VkPresentInfoKHR pi = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
    int fps = nv2a_host_fps(), sync, shot;
    uint32_t idx = 0, need;
    UINT cw = 0, ch = 0;
    char path[MAX_PATH];
    double t;
    VkResult r;

    /* A display's own rate waits for it, a cap or none does not. */
    sync = fps == NV2A_FPS_DISPLAY ? nv2a_host_vsync(1) : nv2a_host_vsync(0);
    d3d11_host_client_size(&cw, &ch);
    if (!s_swap || sync != s_sw_sync || (cw && ch && (cw != s_back_w || ch != s_back_h))) {
        int ok;
        if (!cw || !ch)
            return 0;
        AcquireSRWLockExclusive(&s_qlock);
        ok = swap_make(sync);
        ReleaseSRWLockExclusive(&s_qlock);
        if (!ok)
            return 0;
    }
    if (!tw_wait(s->val))
        return 0;
    need = (uint32_t)f->n;
    for (shot = 0; f->cubes && shot < 6; shot++)
        need += (uint32_t)f->face[shot].n;
    need = need * (TW_VPC * 16u + 256u) + (2u << 20);
    if (s->up.size < need) {
        if (s->up.buf) {
            vkDestroyBuffer(s_dev, s->up.buf, NULL);
            vkFreeMemory(s_dev, s->up.mem, NULL);
        }
        if (!buf_make((need * 5u / 4u + 0xFFFFFu) & ~0xFFFFFu,
                      VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT
                      | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                      &s->up))
            return 0;
    }
    r = vkAcquireNextImageKHR(s_dev, s_swap, 200000000ull, s->acq, VK_NULL_HANDLE, &idx);
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) {
        if (r != VK_TIMEOUT && r != VK_NOT_READY)
            s_sw_sync = -1;
        return 0;
    }
    if (r == VK_SUBOPTIMAL_KHR)
        s_sw_sync = -1;
    s->at = 0;
    vkResetCommandPool(s_dev, s->pool, 0);
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(s->cb, &bi);
    gt_begin(SLOTS + (int)(s - s_tw_slot), s->cb);
    t = tof(f);
    if (f->replay && f->cubes)
        tw_faces(s, f, t);
    if (f->replay)
        tw_replay(s, f, t);
    gt_end(SLOTS + (int)(s - s_tw_slot), s->cb);
    tw_compose(s, f, idx);
    shot = tw_shot_wanted(f, path, sizeof path);
    if (shot)
        tw_shot_copy(s->cb, idx);
    tw_barrier(s->cb, s_sw_img[idx], 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
               VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
               VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
               VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, 0);
    vkEndCommandBuffer(s->cb);
    ci.commandBuffer = s->cb;
    w.semaphore = s->acq;
    w.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
    g[0] = g[1] = w;
    g[0].semaphore = s_tw_tl;
    g[0].value = s->val = ++s_tw_val;
    g[0].stageMask = g[1].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    g[1].semaphore = s_sw_done[idx];
    g[1].value = 0;
    si.waitSemaphoreInfoCount = 1;
    si.pWaitSemaphoreInfos = &w;
    si.commandBufferInfoCount = 1;
    si.pCommandBufferInfos = &ci;
    si.signalSemaphoreInfoCount = 2;
    si.pSignalSemaphoreInfos = g;
    AcquireSRWLockExclusive(&s_qlock);
    r = vkQueueSubmit2(s_queue, 1, &si, VK_NULL_HANDLE);
    ReleaseSRWLockExclusive(&s_qlock);
    if (r != VK_SUCCESS) {
        fprintf(stderr, LOGP "in-between frames: vkQueueSubmit2 %d\n", (int)r);
        s_failed = 1;
        return 0;
    }
    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &s_sw_done[idx];
    pi.swapchainCount = 1;
    pi.pSwapchains = &s_swap;
    pi.pImageIndices = &idx;
    if (s_pqueue != s_queue) {
        r = vkQueuePresentKHR(s_pqueue, &pi);
    } else {
        AcquireSRWLockExclusive(&s_qlock);
        r = vkQueuePresentKHR(s_queue, &pi);
        ReleaseSRWLockExclusive(&s_qlock);
    }
    d3d11_host_shown();
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        s_sw_sync = -1;
    else if (r < 0) {
        static int said;
        if (!said++)
            fprintf(stderr, LOGP "vkQueuePresentKHR: %d\n", (int)r);
    }
    if (shot && s_tw_shot.p && tw_wait(s->val)) {
        /* a run in a row is kept and written at its end: writing would hold
         * the title up, and the frames would not be a race's */
        static struct { char path[MAX_PATH]; uint8_t *p; UINT w, h; } *kept;
        static unsigned long nkept;
        size_t bytes = (size_t)s_back_w * 4u * s_back_h;
        if (s_tw_count && !kept)
            kept = calloc(s_tw_count, sizeof *kept);
        if (s_tw_count && kept && nkept < s_tw_count && (kept[nkept].p = malloc(bytes))) {
            memcpy(kept[nkept].p, s_tw_shot.p, bytes);
            snprintf(kept[nkept].path, sizeof kept[nkept].path, "%s", path);
            kept[nkept].w = s_back_w;
            kept[nkept++].h = s_back_h;
            for (unsigned long i = 0; s_tw_shot_n >= s_tw_count && i < nkept; i++) {
                write_bmp32(kept[i].path, kept[i].p, (size_t)kept[i].w * 4u, kept[i].w, kept[i].h);
                free(kept[i].p);
            }
        } else
            write_bmp32(path, s_tw_shot.p, (size_t)s_back_w * 4u, s_back_w, s_back_h);
        if (recomp_env(RENV_TWEEN_DUMP))
            fprintf(stderr, LOGP "tween_dump: %s guest frame %llu at %.3f%s; drawn again %d,"
                    " %d ops, %d views, the first moves %.2f\n", path,
                    (unsigned long long)f->serial, t, f->matched ? "" : " (not blended)",
                    f->replay, f->n, f->ncam, f->ncam ? sqrt(tw_dot(f->cam[0].p, f->cam[0].p)) : 0);
    }
    s->serial = f->serial;
    s_tw_shown++;
    nv2a_stats_add(NV2A_STAT_PRESENTS, 1);
    nv2a_host_shown();
    return 1;
}

/* The clock of the pictures: frame f starts at s_tw_from and is reached in
 * s_tw_len. */
static double s_tw_from, s_tw_len = 1000.0 / 59.94, s_tw_t, s_tw_beat;

static double tw_now_t(const TwFrame *f)
{
    double now = d3d11_host_now_ms(), t;
    if (s_tw_ends && f->serial >= s_tw_first && s_tw_shot_n < s_tw_count) {
        static uint64_t of;
        if (s_tw_ends == 2) {
            static double seq;
            if (of != f->serial) seq = 0; else if (seq < 1) seq += 0.5;
            of = f->serial;
            return s_tw_t = seq;
        }
        s_tw_t = of == f->serial ? 1 : 0;
        of = f->serial;
        return s_tw_t;
    }
    /* With the display setting the pace, its beat and not this thread's
     * wake-ups. */
    if (s_tw_beat > 0) {
        double want = s_tw_mark + s_tw_beat;
        s_tw_mark = fabs(now - want) < 0.6 * s_tw_beat ? want + 0.1 * (now - want) : now;
        now = s_tw_mark;
    }
    t = f->matched ? (now - s_tw_from) / s_tw_len : 1.0;
    s_tw_t = t < 0 ? 0 : t > 1 ? 1 : t;
    return s_tw_t;
}

static DWORD WINAPI tw_thread(void *arg)
{
    TwFrame *a = NULL, *b = NULL;
    double due = 0, hz = 60, hz_at = -1e9;
    int still = 0;
    (void)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    for (;;) {
        double now;
        int fps = nv2a_host_fps(), i, quit;
        TwFrame *next = NULL;

        AcquireSRWLockExclusive(&s_tw.lock);
        /* The picture on screen is the last there is: nothing to do before
         * the next. */
        while (still && !s_tw.nq && !s_tw.quit)
            if (!SleepConditionVariableSRW(&s_tw.cv, &s_tw.lock, 100, 0)) {
                still = 0;          /* a window that was resized meanwhile */
                break;
            }
        now = d3d11_host_now_ms();
        /* The next frame once this one is reached; one that waited longer
         * than a frame is late, and its successor takes over. */
        if (s_tw.nq && !(s_tw_ends && b && !still && b->serial >= s_tw_first
                         && s_tw_shot_n < s_tw_count) && (!b || now >= s_tw_from + s_tw_len - 0.3 || s_tw.nq > 1 || !b->matched)) {
            next = s_tw.q[0];
            for (i = 1; i < s_tw.nq; i++)
                s_tw.q[i - 1] = s_tw.q[i];
            s_tw.nq--;
        }
        quit = s_tw.quit;
        ReleaseSRWLockExclusive(&s_tw.lock);
        if (quit || d3d11_host_closing())
            break;
        if (next) {
            double from = s_tw_from + s_tw_len, gap = b ? next->ms - b->ms : 0;
            /* This frame's way takes as long as the title took for it. */
            double len = gap > 25 && gap < 70 ? gap : 1000.0 / 59.94;
            double err = next->ms + 1.0 - from;
            from = fabs(err) > 9 ? next->ms + 1.0 : from + 0.08 * err;
            /* After a hitch too much has gone by to draw what lies between:
             * lights and quads would be paired with their neighbours. */
            tw_match(next, gap > TW_LATE ? NULL : b);
            for (i = 0; next->cubes && i < 6; i++)
                tw_match(&next->face[i], b && b->cubes && gap <= TW_LATE ? &b->face[i] : NULL);
            a = b;
            b = next;
            s_tw_from = from;
            s_tw_len = len;
            still = 0;
            /* a is only read by tw_consts through b's c0: kept with b */
            {
                uint64_t keep = a ? a->serial : b->serial, v = 0;
                uint64_t old = keep - 1;
                for (i = 0; i < TW_SLOTS; i++) {
                    vkGetSemaphoreCounterValue(s_dev, s_tw_tl, &v);
                    if (s_tw_slot[i].val > v && s_tw_slot[i].serial
                            && s_tw_slot[i].serial - 1 < old)
                        old = s_tw_slot[i].serial - 1;
                }
                if (old > (uint64_t)s_tw.retired)
                    InterlockedExchange64(&s_tw.retired, (LONG64)old);
            }
        }
        if (!b) {
            still = 1;
            continue;
        }
        if (now - hz_at > 1000) {
            hz_at = now;
            hz = tw_refresh();
        }
        s_tw_beat = fps == NV2A_FPS_DISPLAY && s_sw_sync == 1 ? 1000.0 / hz : 0;
        {
            double cap = fps > 0 ? fps : fps == NV2A_FPS_DISPLAY && s_sw_sync == 0 ? hz : 0;
            if (cap > 0) {
                due = due + 1000.0 / cap < now - 1000.0 / cap ? now : due + 1000.0 / cap;
                tw_sleep_until(due);
            }
        }
        if (!tw_show(b, tw_now_t)) {
            Sleep(5);
            continue;
        }
        still = s_tw_t >= 1;
        if (s_failed)
            break;
    }
    for (int i = 0; i < TW_SLOTS; i++)
        tw_wait(s_tw_slot[i].val);
    return 0;
}

/* ---- start, stop, the flip --------------------------------------------------- */

static int tw_objects(void)
{
    static int state;
    VkSemaphoreTypeCreateInfo ti = { VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO };
    VkSemaphoreCreateInfo si = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    int i;
    if (state)
        return state > 0;
    state = -1;
    ti.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE;
    si.pNext = &ti;
    if (vkCreateSemaphore(s_dev, &si, NULL, &s_tw_tl) != VK_SUCCESS)
        return 0;
    si.pNext = NULL;
    for (i = 0; i < TW_SLOTS; i++) {
        VkCommandPoolCreateInfo ci = { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
        VkCommandBufferAllocateInfo ai = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
        ci.queueFamilyIndex = s_qfam;
        ci.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
        if (vkCreateCommandPool(s_dev, &ci, NULL, &s_tw_slot[i].pool) != VK_SUCCESS)
            return 0;
        ai.commandPool = s_tw_slot[i].pool;
        ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        ai.commandBufferCount = 1;
        if (vkAllocateCommandBuffers(s_dev, &ai, &s_tw_slot[i].cb) != VK_SUCCESS
                || vkCreateSemaphore(s_dev, &si, NULL, &s_tw_slot[i].acq) != VK_SUCCESS)
            return 0;
    }
#if defined(_WIN32)
    s_tw.timer = CreateWaitableTimerExW(NULL, NULL, 0x00000002 /* high resolution */,
                                        TIMER_ALL_ACCESS);
#endif
    state = 1;
    return 1;
}

/* The presenter gone and the swapchain the walker's again. */
static int tw_live(void)
{
    return s_tw.on;
}

static void tw_stop(void)
{
    int i;
    if (!s_tw.on)
        return;
    AcquireSRWLockExclusive(&s_tw.lock);
    s_tw.quit = 1;
    ReleaseSRWLockExclusive(&s_tw.lock);
    WakeAllConditionVariable(&s_tw.cv);
    WaitForSingleObject(s_tw.thread, INFINITE);
    CloseHandle(s_tw.thread);
    s_tw.thread = NULL;
    s_tw.on = s_tw.nq = s_tw.quit = 0;
    InterlockedExchange64(&s_tw.retired, (LONG64)s_tw.serial);
    for (i = 0; i < TW_FRAMES; i++)
        s_tw.f[i].busy = 0;
    s_tw.rec = NULL;
    fprintf(stderr, LOGP "in-between frames: off\n");
}

static void tw_start(void)
{
    const char *e;
    if (s_tw.on || !tw_objects())
        return;
    if ((e = recomp_env(RENV_TWEEN_DUMP)))
        s_tw_ends = sscanf(e, "%lu:%lu", &s_tw_first, &s_tw_count) != 2 ? 0
                  : strstr(e, ":ends") ? 1 : strstr(e, ":half") ? 2 : 0;
    s_tw_from = s_tw_mark = 0;
    s_tw.thread = CreateThread(NULL, 0, tw_thread, NULL, 0, NULL);
    s_tw.on = s_tw.thread != NULL;
    if (s_tw.on)
        fprintf(stderr, LOGP "in-between frames: on, the display runs at %.0f Hz\n",
                tw_refresh());
}

static Img *tw_fit(Img **im, int kind, VkFormat fmt, uint32_t w, uint32_t h)
{
    if (*im && ((*im)->w != w || (*im)->h != h)) {
        img_free(*im);
        *im = NULL;
    }
    if (!*im)
        *im = img_make(kind, fmt, w, h, 1, 0);
    return *im;
}

/* The flip: the kept frame, or a copy of the finished one, to the presenter. */
static void tw_flip(void)
{
    TwFrame *f = s_tw.rec;
    const struct nv2a_host_opts *eo = nv2a_host_opts();
    const struct nv2a_ovl_list *ls[NV2A_OVL_COUNT];
    PipeKey k;
    Img *z = NULL;
    int i, j, n, posed = 0, on = 0;

    if (!f || !s_drawn || !s_drawn->tex)
        goto out;
    /* Only the shown target's commands, and one depth buffer under them. */
    f->replay = !s_tw.broken;
    for (i = j = 0; i < f->n; i++) {
        if ((uint32_t)f->op[i].next != s_drawn->offset)
            continue;
        if (f->op[i].zimg) {
            if (z && z != f->op[i].zimg)
                f->replay = 0;
            z = f->op[i].zimg;
        }
        posed += f->op[i].kind == TW_DRAW && f->op[i].mvp;
        f->op[i].posed = 0;
        if (i != j)
            f->op[j] = f->op[i];
        j++;
    }
    f->n = j;
    f->replay = f->replay && posed > 0;
    f->cubes = 0;
    for (i = 0; i < f->n && !f->cubes; i++)
        f->cubes = f->op[i].cube != 0;
    f->cubes = f->cubes && f->replay && f->face && s_tw.cube;
    for (i = 0; f->face && i < 6; i++) {
        TwFrame *a = &f->face[i];
        a->replay = 0;
        if (!f->cubes)
            continue;
        z = NULL;
        for (posed = j = 0; j < a->n; j++) {
            z = z ? z : a->op[j].zimg;
            if (a->op[j].zimg && a->op[j].zimg != z)
                break;
            posed += a->op[j].kind == TW_DRAW && a->op[j].mvp;
            a->op[j].posed = 0;
        }
        if (j < a->n || !posed)
            continue;
        a->col = tw_fit(&s_tw.fcol, IMG_TARGET, VK_FORMAT_B8G8R8A8_UNORM, a->hw, a->hh);
        a->dep = tw_fit(&s_tw.fdep, IMG_DEPTH, s_zfmt, a->hw, a->hh);
        a->replay = a->col && a->dep;
    }
    f->w = s_drawn->w;
    f->h = s_drawn->h;
    f->pad = s_drawn->pad;
    f->scale = s_drawn->n;
    f->hw = s_drawn->hw;
    f->hh = s_drawn->hh;
    f->sw = s_shown_w;
    f->sh = s_shown_h;
    f->filter = eo->present_filter;
    f->overscan = (int)eo->overscan;
    f->nls = 0;
    f->pipe = f->ovl = VK_NULL_HANDLE;
    f->flat = NULL;
    if (f->replay) {
        f->col = tw_fit(&s_tw.col, IMG_TARGET, VK_FORMAT_B8G8R8A8_UNORM, f->hw, f->hh);
        f->dep = tw_fit(&s_tw.dep, IMG_DEPTH, s_zfmt, f->hw, f->hh);
        if (!f->col || !f->dep)
            goto out;
    } else {
        i = (int)(f - s_tw.f);
        f->flat = tw_fit(&s_tw.flat[i], IMG_TEX, s_drawn->tex->fmt, f->hw, f->hh);
        if (!f->flat)
            goto out;
        img_copy(f->flat, 0, 0, s_drawn->tex, 0, 0, f->hw, f->hh);
        img_sampled(f->flat);
    }
#ifdef XBOXRECOMP_ENHANCE
    n = ovl_prepare(ls);
    for (i = 0; i < n && f->nls < 8; i++) {
        const struct nv2a_ovl_list *l = ls[i];
        struct nv2a_ovl_list *o = &f->ls[f->nls];
        void *v, *x, *c;
        Img **im;
        if (!l->nvtx || !l->nidx || !l->ncmd
                || !(v = tw_alloc(f, l->nvtx * (uint32_t)sizeof *l->vtx))
                || !(x = tw_alloc(f, l->nidx * (uint32_t)sizeof *l->idx))
                || !(c = tw_alloc(f, l->ncmd * (uint32_t)sizeof *l->cmd))
                || !(im = (Img **)tw_alloc(f, l->ncmd * (uint32_t)sizeof *im)))
            continue;
        *o = *l;
        memcpy(v, l->vtx, l->nvtx * sizeof *l->vtx);
        memcpy(x, l->idx, l->nidx * sizeof *l->idx);
        memcpy(c, l->cmd, l->ncmd * sizeof *l->cmd);
        o->vtx = (const struct nv2a_ovl_vtx *)v;
        o->idx = (const uint16_t *)x;
        o->cmd = (const struct nv2a_ovl_cmd *)c;
        for (j = 0; j < (int)l->ncmd; j++)
            im[j] = l->cmd[j].count ? ovl_texture(l->cmd[j].tex) : NULL;
        f->limg[f->nls++] = im;
    }
    if (f->nls) {
        ovl_key(&k);
        f->ovl = pipeline(&k, &s_ovl[0], &s_ovl[1]);
    }
#endif
    if (present_ready()) {
        img_sampled(s_lut);
        f->lut = s_lut;
        present_key(&k);
        f->pipe = pipeline(&k, &s_full[0], &s_full[1]);
    }
    on = 1;
out:
    submit(VK_NULL_HANDLE, VK_NULL_HANDLE);
    /* At most two frames ahead of the GPU, as a present is. */
    if (s_batch > 3)
        batch_wait(s_batch - 3, UINT64_MAX);
    if (on) {
        f->ms = d3d11_host_now_ms();
        f->busy = 1;
        AcquireSRWLockExclusive(&s_tw.lock);
        s_tw.q[s_tw.nq++] = f;
        ReleaseSRWLockExclusive(&s_tw.lock);
        WakeConditionVariable(&s_tw.cv);
    }
}
