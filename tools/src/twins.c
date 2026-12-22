/* twins.c -- twin finder: functions with the same retail bytes in every module, relocated fields masked.

   usage: twins [-p] [-m pattern]... [-n min] [-s size] [-L] [-q] module...

   For every function of every given module, the retail bytes are taken with the fields that a relocation
   of the built object covers masked out (jal targets, %hi/%lo immediates, $gp-relative offsets: the same
   masks fdiff uses for "only in relocated fields"). Functions with equal masked bytes and equal size form
   a group. Every byte gate is green, so the built objects' relocations sit exactly on retail's words.

   Output, one line per group and one per member, every line starting with the group id (grep G0042):
     G0042 0x0058 x127  C 1  pending 0  asm 126
     G0042 0x0058 C        cdstg000:func_8015F3D0  src/cdstg000/map_common.c
     G0042 0x0058 asm      cdstg001:func_80154378  src/cdstg001/map_common.c
   Member status: C (defined in C, bytes match, no [match] rule finding: matched under the rules),
   pending (C, bytes match, a [match] rule fails: MATCH-PENDING), differs (C, bytes do not match),
   asm (INCLUDE_ASM, or an assembly file), orig (ORIGINAL-ASM, only with -L).
   Groups are sorted by the bytes still in assembly (size x asm members), largest first.

   -p          only groups with at least one C member (matched under the rules) and one asm member:
               the "port these now" list
   -m pattern  only groups with a member in a module matching the pattern (fnmatch: 'cdstg*'), repeatable
   -n min      only groups with at least min members (default 2)
   -s size     only functions of at least size bytes (default 0; 0x10 drops the empty functions)
   -L          include ORIGINAL-ASM (library) functions
   -q          group lines only (with -t: pair lines only)

   Template mode (-t): functions built from one template with other constants (clut, tpage, counts, kinds,
   entries) or other callees are not byte twins, so the groups above miss them. With -t every word is
   reduced to its shape: the opcode and registers stay, every 16-bit immediate (stack offsets, constants,
   %hi/%lo and $gp offsets), the shift amounts and the j/jal targets are masked; branch offsets stay (they
   are the control flow). Functions with equal shapes form a template. For every asm function the tool
   picks the C member (matched under the rules) of its template with the fewest differing words, same
   module first, and prints what differs. Pairs that are byte twins (only relocated fields differ) are
   left to twinport and only counted. Near matches: an asm function without a template partner is
   compared with every C function of a similar length on the opcode alone (registers and immediates
   ignored): an opcode histogram bounds the score, a banded longest common subsequence gives it
   (2 * equal / (n + m), difflib's ratio); a score of at least -r (default 0.90) is a near pair, the best
   C partner is kept.

   Output, one line per pair (largest first, then by score), then one line per difference:
     P0001 0x01A0 tmpl 1.000  asm main:func_8002B000 (src/main/fld_layer.c)  C main:func_8002A000 (src/main/fld_layer.c)  imm 2 call 1 data 1 stack 3 ops 0
     P0001   +0x0014 addiu      imm   0x10 -> 0x20
     P0001   +0x0040 jal        call  func_80012345 -> func_80054321
     P0001   +0x0050 lw         data  D_800C0000 -> D_800C0010
     P0001   +0x0060 lh         op    lh -> lhu                 (near pairs only)
     P0001   +0x0064 sw         op    + sw (only in asm)        (near pairs: inserted / dropped words)
     P0001   -       lui        op    - lui (only in C, at C +0x014C)
     P0001   stack: 3 sp offsets / frame size differ (frame 0x28 -> 0x30)
   The values read "C -> asm": what the C has, what the asm function needs. data names come from the
   built objects' relocations (a C object's statics read as section+offset; %hi halves are not shown, the
   %lo shows the symbol; local j targets are not shown). A summary counts the pairs per module family (main, boot, opening, ut, cdef,
   cdgd, cdstg) of the asm member. -m filters on the asm member's module.

   -t          template mode
   -N          template mode without near pairs
   -r ratio    near-pair threshold (default 0.90)
   -d max      at most max difference lines per pair (default 40; 0 = all)
   -a          also list templates with two or more asm members and no C member, before the pairs:
                 A0001 0x0068 x2  tmpl  main:func_8002EF54 main:func_8002F0B8
               ("twins" instead of "tmpl" when they are byte twins): write one, port the others
   With -t, -s defaults to 0x20 (functions of 8 instructions and more). */
#include "common.h"

#include <fnmatch.h>
#include <stdlib.h>
#include <string.h>

enum { ST_C, ST_PENDING, ST_DIFFERS, ST_ASM, ST_ORIG };
static const char *const st_name[] = {"C", "pending", "differs", "asm", "orig"};

typedef struct {
    module_t *mod;
    func_t *f;
    uint32_t *words;  /* masked retail words */
    int nwords;
    uint64_t hash;
    /* template mode */
    uint32_t *raw;    /* retail words */
    uint8_t *rtype;   /* relocation type per word (0: none) */
    char **rsym;      /* relocation target per word: symbol, or section+addend */
    uint32_t *shape;  /* template words */
    uint64_t thash;
    int status;
    const char *file; /* source file (the C file for C and INCLUDE_ASM functions) */
} entry_t;

typedef struct {
    int first, n;     /* range in the sorted entries */
    int count[5];
    uint64_t asm_bytes;
} group_t;

static uint64_t fnv(const uint32_t *w, int n, uint32_t size)
{
    uint64_t h = 1469598103934665603ULL ^ size;
    for (int i = 0; i < n; i++)
        for (int b = 0; b < 4; b++) {
            h ^= (w[i] >> (b * 8)) & 0xFF;
            h *= 1099511628211ULL;
        }
    return h;
}

static int cmp_entry(const void *a, const void *b)
{
    const entry_t *x = a, *y = b;
    if (x->f->rsize != y->f->rsize)
        return x->f->rsize < y->f->rsize ? -1 : 1;
    if (x->hash != y->hash)
        return x->hash < y->hash ? -1 : 1;
    int c = memcmp(x->words, y->words, x->nwords * 4);
    if (c)
        return c;
    /* members in module order (the order given), then by address */
    if (x->mod != y->mod)
        return x->mod < y->mod ? -1 : 1;
    return x->f->raddr < y->f->raddr ? -1 : x->f->raddr > y->f->raddr;
}

static int same(const entry_t *x, const entry_t *y)
{
    return x->f->rsize == y->f->rsize && x->hash == y->hash && !memcmp(x->words, y->words, x->nwords * 4);
}

static entry_t *g_ent;

static int cmp_group(const void *a, const void *b)
{
    const group_t *x = a, *y = b;
    if (x->asm_bytes != y->asm_bytes)
        return x->asm_bytes > y->asm_bytes ? -1 : 1;
    if (g_ent[x->first].f->rsize != g_ent[y->first].f->rsize)
        return g_ent[x->first].f->rsize > g_ent[y->first].f->rsize ? -1 : 1;
    return x->first - y->first;
}

/* Masks of every function in one built object, by its relocations. */
static void mask_object(const char *obj, entry_t *ent, int n, int tmpl)
{
    elf_t *o = elf_load(obj);
    if (!o)
        return;
    elfrel_t **rels = xcalloc(o->nsec, sizeof(elfrel_t *));
    int *nrels = xcalloc(o->nsec, sizeof(int));
    for (int i = 0; i < o->nsec; i++)
        nrels[i] = elf_rels_for(o, i, &rels[i]);
    map_t sym = {0};
    for (int i = 0; i < o->nsym; i++) {
        elfsym_t *s = &o->sym[i];
        if (s->type == ELF_STT_FUNC && s->shndx && s->shndx < o->nsec)
            map_put(&sym, s->name, s);
    }
    for (int k = 0; k < n; k++) {
        entry_t *e = &ent[k];
        if (!e->f->obj || strcmp(e->f->obj, obj))
            continue;
        elfsym_t *s = map_get(&sym, e->f->name);
        if (!s)
            continue;
        for (int r = 0; r < nrels[s->shndx]; r++) {
            elfrel_t *x = &rels[s->shndx][r];
            if (x->off < s->value || x->off >= s->value + s->size)
                continue;
            int w = (x->off - s->value) / 4;
            if (w >= e->nwords)
                continue;
            e->words[w] &= ~mips_reloc_mask(x->type);
            if (!tmpl || !mips_reloc_mask(x->type) || x->sym >= (uint32_t)o->nsym)
                continue;
            elfsym_t *t = &o->sym[x->sym];
            e->rtype[w] = x->type;
            free(e->rsym[w]);
            if (t->name && t->name[0] && t->type != 3 /* STT_SECTION */)
                e->rsym[w] = xstrdup(t->name);
            else {
                /* a section symbol: the addend sits in the instruction (REL) */
                const char *sec = t->shndx < o->nsec ? o->sec[t->shndx].name : "?";
                int16_t a = (int16_t)(e->raw[w] & 0xFFFF);
                e->rsym[w] = a < 0 ? xasprintf("%s-0x%X", sec, -(int)a) : xasprintf("%s+0x%X", sec, a);
            }
        }
    }
    for (int i = 0; i < o->nsec; i++)
        free(rels[i]);
    free(rels);
    free(nrels);
    free(sym.keys);
    free(sym.vals);
    elf_free(o);
}

/* ===== Template mode ===== */

/* The shape of one word: opcode and registers, without immediates, shift amounts and jump targets. */
static uint32_t shape_word(uint32_t w)
{
    uint32_t op = w >> 26;
    switch (op) {
    case 0: {
        uint32_t fn = w & 63;
        return fn == 0 || fn == 2 || fn == 3 ? w & ~(31u << 6) : w;
    }
    case 1:
    case 4: case 5: case 6: case 7:  /* branches: the offset is the control flow */
    case 16: case 17: case 18: case 19:  /* coprocessor moves and GTE commands */
        return w;
    case 2: case 3:
        return w & 0xFC000000;
    default:
        return w & 0xFFFF0000;
    }
}

/* The opcode alone (registers and immediates ignored), for near pairs. */
static uint32_t op_class(uint32_t w)
{
    uint32_t op = w >> 26, rs = (w >> 21) & 31, rt = (w >> 16) & 31;
    if (w == 0)
        return 0xFFFFFFFF; /* nop */
    if (op == 0)
        return w & 63;
    if (op == 1)
        return op << 16 | rt;
    if (op >= 16 && op <= 19)
        return op << 16 | rs << 8 | (rs >= 16 ? (w & 63) : 0);
    if (op == 4 && rs == 0 && rt == 0)
        return 0x7F0000; /* b */
    return op << 16;
}

static int same_shape(const entry_t *x, const entry_t *y)
{
    return x->nwords == y->nwords && x->thash == y->thash && !memcmp(x->shape, y->shape, x->nwords * 4);
}

static int cmp_shape(const void *a, const void *b)
{
    const entry_t *x = a, *y = b;
    if (x->nwords != y->nwords)
        return x->nwords < y->nwords ? -1 : 1;
    if (x->thash != y->thash)
        return x->thash < y->thash ? -1 : 1;
    int c = memcmp(x->shape, y->shape, x->nwords * 4);
    if (c)
        return c;
    if (x->mod != y->mod)
        return x->mod < y->mod ? -1 : 1;
    return x->f->raddr < y->f->raddr ? -1 : x->f->raddr > y->f->raddr;
}

/* Words that differ outside relocated fields, and whether every relocated field names the same target. */
static int ndiff_words(const entry_t *a, const entry_t *b)
{
    int n = 0;
    for (int i = 0; i < a->nwords; i++)
        if (a->words[i] != b->words[i])
            n++;
    return n;
}

static int is_stack_word(uint32_t w)
{
    uint32_t op = w >> 26, rs = (w >> 21) & 31;
    if (op == 9 && rs == 29 && ((w >> 16) & 31) == 29)
        return 1; /* addiu $sp, $sp, frame */
    if (rs == 29 && ((op >= 32 && op <= 46) || op == 50 || op == 58 || op == 8 || op == 9))
        return 1; /* sp-relative access or address */
    return 0;
}

static void mnem(uint32_t w, char *buf, size_t n)
{
    char d[96];
    mips_disasm(w, 0, d, sizeof(d));
    size_t k = strcspn(d, " ");
    if (k >= n)
        k = n - 1;
    memcpy(buf, d, k);
    buf[k] = 0;
}

static const char *imm_str(uint32_t w, char *buf)
{
    uint32_t op = w >> 26;
    if (op == 0)
        sprintf(buf, "%u", (w >> 6) & 31);
    else if (op >= 12 && op <= 15)
        sprintf(buf, "0x%X", w & 0xFFFF);
    else {
        int16_t v = (int16_t)(w & 0xFFFF);
        if (v < 0)
            sprintf(buf, "-0x%X", -(int)v);
        else
            sprintf(buf, "0x%X", v);
    }
    return buf;
}

typedef struct {
    int asm_i, c_i;
    int near;         /* 0: same template, 1: near pair */
    double score;
    int nimm, ncall, ndata, nstack, nops;
} pair_t;

static entry_t *g_tent;
static uint32_t **g_cls; /* opcode classes per entry (near pairs) */

static int cmp_pair(const void *a, const void *b)
{
    const pair_t *x = a, *y = b;
    uint32_t sx = g_tent[x->asm_i].f->rsize, sy = g_tent[y->asm_i].f->rsize;
    if (x->near != y->near)
        return x->near - y->near;
    if (x->near && x->score != y->score)
        return x->score > y->score ? -1 : 1;
    if (sx != sy)
        return sx > sy ? -1 : 1;
    return x->asm_i - y->asm_i;
}

/* Longest common subsequence of two opcode-class sequences inside a diagonal band; with al, the
   alignment as index pairs (-1 for a gap), C first. Returns the number of equal pairs. */
static int band_lcs(const uint32_t *x, int n, const uint32_t *y, int m, int band, int (*al)[2], int *nal)
{
    int w = 2 * band + 1;
    int *dp = xcalloc((size_t)(n + 1) * w, sizeof(int));
    uint8_t *dir = al ? xcalloc((size_t)(n + 1) * w, 1) : NULL;
#define AT(i, j) ((size_t)(i) * w + ((j) - (i) + band))
    for (int i = 0; i <= n; i++) {
        int lo = i - band < 0 ? 0 : i - band, hi = i + band > m ? m : i + band;
        for (int j = lo; j <= hi; j++) {
            int v = 0, d = 0;
            if (i && j) {
                if (x[i - 1] == y[j - 1] && dp[AT(i - 1, j - 1)] + 1 > v) {
                    v = dp[AT(i - 1, j - 1)] + 1;
                    d = 3;
                }
                if (j - 1 >= i - band && dp[AT(i, j - 1)] > v) {
                    v = dp[AT(i, j - 1)];
                    d = 2;
                }
                if (j <= i - 1 + band && dp[AT(i - 1, j)] > v) {
                    v = dp[AT(i - 1, j)];
                    d = 1;
                }
                if (!d) /* nothing equal yet: step diagonally, or along the edge of the band */
                    d = j - 1 >= i - band && j - 1 > i - 1 ? 2 : j > i - 1 + band ? 2 : 1;
            } else
                d = i ? 1 : 2;
            dp[AT(i, j)] = v;
            if (dir)
                dir[AT(i, j)] = d;
        }
    }
    int r = m >= n - band && m <= n + band ? dp[AT(n, m)] : 0;
    if (al) {
        int i = n, j = m, k = 0;
        while (i > 0 || j > 0) {
            int d = dir[AT(i, j)];
            if (d == 3) {
                al[k][0] = --i;
                al[k][1] = --j;
            } else if (d == 2) {
                al[k][0] = -1;
                al[k][1] = --j;
            } else {
                al[k][0] = --i;
                al[k][1] = -1;
            }
            k++;
        }
        for (int l = 0; l < k / 2; l++) {
            int t0 = al[l][0], t1 = al[l][1];
            al[l][0] = al[k - 1 - l][0];
            al[l][1] = al[k - 1 - l][1];
            al[k - 1 - l][0] = t0;
            al[k - 1 - l][1] = t1;
        }
        *nal = k;
    }
#undef AT
    free(dp);
    free(dir);
    return r;
}

static int near_band(int n, int m)
{
    int d = n > m ? n - m : m - n;
    return d + (n > m ? n : m) / 20 + 2;
}

/* Walk the differences of a pair; with out, print them (at most maxd lines). */
static void pair_diff(pair_t *p, const char *tag, FILE *out, int maxd)
{
    const entry_t *c = &g_tent[p->c_i], *a = &g_tent[p->asm_i];
    int shown = 0, nal = 0;
    uint32_t fc = 0, fa = 0;
    int (*al)[2] = xcalloc(c->nwords + a->nwords + 1, sizeof(*al));
    if (!p->near || c->nwords == a->nwords) {
        nal = a->nwords;
        for (int i = 0; i < nal; i++)
            al[i][0] = al[i][1] = i;
    } else
        band_lcs(g_cls[p->c_i], c->nwords, g_cls[p->asm_i], a->nwords, near_band(c->nwords, a->nwords), al, &nal);
    p->nimm = p->ncall = p->ndata = p->nstack = p->nops = 0;
    for (int k = 0; k < nal; k++) {
        int ic = al[k][0], ia = al[k][1];
        char m1[16], m2[16], b1[24], b2[24], line[256];
        int off = ia >= 0 ? ia * 4 : -1;
        line[0] = 0;
        if (ic < 0 || ia < 0) {
            p->nops++;
            mnem(ic < 0 ? a->raw[ia] : c->raw[ic], m1, sizeof(m1));
            if (ic < 0)
                snprintf(line, sizeof(line), "%-10s op    + %s (only in asm)", m1, m1);
            else
                snprintf(line, sizeof(line), "%-10s op    - %s (only in C, at C +0x%04X)", m1, m1, ic * 4);
            if (ia < 0) {
                if (out && (!maxd || shown < maxd)) {
                    fprintf(out, "%s   -       %s\n", tag, line);
                    shown++;
                }
                continue;
            }
        } else {
            uint32_t wc = c->raw[ic], wa = a->raw[ia];
            if (op_class(wc) != op_class(wa)) {
                p->nops++;
                mnem(wc, m1, sizeof(m1));
                mnem(wa, m2, sizeof(m2));
                snprintf(line, sizeof(line), "%-10s op    %s -> %s", m1, m1, m2);
            } else if ((wc >> 26) == 2) {
                continue; /* j inside the function: the control flow, equal by the alignment */
            } else if (c->rtype[ic] || a->rtype[ia]) {
                const char *s1 = c->rsym[ic] ? c->rsym[ic] : "(none)", *s2 = a->rsym[ia] ? a->rsym[ia] : "(none)";
                if (c->rtype[ic] == 5 && a->rtype[ia] == 5)
                    continue; /* %hi: the %lo shows the target */
                if (!strcmp(s1, s2) && c->words[ic] == a->words[ia])
                    continue;
                mnem(wc, m1, sizeof(m1));
                int call = (wc >> 26) == 3;
                if (call)
                    p->ncall++;
                else
                    p->ndata++;
                if (strcmp(s1, s2))
                    snprintf(line, sizeof(line), "%-10s %s  %s -> %s", m1, call ? "call" : "data", s1, s2);
                else
                    snprintf(line, sizeof(line), "%-10s %s  %s (%s -> %s)", m1, call ? "call" : "data", s1,
                             imm_str(wc, b1), imm_str(wa, b2));
            } else if (shape_word(wc) != wc || shape_word(wa) != wa) {
                /* an instruction with an immediate field */
                uint32_t ic_ = wc ^ shape_word(wc), ia_ = wa ^ shape_word(wa);
                if (ic_ == ia_ || (wc >> 26) == 2 || (wc >> 26) == 3)
                    continue;
                if (is_stack_word(wc) && is_stack_word(wa)) {
                    p->nstack++;
                    if ((wc >> 26) == 9 && ((wc >> 16) & 31) == 29 && (int16_t)wc < 0) {
                        fc = -(int16_t)wc;
                        fa = -(int16_t)wa;
                    }
                    continue;
                }
                p->nimm++;
                mnem(wc, m1, sizeof(m1));
                snprintf(line, sizeof(line), "%-10s imm   %s -> %s", m1, imm_str(wc, b1), imm_str(wa, b2));
            }
        }
        if (line[0] && out && (!maxd || shown < maxd)) {
            fprintf(out, "%s   +0x%04X %s\n", tag, off, line);
            shown++;
        }
    }
    free(al);
    if (out && p->nstack) {
        if (fc != fa)
            fprintf(out, "%s   stack: %d sp offsets / frame size differ (frame 0x%X -> 0x%X)\n", tag, p->nstack, fc,
                    fa);
        else
            fprintf(out, "%s   stack: %d sp offsets differ\n", tag, p->nstack);
    }
    if (out && maxd && shown >= maxd)
        fprintf(out, "%s   ...\n", tag);
}

static void family(const char *mod, char *buf, size_t n)
{
    size_t k = 0;
    while (mod[k] && !(mod[k] >= '0' && mod[k] <= '9') && k + 1 < n) {
        buf[k] = mod[k];
        k++;
    }
    buf[k] = 0;
}

static int template_mode(entry_t *ent, int nent, strvec_t *pats, int quiet, int near, double ratio, int maxd,
                         int asmonly)
{
    for (int i = 0; i < nent; i++) {
        entry_t *e = &ent[i];
        e->shape = xcalloc(e->nwords, sizeof(uint32_t));
        for (int w = 0; w < e->nwords; w++)
            e->shape[w] = shape_word(e->raw[w]);
        e->thash = fnv(e->shape, e->nwords, e->nwords * 4);
        e->hash = fnv(e->words, e->nwords, e->f->rsize);
    }
    qsort(ent, nent, sizeof(entry_t), cmp_shape);
    g_tent = ent;

    pair_t *pr = NULL;
    int np = 0, cap = 0, ntwin = 0, ntmpl_groups = 0, nasmonly = 0;
    char *has = xcalloc(nent, 1); /* asm entries with a template pair */
    for (int i = 0; i < nent;) {
        int j = i + 1;
        while (j < nent && same_shape(&ent[i], &ent[j]))
            j++;
        int nc = 0, na = 0;
        for (int k = i; k < j; k++) {
            nc += ent[k].status == ST_C;
            na += ent[k].status == ST_ASM;
        }
        if (nc && na)
            ntmpl_groups++;
        if (asmonly && !nc && na >= 2) {
            /* a template with only asm members: write one, the others follow */
            int hit = !pats->n, twin = 1;
            for (int k = i; k < j; k++) {
                for (int q = 0; q < pats->n && !hit; q++)
                    hit = ent[k].status == ST_ASM && !fnmatch(pats->v[q], ent[k].mod->name, 0);
                if (ent[k].status == ST_ASM && (ent[k].hash != ent[i].hash ||
                                                memcmp(ent[k].words, ent[i].words, ent[i].nwords * 4)))
                    twin = 0;
            }
            if (hit) {
                nasmonly++;
                printf("A%04d 0x%04X x%-3d %s", nasmonly, ent[i].nwords * 4, na, twin ? "twins" : "tmpl ");
                for (int k = i; k < j; k++)
                    if (ent[k].status == ST_ASM)
                        printf(" %s:%s", ent[k].mod->name, ent[k].f->name);
                printf("\n");
            }
        }
        for (int k = i; nc && k < j; k++) {
            entry_t *a = &ent[k];
            if (a->status != ST_ASM)
                continue;
            int best = -1, bestd = 0, twin = 0;
            for (int l = i; l < j; l++) {
                entry_t *c = &ent[l];
                if (c->status != ST_C)
                    continue;
                if (c->hash == a->hash && !memcmp(c->words, a->words, a->nwords * 4)) {
                    twin = 1;
                    break;
                }
                int d = ndiff_words(c, a);
                if (best < 0 || d < bestd || (d == bestd && c->mod == a->mod && ent[best].mod != a->mod)) {
                    best = l;
                    bestd = d;
                }
            }
            has[k] = 1;
            if (twin) {
                ntwin++;
                continue;
            }
            if (np == cap) {
                cap = cap ? cap * 2 : 256;
                pr = xrealloc(pr, cap * sizeof(pair_t));
            }
            pair_t *p = &pr[np++];
            memset(p, 0, sizeof(*p));
            p->asm_i = k;
            p->c_i = best;
            p->score = 1.0;
        }
        i = j;
    }

    /* near pairs: asm functions without a template partner against every C function of a similar
       length: an opcode histogram bounds the score, a banded LCS of the opcodes gives it */
    if (near) {
        g_cls = xcalloc(nent, sizeof(uint32_t *));
        uint16_t **hist = xcalloc(nent, sizeof(uint16_t *));
        for (int i = 0; i < nent; i++) {
            if (ent[i].status != ST_C && ent[i].status != ST_ASM)
                continue;
            g_cls[i] = xcalloc(ent[i].nwords, sizeof(uint32_t));
            hist[i] = xcalloc(256, sizeof(uint16_t));
            for (int w = 0; w < ent[i].nwords; w++) {
                uint32_t k = op_class(ent[i].raw[w]);
                g_cls[i][w] = k;
                hist[i][(k * 2654435761u) >> 24]++;
            }
        }
        for (int k = 0; k < nent; k++) {
            if (ent[k].status != ST_ASM || has[k])
                continue;
            int n = ent[k].nwords, best = -1, bestd = 0;
            double bests = 0;
            for (int l = 0; l < nent; l++) {
                if (ent[l].status != ST_C)
                    continue;
                int m = ent[l].nwords;
                if (2.0 * (n < m ? n : m) / (n + m) < ratio)
                    continue;
                int eq = 0;
                for (int h = 0; h < 256; h++)
                    eq += hist[k][h] < hist[l][h] ? hist[k][h] : hist[l][h];
                if (2.0 * eq / (n + m) < ratio || 2.0 * eq / (n + m) < bests)
                    continue;
                int lcs = band_lcs(g_cls[l], m, g_cls[k], n, near_band(m, n), NULL, NULL);
                double sc = 2.0 * lcs / (n + m);
                if (sc < ratio)
                    continue;
                int d = m == n ? ndiff_words(&ent[l], &ent[k]) : 0;
                if (sc > bests || (sc == bests && d < bestd)) {
                    best = l;
                    bests = sc;
                    bestd = d;
                }
            }
            if (best < 0)
                continue;
            if (np == cap) {
                cap = cap ? cap * 2 : 256;
                pr = xrealloc(pr, cap * sizeof(pair_t));
            }
            pair_t *p = &pr[np++];
            memset(p, 0, sizeof(*p));
            p->asm_i = k;
            p->c_i = best;
            p->near = 1;
            p->score = bests;
        }
        for (int i = 0; i < nent; i++)
            free(hist[i]);
        free(hist);
    }

    /* the module filter applies to the asm member */
    int kept = 0;
    for (int i = 0; i < np; i++) {
        int hit = !pats->n;
        for (int q = 0; q < pats->n && !hit; q++)
            hit = !fnmatch(pats->v[q], ent[pr[i].asm_i].mod->name, 0);
        if (hit)
            pr[kept++] = pr[i];
    }
    np = kept;
    qsort(pr, np, sizeof(pair_t), cmp_pair);

    map_t fam = {0};
    strvec_t fams = {0};
    uint64_t bytes[2] = {0, 0};
    int cnt[2] = {0, 0};
    for (int i = 0; i < np; i++) {
        pair_t *p = &pr[i];
        entry_t *a = &ent[p->asm_i], *c = &ent[p->c_i];
        char tag[16];
        snprintf(tag, sizeof(tag), "P%04d", i + 1);
        pair_diff(p, tag, NULL, 0);
        printf("%s 0x%04X %s %.3f  asm %s:%s (%s)  C %s:%s (%s)  imm %d call %d data %d stack %d ops %d\n", tag,
               a->f->rsize, p->near ? "near" : "tmpl", p->score, a->mod->name, a->f->name,
               a->file ? a->file : "?", c->mod->name, c->f->name, c->file ? c->file : "?", p->nimm, p->ncall,
               p->ndata, p->nstack, p->nops);
        if (!quiet)
            pair_diff(p, tag, stdout, maxd);
        char fb[32];
        family(a->mod->name, fb, sizeof(fb));
        if (!map_has(&fam, fb)) {
            sv_push(&fams, fb);
            map_put(&fam, fb, xcalloc(4, sizeof(uint64_t)));
        }
        uint64_t *v = map_get(&fam, fb);
        v[p->near * 2]++;
        v[p->near * 2 + 1] += a->f->rsize;
        cnt[p->near]++;
        bytes[p->near] += a->f->rsize;
    }
    printf("%d template groups with a C and an asm member; %d asm byte twins of a C function left to twinport\n",
           ntmpl_groups, ntwin);
    if (asmonly)
        printf("%d template groups with two or more asm members and no C member (A lines)\n", nasmonly);
    for (int k = 0; k < fams.n; k++) {
        uint64_t *v = map_get(&fam, fams.v[k]);
        printf("family %-8s tmpl %4llu pairs (0x%05llX bytes)  near %4llu pairs (0x%05llX bytes)\n", fams.v[k],
               (unsigned long long)v[0], (unsigned long long)v[1], (unsigned long long)v[2],
               (unsigned long long)v[3]);
    }
    printf("%d pairs: %d tmpl (0x%llX bytes in asm), %d near (0x%llX bytes in asm)\n", np, cnt[0],
           (unsigned long long)bytes[0], cnt[1], (unsigned long long)bytes[1]);
    free(has);
    free(pr);
    return 0;
}

static void usage(void)
{
    fprintf(stderr, "usage: twins [-p] [-m pattern]... [-n min] [-s size] [-L] [-q] module...\n"
                    "       twins -t [-N] [-a] [-r ratio] [-d max] [-m pattern]... [-s size] [-q] module...\n");
    exit(2);
}

int main(int argc, char **argv)
{
    strvec_t pats = {0}, mods = {0};
    int port = 0, minn = 2, lib = 0, quiet = 0, tmpl = 0, near = 1, maxd = 40, have_size = 0, asmonly = 0;
    double ratio = 0.90;
    uint32_t minsize = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-p"))
            port = 1;
        else if (!strcmp(argv[i], "-L"))
            lib = 1;
        else if (!strcmp(argv[i], "-q"))
            quiet = 1;
        else if (!strcmp(argv[i], "-m") && i + 1 < argc)
            sv_push(&pats, argv[++i]);
        else if (!strcmp(argv[i], "-n") && i + 1 < argc)
            minn = strtol(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "-s") && i + 1 < argc) {
            minsize = strtoul(argv[++i], NULL, 0);
            have_size = 1;
        } else if (!strcmp(argv[i], "-t"))
            tmpl = 1;
        else if (!strcmp(argv[i], "-N"))
            near = 0;
        else if (!strcmp(argv[i], "-a"))
            asmonly = 1;
        else if (!strcmp(argv[i], "-r") && i + 1 < argc)
            ratio = strtod(argv[++i], NULL);
        else if (!strcmp(argv[i], "-d") && i + 1 < argc)
            maxd = strtol(argv[++i], NULL, 0);
        else if (argv[i][0] == '-')
            usage();
        else
            sv_push(&mods, argv[i]);
    }
    if (!mods.n)
        usage();
    if (tmpl && !have_size)
        minsize = 0x20;

    strvec_t orig = {0}, cnames = {0}, cfiles = {0};
    read_all_orig_asm(&orig);
    ruleset_t rs;
    rules_run(&rs, &orig);
    rules_c_functions(&rs, &cnames, &cfiles);
    map_t cdef = {0}; /* "file:name" -> index+1 in cnames */
    for (int k = 0; k < cnames.n; k++) {
        char *key = xasprintf("%s:%s", cfiles.v[k], cnames.v[k]);
        map_put(&cdef, key, (void *)(uintptr_t)(k + 1));
        free(key);
    }

    module_t *m = xcalloc(mods.n, sizeof(module_t));
    entry_t *ent = NULL;
    int nent = 0, cap = 0;
    for (int k = 0; k < mods.n; k++) {
        module_init(&m[k], mods.v[k]);
        module_load(&m[k]);
        int base = nent;
        for (int j = 0; j < m[k].nfunc; j++) {
            func_t *f = &m[k].funcs[j];
            if (!f->has_raddr || f->rsize < 4 || f->rsize < minsize || (f->orig_asm && !lib))
                continue;
            uint32_t roff = f->raddr - m[k].vram + m[k].rom;
            if (f->raddr < m[k].vram || (uint64_t)roff + f->rsize > m[k].exe_len)
                continue;
            if (nent == cap) {
                cap = cap ? cap * 2 : 4096;
                ent = xrealloc(ent, cap * sizeof(entry_t));
            }
            entry_t *e = &ent[nent++];
            memset(e, 0, sizeof(*e));
            e->mod = &m[k];
            e->f = f;
            e->nwords = f->rsize / 4;
            e->words = xcalloc(e->nwords, sizeof(uint32_t));
            for (int w = 0; w < e->nwords; w++)
                e->words[w] = rd32(m[k].exe + roff + w * 4);
            if (tmpl) {
                e->raw = xmalloc(e->nwords * 4);
                memcpy(e->raw, e->words, e->nwords * 4);
                e->rtype = xcalloc(e->nwords, 1);
                e->rsym = xcalloc(e->nwords, sizeof(char *));
            }
            e->file = f->unit;
            if (f->orig_asm)
                e->status = ST_ORIG;
            else {
                char *key = f->unit ? xasprintf("%s:%s", f->unit, f->name) : NULL;
                if (key && map_has(&cdef, key)) {
                    diffres_t d = func_diff(&m[k], f, 0, NULL);
                    if (!d.ok)
                        e->status = ST_DIFFERS;
                    else
                        e->status = rules_blocking(&rs, f->unit, f->name) ? ST_PENDING : ST_C;
                } else
                    e->status = ST_ASM;
                free(key);
            }
        }
        /* masks, one object at a time */
        strvec_t objs = {0};
        for (int j = base; j < nent; j++)
            if (ent[j].f->obj && sv_find(&objs, ent[j].f->obj) < 0)
                sv_push(&objs, ent[j].f->obj);
        for (int j = 0; j < objs.n; j++)
            mask_object(objs.v[j], ent + base, nent - base, tmpl);
        for (int j = base; j < nent; j++)
            ent[j].hash = fnv(ent[j].words, ent[j].nwords, ent[j].f->rsize);
        /* the module's ELF and retail file are no longer needed */
    }

    if (tmpl)
        return template_mode(ent, nent, &pats, quiet, near, ratio, maxd, asmonly);

    qsort(ent, nent, sizeof(entry_t), cmp_entry);
    group_t *grp = xcalloc(nent + 1, sizeof(group_t));
    int ngrp = 0;
    for (int i = 0; i < nent;) {
        int j = i + 1;
        while (j < nent && same(&ent[i], &ent[j]))
            j++;
        group_t *g = &grp[ngrp];
        memset(g, 0, sizeof(*g));
        g->first = i;
        g->n = j - i;
        for (int k = i; k < j; k++) {
            g->count[ent[k].status]++;
            if (ent[k].status == ST_ASM)
                g->asm_bytes += ent[k].f->rsize;
        }
        int keep = g->n >= minn;
        if (keep && port)
            keep = g->count[ST_C] > 0 && g->count[ST_ASM] > 0;
        if (keep && pats.n) {
            int hit = 0;
            for (int k = i; k < j && !hit; k++)
                for (int p = 0; p < pats.n && !hit; p++)
                    hit = !fnmatch(pats.v[p], ent[k].mod->name, 0);
            keep = hit;
        }
        if (keep)
            ngrp++;
        i = j;
    }
    g_ent = ent;
    qsort(grp, ngrp, sizeof(group_t), cmp_group);

    int tot[5] = {0};
    uint64_t asm_bytes = 0;
    for (int gi = 0; gi < ngrp; gi++) {
        group_t *g = &grp[gi];
        uint32_t size = ent[g->first].f->rsize;
        printf("G%04d 0x%04X x%-3d C %d  pending %d  differs %d  asm %d", gi + 1, size, g->n, g->count[ST_C],
               g->count[ST_PENDING], g->count[ST_DIFFERS], g->count[ST_ASM]);
        if (g->count[ST_ORIG])
            printf("  orig %d", g->count[ST_ORIG]);
        printf("\n");
        for (int s = 0; s < 5; s++)
            tot[s] += g->count[s];
        asm_bytes += g->asm_bytes;
        if (quiet)
            continue;
        for (int k = g->first; k < g->first + g->n; k++) {
            entry_t *e = &ent[k];
            char *who = xasprintf("%s:%s", e->mod->name, e->f->name);
            printf("G%04d 0x%04X %-8s %-36s %s\n", gi + 1, size, st_name[e->status], who,
                   e->file ? e->file : "(no object)");
            free(who);
        }
    }
    printf("%d groups shown, %d functions: %d C, %d pending, %d differs, %d asm (0x%llX bytes in asm)\n", ngrp,
           tot[0] + tot[1] + tot[2] + tot[3] + tot[4], tot[ST_C], tot[ST_PENDING], tot[ST_DIFFERS], tot[ST_ASM],
           (unsigned long long)asm_bytes);
    return 0;
}
