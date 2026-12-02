/* eucheck.c -- the EU cross-check: our C compiled with the EU release's compiler against the EU code
   (SCES-00321), a second answer key next to the US byte gate (reports/eucheck.md).

   The EU programs are the same source built with a later compiler: Cygnus GCC 2.7.2-970404 (SN
   32.3.7.0004, decompals' gcc-2.7.2-cdk; "cdk" below), aspsx 2.6x as for US. It differs from the US
   compiler (gcc-2.7.2-psx) in frames (no 8-byte phantom slot; stack slots of disjoint blocks shared) and
   in some scheduling and register choices, so a spelling that only 2.7.2-psx is blind to shows here.

   usage: eucheck [-m module]... [-v] [-a] [-l] [function...]

   Per module (built US module build/<m>.elf, US file, EU file: extracted-eu/<same name> (boot: SCES_003.21),
   the archive overlays build/blobs-eu/<same name>, cut like the US blobs):

   1. Counterparts. EU function starts are the jal targets, every addiu sp,sp,-N and the first non-zero
      word after every jr ra + delay slot; consecutive starts give segments (a leaf function with two
      returns is two segments, so a counterpart may span up to six). Every US function is scored against
      every span on its masked opcodes (opcode, SPECIAL funct, REGIMM rt, COP2 command; registers and
      immediates ignored) with difflib's ratio 2 * LCS / (n + m) (bit-parallel LCS); the best 8 spans are
      kept (ties go to the one nearest the expected address, frame equality as a small bonus), and a
      monotone chain (the link order is the same) maximising the summed ratio picks one span per US
      function. A second pass searches the EU gap left between two placed neighbours for every run of
      functions still without one (families of equal functions). A counterpart needs a ratio of at
      least 0.60; the output shows it ("=": EU has the US bytes, relocated fields masked).
   2. Objects (made by make eucheck): build/eu/<m>/<unit>.o is the unit compiled with cdk,
      build/eu-nm/<m>/<unit>.o and build/us-nm/<m>/<unit>.o the drafts (NON_MATCHING, INCLUDE_ASM left
      out) with cdk and with ours. A C function (defined in C, not parked) is compared from build/<m>/
      against the US file and from build/eu/ against EU; a draft from build/us-nm/ and build/eu-nm/.
   3. Comparison, relocated fields masked (the object's relocations): exact; slots (equal once nops go
      and the delay slot of jr ra moves in front of it: assembler-level placement only); frame (only sp
      offsets differ); or differs, with the words outside the LCS of the two. The frames
      (addiu sp,sp,-N): retail and ours, US@2.7.2 and EU@cdk. A stack shortfall (ours smaller than
      retail) is classed: source (the same shortfall under both compilers: the room is in the source),
      artefact (gone under cdk: a 2.7.2 phantom slot of the spelling), mixed (another amount), eu-only
      (only under cdk). The unread stack bytes of retail (gap): bytes between the outgoing-argument area
      and the saved registers that no sp-relative load or store touches and no address-taken
      (addiu r, sp, k) object covers (an object reaches to the next touched or taken offset), for US
      and EU; unknown (-1) when sp is copied or added in a register. An open function without a
      compiled draft is classed on its gaps: source (EU has the same gap, within 8 bytes of alignment
      padding), artefact (EU has under 8), mixed.

   Output: per module a summary, then one line per C function and draft (-a: every game function), then
   the lists: (a) matched under the rules, not exact against EU; (b) open functions with a stack shortfall
   or unread stack bytes, classed; (c) exact against EU under cdk but not against US under 2.7.2.
   A module whose EU file equals the US file was not rebuilt; one whose every function has the US bytes
   was only relinked (the CDSTG map programs with changed data): neither has a second answer key, both
   are only counted. -l: only list the modules whose EU image differs from the US one. -v with functions:
   an instruction listing, ours@cdk | EU. EUCHECK_DEBUG=<function>: its counterpart options. */
#include "common.h"

#include <stdlib.h>
#include <string.h>

#define TOPK 8
#define MAXSPAN 6
#define MIN_RATIO 0.60f

typedef struct {
    uint32_t vram;
    uint32_t *w;
    int n;
} image_t;

enum { K_ASM, K_C, K_DRAFT, K_ORIG };
static const char *const kind_name[] = {"asm", "C", "draft", "orig"};

typedef struct {
    int exact, slots, frameonly, ndiff, nwords, missing;
    int frame_ours, frame_ret;
} cmp_t;

typedef struct {
    func_t *f;
    int us_i, us_n;       /* word index in the US image, words */
    int kind;
    int pending;          /* C, bytes match, a [match] rule fails */
    int eu_i, eu_n;       /* counterpart, -1: none */
    float ratio;
    int same_as_us;       /* EU bytes equal the US bytes (relocated fields masked) */
    int frame_us, frame_eu;
    int gap_us, gap_eu;
    int have_us, have_eu; /* comparisons made */
    cmp_t us, eu;         /* ours@2.7.2 vs US, ours@cdk vs EU */
    const char *module;
} uf_t;

/* ---- images ---- */

static char *eu_file(const char *us)
{
    if (!strncmp(us, "extracted/", 10)) {
        const char *b = us + 10;
        if (!strcmp(b, "SCUS_946.08"))
            b = "SCES_003.21";
        return xasprintf("extracted-eu/%s", b);
    }
    if (!strncmp(us, "build/blobs/", 12))
        return xasprintf("build/blobs-eu/%s", us + 12);
    return NULL;
}

static int image_load(image_t *im, const char *path, uint32_t vram, uint32_t rom)
{
    size_t len;
    uint8_t *b = read_file(path, &len);
    if (!b || len <= rom)
        return 0;
    im->vram = vram;
    im->n = (len - rom) / 4;
    im->w = xmalloc((im->n + 1) * sizeof(uint32_t));
    for (int i = 0; i < im->n; i++)
        im->w[i] = rd32(b + rom + 4 * i);
    free(b);
    return 1;
}

/* ---- instruction shapes ---- */

/* The opcode alone: what the counterpart search compares. */
static uint32_t mop(uint32_t w)
{
    uint32_t op = w >> 26;
    if (w == 0)
        return 0xFFFF;
    switch (op) {
    case 0:
        return w & 0x3F;
    case 1:
        return 1 << 8 | ((w >> 16) & 0x1F);
    case 0x10:
    case 0x12:
        return op << 8 | ((w >> 25) & 1 ? 0x80 | (w & 0x3F) : (w >> 21) & 0x1F);
    default:
        return op << 8;
    }
}

static int is_mem(uint32_t op) { return (op >= 0x20 && op <= 0x2E) || op == 0x32 || op == 0x3A; }

/* Size of a load/store (lwc2/swc2: 4). */
static int mem_size(uint32_t op)
{
    switch (op) {
    case 0x20: case 0x24: case 0x28: return 1;
    case 0x21: case 0x25: case 0x29: return 2;
    default: return 4;
    }
}

static int frame_of(const uint32_t *w, int n)
{
    for (int i = 0; i < n && i < 8; i++)
        if ((w[i] >> 16) == 0x27BD && (w[i] & 0x8000))
            return 0x10000 - (w[i] & 0xFFFF);
    return 0;
}

/* Retail words reduced for comparing two retail copies at different addresses: j/jal targets, lui
   immediates, $gp offsets and the %lo of a register a lui set shortly before are masked. */
static void retail_masks(const uint32_t *w, int n, uint32_t *mask)
{
    uint32_t luiregs = 0;
    for (int i = 0; i < n; i++) {
        uint32_t op = w[i] >> 26, rs = (w[i] >> 21) & 31, rt = (w[i] >> 16) & 31;
        mask[i] = 0;
        if (op == 2 || op == 3)
            mask[i] = 0x03FFFFFF;
        else if (op == 0x0F) {
            mask[i] = 0xFFFF;
            luiregs |= 1u << rt;
        } else if ((is_mem(op) || op == 0x09 || op == 0x0D) && (rs == 28 || (luiregs >> rs & 1)))
            mask[i] = 0xFFFF;
    }
}

/* Unread stack bytes (see the header). */
static int stack_gap(const uint32_t *w, int n)
{
    int frame = frame_of(w, n);
    if (frame <= 0 || frame > 0x4000)
        return 0;
    uint8_t *touched = xcalloc(frame + 4, 1);
    uint8_t *taken = xcalloc(frame + 4, 1);
    int calls = 0, lowsave = frame;
    for (int i = 0; i < n; i++) {
        uint32_t op = w[i] >> 26, rs = (w[i] >> 21) & 31, rt = (w[i] >> 16) & 31;
        int imm = (int16_t)(w[i] & 0xFFFF);
        if (op == 3 || (op == 0 && (w[i] & 0x3F) == 9))
            calls = 1;
        /* sp copied or added in a register: an object whose reach is unknown */
        if (op == 0 && (w[i] & 0x3F) == 0x21 && (rs == 29 || rt == 29) && ((w[i] >> 11) & 31) != 29) {
            free(touched);
            free(taken);
            return -1;
        }
        if (rs != 29 || imm < 0 || imm >= frame)
            continue;
        if (is_mem(op)) {
            int sz = mem_size(op);
            for (int k = 0; k < sz && imm + k < frame; k++)
                touched[imm + k] = 1;
            /* the register save area: sw $s0-$s8/$ra in the prologue */
            if (op == 0x2B && i < 24 && ((rt >= 16 && rt <= 23) || rt == 30 || rt == 31) && imm < lowsave)
                lowsave = imm;
        } else if (op == 0x09 && rt != 29)
            taken[imm] = 1;
    }
    /* an address-taken object reaches to the next touched or taken offset */
    for (int o = 0; o < frame; o++)
        if (taken[o]) {
            touched[o] = 1;
            for (int k = o + 1; k < frame && !touched[k] && !taken[k]; k++)
                touched[k] = 1;
        }
    int gap = 0;
    for (int o = calls ? 0x10 : 0; o < lowsave; o++)
        gap += !touched[o];
    free(touched);
    free(taken);
    return gap;
}

/* ---- bit-parallel LCS (Hyyro): a is fixed, b varies ---- */

typedef struct {
    int n, nw, nsym, htcap;
    uint32_t *sym;     /* distinct symbols of a */
    int *cnt;          /* their counts */
    uint64_t *peq;     /* nsym rows of nw words */
    int *ht;           /* symbol hash -> index+1 */
    int *tmp;
} lcsa_t;

static uint32_t hsym(uint32_t s) { return (s * 2654435761u) >> 7; }

static int lcsa_find(const lcsa_t *L, uint32_t s)
{
    for (uint32_t h = hsym(s) & (L->htcap - 1);; h = (h + 1) & (L->htcap - 1)) {
        int v = L->ht[h];
        if (!v)
            return -1;
        if (L->sym[v - 1] == s)
            return v - 1;
    }
}

static void lcsa_init(lcsa_t *L, const uint32_t *a, int n)
{
    memset(L, 0, sizeof(*L));
    L->n = n;
    L->nw = (n + 63) / 64;
    L->htcap = 16;
    while (L->htcap < 2 * n + 2)
        L->htcap *= 2;
    L->ht = xcalloc(L->htcap, sizeof(int));
    L->sym = xcalloc(n + 1, sizeof(uint32_t));
    L->cnt = xcalloc(n + 1, sizeof(int));
    L->tmp = xcalloc(n + 1, sizeof(int));
    int *idx = xcalloc(n + 1, sizeof(int));
    for (int i = 0; i < n; i++) {
        int k = lcsa_find(L, a[i]);
        if (k < 0) {
            k = L->nsym++;
            L->sym[k] = a[i];
            uint32_t h = hsym(a[i]) & (L->htcap - 1);
            while (L->ht[h])
                h = (h + 1) & (L->htcap - 1);
            L->ht[h] = k + 1;
        }
        L->cnt[k]++;
        idx[i] = k;
    }
    L->peq = xcalloc((size_t)L->nsym * L->nw, sizeof(uint64_t));
    for (int i = 0; i < n; i++)
        L->peq[(size_t)idx[i] * L->nw + i / 64] |= 1ull << (i % 64);
    free(idx);
}

static void lcsa_free(lcsa_t *L)
{
    free(L->ht);
    free(L->sym);
    free(L->cnt);
    free(L->tmp);
    free(L->peq);
}

/* Upper bound of the LCS: the common symbol counts. */
static int lcsa_bound(const lcsa_t *L, const uint32_t *b, int m)
{
    int common = 0;
    for (int j = 0; j < m; j++) {
        int k = lcsa_find(L, b[j]);
        if (k >= 0 && L->tmp[k] < L->cnt[k]) {
            L->tmp[k]++;
            common++;
        }
    }
    for (int j = 0; j < m; j++) {
        int k = lcsa_find(L, b[j]);
        if (k >= 0)
            L->tmp[k] = 0;
    }
    return common;
}

static int lcsa_run(const lcsa_t *L, const uint32_t *b, int m)
{
    int nw = L->nw;
    uint64_t *V = xmalloc(nw * sizeof(uint64_t));
    for (int k = 0; k < nw; k++)
        V[k] = ~0ull;
    for (int j = 0; j < m; j++) {
        int s = lcsa_find(L, b[j]);
        if (s < 0)
            continue;
        const uint64_t *row = L->peq + (size_t)s * nw;
        uint64_t carry = 0, borrow = 0;
        for (int k = 0; k < nw; k++) {
            uint64_t v = V[k], u = v & row[k];
            uint64_t t = v + u, c1 = t < v, sum = t + carry, c2 = sum < t;
            uint64_t d = v - u, b1 = v < u, diff = d - borrow, b2 = d < borrow;
            carry = c1 | c2;
            borrow = b1 | b2;
            V[k] = sum | diff;
        }
    }
    int ones = 0;
    for (int k = 0; k < nw; k++) {
        uint64_t v = V[k];
        if (k == nw - 1 && L->n % 64)
            v &= (1ull << (L->n % 64)) - 1;
        ones += __builtin_popcountll(v);
    }
    free(V);
    return L->n - ones;
}

static int lcs_words(const uint32_t *a, int n, const uint32_t *b, int m)
{
    if (!n || !m)
        return 0;
    lcsa_t L;
    lcsa_init(&L, a, n);
    int r = lcsa_run(&L, b, m);
    lcsa_free(&L);
    return r;
}

/* ---- counterparts ---- */

static const char *g_debug; /* EUCHECK_DEBUG=<function>: its counterpart options */

typedef struct {
    int u, start, end;
    float ratio, key;
} opt_t;


/* Function starts of an image (see the header). */
static int *find_starts(const image_t *im, int *nout)
{
    uint8_t *is = xcalloc(im->n + 1, 1);
    for (int i = 0; i < im->n; i++) {
        uint32_t w = im->w[i];
        if ((w >> 26) == 3) {
            uint32_t t = ((w & 0x03FFFFFF) << 2) | (im->vram & 0xF0000000);
            if (t >= im->vram && t < im->vram + 4u * im->n)
                is[(t - im->vram) / 4] = 1;
        }
        /* a prologue: GCC emits addiu sp,sp,-N first (the first function after data, callbacks) */
        if ((w >> 16) == 0x27BD && (w & 0x8000))
            is[i] = 1;
        if (w == 0x03E00008 && i + 2 < im->n) {
            int j = i + 2;
            while (j < im->n && im->w[j] == 0)
                j++;
            if (j < im->n)
                is[j] = 1;
        }
    }
    int *s = xcalloc(im->n + 1, sizeof(int)), n = 0;
    for (int i = 0; i < im->n; i++)
        if (is[i])
            s[n++] = i;
    free(is);
    *nout = n;
    return s;
}

/* Fenwick tree of (value, option) prefix maxima over word positions. */
typedef struct {
    int n;
    float *v;
    int *o;
} fen_t;

static void fen_put(fen_t *F, int pos, float v, int o)
{
    for (int i = pos + 1; i <= F->n; i += i & -i)
        if (v > F->v[i]) {
            F->v[i] = v;
            F->o[i] = o;
        }
}

static void fen_max(const fen_t *F, int pos, float *v, int *o)
{
    *v = 0;
    *o = -1;
    for (int i = pos + 1; i > 0; i -= i & -i)
        if (F->v[i] > *v) {
            *v = F->v[i];
            *o = F->o[i];
        }
}

typedef struct {
    const image_t *us, *eu;
    int *s, ns, *send;
    uint32_t *eop;
} cpctx_t;

/* Options and the monotone chain for US functions [u0, u1) over EU words [w0, w1); assigns the chain. */
static void chain(uf_t *uf, int u0, int u1, int w0, int w1, const cpctx_t *C, int pass)
{
    const image_t *us = C->us, *eu = C->eu;
    opt_t *opts = xcalloc((size_t)(u1 - u0) * TOPK + 1, sizeof(opt_t));
    int nopt = 0;
    int maxn = 0;
    for (int u = u0; u < u1; u++)
        if (uf[u].us_n > maxn)
            maxn = uf[u].us_n;
    uint32_t *a = xmalloc((maxn + 1) * sizeof(uint32_t));
    /* the first start at or after w0 */
    int k0 = 0;
    while (k0 < C->ns && C->s[k0] < w0)
        k0++;
    for (int u = u0; u < u1; u++) {
        int n = uf[u].us_n;
        if (n <= 0)
            continue;
        /* expected position: on the second pass, interpolated inside the window */
        double expect = pass == 0 ? uf[u].us_i
                                  : w0 + (double)(w1 - w0) * (uf[u].us_i - uf[u0].us_i) /
                                             (uf[u1 - 1].us_i + uf[u1 - 1].us_n - uf[u0].us_i + 1);
        double dscale = pass == 0 ? 0.02 / (eu->n + 1) : 0.02 / (w1 - w0 + 1);
        for (int i = 0; i < n; i++)
            a[i] = mop(us->w[uf[u].us_i + i]);
        int fus = frame_of(us->w + uf[u].us_i, n);
        lcsa_t L;
        lcsa_init(&L, a, n);
        opt_t top[TOPK];
        int ntop = 0;
        int minlen = n / 2 - 2, maxlen = n + n / 2 + 8;
        for (int k = k0; k < C->ns && C->s[k] < w1; k++) {
            for (int t = 0; t < MAXSPAN && k + t < C->ns; t++) {
                int m = C->send[k + t] - C->s[k];
                if (m > maxlen || C->send[k + t] > w1)
                    break;
                if (m < minlen || m <= 0)
                    continue;
                float worst = ntop == TOPK ? top[TOPK - 1].key : -1;
                int common = lcsa_bound(&L, C->eop + C->s[k], m);
                float bound = 2.0f * common / (n + m);
                if (bound < MIN_RATIO || bound + 0.03f <= worst)
                    continue;
                int l = lcsa_run(&L, C->eop + C->s[k], m);
                float r = 2.0f * l / (n + m);
                if (r < MIN_RATIO)
                    continue;
                double dist = C->s[k] > expect ? C->s[k] - expect : expect - C->s[k];
                float key = r - (float)(dscale * dist) + (frame_of(eu->w + C->s[k], m) == fus ? 0.005f : 0);
                if (key <= worst)
                    continue;
                /* one option per start: keep the better span */
                int dup = -1;
                for (int q = 0; q < ntop; q++)
                    if (top[q].start == C->s[k])
                        dup = q;
                if (dup >= 0) {
                    if (top[dup].key >= key)
                        continue;
                    for (int q = dup; q + 1 < ntop; q++)
                        top[q] = top[q + 1];
                    ntop--;
                }
                opt_t o = {u, C->s[k], C->s[k] + m, r, key};
                int q = ntop < TOPK ? ntop++ : TOPK - 1;
                while (q > 0 && top[q - 1].key < key) {
                    top[q] = top[q - 1];
                    q--;
                }
                top[q] = o;
            }
        }
        lcsa_free(&L);
        if (g_debug && !strcmp(g_debug, uf[u].f->name))
            for (int q = 0; q < ntop; q++)
                fprintf(stderr, "%s: pass %d option 0x%08X..0x%08X ratio %.3f key %.4f\n", g_debug, pass,
                        eu->vram + 4 * top[q].start, eu->vram + 4 * top[q].end, top[q].ratio, top[q].key);
        for (int q = 0; q < ntop; q++)
            opts[nopt++] = top[q];
    }
    free(a);

    /* The monotone chain: options in US order; an option follows the best one of an earlier US function
       that ends at or before its start. Ties go to the higher key (the nearer one). */
    fen_t F = {eu->n + 1, xcalloc(eu->n + 3, sizeof(float)), xcalloc(eu->n + 3, sizeof(int))};
    float *best = xcalloc(nopt + 1, sizeof(float));
    int *prev = xcalloc(nopt + 1, sizeof(int));
    int g0 = 0;
    for (int o = 0; o < nopt; o++) {
        if (o > 0 && opts[o].u != opts[o - 1].u) {
            for (int p = g0; p < o; p++)
                fen_put(&F, opts[p].end, best[p], p);
            g0 = o;
        }
        float v;
        int po;
        fen_max(&F, opts[o].start, &v, &po);
        best[o] = v + opts[o].ratio + 0.001f * (opts[o].key - opts[o].ratio);
        prev[o] = po;
    }
    int bo = -1;
    for (int o = 0; o < nopt; o++)
        if (bo < 0 || best[o] > best[bo])
            bo = o;
    for (int o = bo; o >= 0; o = prev[o]) {
        uf_t *x = &uf[opts[o].u];
        x->eu_i = opts[o].start;
        x->eu_n = opts[o].end - opts[o].start;
        x->ratio = opts[o].ratio;
    }
    free(F.v);
    free(F.o);
    free(best);
    free(prev);
    free(opts);
}

static void find_counterparts(uf_t *uf, int nu, const image_t *us, const image_t *eu)
{
    cpctx_t C = {us, eu, NULL, 0, NULL, NULL};
    C.s = find_starts(eu, &C.ns);
    C.send = xcalloc(C.ns + 1, sizeof(int));
    for (int k = 0; k < C.ns; k++) {
        int e = k + 1 < C.ns ? C.s[k + 1] : eu->n;
        /* alignment padding goes, the nop in the delay slot of the last jr ra stays */
        while (e > C.s[k] + 1 && eu->w[e - 1] == 0 && !(e - 2 >= C.s[k] && eu->w[e - 2] == 0x03E00008))
            e--;
        C.send[k] = e;
    }
    C.eop = xmalloc((eu->n + 1) * sizeof(uint32_t));
    for (int i = 0; i < eu->n; i++)
        C.eop[i] = mop(eu->w[i]);
    for (int u = 0; u < nu; u++)
        uf[u].eu_i = -1;
    chain(uf, 0, nu, 0, eu->n, &C, 0);
    /* Second pass: every run of US functions left without a counterpart (a family of equal functions
       larger than TOPK, say) gets another search inside the EU gap its neighbours leave. */
    for (int u = 0; u < nu;) {
        if (uf[u].eu_i >= 0) {
            u++;
            continue;
        }
        int v = u;
        while (v < nu && uf[v].eu_i < 0)
            v++;
        int w0 = u > 0 ? uf[u - 1].eu_i + uf[u - 1].eu_n : 0;
        int w1 = v < nu ? uf[v].eu_i : eu->n;
        if (w1 > w0)
            chain(uf, u, v, w0, w1, &C, 1);
        u = v;
    }
    free(C.eop);
    free(C.send);
    free(C.s);
}

/* ---- objects ---- */

typedef struct {
    elf_t *e;
    map_t sym;
    elfrel_t **rels;
    int *nrels;
} obj_t;

static map_t g_objs;

static obj_t *obj_get(const char *path)
{
    if (map_has(&g_objs, path))
        return map_get(&g_objs, path);
    obj_t *o = NULL;
    elf_t *e = file_exists(path) ? elf_load(path) : NULL;
    if (e) {
        o = xcalloc(1, sizeof(obj_t));
        o->e = e;
        o->rels = xcalloc(e->nsec, sizeof(elfrel_t *));
        o->nrels = xcalloc(e->nsec, sizeof(int));
        for (int i = 0; i < e->nsec; i++)
            o->nrels[i] = elf_rels_for(e, i, &o->rels[i]);
        for (int i = 0; i < e->nsym; i++) {
            elfsym_t *s = &e->sym[i];
            if (s->type == ELF_STT_FUNC && s->shndx && s->shndx < e->nsec && s->size)
                map_put(&o->sym, s->name, s);
        }
    }
    map_put(&g_objs, path, o);
    return o;
}

/* A function's words and relocation masks in an object; 0 if not there. */
static int obj_func(const char *path, const char *name, uint32_t **w, uint32_t **mask, int *n)
{
    obj_t *o = path ? obj_get(path) : NULL;
    elfsym_t *s = o ? map_get(&o->sym, name) : NULL;
    if (!s)
        return 0;
    elfsec_t *sec = &o->e->sec[s->shndx];
    *n = s->size / 4;
    *w = xcalloc(*n + 1, sizeof(uint32_t));
    *mask = xcalloc(*n + 1, sizeof(uint32_t));
    for (int i = 0; i < *n; i++)
        (*w)[i] = rd32(o->e->data + sec->off + s->value + 4 * i);
    elfrel_t *r = o->rels[s->shndx];
    for (int k = 0; k < o->nrels[s->shndx]; k++)
        if (r[k].off >= s->value && r[k].off < s->value + s->size)
            (*mask)[(r[k].off - s->value) / 4] |= mips_reloc_mask(r[k].type);
    return 1;
}

static int sp_imm(uint32_t w)
{
    uint32_t op = w >> 26;
    return ((w >> 21) & 31) == 29 && (is_mem(op) || op == 0x09);
}

static int is_branch(uint32_t w)
{
    uint32_t op = w >> 26;
    return op == 1 || (op >= 4 && op <= 7) || ((op & 0x3C) == 0x10 && ((w >> 21) & 31) == 8);
}

static int is_cti(uint32_t w)
{
    uint32_t op = w >> 26;
    return is_branch(w) || op == 2 || op == 3 || (op == 0 && ((w & 0x3F) == 8 || (w & 0x3F) == 9));
}

/* Delay slots canonicalised: every nop goes (delay slots and load delays: the assembler's), and the
   delay slot of jr ra moves in front of it: only where the assembler puts things (epilogue addiu sp;
   jr ra; nop against jr ra; addiu sp, a branch slot filled from the fall-through against bne; nop).
   Branch offsets are recomputed on the new positions. */
static int canon(const uint32_t *w, const uint32_t *mask, int n, uint32_t *ow, uint32_t *om)
{
    int *pos = xcalloc(n + 2, sizeof(int)), *src = xcalloc(n + 1, sizeof(int));
    uint8_t *drop = xcalloc(n + 1, 1), *swap = xcalloc(n + 1, 1);
    for (int i = 0; i < n; i++) {
        if (w[i] == 0)
            drop[i] = 1;
        else if (is_cti(w[i]) && i + 1 < n) {
            if (w[i + 1] == 0)
                drop[i + 1] = 1;
            else if (w[i] == 0x03E00008)
                swap[i] = 1;
            i++;
        }
    }
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (drop[i])
            continue;
        if (swap[i]) {
            src[k++] = i + 1;
            src[k++] = i;
            i++;
            continue;
        }
        src[k++] = i;
    }
    for (int j = 0; j < k; j++)
        pos[src[j]] = j;
    pos[n] = k;
    for (int i = n - 1; i >= 0; i--)
        if (drop[i])
            pos[i] = pos[i + 1];
    for (int j = 0; j < k; j++) {
        int i = src[j];
        uint32_t x = w[i];
        if (is_branch(x)) {
            int t = i + 1 + (int16_t)(x & 0xFFFF);
            int nt = t < 0 ? t : t > n ? k + (t - n) : pos[t];
            x = (x & 0xFFFF0000) | ((uint32_t)(nt - (j + 1)) & 0xFFFF);
        }
        ow[j] = x;
        om[j] = mask ? mask[i] : 0;
    }
    free(pos);
    free(src);
    free(drop);
    free(swap);
    return k;
}

static cmp_t compare(const uint32_t *b, const uint32_t *mask, int nb, const uint32_t *r, int nr, int slots)
{
    cmp_t c = {0};
    c.frame_ours = frame_of(b, nb);
    c.frame_ret = frame_of(r, nr);
    c.nwords = nb > nr ? nb : nr;
    int same = nb == nr;
    for (int i = 0; i < nb && i < nr && same; i++)
        same = ((b[i] ^ r[i]) & ~mask[i]) == 0;
    c.exact = same;
    if (same)
        return c;
    /* the canonical forms (EU: delay slots canonicalised; US: as they are) */
    uint32_t *x = xmalloc((nb + 1) * 4), *xm = xmalloc((nb + 1) * 4);
    uint32_t *y = xmalloc((nr + 1) * 4), *ym = xmalloc((nr + 1) * 4);
    int nx, ny;
    if (slots) {
        nx = canon(b, mask, nb, x, xm);
        ny = canon(r, NULL, nr, y, ym);
    } else {
        nx = nb;
        ny = nr;
        memcpy(x, b, nb * 4);
        memcpy(xm, mask, nb * 4);
        memset(ym, 0, nr * 4);
        memcpy(y, r, nr * 4);
    }
    int eq = nx == ny, frame = nx == ny;
    for (int i = 0; i < nx && i < ny; i++) {
        uint32_t d = (x[i] ^ y[i]) & ~xm[i];
        if (d) {
            eq = 0;
            if (!(sp_imm(x[i]) && sp_imm(y[i]) && (d & 0xFFFF0000) == 0))
                frame = 0;
        }
    }
    c.slots = slots && eq;
    c.frameonly = !eq && frame;
    if (!eq) {
        uint32_t *rm = xmalloc((ny + 1) * 4);
        retail_masks(y, ny, rm);
        for (int i = 0; i < nx; i++)
            x[i] &= ~(xm[i] | (i < ny ? rm[i] : 0));
        for (int i = 0; i < ny; i++)
            y[i] &= ~(rm[i] | (i < nx ? xm[i] : 0));
        int big = nx > ny ? nx : ny;
        c.ndiff = big - lcs_words(x, nx, y, ny);
        free(rm);
    }
    free(x);
    free(xm);
    free(y);
    free(ym);
    return c;
}

/* Two retail copies at different addresses. */
static int retail_same(const uint32_t *a, int na, const uint32_t *b, int nb)
{
    if (na != nb)
        return 0;
    uint32_t *ma = xmalloc((na + 1) * 4), *mb = xmalloc((nb + 1) * 4);
    retail_masks(a, na, ma);
    retail_masks(b, nb, mb);
    int same = 1;
    for (int i = 0; i < na && same; i++)
        same = ((a[i] ^ b[i]) & ~(ma[i] | mb[i])) == 0;
    free(ma);
    free(mb);
    return same;
}

/* build/<m>/x.o -> build/<dir>/<m>/x.o */
static char *obj_in(const module_t *m, const char *obj, const char *dir)
{
    size_t bl = strlen(m->build_dir);
    if (!obj || strncmp(obj, m->build_dir, bl) != 0)
        return NULL;
    return xasprintf("build/%s/%s%s", dir, m->name, obj + bl);
}

/* ---- classes ---- */

static const char *short_class(int dus, int deu, int have_eu)
{
    if (!have_eu)
        return dus < 0 ? "no-eu" : NULL;
    if (dus < 0 && deu == dus)
        return "source";
    if (dus < 0 && deu == 0)
        return "artefact";
    if (dus < 0)
        return "mixed";
    if (dus == 0 && deu < 0)
        return "eu-only";
    return NULL;
}

/* Gaps within alignment padding (under 8 bytes) of each other count as the same. */
static const char *gap_class(int gus, int geu, int have_eu)
{
    if (!have_eu)
        return "no-eu";
    if (geu < 0)
        return "mixed";
    if (abs(gus - geu) < 8)
        return "source";
    if (geu < 8)
        return "artefact";
    return "mixed";
}

static void cmp_str(char *buf, size_t n, const cmp_t *c)
{
    if (c->exact)
        snprintf(buf, n, "exact");
    else if (c->slots)
        snprintf(buf, n, "slots");
    else if (c->frameonly)
        snprintf(buf, n, "frame");
    else
        snprintf(buf, n, "%dw", c->ndiff);
}

/* ---- per module ---- */

typedef struct {
    strvec_t a, b, c;
    int bcls[5];
} lists_t;

typedef struct {
    int funcs, cp, cp90, same, c, c_exact, c_slots, c_frame, c_diff, c_nocp, d, d_exact, d_slots, d_frame, d_diff,
        d_nocp;
    int sh[5];
} tot_t;

static const char *const sh_names[] = {"source", "artefact", "mixed", "eu-only", "no-eu"};

static int sh_index(const char *s)
{
    for (int i = 0; i < 5; i++)
        if (s && !strcmp(s, sh_names[i]))
            return i;
    return -1;
}

static int do_module(const char *name, ruleset_t *rs, strvec_t *cn, strvec_t *cf, strvec_t *only, int verbose,
                     int every, int list_only, lists_t *L, tot_t *T)
{
    module_t m;
    module_init(&m, name);
    module_load(&m);
    char *eupath = eu_file(m.exe_path);
    image_t us = {0}, eu = {0};
    if (!image_load(&us, m.exe_path, m.vram, m.rom))
        die("%s: cannot read", m.exe_path);
    if (!eupath || !image_load(&eu, eupath, m.vram, m.rom)) {
        printf("module %s: no EU file (%s)\n", name, eupath ? eupath : "-");
        return 0;
    }
    int rebuilt = us.n != eu.n || memcmp(us.w, eu.w, us.n * 4) != 0;
    if (list_only) {
        if (rebuilt)
            printf("%s\n", name);
        return 0;
    }

    uf_t *uf = xcalloc(m.nfunc + 1, sizeof(uf_t));
    int nu = 0;
    for (int i = 0; i < m.nfunc; i++) {
        func_t *f = &m.funcs[i];
        if (!f->has_raddr || f->raddr < us.vram || (f->raddr - us.vram) / 4 + f->rsize / 4 > (uint32_t)us.n ||
            f->rsize < 4)
            continue;
        uf_t *x = &uf[nu++];
        x->f = f;
        x->module = name;
        x->us_i = (f->raddr - us.vram) / 4;
        x->us_n = f->rsize / 4;
        x->kind = f->orig_asm ? K_ORIG : K_ASM;
        if (!f->orig_asm && f->unit)
            for (int k = 0; k < cn->n; k++)
                if (!strcmp(cn->v[k], f->name) && !strcmp(cf->v[k], f->unit)) {
                    x->kind = K_C;
                    x->pending = rules_blocking(rs, cf->v[k], f->name) != NULL;
                }
    }
    /* drafts: in the NON_MATCHING objects, not C */
    for (int u = 0; u < nu; u++) {
        uf_t *x = &uf[u];
        if (x->kind != K_ASM)
            continue;
        char *p1 = obj_in(&m, x->f->obj, "us-nm"), *p2 = obj_in(&m, x->f->obj, "eu-nm");
        obj_t *o1 = p1 ? obj_get(p1) : NULL, *o2 = p2 ? obj_get(p2) : NULL;
        if ((o1 && map_has(&o1->sym, x->f->name)) || (o2 && map_has(&o2->sym, x->f->name)))
            x->kind = K_DRAFT;
    }

    if (rebuilt)
        find_counterparts(uf, nu, &us, &eu);
    else
        for (int u = 0; u < nu; u++) {
            uf[u].eu_i = uf[u].us_i;
            uf[u].eu_n = uf[u].us_n;
            uf[u].ratio = 1;
        }

    /* Retail against retail first: a module whose every counterpart has the US bytes (relocated fields
       masked) was relinked for EU, not recompiled (the CDSTG map programs with EU data): no answer key. */
    int ncp = 0, nsame = 0;
    for (int u = 0; u < nu; u++) {
        uf_t *x = &uf[u];
        const uint32_t *uw = us.w + x->us_i;
        x->frame_us = frame_of(uw, x->us_n);
        x->gap_us = stack_gap(uw, x->us_n);
        if (x->eu_i >= 0) {
            const uint32_t *ew = eu.w + x->eu_i;
            x->frame_eu = frame_of(ew, x->eu_n);
            x->gap_eu = stack_gap(ew, x->eu_n);
            x->same_as_us = retail_same(uw, x->us_n, ew, x->eu_n);
            ncp++;
            nsame += x->same_as_us;
        }
    }
    int relinked = rebuilt && ncp && nsame == ncp;
    if (relinked)
        rebuilt = 0;

    tot_t t = {0};
    int printed_header = 0;
    for (int u = 0; u < nu; u++) {
        uf_t *x = &uf[u];
        const uint32_t *uw = us.w + x->us_i;
        int has_eu = x->eu_i >= 0;
        const uint32_t *ew = has_eu ? eu.w + x->eu_i : NULL;
        if (x->kind == K_ORIG)
            continue;
        t.funcs++;
        t.cp += has_eu;
        t.cp90 += has_eu && x->ratio >= 0.9f;
        t.same += has_eu && x->same_as_us;

        if (x->kind == K_C || x->kind == K_DRAFT) {
            uint32_t *w, *mk;
            int n;
            char *pus = x->kind == K_C ? xstrdup(x->f->obj ? x->f->obj : "") : obj_in(&m, x->f->obj, "us-nm");
            char *peu = obj_in(&m, x->f->obj, x->kind == K_C ? "eu" : "eu-nm");
            if (pus && obj_func(pus, x->f->name, &w, &mk, &n)) {
                x->have_us = 1;
                x->us = compare(w, mk, n, uw, x->us_n, 0);
                free(w);
                free(mk);
            }
            if (has_eu && rebuilt && peu && obj_func(peu, x->f->name, &w, &mk, &n)) {
                x->have_eu = 1;
                x->eu = compare(w, mk, n, ew, x->eu_n, 1);
                if (verbose && sv_find(only, x->f->name) >= 0) {
                    printf("%s: ours@cdk (%s) | EU 0x%08X\n", x->f->name, peu, eu.vram + 4 * x->eu_i);
                    int big = n > x->eu_n ? n : x->eu_n;
                    for (int i = 0; i < big; i++) {
                        char ba[64] = "", ea[64] = "";
                        if (i < n)
                            mips_disasm(w[i], 4 * i, ba, sizeof(ba));
                        if (i < x->eu_n)
                            mips_disasm(ew[i], eu.vram + 4 * (x->eu_i + i), ea, sizeof(ea));
                        int d = i >= n || i >= x->eu_n || ((w[i] ^ ew[i]) & ~mk[i]);
                        printf("%c %4X  %-34s | %s\n", d ? '*' : ' ', 4 * i, ba, ea);
                    }
                }
                free(w);
                free(mk);
            }
            free(pus);
            free(peu);
            int isc = x->kind == K_C;
            if (isc)
                t.c++;
            else
                t.d++;
            if (!x->have_eu) {
                if (rebuilt)
                    (isc ? t.c_nocp++ : t.d_nocp++);
            } else if (x->eu.exact)
                (isc ? t.c_exact++ : t.d_exact++);
            else if (x->eu.slots)
                (isc ? t.c_slots++ : t.d_slots++);
            else if (x->eu.frameonly)
                (isc ? t.c_frame++ : t.d_frame++);
            else
                (isc ? t.c_diff++ : t.d_diff++);
        }

        int dus = x->have_us ? x->us.frame_ours - x->us.frame_ret : 0;
        int deu = x->have_eu ? x->eu.frame_ours - x->eu.frame_ret : 0;
        const char *sc = (x->have_us && rebuilt) ? short_class(dus, deu, x->have_eu) : NULL;
        if (sc)
            t.sh[sh_index(sc)]++;

        int matched = x->kind == K_C && x->have_us && x->us.exact && !x->pending;
        if (only->n && sv_find(only, x->f->name) < 0)
            continue;

        /* the function line */
        if (every || x->kind == K_C || x->kind == K_DRAFT || only->n) {
            if (!printed_header++)
                printf("module %s: %s | %s%s\n", name, m.exe_path, eupath,
                       rebuilt ? "" : relinked ? " (relinked for EU, code = US)" : " (EU file = US file)");
            char su[16] = "-", se[16] = "-";
            if (x->have_us)
                cmp_str(su, sizeof(su), &x->us);
            if (x->have_eu)
                cmp_str(se, sizeof(se), &x->eu);
            printf("  %-24s %-7s", x->f->name, x->kind == K_C && x->pending ? "pending" : kind_name[x->kind]);
            if (has_eu)
                printf(" EU 0x%08X r%.2f%s", eu.vram + 4 * x->eu_i, x->ratio, x->same_as_us ? "=" : " ");
            else
                printf(" EU -               ");
            printf("  US@2.7.2 %-6s EU@cdk %-6s", su, se);
            printf("  frame US %3d ours %3s | EU %3d ours %3s", x->frame_us,
                   x->have_us ? xasprintf("%d", x->us.frame_ours) : "-", has_eu ? x->frame_eu : -1,
                   x->have_eu ? xasprintf("%d", x->eu.frame_ours) : "-");
            printf("  gap %d/%d", x->gap_us, has_eu ? x->gap_eu : -1);
            if (sc)
                printf("  [%s]", sc);
            printf("\n");
        }
        if (!rebuilt)
            continue;

        /* (a) matched under the rules, not exact against EU */
        if (matched && x->have_eu && !x->eu.exact && !x->eu.slots) {
            char se[16];
            cmp_str(se, sizeof(se), &x->eu);
            sv_push(&L->a, xasprintf("%-8s %-24s %-6s of %3d words  frame EU %3d ours %3d  r%.2f%s", name, x->f->name,
                                     se, x->eu.nwords, x->eu.frame_ret, x->eu.frame_ours, x->ratio,
                                     x->same_as_us ? "  EU = US bytes" : ""));
        }
        /* (b) open functions with a stack shortfall or unread stack bytes */
        if (!matched && x->kind != K_ORIG) {
            const char *cls = NULL, *why = NULL;
            if (x->have_us && dus < 0) {
                cls = short_class(dus, deu, x->have_eu);
                why = "frame";
            } else if (!x->have_us && x->gap_us >= 8) {
                cls = gap_class(x->gap_us, x->gap_eu, has_eu);
                why = "gap";
            }
            if (cls) {
                L->bcls[sh_index(cls)]++;
                sv_push(&L->b, xasprintf("%-8s %-9s %-24s %-7s %-5s US %3d ours %3s gap %3d | EU %3d ours %3s gap %3d  r%.2f",
                                         cls, name, x->f->name, x->kind == K_C && x->pending ? "pending" : kind_name[x->kind], why,
                                         x->frame_us, x->have_us ? xasprintf("%d", x->us.frame_ours) : "-", x->gap_us,
                                         has_eu ? x->frame_eu : -1, x->have_eu ? xasprintf("%d", x->eu.frame_ours) : "-",
                                         has_eu ? x->gap_eu : -1, has_eu ? x->ratio : 0));
            }
        }
        /* (c) exact against EU under cdk, not against US under 2.7.2 */
        if (x->have_eu && (x->eu.exact || x->eu.slots) && x->have_us && !x->us.exact) {
            char su[16];
            cmp_str(su, sizeof(su), &x->us);
            sv_push(&L->c, xasprintf("%-8s %-24s %-7s US@2.7.2 %s of %d words, frame US %d ours %d", name, x->f->name,
                                     kind_name[x->kind], su, x->us.nwords, x->us.frame_ret, x->us.frame_ours));
        }
    }

    printf("module %-9s %s: %d game functions, EU counterpart %d (ratio >= 0.9: %d), EU = US bytes %d\n", name,
           rebuilt ? "rebuilt" : relinked ? "relinked" : "EU = US", t.funcs, t.cp, t.cp90, t.same);
    if (rebuilt) {
        printf("  C %d: exact %d, slots %d, frame %d, differs %d, no counterpart %d | drafts %d: exact %d, slots %d, "
               "frame %d, differs %d, no counterpart %d\n",
               t.c, t.c_exact, t.c_slots, t.c_frame, t.c_diff, t.c_nocp, t.d, t.d_exact, t.d_slots, t.d_frame, t.d_diff,
               t.d_nocp);
        printf("  stack shortfall: source %d, artefact %d, mixed %d, eu-only %d, no-eu %d\n", t.sh[0], t.sh[1],
               t.sh[2], t.sh[3], t.sh[4]);
    }
    if (rebuilt) {
        T->funcs += t.funcs; T->cp += t.cp; T->cp90 += t.cp90; T->same += t.same;
        T->c += t.c; T->c_exact += t.c_exact; T->c_slots += t.c_slots; T->c_frame += t.c_frame; T->c_diff += t.c_diff; T->c_nocp += t.c_nocp;
        T->d += t.d; T->d_exact += t.d_exact; T->d_slots += t.d_slots; T->d_frame += t.d_frame; T->d_diff += t.d_diff; T->d_nocp += t.d_nocp;
        for (int i = 0; i < 5; i++)
            T->sh[i] += t.sh[i];
    }
    return rebuilt + 2 * relinked;
}

int main(int argc, char **argv)
{
    strvec_t mods = {0}, only = {0};
    int verbose = 0, every = 0, list_only = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-m") && i + 1 < argc)
            sv_push(&mods, argv[++i]);
        else if (!strcmp(argv[i], "-v"))
            verbose = 1;
        else if (!strcmp(argv[i], "-a"))
            every = 1;
        else if (!strcmp(argv[i], "-l"))
            list_only = 1;
        else if (argv[i][0] == '-') {
            fprintf(stderr, "usage: eucheck [-m module]... [-v] [-a] [-l] [function...]\n");
            return 2;
        } else
            sv_push(&only, argv[i]);
    }
    if (!mods.n)
        sv_push(&mods, "main");
    g_debug = getenv("EUCHECK_DEBUG");
    strvec_t orig = {0}, cn = {0}, cf = {0};
    ruleset_t rs;
    if (!list_only) {
        read_all_orig_asm(&orig);
        rules_run(&rs, &orig);
        rules_c_functions(&rs, &cn, &cf);
    }
    lists_t L = {0};
    tot_t T = {0};
    int nreb = 0, nsame = 0, nrelink = 0;
    for (int i = 0; i < mods.n; i++) {
        int r = do_module(mods.v[i], &rs, &cn, &cf, &only, verbose, every, list_only, &L, &T);
        nreb += r == 1;
        nrelink += r == 2;
        nsame += r == 0;
    }
    if (list_only)
        return 0;
    if (mods.n > 1) {
        printf("\ntotal over %d recompiled modules (%d relinked only, %d with the US file): %d game functions, EU "
               "counterpart %d (>= 0.9: %d), EU = US bytes %d\n",
               nreb, nrelink, nsame, T.funcs, T.cp, T.cp90, T.same);
        printf("  C %d: exact %d, slots %d, frame %d, differs %d, no counterpart %d | drafts %d: exact %d, slots %d, "
               "frame %d, differs %d, no counterpart %d\n",
               T.c, T.c_exact, T.c_slots, T.c_frame, T.c_diff, T.c_nocp, T.d, T.d_exact, T.d_slots, T.d_frame, T.d_diff,
               T.d_nocp);
        printf("  stack shortfall: source %d, artefact %d, mixed %d, eu-only %d, no-eu %d\n", T.sh[0], T.sh[1],
               T.sh[2], T.sh[3], T.sh[4]);
    }
    printf("\n(a) matched under the rules, not exact (or slots) against EU under cdk: %d\n", L.a.n);
    for (int i = 0; i < L.a.n; i++)
        printf("  %s\n", L.a.v[i]);
    printf("\n(b) open functions with a stack shortfall (frame) or unread stack bytes (gap): %d "
           "(source %d, artefact %d, mixed %d, no-eu %d)\n",
           L.b.n, L.bcls[0], L.bcls[1], L.bcls[2], L.bcls[4]);
    for (int i = 0; i < L.b.n; i++)
        printf("  %s\n", L.b.v[i]);
    printf("\n(c) exact (or slots) against EU under cdk, not exact against US under 2.7.2: %d\n", L.c.n);
    for (int i = 0; i < L.c.n; i++)
        printf("  %s\n", L.c.v[i]);
    return 0;
}
