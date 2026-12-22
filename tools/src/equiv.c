/* equiv.c -- does a draft behave like retail? make equiv [F="f1 f2"] [M=<module>] [A=<options>].

   usage: equiv [-t] [-v] [-L] [-c] [-n runs] [-j procs] [-m module]... [-M n] [-S n] [-r run] [function...]

   A differential tester. It runs retail's code of a function (from the retail file) and ours (the unit
   compiled with its drafts, build/us-nm/<m>/<unit>.o, GCC 2.7.2) in an R3000 interpreter, from the same
   made-up state, many times, and compares what the two do. Nothing here looks at how the code is spelled:
   registers, instruction order, frame layout and the place of literals may all differ.

   The state. Memory outside the stack is known (the retail image: code, tables, initialised data) or made
   up on first touch: a hash of the seed and the address, the same for both sides, biased to small numbers,
   flag bits and the constants the function itself uses. A made-up word that turns out to be used as a
   pointer is made one (into an arena of its own, SLOT_LO), and one used as an array index is made small;
   then the run starts over. The arguments, the results of calls, the bytes a callee writes and the GTE's
   results are made up in the same way. All of these are "inputs".

   Steering. Every value carries the expression it was computed with, down to the inputs. After a run, for
   every branch whose other side was never taken, on either side's code, the condition is solved for an input
   (inverting the operations, or trying values), and a new run gets that input fixed. The same for the cases
   of a switch (its jump table). So coverage does not depend on luck.

   Calls are not run. A call is recorded with its arguments and the memory the callee can see, and gives a
   made-up result. What a callee takes is read from its own retail code (summary, below): which argument
   registers and stack arguments it uses and how many bits of them, which bytes it reads and writes through
   them, which globals it touches, whether it uses the GTE. Pointers into the caller's frame are compared by
   what they point at. memcpy, memset and the like do what they do.

   The GTE's registers are modelled; a command's results are made up from a hash of the command and its
   input registers.

   Compared: the sequence of calls, GTE commands and hardware register writes; the arguments of each call;
   the memory at each call that reads memory, and at the end; $v0 when the function returns a value. Bits
   that retail itself leaves undefined (uninitialised stack, registers clobbered by a call, padding) are
   tracked per bit and not compared; a bit that is undefined only on our side is a difference.

   -t: print the objects needed and stop. -v: also the branches never taken and more differences. -c: check
   the functions of the modules that are in C (validation: they must come out equal). -M n: mutate each of
   those functions n times (a constant, a branch, a store, a callee, ...) and count the mutants caught.
   -S n: with -c or -M, only every n-th function. -L: what was learned (pointers, indexes, the callees). -r run: print both sides' trace of that run.
   Exit status: 1 if a function differs. */
#include "common.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t s32;

#define STK_TOP 0x9FF80000u  /* $sp at entry; the incoming stack arguments are at +16 */
#define STK_LO  0x9FF00000u
#define SLOT_LO 0x90000000u  /* the arena: one slot per made-up pointer */
#define SLOT_SZ 0x00040000u
#define NSLOT   960
#define SLOT_HI (SLOT_LO + NSLOT * SLOT_SZ)
#define SLOT_AT 0x00001000u  /* a made-up pointer points this far into its slot (negative offsets work) */
#define DTEXT   0x88000000u  /* our function's code */
#define DSECT   0x89000000u  /* our object's other sections (literals, jump tables), 1 MB each */
#define DSECT_HI 0x8A000000u

#define MAXSTEP 60000
#define FULL    0xFFFFFFFFu

static int opt_v, opt_learned, opt_runs = 1500, opt_trace = -1;

static u64 mix(u64 x)
{
    x ^= x >> 30;
    x *= 0xBF58476D1CE4E5B9ull;
    x ^= x >> 27;
    x *= 0x94D049BB133111EBull;
    return x ^ x >> 31;
}
static u64 hash2(u64 a, u64 b) { return mix(a * 0x9E3779B97F4A7C15ull + mix(b + 0x632BE59BD9B4E019ull)); }

/* ================================ modules, images, symbols ================================ */

typedef struct {
    u32 lo, hi;             /* addresses the bytes cover */
    u32 wlo, whi;           /* mapIface: in the rodata, but the game fills it in */
    const uint8_t *b;
    u32 text_lo, const_hi;  /* rodata, from text_lo text, from const_hi initialised data */
} region_t;

typedef struct {
    module_t m;
    region_t reg;
    u32 gp;
    func_t **byaddr;        /* functions with a retail address, sorted by it */
    int nbyaddr;
    struct { u32 a; const char *n; } *syms; /* sorted by address */
    int nsyms;
} mod_t;

static mod_t *g_mods[256];
static int g_nmods;

static int cmp_faddr(const void *a, const void *b)
{
    const func_t *x = *(func_t *const *)a, *y = *(func_t *const *)b;
    return x->raddr < y->raddr ? -1 : x->raddr > y->raddr;
}
static int cmp_sym(const void *a, const void *b)
{
    u32 x = *(const u32 *)a, y = *(const u32 *)b;
    return x < y ? -1 : x > y;
}

static mod_t *mod_get(const char *name)
{
    for (int i = 0; i < g_nmods; i++)
        if (!strcmp(g_mods[i]->m.name, name))
            return g_mods[i];
    mod_t *x = xcalloc(1, sizeof(*x));
    module_init(&x->m, xstrdup(name));
    module_load(&x->m);
    module_t *m = &x->m;
    x->byaddr = xcalloc(m->nfunc + m->elf->nsym + 1, sizeof(func_t *));
    u32 text_hi = 0;
    for (int i = 0; i < m->nfunc; i++)
        if (m->funcs[i].has_raddr) {
            x->byaddr[x->nbyaddr++] = &m->funcs[i];
            if (m->funcs[i].raddr + m->funcs[i].bsize > text_hi)
                text_hi = m->funcs[i].raddr + m->funcs[i].bsize;
        }
    for (int i = 0; i < m->elf->nsym; i++) { /* a second function of the same name (static, in libraries) */
        const elfsym_t *s = &m->elf->sym[i];
        func_t *f = s->type == ELF_STT_FUNC && s->shndx && s->shndx < 0xFF00 && s->size ? module_func(m, s->name) : NULL;
        if (!f || f->baddr == s->value)
            continue;
        func_t *g = xcalloc(1, sizeof(*g));
        *g = *f;
        g->baddr = g->raddr = s->value;
        g->bsize = g->rsize = s->size;
        g->has_raddr = 1;
        x->byaddr[x->nbyaddr++] = g;
    }
    qsort(x->byaddr, x->nbyaddr, sizeof(func_t *), cmp_faddr);
    x->reg.lo = m->vram;
    x->reg.hi = m->vram + (u32)(m->exe_len - m->rom);
    x->reg.b = m->exe + m->rom;
    x->reg.const_hi = text_hi;
    x->reg.text_lo = x->nbyaddr ? x->byaddr[0]->raddr : text_hi;
    for (int i = 0; i < m->elf->nsec; i++) { /* the file's zero padding runs on over the start of the bss */
        const elfsec_t *s = &m->elf->sec[i];
        if (s->type == 8 && (s->flags & 2) && s->size && s->addr > x->reg.lo && s->addr < x->reg.hi)
            x->reg.hi = s->addr;
    }
    x->syms = xcalloc(m->elf->nsym + 1, sizeof(*x->syms));
    for (int i = 0; i < m->elf->nsym; i++) {
        const elfsym_t *s = &m->elf->sym[i];
        if (s->value < 0x80000000u || !s->shndx || !*s->name || s->type == 3 || s->type == 4 || strchr(s->name, '.')
            || !strncmp(s->name, "gcc2_", 5) || !strncmp(s->name, "__gnu", 5) || strstr(s->name, "_START")
            || strstr(s->name, "_END") || strstr(s->name, "_binary_"))
            continue;
        x->syms[x->nsyms].a = s->value;
        x->syms[x->nsyms++].n = s->name;
    }
    qsort(x->syms, x->nsyms, sizeof(*x->syms), cmp_sym);
    for (int i = 0; i < x->nsyms; i++)
        if (!strcmp(x->syms[i].n, "mapIface"))
            x->reg.wlo = x->syms[i].a, x->reg.whi = x->reg.wlo + 0x78; /* mapIface_t */
    char *y = (char *)read_file(m->yaml_path, NULL), *g = y ? strstr(y, "gp_value:") : NULL;
    x->gp = g ? strtoul(g + 9, NULL, 0) : 0;
    free(y);
    g_mods[g_nmods++] = x;
    return x;
}

/* The programs in memory while a module's code runs: itself, and WILDARMS.EXE under an overlay. */
static mod_t *g_vis[2];
static int g_nvis;

static void set_visible(mod_t *m)
{
    g_nvis = 0;
    g_vis[g_nvis++] = m;
    if (strcmp(m->m.name, "main") && strcmp(m->m.name, "boot") && strcmp(m->m.name, "opening"))
        g_vis[g_nvis++] = mod_get("main");
}

static const uint8_t *img_at(u32 a, int *isconst)
{
    for (int i = 0; i < g_nvis; i++) {
        const region_t *r = &g_vis[i]->reg;
        if (a >= r->lo && a < r->hi) {
            if (isconst)
                *isconst = a < r->const_hi && !(a >= r->wlo && a < r->whi);
            return r->b + (a - r->lo);
        }
    }
    return NULL;
}

static func_t *func_at(u32 a) /* starting at a */
{
    for (int i = 0; i < g_nvis; i++) {
        func_t **v = g_vis[i]->byaddr;
        int lo = 0, hi = g_vis[i]->nbyaddr;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (v[mid]->raddr < a)
                lo = mid + 1;
            else
                hi = mid;
        }
        if (lo < g_vis[i]->nbyaddr && v[lo]->raddr == a)
            return v[lo];
    }
    return NULL;
}

/* ================================ our object, linked at retail's addresses ================================ */

typedef struct {
    u32 *w;                 /* the function, relocated */
    u32 *gpabs;             /* a gp-relative access: the address it means */
    uint8_t *rel;           /* the word has a relocation */
    int n;
    uint8_t *sec[64];       /* section contents, relocated */
    u32 seclen[64];
    int lit;                /* the section (.sdata, .data) with a literal of the function, 0 if none */
} draft_t;

static const draft_t *g_draft; /* the one under test */

/* Is v a word of our object's literals? They are constants on our side, so on retail's too. */
static int in_literals(u32 v)
{
    const draft_t *d = g_draft;
    for (u32 o = 0; d && d->lit && o < d->seclen[d->lit]; o += 4)
        if (rd32(d->sec[d->lit] + o) == v)
            return 1;
    return 0;
}


static u32 sym_addr(mod_t *m, const char *name)
{
    for (int k = 0; k < 2; k++) { /* globals first, then locals */
        for (int i = 0; i < m->m.elf->nsym; i++) {
            const elfsym_t *s = &m->m.elf->sym[i];
            if (s->shndx && s->value >= 0x80000000u && (k || s->bind) && !strcmp(s->name, name))
                return s->value;
        }
    }
    for (int i = 0; i < g_nvis; i++) {
        void *v = map_get(&g_vis[i]->m.symfile, name);
        if (v)
            return (u32)((uintptr_t)v - 1);
        func_t *f = module_func(&g_vis[i]->m, name);
        if (f && f->has_raddr)
            return f->raddr;
    }
    if (g_nvis > 1 && m != g_vis[1])
        return sym_addr(g_vis[1], name);
    if ((!strncmp(name, "D_", 2) && strlen(name) == 10) || (!strncmp(name, "func_", 5) && strlen(name) == 13))
        return strtoul(strchr(name, '_') + 1, NULL, 16);
    return 0;
}

static u32 link_sym(mod_t *m, const elf_t *e, const elfsym_t *fs, u32 symi, s32 add, char *err)
{
    const elfsym_t *s = &e->sym[symi];
    int local_sec = s->shndx && s->shndx < e->nsec;
    if (s->type != 3 && *s->name && s->name[0] != '$') {
        if (s == fs)
            return m->m.nfunc ? sym_addr(m, s->name) + add : 0;
        u32 a = sym_addr(m, s->name);
        if (a)
            return a + add;
        if (!local_sec) {
            sprintf(err, "symbol %.80s has no address", s->name);
            return 0;
        }
    }
    if (!local_sec) {
        sprintf(err, "symbol %.80s in section %d", s->name, s->shndx);
        return 0;
    }
    u32 off = s->value + add;
    const char *sn = e->sec[s->shndx].name;
    if (!strcmp(sn, ".text")) {
        if (off >= fs->value && off < fs->value + fs->size)
            return DTEXT + off - fs->value;
        for (int i = 0; i < e->nsym; i++)
            if (e->sym[i].type == ELF_STT_FUNC && e->sym[i].shndx == s->shndx && e->sym[i].value == off)
                return sym_addr(m, e->sym[i].name);
        return DTEXT + 0x800000; /* another function's label (its jump table): never reached */
    }
    if (strcmp(sn, ".rodata") != 0) { /* a static: at its retail address, through its name */
        const elfsym_t *best = NULL;
        for (int i = 0; i < e->nsym; i++) {
            const elfsym_t *q = &e->sym[i];
            if (q->shndx == s->shndx && q->type != 3 && *q->name && q->name[0] != '$' && q->value <= off
                && (!best || q->value > best->value))
                best = q;
        }
        u32 a = best ? sym_addr(m, best->name) : 0;
        if (a)
            return a + (off - best->value);
    }
    return DSECT + ((u32)s->shndx << 20) + off;
}

static void put32(uint8_t *p, u32 v)
{
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

/* Link function name of object path; NULL with err set if it cannot be done. */
static draft_t *draft_load(mod_t *m, const char *path, const char *name, char *err)
{
    elf_t *e = elf_load(path);
    *err = 0;
    if (!e) {
        sprintf(err, "%.120s: not built", path);
        return NULL;
    }
    const elfsym_t *fs = NULL;
    for (int i = 0; i < e->nsym; i++)
        if (e->sym[i].type == ELF_STT_FUNC && e->sym[i].shndx && !strcmp(e->sym[i].name, name))
            fs = &e->sym[i];
    if (!fs) {
        sprintf(err, "no draft");
        return NULL;
    }
    draft_t *d = xcalloc(1, sizeof(*d));
    d->n = fs->size / 4;
    d->w = xcalloc(d->n + 1, 4);
    d->gpabs = xcalloc(d->n + 1, 4);
    d->rel = xcalloc(d->n + 1, 1);
    const uint8_t *txt = e->data + e->sec[fs->shndx].off + fs->value;
    for (int i = 0; i < d->n; i++)
        d->w[i] = rd32(txt + i * 4);
    elfrel_t *r;
    int nr = elf_rels_for(e, fs->shndx, &r);
    for (int i = 0; i < nr; i++) {
        if (r[i].off < fs->value || r[i].off >= fs->value + fs->size)
            continue;
        int k = (r[i].off - fs->value) / 4;
        u32 w = d->w[k];
        d->rel[k] = 1;
        if (r[i].type == 4) {
            u32 t = link_sym(m, e, fs, r[i].sym, (w & 0x3FFFFFF) << 2, err);
            d->w[k] = (w & 0xFC000000) | (t >> 2 & 0x3FFFFFF);
        } else if (r[i].type == 5) { /* HI16: its LO16 is the next one with the same symbol */
            s32 lo = 0;
            for (int j = i + 1; j < nr; j++)
                if (r[j].type == 6 && r[j].sym == r[i].sym) {
                    lo = (int16_t)(rd32(e->data + e->sec[fs->shndx].off + r[j].off) & 0xFFFF);
                    break;
                }
            u32 t = link_sym(m, e, fs, r[i].sym, ((w & 0xFFFF) << 16) + lo, err);
            d->w[k] = (w & 0xFFFF0000) | ((t + 0x8000) >> 16);
        } else if (r[i].type == 6) {
            u32 hi = 0;
            for (int j = i - 1; j >= 0; j--)
                if (r[j].type == 5 && r[j].sym == r[i].sym) {
                    hi = rd32(e->data + e->sec[fs->shndx].off + r[j].off) << 16;
                    break;
                }
            u32 t = link_sym(m, e, fs, r[i].sym, hi + (int16_t)(w & 0xFFFF), err);
            d->w[k] = (w & 0xFFFF0000) | (t & 0xFFFF);
        } else if (r[i].type == 7)
            d->gpabs[k] = link_sym(m, e, fs, r[i].sym, (int16_t)(w & 0xFFFF), err);
        if (*err)
            return NULL;
        u32 t = r[i].type == 7 ? d->gpabs[k] : r[i].type == 5 ? d->w[k] << 16 : 0;
        int sec = t >> 24 == DSECT >> 24 ? t >> 20 & 15 : 0;
        if (sec && strcmp(e->sec[sec].name, ".rodata") != 0)
            d->lit = sec;
    }
    free(r);
    for (int s = 0; s < e->nsec && s < 64; s++) {
        if (e->sec[s].type != 1 || !(e->sec[s].flags & 2) || s == fs->shndx)
            continue;
        d->seclen[s] = e->sec[s].size;
        d->sec[s] = xcalloc(e->sec[s].size + 8, 1);
        memcpy(d->sec[s], e->data + e->sec[s].off, e->sec[s].size);
        nr = elf_rels_for(e, s, &r);
        for (int i = 0; i < nr; i++)
            if (r[i].type == 2 && r[i].off + 4 <= d->seclen[s]) {
                char ig[200] = "";
                put32(d->sec[s] + r[i].off, link_sym(m, e, fs, r[i].sym, rd32(d->sec[s] + r[i].off), ig));
            }
        free(r);
    }
    return d; /* e stays: names point into it */
}

/* ================================ what a callee takes: a summary of its code ================================ */

enum { AV_NONE, AV_ARG, AV_ABS, AV_SP };
typedef struct {
    uint8_t k, arg, known, fill; /* fill: added to since: a demanded bit demands all lower ones */
    s32 off;
    uint16_t taint;         /* the arguments this value is a copy of: 0-3 registers, 4.. stack */
} av_t;

#define NSS 256             /* stack words tracked, from entry $sp - 0x380 up */
#define SS_LO (-0x380)
typedef struct {
    av_t r[32], s[NSS];
} ast_t;

typedef struct { s32 off; int n; } range_t; /* n = 0: an array of unknown length from off */
#define MAXRNG 64
typedef struct {
    u32 addr;
    int busy;
    int unknown;            /* no code, or too deep: assume anything */
    u32 demand[16];         /* bits used of each argument */
    int variadic;
    int rglob, runk, wunk;  /* reads globals; reads / writes through unknown pointers */
    int gte, gtectl;        /* changes the GTE's data / control registers */
    range_t rd[16][MAXRNG], wr[16][MAXRNG];
    int nrd[16], nwr[16];
    uint8_t rdunk[16], wrunk[16];
    range_t *absr, *absw;
    int nabsr, nabsw;
} sum_t;

static void rng_add(range_t *r, int *n, s32 off, int len)
{
    for (int i = 0; i < *n; i++)
        if (r[i].off == off && r[i].n >= len)
            return;
    if (*n < MAXRNG) {
        r[*n].off = off;
        r[(*n)++].n = len;
    }
}
static void abs_add(range_t **r, int *n, u32 a, int len)
{
    for (int i = 0; i < *n; i++)
        if ((u32)(*r)[i].off == a && ((*r)[i].n >= len || !(*r)[i].n))
            return;
    if (*n >= 4000)
        return;
    if (!(*n & 63))
        *r = xrealloc(*r, (*n + 64) * sizeof(range_t));
    (*r)[*n].off = a;
    (*r)[(*n)++].n = len;
}

static void demand(sum_t *s, av_t v, u32 bits)
{
    if (v.fill)
        for (int i = 1; i < 32; i++)
            bits |= bits >> 1;
    for (int i = 0; i < 16; i++)
        if (v.taint >> i & 1)
            s->demand[i] |= bits;
}

static sum_t *summary(u32 addr, int depth);

static void sum_mem(sum_t *s, av_t base, s32 imm, int len, int wr)
{
    demand(s, base, FULL);
    if (base.k == AV_ARG) {
        int i = base.arg;
        if (!base.known) {
            *(wr ? &s->wrunk[i] : &s->rdunk[i]) = 1;
        } else if (wr)
            rng_add(s->wr[i], &s->nwr[i], base.off + imm, len);
        else
            rng_add(s->rd[i], &s->nrd[i], base.off + imm, len);
        if ((wr ? s->nwr[i] : s->nrd[i]) == MAXRNG)
            *(wr ? &s->wrunk[i] : &s->rdunk[i]) = 1;
    } else if (base.k == AV_ABS) {
        u32 a = base.off + imm;
        int c = 0;
        if (!wr && img_at(a, &c) && c)
            return;
        if (a < 0x1000) {
            *(wr ? &s->wunk : &s->runk) = 1;
            return;
        }
        if (wr)
            abs_add(&s->absw, &s->nabsw, a, base.known ? len : 0);
        else
            abs_add(&s->absr, &s->nabsr, a, base.known ? len : 0), s->rglob = 1;
    } else if (base.k != AV_SP)
        *(wr ? &s->wunk : &s->runk) = 1;
}

static av_t *ss_at(ast_t *t, s32 off) { return off >= SS_LO && off < SS_LO + NSS * 4 ? &t->s[(off - SS_LO) / 4] : NULL; }

static void sum_call(sum_t *s, ast_t *t, u32 target, int depth)
{
    sum_t *c = target ? summary(target, depth + 1) : NULL;
    s32 spo = t->r[29].k == AV_SP && t->r[29].known ? t->r[29].off : 0x7FFFFFF;
    int unk = !c || c->unknown || c->busy;
    for (int i = 0; i < 16; i++) {
        av_t *sl = i < 4 ? &t->r[4 + i] : spo != 0x7FFFFFF ? ss_at(t, spo + 16 + (i - 4) * 4) : NULL;
        if (!sl || (unk && i >= 4))
            continue;
        av_t v = *sl;
        demand(s, v, unk || (c->variadic && i > 0) ? FULL : c->demand[i]);
        if (unk) {
            if (v.k == AV_ARG)
                s->rdunk[v.arg] = s->wrunk[v.arg] = 1;
            if (v.k == AV_SP)
                for (int k = 0; k < NSS; k++)
                    if (SS_LO + k * 4 >= v.off)
                        t->s[k] = (av_t){0};
            continue;
        }
        for (int k = 0; k < c->nrd[i]; k++)
            if (v.k != AV_SP)
                sum_mem(s, v, c->rd[i][k].off, c->rd[i][k].n, 0);
            else /* a local of this function: what it holds is read */
                for (s32 o = c->rd[i][k].off & ~3; o < c->rd[i][k].off + c->rd[i][k].n; o += 4)
                    if (ss_at(t, v.off + o))
                        demand(s, *ss_at(t, v.off + o), FULL);
        if ((c->rdunk[i] || (c->variadic && i > 0)) && v.k == AV_SP)
            for (s32 o = 0; o < 0x40; o += 4)
                if (ss_at(t, v.off + o))
                    demand(s, *ss_at(t, v.off + o), FULL);
        for (int k = 0; k < c->nwr[i]; k++)
            if (v.k != AV_SP)
                sum_mem(s, v, c->wr[i][k].off, c->wr[i][k].n, 1);
            else if (ss_at(t, v.off + c->wr[i][k].off))
                *ss_at(t, v.off + c->wr[i][k].off) = (av_t){0};
        av_t u = v;
        u.known = 0;
        if (c->rdunk[i] && v.k != AV_SP)
            sum_mem(s, u, 0, 4, 0);
        if (c->wrunk[i] && v.k != AV_SP)
            sum_mem(s, u, 0, 4, 1);
        if (c->wrunk[i] && v.k == AV_SP)
            for (int k = 0; k < NSS; k++)
                if (SS_LO + k * 4 >= v.off && SS_LO + k * 4 < v.off + 0x100)
                    t->s[k] = (av_t){0};
    }
    if (unk)
        s->rglob = s->runk = s->wunk = s->gte = s->gtectl = 1;
    else {
        s->rglob |= c->rglob;
        s->runk |= c->runk;
        s->wunk |= c->wunk;
        s->gte |= c->gte;
        s->gtectl |= c->gtectl;
        for (int k = 0; k < c->nabsr; k++)
            abs_add(&s->absr, &s->nabsr, c->absr[k].off, c->absr[k].n);
        for (int k = 0; k < c->nabsw; k++)
            abs_add(&s->absw, &s->nabsw, c->absw[k].off, c->absw[k].n);
    }
    static const uint8_t clob[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31};
    for (unsigned k = 0; k < sizeof(clob); k++)
        t->r[clob[k]] = (av_t){0};
}

static av_t av_add(sum_t *s, av_t a, av_t b)
{
    if (b.k && !a.k) {
        av_t x = a;
        a = b;
        b = x;
    }
    if (a.k && !b.k) { /* a base and an index */
        demand(s, b, FULL);
        a.known = 0;
        a.fill = 1;
        return a;
    }
    demand(s, a, FULL);
    demand(s, b, FULL);
    return (av_t){0};
}

/* One instruction that is not a control transfer. */
static void sum_insn(sum_t *s, ast_t *t, u32 w, u32 gp)
{
    u32 op = w >> 26, rs = w >> 21 & 31, rt = w >> 16 & 31, rd = w >> 11 & 31, sa = w >> 6 & 31, fn = w & 63;
    s32 imm = (int16_t)w;
    av_t a = t->r[rs], b = t->r[rt], n = {0};
    if (rs == 28)
        a = (av_t){.k = AV_ABS, .known = 1, .off = gp};
    switch (op) {
    case 0:
        switch (fn) {
        case 0: case 2: case 3:
            if (!sa)
                n = b;
            else
                demand(s, b, fn ? FULL << sa : FULL >> sa);
            break;
        case 33: case 32: case 37:
            if (!rt)
                n = a;
            else if (!rs)
                n = b;
            else if (fn == 37)
                demand(s, a, FULL), demand(s, b, FULL);
            else
                n = av_add(s, a, b);
            break;
        case 35: case 34:
            if (!rt) {
                n = a;
                break;
            }
            demand(s, b, FULL);
            if (a.k)
                n = a, n.known = 0, n.fill = 1;
            else
                demand(s, a, FULL);
            break;
        case 17: case 19: case 24: case 25: case 26: case 27:
            demand(s, a, FULL), demand(s, b, FULL);
            return;
        case 16: case 18:
            break;
        case 12: case 13:
            return;
        default:
            demand(s, a, FULL), demand(s, b, FULL);
        }
        if (rd == 29)
            demand(s, n, FULL);
        if (rd)
            t->r[rd] = n;
        return;
    case 8: case 9:
        if (rs == 0)
            n = (av_t){.k = AV_ABS, .known = 1, .off = imm};
        else if (a.k || a.taint) {
            n = a;
            n.off += imm;
            n.fill = 1;
            if (a.k == AV_SP && a.known && n.off >= 0 && n.off < 64 && rt != 29)
                s->variadic = 1;
        }
        break;
    case 10: case 11: case 14:
        demand(s, a, FULL);
        break;
    case 12:
        demand(s, a, w & 0xFFFF);
        break;
    case 13:
        if (a.k == AV_ABS && a.known)
            n = a, n.off |= w & 0xFFFF;
        else if (!rs)
            n = (av_t){.k = AV_ABS, .known = 1, .off = w & 0xFFFF};
        else
            demand(s, a, FULL);
        break;
    case 15:
        n = (av_t){.k = AV_ABS, .known = 1, .off = (s32)(w << 16)};
        break;
    case 16: case 18:
        if (op == 18 && (rs & 16))
            s->gte = 1;
        else if (rs == 4 || rs == 6) {
            demand(s, b, FULL);
            if (op == 18)
                *(rs == 4 ? &s->gte : &s->gtectl) = 1;
            return;
        } else
            break;
        return;
    case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 50: {
        int len = op == 32 || op == 36 ? 1 : op == 33 || op == 37 ? 2 : 4;
        if (op == 34)
            sum_mem(s, a, imm - 3, 4, 0);
        else if (op == 38)
            sum_mem(s, a, imm, 1, 0);
        else
            sum_mem(s, a, imm, len, 0);
        if (op == 50) {
            s->gte = 1;
            return;
        }
        if (a.k == AV_SP && a.known) {
            s32 o = a.off + imm;
            av_t *sl = ss_at(t, o);
            if (sl && len == 4 && op == 35)
                n = *sl;
            else if (sl)
                demand(s, *sl, (len == 1 ? 0xFFu : len == 2 ? 0xFFFFu : FULL) << (o & 3) * 8);
        }
        break;
    }
    case 40: case 41: case 42: case 43: case 46: case 58: {
        int len = op == 40 ? 1 : op == 41 ? 2 : 4;
        if (op == 42)
            sum_mem(s, a, imm - 3, 4, 1);
        else if (op == 46)
            sum_mem(s, a, imm, 1, 1);
        else
            sum_mem(s, a, imm, len, 1);
        if (op == 58)
            return;
        av_t *sl = a.k == AV_SP && a.known ? ss_at(t, a.off + imm) : NULL;
        if (sl && op == 43)
            *sl = b;
        else
            demand(s, b, len == 1 ? 0xFF : len == 2 ? 0xFFFF : FULL);
        return;
    }
    default:
        return;
    }
    if (rt)
        t->r[rt] = n;
}

static int av_join(av_t *a, av_t b)
{
    av_t o = *a;
    if (a->k != b.k || (a->k == AV_ARG && a->arg != b.arg))
        a->k = AV_NONE, a->known = 0, a->off = 0;
    else if (a->k && (!b.known || a->off != b.off)) {
        a->known = 0;
        if (a->k == AV_ABS && a->off != b.off && (u32)b.off < (u32)a->off)
            a->off = b.off;
        else if (a->k != AV_ABS)
            a->off = 0;
    }
    a->taint |= b.taint;
    a->fill |= b.fill;
    return memcmp(&o, a, sizeof(o)) != 0;
}

static sum_t *g_sums[4096]; /* by address, open addressing; per visible set */
static int g_nsums;

static void sums_clear(void)
{
    for (int i = 0; i < 4096; i++)
        if (g_sums[i]) {
            free(g_sums[i]->absr);
            free(g_sums[i]->absw);
            free(g_sums[i]);
            g_sums[i] = NULL;
        }
    g_nsums = 0;
}

static sum_t *summary(u32 addr, int depth)
{
    int h = mix(addr) & 4095;
    while (g_sums[h] && g_sums[h]->addr != addr)
        h = (h + 1) & 4095;
    if (g_sums[h])
        return g_sums[h];
    if (g_nsums > 3500)
        return NULL;
    func_t *f = func_at(addr);
    sum_t *s = xcalloc(1, sizeof(*s));
    s->addr = addr;
    g_sums[h] = s;
    g_nsums++;
    const uint8_t *code = f ? img_at(addr, NULL) : NULL;
    int n = f ? f->rsize / 4 : 0;
    /* a BIOS stub (li $t2,0xA0; jr $t2) or no code */
    if (!code || n < 1 || n > 6000 || depth > 12
        || (n <= 4 && ((rd32(code) & 0xFFFF0000) == 0x240A0000 || (n > 1 && (rd32(code + 4) & 0xFC1FFFFF) == 8
                                                                   && rd32(code + 4) != 0x03E00008)))) {
        s->unknown = 1;
        return s;
    }
    s->busy = 1;
    u32 gp = 0;
    for (int i = 0; i < g_nvis; i++)
        if (addr >= g_vis[i]->reg.lo && addr < g_vis[i]->reg.hi)
            gp = g_vis[i]->gp;
    uint8_t *lead = xcalloc(n + 2, 1), *seen = xcalloc(n + 2, 1);
    ast_t **in = xcalloc(n + 2, sizeof(*in));
    lead[0] = 1;
    int hasjr = 0;
#define TGT(i, w) ((i) + 1 + (int16_t)(w))
    for (int i = 0; i < n; i++) {
        u32 w = rd32(code + i * 4), op = w >> 26;
        int t = -1;
        if (op == 1 || (op >= 4 && op <= 7))
            t = TGT(i, w);
        else if (op == 2)
            t = (int)(((addr & 0xF0000000) | (w & 0x3FFFFFF) << 2) - addr) / 4;
        else if (!(op == 0 && (w & 63) == 8))
            continue;
        if (t >= 0 && t < n)
            lead[t] = 1;
        if (i + 2 <= n)
            lead[i + 2] = 1;
    }
    ast_t init;
    memset(&init, 0, sizeof(init));
    for (int i = 0; i < 4; i++)
        init.r[4 + i] = (av_t){.k = AV_ARG, .arg = i, .known = 1, .taint = 1 << i};
    init.r[29] = (av_t){.k = AV_SP, .known = 1};
    for (int i = 4; i < 16; i++)
        init.s[(16 + (i - 4) * 4 - SS_LO) / 4] = (av_t){.k = AV_ARG, .arg = i, .known = 1, .taint = 1 << i};
    in[0] = xcalloc(1, sizeof(ast_t));
    *in[0] = init;
    seen[0] = 1; /* seen: to visit */
    ast_t jrst;
    int again = 1, rounds = 0;
    while (again && rounds++ < 60) {
        again = 0;
        for (int b = 0; b < n; b++) {
            if (!seen[b])
                continue;
            seen[b] = 0;
            again = 1;
            ast_t t = *in[b];
            int succ[2] = {-1, -1};
            int i = b;
            for (;; i++) {
                if (i >= n)
                    break;
                if (i > b && lead[i]) {
                    succ[0] = i;
                    break;
                }
                u32 w = rd32(code + i * 4), op = w >> 26, fn = w & 63, ds = i + 1 < n ? rd32(code + (i + 1) * 4) : 0;
                if (op == 3) {
                    sum_insn(s, &t, ds, gp);
                    sum_call(s, &t, (addr & 0xF0000000) | (w & 0x3FFFFFF) << 2, depth);
                    i++;
                } else if (op == 0 && fn == 9) {
                    av_t v = t.r[w >> 21 & 31];
                    demand(s, v, FULL);
                    sum_insn(s, &t, ds, gp);
                    sum_call(s, &t, v.k == AV_ABS && v.known ? (u32)v.off : 0, depth);
                    i++;
                } else if (op == 0 && fn == 8) {
                    int ra = (w >> 21 & 31) == 31;
                    if (!ra)
                        demand(s, t.r[w >> 21 & 31], FULL);
                    sum_insn(s, &t, ds, gp);
                    if (ra) /* what it returns may be made of an argument */
                        demand(s, t.r[2], FULL);
                    if (!ra) {
                        jrst = t;
                        hasjr = 1;
                    }
                    break;
                } else if (op == 1 || (op >= 4 && op <= 7) || op == 2) {
                    int k;
                    if (op == 2)
                        k = (int)(((addr & 0xF0000000) | (w & 0x3FFFFFF) << 2) - addr) / 4;
                    else {
                        demand(s, t.r[w >> 21 & 31], FULL);
                        if (op == 4 || op == 5)
                            demand(s, t.r[w >> 16 & 31], FULL);
                        k = TGT(i, w);
                        if (!(op == 4 && !(w >> 16 & 0x3FF)))
                            succ[1] = i + 2;
                    }
                    sum_insn(s, &t, ds, gp);
                    if (k >= 0 && k < n)
                        succ[0] = k;
                    break;
                } else
                    sum_insn(s, &t, w, gp);
            }
            for (int k = 0; k < 2; k++) {
                int q = succ[k];
                if (q < 0 || q >= n)
                    continue;
                if (!in[q]) {
                    in[q] = xcalloc(1, sizeof(ast_t));
                    *in[q] = t;
                    seen[q] = 1;
                } else {
                    int ch = 0;
                    for (int r = 0; r < 32; r++)
                        ch |= av_join(&in[q]->r[r], t.r[r]);
                    for (int r = 0; r < NSS; r++)
                        ch |= av_join(&in[q]->s[r], t.s[r]);
                    seen[q] |= ch;
                }
            }
        }
        if (!again && hasjr) /* the cases of a switch: leaders nothing else reaches */
            for (int b = 0; b < n; b++)
                if (lead[b] && !in[b] && rd32(code + b * 4)) {
                    in[b] = xcalloc(1, sizeof(ast_t));
                    *in[b] = jrst;
                    seen[b] = 1;
                    again = 1;
                }
    }
    for (int i = 0; i < n; i++)
        free(in[i]);
    free(in);
    free(lead);
    free(seen);
    s->busy = 0;
    return s;
}

/* ================================ inputs ================================ */

enum { K_MEM = 1, K_ARG, K_SARG, K_RET, K_FILL, K_HAVOC, K_GTE, K_HW, K_UNSET };
#define KEY(k, d) ((u64)(k) << 56 | (u64)(d))
#define KKIND(k) ((int)((k) >> 56))

typedef struct {
    u64 key;
    u32 mask, val;
} ov_t;
#define MAXOV 48
typedef struct {
    u64 seed;
    int nov;
    ov_t ov[MAXOV];
} input_t;

/* A hash map u64 -> three words, cleared by generation. */
typedef struct {
    u64 key;
    u32 gen, a, b, c;
} kv_t;
typedef struct {
    kv_t *t;
    u32 cap, n, gen;
} kvmap_t;

static kv_t *kv_get(kvmap_t *m, u64 key, int make)
{
    if (!m->cap) {
        m->cap = 1024;
        m->t = xcalloc(m->cap, sizeof(kv_t));
        m->gen = 1;
    }
    if (make && m->n * 2 >= m->cap) {
        kvmap_t o = *m;
        m->cap *= 2;
        m->t = xcalloc(m->cap, sizeof(kv_t));
        m->n = 0;
        for (u32 i = 0; i < o.cap; i++)
            if (o.t[i].gen == o.gen)
                *kv_get(m, o.t[i].key, 1) = o.t[i];
        free(o.t);
    }
    u32 h = mix(key) & (m->cap - 1);
    while (m->t[h].gen == m->gen && m->t[h].key != key)
        h = (h + 1) & (m->cap - 1);
    if (m->t[h].gen == m->gen)
        return &m->t[h];
    if (!make)
        return NULL;
    m->t[h] = (kv_t){.key = key, .gen = m->gen};
    m->n++;
    return &m->t[h];
}
static void kv_clear(kvmap_t *m)
{
    m->gen++;
    m->n = 0;
}

/* Learned about the function under test, kept over its runs. */
static kvmap_t l_ptr;       /* key -> slot + 1; b, c: not a slot but c + 0..3 times b, an element of an array */
static kvmap_t l_small;     /* key -> level; b: an offset in bytes, added to a pointer as it is */
static kvmap_t l_hint;      /* key -> narrowest access */
static kvmap_t l_touch;     /* memory words retail touched: address -> 1 */
static kvmap_t l_ptrpc, l_smallpc; /* the instruction that loads such a value */
static u64 *l_slotkey;      /* slot -> the pointer's key */
static int l_nslot;
static u32 *l_touched;
static int l_ntouched, l_captouched, l_usable; /* the words known before this run: a callee may change them */
static u32 g_pool[512];
static int g_npool;

/* This run's. */
static input_t *g_in;
static kvmap_t g_val;       /* input key -> value */
/* In some runs everything that is not set at the entry (registers, the stack) holds one and the same number, so that
   the paths where retail itself uses an unset local can be compared too. What only differs there is a perhaps. */
static int g_fill;
static u64 *g_order;        /* keys in order of first use */
static int g_norder, g_caporder;

static u32 slot_addr(int i) { return SLOT_LO + (u32)(i % NSLOT) * SLOT_SZ + SLOT_AT; }

static u32 ptr_val(const kv_t *p, u64 key)
{
    return p->c ? p->c + (hash2(g_in->seed, key) >> 9 & 3) * p->b : slot_addr(p->a - 1);
}

static u32 mark_ptr(u64 key)
{
    kv_t *k = kv_get(&l_ptr, key, 1);
    if (!k->a) {
        l_slotkey = xrealloc(l_slotkey, (l_nslot + 1) * sizeof(u64));
        l_slotkey[l_nslot++] = key;
        k->a = l_nslot;
    }
    return slot_addr(k->a - 1);
}

static u32 gen_part(u64 h, int w)
{
    u32 r = h % 100, x = h >> 8 & 0xFFFFFFFF;
    u32 v;
    if (r < 25)
        v = x & 3;
    else if (r < 38)
        v = x & 15;
    else if (r < 52 && g_npool)
        v = g_pool[x % g_npool] + (h >> 44) % 3 - 1;
    else if (r < 62)
        v = 1u << (x % (w * 8));
    else if (r < 66)
        v = -(x & 3) - 1;
    else if (r < 70)
        v = -(x & 0x3F) - 1;
    else if (r < 80)
        v = x & 0xFF;
    else if (r < 88)
        v = (s32)(int16_t)x;
    else
        v = x;
    return w == 1 ? v & 0xFF : w == 2 ? v & 0xFFFF : v;
}

/* The value of input key; w, off: how it is first looked at (sets the shape of the made-up word). pc: the
   retail instruction that loads it, 0 if not retail's side. */
static u32 input_val(u64 key, int w, u32 pc)
{
    kv_t *k = kv_get(&g_val, key, 0);
    if (k)
        return k->a;
    u64 lk = KKIND(key) == K_HAVOC ? KEY(K_MEM, key & FULL) : key;
    kv_t *h = kv_get(&l_hint, lk, 1);
    if (!h->a || w < (int)h->a)
        h->a = w;
    u32 v;
    kv_t *p = kv_get(&l_ptr, lk, 0), *sm = kv_get(&l_small, lk, 0);
    if (!p && pc && w == 4 && kv_get(&l_ptrpc, pc, 0))
        mark_ptr(lk), p = kv_get(&l_ptr, lk, 0);
    if (!sm && pc && kv_get(&l_smallpc, pc, 0))
        sm = kv_get(&l_small, lk, 1), sm->a = 1;
    u64 r = hash2(g_in->seed, key);
    if (p)
        v = ptr_val(p, lk);
    else if (sm && sm->b && sm->a <= 3)
        v = r & (sm->a == 1 ? 0x3FC : sm->a == 2 ? 0x3C : 0);
    else if (sm) {
        u32 m = sm->a > 2 ? 0 : sm->a == 2 ? 1 : (r >> 40 & 3) ? 3 : 7;
        v = h->a == 1 ? r & (m * 0x01010101u) : h->a == 2 ? r & (m * 0x00010001u) : r & m;
    } else if (h->a == 1)
        v = gen_part(r, 1) | gen_part(mix(r), 1) << 8 | gen_part(mix(r + 1), 1) << 16 | gen_part(mix(r + 2), 1) << 24;
    else if (h->a == 2)
        v = gen_part(r, 2) | gen_part(mix(r), 2) << 16;
    else
        v = gen_part(r, 4);
    if (KKIND(key) == K_MEM) { /* initialised data starts as in retail */
        const uint8_t *b = img_at((u32)key, NULL);
        if (b && !p) {
            u32 iv = rd32(b);
            /* in some runs other numbers; pointers stay */
            if (iv != (u32)key /* mapIface's numbers, before the game fills them in */
                && !((g_in->seed & 3) == 1 && iv + 0x10000 < 0x20000 && !(r >> 50 & 3) && !in_literals(iv)))
                v = iv;
            /* in some runs a table that starts out clear is full, so that a search for a free entry fails */
            if (!iv && (g_in->seed >> 4 & 31) == 1)
                v = 0x01010101;
        }
    }
    for (int i = 0; i < g_in->nov; i++)
        if (g_in->ov[i].key == key)
            v = (v & ~g_in->ov[i].mask) | g_in->ov[i].val;
    k = kv_get(&g_val, key, 1);
    k->a = v;
    if (g_norder == g_caporder)
        g_order = xrealloc(g_order, (g_caporder = g_caporder ? g_caporder * 2 : 1024) * sizeof(u64));
    g_order[g_norder++] = key;
    return v;
}

static int overridden(u64 key)
{
    for (int i = 0; i < g_in->nov; i++)
        if (g_in->ov[i].key == key)
            return 1;
    return 0;
}

/* ================================ expressions ================================ */

enum { N_NONE, N_INPUT, N_LOADK, N_ADD, N_SUB, N_AND, N_OR, N_XOR, N_NOR, N_SLL, N_SRL, N_SRA, N_SLT, N_SLTU,
       N_MULLO, N_MULHI, N_MULHIU, N_DIVQ, N_DIVR, N_DIVQU, N_DIVRU, N_EXT };
typedef struct {
    uint8_t op, w, off, sgn;
    u32 a, b;               /* operand nodes, 0: a constant */
    u32 va, vb;             /* operand values */
    u32 val;
    u64 key;                /* N_INPUT */
    u32 pc;
} node_t;
#define MAXNODE 600000
static node_t *g_node;
static u32 g_nnode;

static u32 mk(int op, u32 a, u32 b, u32 va, u32 vb, u32 val)
{
    if ((!a && !b) || g_nnode >= MAXNODE - 64)
        return 0;
    g_node[g_nnode] = (node_t){.op = op, .a = a, .b = b, .va = va, .vb = vb, .val = val};
    return g_nnode++;
}

static u32 ext(u32 v, int w, int sgn)
{
    return w == 1 ? (sgn ? (u32)(int8_t)v : v & 0xFF) : w == 2 ? (sgn ? (u32)(int16_t)v : v & 0xFFFF) : v;
}

static u32 apply(const node_t *n, u32 a, u32 b)
{
    switch (n->op) {
    case N_ADD: return a + b;
    case N_SUB: return a - b;
    case N_AND: return a & b;
    case N_OR: return a | b;
    case N_XOR: return a ^ b;
    case N_NOR: return ~(a | b);
    case N_SLL: return a << (b & 31);
    case N_SRL: return a >> (b & 31);
    case N_SRA: return (u32)((s32)a >> (b & 31));
    case N_SLT: return (s32)a < (s32)b;
    case N_SLTU: return a < b;
    case N_MULLO: return a * b;
    case N_MULHI: return (u32)((int64_t)(s32)a * (s32)b >> 32);
    case N_MULHIU: return (u32)((u64)a * b >> 32);
    case N_DIVQ: return !b || (a == 0x80000000u && b == FULL) ? 0 : (u32)((s32)a / (s32)b);
    case N_DIVR: return !b || (a == 0x80000000u && b == FULL) ? 0 : (u32)((s32)a % (s32)b);
    case N_DIVQU: return b ? a / b : 0;
    case N_DIVRU: return b ? a % b : 0;
    case N_EXT: return ext(a, n->w, n->sgn);
    case N_LOADK: {
        const uint8_t *p = img_at(a & ~3u, NULL);
        return p ? ext(rd32(p) >> (a & 3) * 8, n->w, n->sgn) : n->val;
    }
    }
    return n->val;
}

static int add_ov(input_t *in, u64 key, u32 mask, u32 val)
{
    for (int i = 0; i < in->nov; i++)
        if (in->ov[i].key == key) {
            in->ov[i].val = (in->ov[i].val & ~mask) | val;
            in->ov[i].mask |= mask;
            return 1;
        }
    if (in->nov == MAXOV)
        return 0;
    in->ov[in->nov++] = (ov_t){key, mask, val};
    return 1;
}

/* A pointer that is what it is in retail's initialised data: other numbers would make no address of it. */
static int is_ptr(const node_t *n)
{
    return n->w == 4 && KKIND(n->key) == K_MEM && n->val >= 0x80010000u && n->val < 0x80200000u
           && n->val != (u32)n->key && img_at((u32)n->key, NULL);
}

/* Make node n (value cur) have value t by fixing one input; 0 if no way is seen. */
static int invert(input_t *in, u32 ni, u32 cur, u32 t, int depth)
{
    if (!ni)
        return cur == t;
    if (depth > 40)
        return 0;
    const node_t *n = &g_node[ni];
    switch (n->op) {
    case N_INPUT: {
        u32 m = n->w == 1 ? 0xFF : n->w == 2 ? 0xFFFF : FULL;
        if (ext(t, n->w, n->sgn) != t || (is_ptr(n) && t && ((t & 3) || !img_at(t, NULL))))
            return 0;
        return add_ov(in, n->key, m << n->off * 8, (t & m) << n->off * 8);
    }
    case N_EXT:
        return ext(t, n->w, n->sgn) == t && invert(in, n->a, n->va, t, depth + 1);
    case N_ADD:
        return invert(in, n->a, n->va, t - n->vb, depth + 1) || invert(in, n->b, n->vb, t - n->va, depth + 1);
    case N_SUB:
        return invert(in, n->a, n->va, t + n->vb, depth + 1) || invert(in, n->b, n->vb, n->va - t, depth + 1);
    case N_XOR:
        return invert(in, n->a, n->va, t ^ n->vb, depth + 1) || invert(in, n->b, n->vb, t ^ n->va, depth + 1);
    case N_AND:
        if (!(t & ~n->vb) && invert(in, n->a, n->va, (n->va & ~n->vb) | t, depth + 1))
            return 1;
        return !(t & ~n->va) && invert(in, n->b, n->vb, (n->vb & ~n->va) | t, depth + 1);
    case N_OR:
        if ((t & n->vb) == n->vb && invert(in, n->a, n->va, t & ~n->vb, depth + 1))
            return 1;
        return (t & n->va) == n->va && invert(in, n->b, n->vb, t & ~n->va, depth + 1);
    case N_NOR:
        return invert(in, n->a, n->va, ~t & ~n->vb, depth + 1);
    case N_SLL: {
        u32 k = n->vb & 31;
        if (n->b || (t & ~(FULL << k)))
            return 0;
        return invert(in, n->a, n->va, (u32)((s32)t >> k), depth + 1)
               || invert(in, n->a, n->va, t >> k, depth + 1);
    }
    case N_SRL: case N_SRA: {
        u32 k = n->vb & 31, x = t << k | (n->va & ~(FULL << k));
        if (n->b || apply(n, x, k) != t)
            return 0;
        return invert(in, n->a, n->va, x, depth + 1);
    }
    case N_MULLO:
        if (n->vb && t % n->vb == 0 && invert(in, n->a, n->va, t / n->vb, depth + 1))
            return 1;
        if (n->vb && (s32)n->vb != -1 && (s32)t % (s32)n->vb == 0
            && invert(in, n->a, n->va, (u32)((s32)t / (s32)n->vb), depth + 1))
            return 1;
        return n->va && t % n->va == 0 && invert(in, n->b, n->vb, t / n->va, depth + 1);
    case N_DIVQ:
        return !n->b && invert(in, n->a, n->va, t * n->vb, depth + 1);
    case N_DIVR:
        return !n->b && n->vb && invert(in, n->a, n->va, n->va - n->val + t, depth + 1);
    }
    return 0;
}

/* The inputs below a node, and its value with one of them changed. */
#define MAXSUB 400
typedef struct {
    u32 id[MAXSUB], v[MAXSUB];
    int n, full;
} sub_t;

static void sub_add(sub_t *s, u32 ni)
{
    if (!ni)
        return;
    for (int i = 0; i < s->n; i++)
        if (s->id[i] == ni)
            return;
    if (s->n == MAXSUB) {
        s->full = 1;
        return;
    }
    s->id[s->n++] = ni;
    if (g_node[ni].op != N_INPUT) {
        sub_add(s, g_node[ni].a);
        sub_add(s, g_node[ni].b);
    }
}
static int cmp_id(const void *a, const void *b)
{
    u32 x = *(const u32 *)a, y = *(const u32 *)b;
    return x < y ? -1 : x > y;
}
static u32 sub_val(const sub_t *s, u32 ni, u32 dflt)
{
    int lo = 0, hi = s->n;
    if (!ni)
        return dflt;
    while (lo < hi) {
        int m = (lo + hi) / 2;
        if (s->id[m] < ni)
            lo = m + 1;
        else
            hi = m;
    }
    return s->v[lo];
}
static void sub_eval(sub_t *s, u64 key, u32 word)
{
    for (int i = 0; i < s->n; i++) {
        const node_t *n = &g_node[s->id[i]];
        if (n->op == N_INPUT)
            s->v[i] = n->key == key ? ext(word >> n->off * 8, n->w, n->sgn) : n->val;
        else
            s->v[i] = apply(n, sub_val(s, n->a, n->va), sub_val(s, n->b, n->vb));
    }
}

enum { R_EQ, R_NE, R_LT, R_GE, R_LTU, R_GEU };
static int rel_holds(int rel, u32 a, u32 b)
{
    switch (rel) {
    case R_EQ: return a == b;
    case R_NE: return a != b;
    case R_LT: return (s32)a < (s32)b;
    case R_GE: return (s32)a >= (s32)b;
    case R_LTU: return a < b;
    default: return a >= b;
    }
}

static u64 g_rng = 1;
static u32 rnd(void) { return (u32)((g_rng = mix(g_rng + 0x9E3779B97F4A7C15ull)) >> 16); }

/* Make rel(a, b) true. */
static int solve(input_t *in, int rel, u32 na, u32 va, u32 nb, u32 vb)
{
    if ((rel == R_EQ || rel == R_NE) && !nb && !vb && na && (g_node[na].op == N_SLT || g_node[na].op == N_SLTU)) {
        const node_t *n = &g_node[na];
        int u = n->op == N_SLTU;
        return solve(in, rel == R_NE ? (u ? R_LTU : R_LT) : (u ? R_GEU : R_GE), n->a, n->va, n->b, n->vb);
    }
    u32 ta[8], tb[8];
    int k = 0;
    switch (rel) {
    case R_EQ: ta[k] = vb, tb[k++] = va; break;
    case R_NE:
        ta[k] = vb + 1, tb[k++] = va + 1;
        ta[k] = vb - 1, tb[k++] = va - 1;
        ta[k] = vb ^ 1, tb[k++] = va ^ 1;
        if (na && g_node[na].op == N_AND && !vb) {
            u32 m = g_node[na].b ? g_node[na].va : g_node[na].vb;
            ta[k] = m, tb[k++] = va ^ 2;
            ta[k] = m & -m, tb[k++] = va ^ 4;
        }
        break;
    case R_LT:
        ta[k] = vb - 1, tb[k++] = va + 1;
        ta[k] = vb - 2, tb[k++] = va + 2;
        ta[k] = vb - (rnd() & 0xFF) - 1, tb[k++] = va + (rnd() & 0xFF) + 1;
        ta[k] = 0, tb[k++] = 0x7FFF;
        break;
    case R_GE:
        ta[k] = vb, tb[k++] = va;
        ta[k] = vb + 1, tb[k++] = va - 1;
        ta[k] = vb + (rnd() & 0xFF), tb[k++] = va - (rnd() & 0xFF);
        break;
    case R_LTU:
        ta[k] = vb - 1, tb[k++] = va + 1;
        ta[k] = vb ? rnd() % vb : 0, tb[k++] = va + 2;
        ta[k] = 0, tb[k++] = FULL;
        break;
    default:
        ta[k] = vb, tb[k++] = va;
        ta[k] = vb + 1, tb[k++] = 0;
        ta[k] = FULL, tb[k++] = va - 1;
    }
    int start = rnd() % k, side = rnd() & 1;
    if (rnd() % 4)
        for (int i = 0; i < k * 2; i++) {
            int j = (start + i / 2) % k, sd = (i + side) & 1;
            input_t save = *in;
            if (sd ? (nb && rel_holds(rel, va, tb[j]) && invert(in, nb, vb, tb[j], 0))
                   : (na && rel_holds(rel, ta[j], vb) && invert(in, na, va, ta[j], 0)))
                return 1;
            *in = save;
        }
    /* try values for each input */
    static sub_t s;
    s.n = s.full = 0;
    sub_add(&s, na);
    sub_add(&s, nb);
    if (s.full)
        return 0;
    qsort(s.id, s.n, sizeof(u32), cmp_id);
    int nl = 0, leaf[64];
    for (int i = 0; i < s.n && nl < 64; i++)
        if (g_node[s.id[i]].op == N_INPUT)
            leaf[nl++] = i;
    if (!nl)
        return 0;
    for (int tries = 0; tries < 160; tries++) {
        const node_t *n = &g_node[s.id[leaf[rnd() % nl]]];
        u32 m = n->w == 1 ? 0xFF : n->w == 2 ? 0xFFFF : FULL, c;
        switch (rnd() % 7) {
        case 0: c = rnd() & 7; break;
        case 1: c = -(rnd() & 7); break;
        case 2: c = g_npool ? g_pool[rnd() % g_npool] : 0; break;
        case 3: c = 1u << (rnd() % (n->w * 8)); break;
        case 4: c = n->val + (rnd() & 1 ? 1 : -1) * (s32)(1u << rnd() % (n->w * 8)); break;
        case 5: c = n->val ^ rnd() >> (rnd() & 31); break;
        default: c = rnd() >> (rnd() & 31);
        }
        if (is_ptr(n) && c)
            continue;
        kv_t *kv = kv_get(&g_val, n->key, 0);
        u32 w0 = kv ? kv->a : 0, w1 = (w0 & ~(m << n->off * 8)) | (c & m) << n->off * 8;
        sub_eval(&s, n->key, w1);
        if (rel_holds(rel, sub_val(&s, na, va), sub_val(&s, nb, vb)))
            return add_ov(in, n->key, m << n->off * 8, (c & m) << n->off * 8);
    }
    return 0;
}

/* ================================ the machine ================================ */

typedef struct {
    u32 addr, gen;
    u32 val, undef;
    uint8_t wm;             /* bytes written */
    uint8_t nw[4];          /* node[o] covers nw[o] bytes from o */
    u32 node[4];
} cell_t;

enum { EV_CALL, EV_GTE, EV_HW };
#define SNAP 256
typedef struct {
    int type;
    u32 what;               /* callee, command or register */
    u32 pc;
    u32 v[16], u[16];       /* arguments; [0] the value or the input hash */
    int snap[16];           /* index of the bytes a frame pointer points at, -1 */
    int nlog;               /* the store log's length at this point */
} ev_t;
typedef struct {
    u32 addr, mask, val, undef, pc;
} slog_t;

enum { ST_DONE, ST_RESTART, ST_INVALID, ST_UNDEF, ST_TIMEOUT, ST_TRAP };
typedef struct {
    u32 pc, na, nb, va, vb;
    uint8_t rel, taken;     /* rel holds when taken; rel 0xFF: a jump table, na the entry's address */
} br_t;
#define MAXBR 6000

typedef struct {
    int draft;
    const u32 *code, *gpabs;
    u32 base;
    int n;
    u32 gp;
    draft_t *d;
    u32 v[34], u[34], nd[34];
    u32 gd[32], gdu[32], gc[32], gcu[32], gdn[32];
    cell_t *mem;
    u32 mcap, mn, mgen;
    ev_t *ev;
    int nev, capev;
    uint8_t *snaps;         /* SNAP bytes, then SNAP flags of undefined bytes */
    int nsnap, capsnap;
    slog_t *log;
    int nlog, caplog;
    int ncall, nhw;
    struct { u32 p, target; int idx, arg; } esc[64];
    int nesc;
    br_t br[MAXBR];
    int nbr;
    int steps;
    u32 badpc, badaddr;
    char why[120];
    uint8_t *cov, *edge;    /* per instruction: run; bit 0 fell through, bit 1 taken */
    u32 *lastbr;
    int strict;
    u32 fill;               /* the node of the number in what is not set (g_fill) */
} side_t;

static side_t R, D;

static int in_stack(u32 a) { return a >= STK_LO && a < STK_TOP + 16; }
static int in_slot(u32 a) { return a >= SLOT_LO && a < SLOT_HI; }

/* The word at wa; st: the bytes about to be written (what was there counts as unknown, whatever retail's
   image has, so that a missing store of the same value shows). */
static cell_t *cell(side_t *s, u32 wa, int w, u32 pc, u32 st)
{
    if (s->mn * 2 >= s->mcap) {
        u32 oc = s->mcap;
        cell_t *o = s->mem;
        s->mcap = oc ? oc * 2 : 4096;
        s->mem = xcalloc(s->mcap, sizeof(cell_t));
        for (u32 i = 0; i < oc; i++)
            if (o[i].gen == s->mgen) {
                u32 h = mix(o[i].addr) & (s->mcap - 1);
                while (s->mem[h].gen == s->mgen)
                    h = (h + 1) & (s->mcap - 1);
                s->mem[h] = o[i];
            }
        free(o);
    }
    u32 h = mix(wa) & (s->mcap - 1);
    while (s->mem[h].gen == s->mgen && s->mem[h].addr != wa)
        h = (h + 1) & (s->mcap - 1);
    cell_t *c = &s->mem[h];
    if (c->gen == s->mgen)
        return c;
    s->mn++;
    memset(c, 0, sizeof(*c));
    c->addr = wa;
    c->gen = s->mgen;
    if (in_stack(wa) && g_fill) {
        c->val = input_val(KEY(K_UNSET, 0), 4, 0);
        c->undef = 0;
        c->node[0] = s->fill;
        c->nw[0] = s->fill ? 4 : 0;
    } else if (in_stack(wa)) {
        c->undef = FULL;
        c->val = 0xDEAD0000u + (wa & 0xFFFF);
    } else if (wa >= STK_TOP && wa < STK_TOP + 0x100)
        c->val = input_val(KEY(K_SARG, wa - STK_TOP), w, s->draft ? 0 : pc);
    else if (wa >= DSECT && wa < DSECT_HI) {
        int k = (wa - DSECT) >> 20;
        u32 o = wa & 0xFFFFF;
        c->val = s->d && s->d->sec[k] && o < s->d->seclen[k] ? rd32(s->d->sec[k] + o) : 0;
    } else {
        int k = 0;
        const uint8_t *b = img_at(wa, &k);
        int new = st && b && !k && !kv_get(&g_val, KEY(K_MEM, wa), 0);
        c->val = b && k ? rd32(b) : input_val(KEY(K_MEM, wa), w, s->draft ? 0 : pc);
        if (new) {
            c->val ^= (u32)hash2(g_in->seed, wa) & st;
            kv_get(&g_val, KEY(K_MEM, wa), 0)->a = c->val;
        }
    }
    return c;
}

static int is_const(u32 a)
{
    int k = 0;
    return (a >= DSECT && a < DSECT_HI) || (img_at(a, &k) && k);
}

/* Code. The rodata can be written: the map programs fill in main's mapIface, which sits there. */
static int is_text(u32 a)
{
    for (int i = 0; i < g_nvis; i++)
        if (a >= g_vis[i]->reg.lo && a < g_vis[i]->reg.hi)
            return a >= g_vis[i]->reg.text_lo && a < g_vis[i]->reg.const_hi;
    return 0;
}

/* Is this address memory? */
static int valid(u32 a)
{
    return (a >= 0x80000000u && a < 0x80200000u) || in_slot(a) || (a >= STK_LO && a < STK_TOP + 0x100)
           || (a >= 0x1F800000u && a < 0x1F800400u) || (a >= 0x1F801000u && a < 0x1F803000u)
           || (a >= DSECT && a < DSECT_HI);
}

/* What is learned about a word holds for its later values too. */
static u64 plain_key(u64 k) { return KKIND(k) == K_HAVOC ? KEY(K_MEM, k & FULL) : k; }

/* An index worked out as a pointer minus the array's start, times the inverse of the element's size: when the
   two are made up apart, that is garbage. Make the pointer one of the first elements. */
static int same_array(const sub_t *sub)
{
    for (int i = 0; i < sub->n; i++) {
        const node_t *x = &g_node[sub->id[i]];
        if (x->op != N_SUB || !x->a || g_node[x->a].op != N_INPUT || g_node[x->a].w != 4)
            continue;
        const node_t *p = &g_node[x->a], *q = x->b ? &g_node[x->b] : NULL;
        u32 stride = 0;
        for (int j = 0; j < sub->n; j++) {
            const node_t *y = &g_node[sub->id[j]];
            if (y->op != N_MULLO || y->a != sub->id[i] || y->b || !(y->vb & 1))
                continue;
            u32 inv = 1, sh = 0;
            for (int k = 0; k < 6; k++)
                inv *= 2 - y->vb * inv;
            for (int k = 0; k < sub->n; k++)
                if (g_node[sub->id[k]].op == N_SRA && g_node[sub->id[k]].a == sub->id[j])
                    sh = g_node[sub->id[k]].vb;
            if (inv << sh < 0x10000)
                stride = inv << sh;
        }
        u32 far = x->va - x->vb;
        if (!stride && !(valid(x->va) && valid(x->vb) && x->va >= 0x80000000u && x->vb >= 0x80000000u && far >= 0x10000))
            continue;
        if (stride && far < 0x10000 && far % stride == 0)
            continue;
        if (!(valid(x->vb) && x->vb >= 0x80000000u)) { /* the array's start first */
            if (!q || q->op != N_INPUT || q->w != 4 || overridden(q->key) || kv_get(&l_ptr, plain_key(q->key), 0))
                continue;
            mark_ptr(plain_key(q->key));
            return 1;
        }
        kv_t *l = kv_get(&l_ptr, plain_key(p->key), 0);
        if (overridden(p->key) || (l && l->c))
            continue;
        if (!l)
            mark_ptr(plain_key(p->key)), l = kv_get(&l_ptr, plain_key(p->key), 0);
        l->b = stride;
        l->c = x->vb;
        return 1;
    }
    return 0;
}

static void addr_leaves(u32 n, u32 val, u64 *ptr, int *nptr, int *base, int depth)
{
    if (!n) {
        *base |= valid(val) && val >= 0x80000000u;
        return;
    }
    const node_t *x = &g_node[n];
    if (depth > 20)
        return;
    if (x->op == N_ADD) {
        addr_leaves(x->a, x->va, ptr, nptr, base, depth + 1);
        addr_leaves(x->b, x->vb, ptr, nptr, base, depth + 1);
    } else if (x->op == N_SUB)
        addr_leaves(x->a, x->va, ptr, nptr, base, depth + 1);
    else if (x->op == N_LOADK)
        *base |= valid(x->val) && x->val >= 0x80000000u;
    else if (x->op == N_INPUT && x->w == 4) {
        if (valid(x->val) && x->val >= 0x80000000u)
            *base = 1;
        else if (*nptr < 8)
            ptr[(*nptr)++] = n;
    }
}

/* An address that is no memory: learn that an input is a pointer or an index. ST_RESTART or ST_INVALID. */
static int bad_address(side_t *s, u32 a, u32 n, u32 pc)
{
    u64 leaf[8];
    int nl = 0, base = 0;
    s->badpc = pc;
    s->badaddr = a;
    snprintf(s->why, sizeof(s->why), "address 0x%08X", a);
    if (!n)
        return ST_INVALID;
    static sub_t sub;
    sub.n = sub.full = 0;
    sub_add(&sub, n);
    if (same_array(&sub))
        return ST_RESTART;
    addr_leaves(n, a, leaf, &nl, &base, 0);
    if (!base) {
        for (int i = 0; i < nl; i++) {
            node_t *x = &g_node[leaf[i]];
            u64 k = plain_key(x->key);
            if (overridden(x->key) || kv_get(&l_ptr, k, 0) || x->off)
                continue;
            mark_ptr(k);
            if (x->pc)
                kv_get(&l_ptrpc, x->pc, 1)->a = 1;
            return ST_RESTART;
        }
        return ST_INVALID;
    }
    int fixed = 0;
    for (int i = 0; i < sub.n; i++)
        fixed |= g_node[sub.id[i]].op == N_INPUT && overridden(g_node[sub.id[i]].key);
    u64 worst = 0; /* the largest is to blame */
    u32 wpc = 0, wabs = 0;
    for (int i = 0; i < sub.n; i++) {
        node_t *x = &g_node[sub.id[i]];
        if (x->op != N_INPUT || overridden(x->key) || (x->w == 4 && valid(x->val) && x->val >= 0x80000000u))
            continue;
        u64 k = plain_key(x->key);
        if (KKIND(k) == K_MEM && img_at((u32)k, NULL))
            continue;
        kv_t *sm = kv_get(&l_small, k, 0);
        u32 v = (s32)x->val < 0 ? -x->val : x->val;
        if (sm && (sm->a >= 3 || (sm->a && fixed)))
            continue; /* not this one's fault, when a condition fixed another */
        if (!wpc || v > wabs)
            worst = k, wabs = v, wpc = x->pc | 1;
    }
    if (!worst)
        return ST_INVALID;
    kv_t *sm = kv_get(&l_small, worst, 1);
    sm->a++;
    for (int i = 0; i < nl; i++) /* added to the address as it is: an offset in bytes */
        if (plain_key(g_node[leaf[i]].key) == worst)
            sm->b = 1;
    if (wpc > 1)
        kv_get(&l_smallpc, wpc & ~1u, 1)->a = 1;
    return ST_RESTART;
}

/* Far from the global it indexes: an index that was made up too large. */
static int wild(u32 a, u32 n)
{
    if (!n || a < 0x80000000u || a >= 0x80200000u)
        return 0;
    const node_t *x = &g_node[n];
    if (x->op != N_ADD)
        return 0;
    if (!x->a && x->va >= 0x80010000u && x->va < 0x80200000u)
        return (s32)x->vb > 0x10000 || (s32)x->vb < -0x1000;
    if (!x->b && x->vb >= 0x80010000u && x->vb < 0x80200000u)
        return (s32)x->va > 0x10000 || (s32)x->va < -0x1000;
    return 0;
}

/* The words of retail's frame that hold a register: stored and loaded as such, and no array starts right there.
   An index past the end of a local array reads these, and our frame has something else in that place. */
static uint8_t g_spill[1024];

static void find_spills(const u32 *w, int n)
{
    static uint8_t ld[1024], st[1024];
    memset(ld, 0, sizeof(ld));
    memset(st, 0, sizeof(st));
    memset(g_spill, 0, sizeof(g_spill));
    for (int i = 0; i < n; i++) {
        u32 op = w[i] >> 26, o = w[i] & 0xFFFF;
        if ((w[i] >> 21 & 31) == 29 && o < 4096 && !(o & 3) && (op == 35 || op == 43))
            (op == 35 ? ld : st)[o / 4] = 1;
    }
    for (int k = 0; k < 1024; k++)
        g_spill[k] = ld[k] & st[k];
    for (int i = 0; i < n; i++) {
        u32 op = w[i] >> 26, o = w[i] & 0xFFFF;
        if (op == 9 && (w[i] >> 21 & 31) == 29 && (w[i] >> 16 & 31) != 29 && o < 4096)
            for (u32 k = o / 4; k < o / 4 + 4 && k < 1024; k++)
                g_spill[k] = 0;
    }
}

static int check_addr(side_t *s, u32 a, u32 u, u32 n, int w, u32 pc)
{
    if (u) {
        s->badpc = pc;
        snprintf(s->why, sizeof(s->why), "an undefined address");
        return ST_UNDEF;
    }
    if (!valid(a) || (a & (w - 1)) || (!s->draft && wild(a, n)))
        return bad_address(s, a, n, pc);
    return ST_DONE;
}

static void mem_load(side_t *s, u32 a, int w, int sgn, u32 an, u32 pc, u32 *v, u32 *u, u32 *n)
{
    if (a >= 0x1F801000u && a < 0x1F803000u) {
        u64 key = KEY(K_HW, (u64)s->nhw++ << 32 | a);
        *v = ext(input_val(key, w, 0), w, sgn);
        *u = 0;
        *n = 0;
        if (g_nnode < MAXNODE - 64) {
            g_node[g_nnode] = (node_t){.op = N_INPUT, .w = w, .sgn = sgn, .val = *v, .key = key};
            *n = g_nnode++;
        }
        return;
    }
    cell_t *c = cell(s, a & ~3u, w, pc, 0);
    int o = a & 3;
    u32 bm = (w == 1 ? 1u : w == 2 ? 3u : 15u) << o;
    if (in_stack(a) && (c->undef >> o * 8 & (w == 4 ? FULL : (1u << w * 8) - 1)) && !(c->wm & bm)) {
        /* never written here: did a callee get a pointer to it? */
        int best = -1;
        for (int i = 0; i < s->nesc; i++)
            if (s->esc[i].p <= a && a - s->esc[i].p < 0x800 && (best < 0 || s->esc[i].p >= s->esc[best].p))
                best = i;
        if (best >= 0) {
            u32 off = (a & ~3u) - s->esc[best].p + 16;
            u64 key = KEY(K_FILL, (u64)s->esc[best].idx << 24 | (u64)s->esc[best].arg << 20 | off);
            u32 iv = input_val(key, w, s->draft ? 0 : pc);
            c->val = iv;
            c->undef = 0;
            c->wm = 15;
            for (int k = 0; k < 4; k++)
                c->nw[k] = 0;
            if (g_nnode < MAXNODE - 64) {
                g_node[g_nnode] = (node_t){.op = N_INPUT, .w = w, .off = o, .sgn = sgn, .val = ext(iv >> o * 8, w, sgn),
                                           .key = key, .pc = s->draft ? 0 : pc};
                c->nw[o] = w;
                c->node[o] = g_nnode++;
            }
        }
    }
    *v = ext(c->val >> o * 8, w, sgn);
    u32 cu = c->undef >> o * 8;
    *u = ext(cu, w, sgn);
    *n = 0;
    if (c->nw[o] == w && c->node[o]) {
        *n = c->node[o];
        if (w < 4 && g_nnode < MAXNODE - 64) {
            const node_t *x = &g_node[*n];
            g_node[g_nnode] = (node_t){.op = N_EXT, .w = w, .sgn = sgn, .a = *n, .va = x->val, .val = *v};
            *n = g_nnode++;
        }
    } else if (!(c->wm & bm) && !in_stack(a) && g_nnode < MAXNODE - 64) {
        if (is_const(a)) {
            if (an)
                g_node[g_nnode] = (node_t){.op = N_LOADK, .w = w, .sgn = sgn, .a = an, .va = a, .val = *v}, *n = g_nnode++;
        } else {
            u64 key = a >= STK_TOP && a < STK_TOP + 0x100 ? KEY(K_SARG, (a & ~3u) - STK_TOP) : KEY(K_MEM, a & ~3u);
            g_node[g_nnode] = (node_t){.op = N_INPUT, .w = w, .off = o, .sgn = sgn, .val = *v, .key = key,
                                       .pc = s->draft ? 0 : pc};
            *n = g_nnode++;
        }
    }
    if (!s->draft && a >= 0x80000000u && a < STK_LO && !is_const(a)) {
        kv_t *t = kv_get(&l_touch, a & ~3u, 1);
        if (!t->a) {
            t->a = l_ntouched + 1;
            if (l_ntouched == l_captouched)
                l_touched = xrealloc(l_touched, (l_captouched = l_captouched ? l_captouched * 2 : 256) * 4);
            l_touched[l_ntouched++] = a & ~3u;
        }
    }
}

static void mem_store(side_t *s, u32 a, int w, u32 v, u32 u, u32 n, u32 pc)
{
    if (a >= 0x1F801000u && a < 0x1F803000u) {
        if (s->nev == s->capev)
            s->ev = xrealloc(s->ev, (s->capev = s->capev ? s->capev * 2 : 256) * sizeof(ev_t));
        ev_t *e = &s->ev[s->nev++];
        memset(e, 0, sizeof(*e));
        e->type = EV_HW;
        e->what = a;
        e->pc = pc;
        e->v[0] = v;
        e->u[0] = u;
        e->nlog = s->nlog;
        return;
    }
    int o = a & 3;
    u32 m = (w == 1 ? 0xFFu : w == 2 ? 0xFFFFu : FULL) << o * 8;
    cell_t *c = cell(s, a & ~3u, w, 0, m);
    c->val = (c->val & ~m) | (v << o * 8 & m);
    c->undef = (c->undef & ~m) | (u << o * 8 & m);
    c->wm |= (w == 1 ? 1 : w == 2 ? 3 : 15) << o;
    for (int k = 0; k < 4; k++)
        if (c->nw[k] && k < o + w && o < k + c->nw[k])
            c->nw[k] = 0;
    c->nw[o] = w;
    c->node[o] = n;
    if (in_stack(a) || a >= STK_TOP)
        return;
    if (s->nlog == s->caplog)
        s->log = xrealloc(s->log, (s->caplog = s->caplog ? s->caplog * 2 : 1024) * sizeof(slog_t));
    s->log[s->nlog++] = (slog_t){a & ~3u, m, v << o * 8 & m, u << o * 8 & m, pc};
}

static ev_t *new_ev(side_t *s, int type, u32 what, u32 pc)
{
    if (s->nev == s->capev)
        s->ev = xrealloc(s->ev, (s->capev = s->capev ? s->capev * 2 : 256) * sizeof(ev_t));
    ev_t *e = &s->ev[s->nev++];
    memset(e, 0, sizeof(*e));
    memset(e->snap, 0xFF, sizeof(e->snap));
    e->type = type;
    e->what = what;
    e->pc = pc;
    e->nlog = s->nlog;
    return e;
}

static int snapshot(side_t *s, u32 p)
{
    if (s->nsnap == s->capsnap)
        s->snaps = xrealloc(s->snaps, (size_t)(s->capsnap = s->capsnap ? s->capsnap * 2 : 64) * SNAP * 2);
    uint8_t *b = s->snaps + (size_t)s->nsnap * SNAP * 2;
    for (int i = 0; i < SNAP; i++) {
        u32 a = p + i, v, u, n;
        if (!in_stack(a)) {
            b[i] = 0;
            b[SNAP + i] = 0xFF;
            continue;
        }
        u32 save = g_nnode;
        mem_load(s, a, 1, 0, 0, 0, &v, &u, &n);
        g_nnode = save > g_nnode ? save : g_nnode;
        b[i] = v;
        b[SNAP + i] = u;
    }
    return s->nsnap++;
}

/* ---- the GTE ---- */

static const struct { uint8_t cmd; u32 in, out; } gte_cmd[] = {
#define V0 0x3u
#define V012 0x3Fu
#define RGBC 0x40u
#define IR 0xF00u
#define IR123 0xE00u
#define SXY 0x7000u
#define SZ 0xF0000u
#define RGBF 0x700000u
#define MAC123 0xE000000u
#define MAC0 0x1000000u
#define OTZ 0x80u
    {0x01, V0 | SXY | SZ, IR | SXY | SZ | MAC0 | MAC123}, {0x30, V012 | SXY | SZ, IR | SXY | SZ | MAC0 | MAC123},
    {0x06, SXY, MAC0}, {0x0C, IR123, IR123 | MAC123}, {0x10, RGBC | IR | RGBF, IR123 | MAC123 | RGBF},
    {0x11, RGBC | IR | RGBF, IR123 | MAC123 | RGBF}, {0x12, V012 | IR123, IR123 | MAC123},
    {0x13, V0 | RGBC | IR | RGBF, IR123 | MAC123 | RGBF}, {0x14, RGBC | IR | RGBF, IR123 | MAC123 | RGBF},
    {0x16, V012 | RGBC | IR | RGBF, IR123 | MAC123 | RGBF}, {0x1B, V0 | RGBC | RGBF, IR123 | MAC123 | RGBF},
    {0x1C, RGBC | IR123 | RGBF, IR123 | MAC123 | RGBF}, {0x1E, V0 | RGBC | RGBF, IR123 | MAC123 | RGBF},
    {0x20, V012 | RGBC | RGBF, IR123 | MAC123 | RGBF}, {0x28, IR123, IR123 | MAC123},
    {0x29, RGBC | IR | RGBF, IR123 | MAC123 | RGBF}, {0x2A, RGBC | IR | RGBF, IR123 | MAC123 | RGBF},
    {0x2D, SZ & ~0x10000u, OTZ | MAC0}, {0x2E, SZ, OTZ | MAC0}, {0x3D, RGBC | IR | RGBF, IR123 | MAC123 | RGBF},
    {0x3E, RGBC | IR | RGBF | MAC123, IR123 | MAC123 | RGBF}, {0x3F, V012 | RGBC | RGBF, IR123 | MAC123 | RGBF},
};

static void gte_set(side_t *s, int r, u32 v, u32 u, u32 n)
{
    if (r == 0x0F) { /* SXYP: push */
        for (int i = 12; i < 14; i++)
            s->gd[i] = s->gd[i + 1], s->gdu[i] = s->gdu[i + 1], s->gdn[i] = s->gdn[i + 1];
        r = 14;
    }
    if (r == 1 || r == 3 || r == 5 || (r >= 8 && r <= 11))
        v = (u32)(int16_t)v, u = (u32)(int16_t)u;
    else if (r == 7 || (r >= 16 && r <= 19))
        v &= 0xFFFF, u &= 0xFFFF;
    s->gd[r] = v;
    s->gdu[r] = u;
    s->gdn[r] = (r == 1 || r == 3 || r == 5 || (r >= 7 && r <= 11) || (r >= 16 && r <= 19)) ? 0 : n;
    if (r == 30) {
        u32 x = (s32)v < 0 ? ~v : v;
        s->gd[31] = x ? __builtin_clz(x) : 32;
        s->gdu[31] = u ? 0x3F : 0;
    }
}
static u32 gte_get(side_t *s, int r, u32 *u, u32 *n)
{
    if (r == 0x0F)
        r = 14;
    *u = s->gdu[r];
    *n = s->gdn[r];
    return s->gd[r];
}
static void gte_out(side_t *s, int r, u64 h, u32 pc)
{
    u64 key = KEY(K_GTE, (h << 5 | r) & 0xFFFFFFFFFFFFull);
    u32 v = input_val(key, r == 7 || (r >= 8 && r <= 11) || (r >= 16 && r <= 19) || (r >= 12 && r <= 14) ? 2 : 4, 0);
    if (r >= 16 && r <= 19)
        v &= 0xFFFF;
    if (r == 7)
        v &= 0x0FFF;
    if (r >= 8 && r <= 11)
        v = (u32)(int16_t)v;
    s->gd[r] = v;
    s->gdu[r] = 0;
    s->gdn[r] = 0;
    if (g_nnode < MAXNODE - 64 && (r == 24 || r == 14 || r == 25 || r == 26 || r == 27 || r == 12 || r == 13)) {
        g_node[g_nnode] = (node_t){.op = N_INPUT, .w = 4, .val = v, .key = key};
        s->gdn[r] = g_nnode++;
    } else if (g_nnode < MAXNODE - 64 && r != 7) {
        g_node[g_nnode] = (node_t){.op = N_INPUT, .w = 2, .sgn = r < 12, .val = v, .key = key};
        s->gdn[r] = g_nnode++;
    } else if (g_nnode < MAXNODE - 64) {
        g_node[g_nnode] = (node_t){.op = N_INPUT, .w = 2, .val = v, .key = key};
        u32 k = g_nnode++;
        s->gdn[r] = mk(N_AND, k, 0, v, 0xFFF, v);
    }
}
static void gte_run(side_t *s, u32 w, u32 pc)
{
    u32 in = 0x3FFFFFFFu, out = OTZ | IR | SXY | SZ | RGBF | MAC0 | MAC123;
    for (unsigned i = 0; i < sizeof(gte_cmd) / sizeof(*gte_cmd); i++)
        if (gte_cmd[i].cmd == (w & 0x3F))
            in = gte_cmd[i].in, out = gte_cmd[i].out;
    u64 h = w & 0x1FFFFFF;
    u32 u = 0;
    for (int r = 0; r < 32; r++)
        if (in >> r & 1) {
            h = hash2(h, s->gd[r] & ~s->gdu[r]);
            u |= s->gdu[r];
        }
    for (int r = 0; r < 31; r++)
        h = hash2(h, s->gc[r] & ~s->gcu[r]);
    ev_t *e = new_ev(s, EV_GTE, w & 0x1FFFFFF, pc);
    e->v[0] = (u32)h;
    e->u[0] = u;
    for (int r = 0, k = 1; r < 32 && k < 16; r++)
        if (in >> r & 1)
            e->v[k] = s->gd[r], e->u[k++] = s->gdu[r];
    for (int r = 0; r < 32; r++)
        if (out >> r & 1)
            gte_out(s, r, h, pc);
    s->gc[31] = (u32)hash2(h, 99) & 0xFFFFF000;
    s->gcu[31] = 0;
}

/* ---- calls ---- */

static void put_input(side_t *s, u64 key, u32 a, int w, u32 pc)
{
    /* the bytes [a, a+w) become an input (one word per aligned word) */
    while (w > 0) {
        int o = a & 3, k = 4 - o < w ? 4 - o : w;
        if (k == 3)
            k = 2;
        if (k == 2 && (o & 1))
            k = 1;
        u32 iv = input_val(key, k, 0), n = 0;
        if (g_nnode < MAXNODE - 64) {
            g_node[g_nnode] = (node_t){.op = N_INPUT, .w = k, .off = o, .val = ext(iv >> o * 8, k, 0), .key = key};
            n = g_nnode++;
        }
        mem_store(s, a, k, iv >> o * 8, 0, n, pc);
        a += k;
        w -= k;
        if (!(a & 3))
            key += 4;
    }
}

static const char *fname(u32 a)
{
    func_t *f = func_at(a);
    return f ? f->name : NULL;
}

static u64 g_moved; /* words moved: work that no step counts */

/* The functions that move memory do it. */
static int builtin(side_t *s, const char *nm, u32 pc, int *st)
{
    if (!nm)
        return 0;
    int cpy = !strcmp(nm, "memcpy") || !strcmp(nm, "memmove"), set = !strcmp(nm, "memset"), z = !strcmp(nm, "bzero");
    int bc = !strcmp(nm, "bcopy");
    if (!cpy && !set && !z && !bc)
        return 0;
    u32 a = s->v[4], b = s->v[5], n = z ? b : s->v[6];
    if (s->u[4] | s->u[5] | (z ? 0 : s->u[6])) {
        s->badpc = pc;
        snprintf(s->why, sizeof(s->why), "undefined argument of %s", nm);
        *st = ST_UNDEF;
        return 1;
    }
    if (bc)
        b = s->v[4], a = s->v[5];
    if (n > 0x4000)
        n = 0x4000;
    if (n && (!valid(a) || !valid(a + n - 1) || ((cpy || bc) && (!valid(b) || !valid(b + n - 1))))) {
        u32 x = !valid(a) ? 4 : 5;
        *st = bad_address(s, s->v[x], s->nd[x], pc);
        return 1;
    }
    for (u32 i = 0; i < n;) {
        int k = cpy || bc ? (!(((a | b) + i) & 3) && !((a ^ b) & 3) && n - i >= 4 ? 4 : 1) : !((a + i) & 3) && n - i >= 4 ? 4 : 1;
        u32 v = set ? (b & 0xFF) * 0x01010101u : 0, u = 0, nd = 0;
        if (cpy || bc)
            mem_load(s, b + i, k, 0, 0, pc, &v, &u, &nd);
        mem_store(s, a + i, k, v, u, nd, pc);
        i += k;
        g_moved++;
    }
    s->v[2] = s->v[4];
    s->u[2] = 0;
    s->nd[2] = s->nd[4];
    return 1;
}

static int do_call(side_t *s, u32 t, u32 pc)
{
    const char *nm = fname(t);
    int idx = s->ncall++, st = ST_DONE;
    ev_t *e = new_ev(s, EV_CALL, t, pc);
    for (int i = 0; i < 4; i++)
        e->v[i] = s->v[4 + i], e->u[i] = s->u[4 + i];
    for (int i = 4; i < 16; i++) {
        u32 a = s->v[29] + 16 + (i - 4) * 4, n;
        if (a < STK_TOP) {
            /* a plain look: no fills */
            cell_t *c = cell(s, a, 4, 0, 0);
            e->v[i] = c->val;
            e->u[i] = c->undef;
        } else
            e->u[i] = FULL;
        (void)n;
    }
    sum_t *sm = summary(t, 0);
    int known = sm && !sm->unknown;
    for (int i = 0; i < 16; i++)
        if (!e->u[i] && in_stack(e->v[i]) && (!known || sm->demand[i] || sm->variadic)) {
            int k = snapshot(s, e->v[i]);
            s->ev[s->nev - 1].snap[i] = k;
            e = &s->ev[s->nev - 1];
        }
    if (builtin(s, nm, pc, &st)) {
        if (st != ST_DONE)
            return st;
    } else {
        u64 h = hash2(g_in->seed, hash2(t, idx));
        if (known) {
            for (int i = 0; i < 16; i++) {
                if (!(sm->nwr[i] || sm->wrunk[i]) || e->u[i])
                    continue;
                u32 p = e->v[i];
                if (!valid(p)) {
                    /* an input the callee takes for a pointer; or, for a callee that indexes with it, not one */
                    if (i < 4 && sm->nwr[i] && s->nd[4 + i]
                        && bad_address(s, p, s->nd[4 + i], pc) == ST_RESTART)
                        return ST_RESTART;
                    s->why[0] = 0;
                    continue;
                }
                for (int k = 0; k < sm->nwr[i]; k++) {
                    u32 a = p + sm->wr[i][k].off;
                    int w = sm->wr[i][k].n;
                    if (w && valid(a) && !(a >= 0x1F801000u && a < 0x1F803000u))
                        put_input(s, KEY(K_FILL, (u64)idx << 24 | (u64)i << 20 | ((a & ~3u) - (p & ~3u) + 0x1000)), a, w, pc);
                }
                if (sm->wrunk[i] && in_stack(p) && s->nesc < 64) {
                    s->esc[s->nesc].p = p;
                    s->esc[s->nesc].target = t;
                    s->esc[s->nesc].arg = i;
                    s->esc[s->nesc++].idx = idx;
                }
            }
            /* globals the callee writes and this function looks at change */
            if (h >> 20 & 1)
                for (int k = 0; k < sm->nabsw; k++) {
                    u32 a = sm->absw[k].off;
                    kv_t *tc = kv_get(&l_touch, a & ~3u, 0);
                    if (tc && (int)tc->a <= l_usable && !kv_get(&l_ptr, KEY(K_MEM, a & ~3u), 0) && sm->absw[k].n && !(mix(h ^ a) & 1))
                        put_input(s, KEY(K_HAVOC, (u64)idx << 32 | (a & ~3u)), a, sm->absw[k].n, pc);
                }
        } else
            for (int i = 0; i < 4; i++)
                if (!e->u[i] && in_stack(e->v[i]) && s->nesc < 64) {
                    s->esc[s->nesc].p = e->v[i];
                    s->esc[s->nesc].target = t;
                    s->esc[s->nesc].arg = i;
                    s->esc[s->nesc++].idx = idx;
                }
        if (s->strict && (!known || sm->wunk))
            for (int k = 0; k < l_usable; k++) {
                u32 a = l_touched[k];
                if (!(mix(h + a) & 3) && !kv_get(&l_ptr, KEY(K_MEM, a), 0) && !img_at(a, NULL))
                    put_input(s, KEY(K_HAVOC, (u64)idx << 32 | a), a, 4, pc);
            }
        u64 key = KEY(K_RET, idx);
        s->v[2] = input_val(key, 4, s->draft ? 0 : pc);
        s->u[2] = 0;
        s->nd[2] = 0;
        if (g_nnode < MAXNODE - 64) {
            g_node[g_nnode] = (node_t){.op = N_INPUT, .w = 4, .val = s->v[2], .key = key, .pc = s->draft ? 0 : pc};
            s->nd[2] = g_nnode++;
        }
        const char *nm = fname(t);
        if (nm && !strcmp(nm, "rand")) { /* never negative: the game takes it % a count, as an index */
            s->nd[2] = mk(N_AND, s->nd[2], 0, s->v[2], 0x7FFF, s->v[2] & 0x7FFF);
            s->v[2] &= 0x7FFF;
        }
        if (!known || sm->gte)
            for (int r = 0; r < 32; r++)
                gte_out(s, r, hash2(idx, 0x6E7E), pc);
        if (!known || sm->gtectl)
            for (int r = 0; r < 31; r++)
                s->gc[r] = (u32)hash2(idx, 0xC0 + r), s->gcu[r] = 0;
    }
    static const uint8_t clob[] = {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 32, 33};
    for (unsigned k = 0; k < sizeof(clob); k++) {
        s->v[clob[k]] = (u32)hash2(idx, clob[k] + s->draft * 64);
        s->u[clob[k]] = FULL;
        s->nd[clob[k]] = 0;
    }
    return ST_DONE;
}

/* ---- running ---- */

static void side_reset(side_t *s)
{
    if (!s->mcap)
        s->mgen = 0;
    s->mgen++;
    s->mn = 0;
    s->nev = s->nsnap = s->nlog = s->ncall = s->nhw = s->nesc = s->nbr = s->steps = 0;
    s->why[0] = 0;
    for (int i = 0; i < 34; i++) {
        s->v[i] = 0xBAD00000u + i * 0x10 + s->draft;
        s->u[i] = FULL;
        s->nd[i] = 0;
    }
    s->v[0] = s->u[0] = 0;
    s->v[28] = s->gp;
    s->v[29] = STK_TOP;
    s->u[28] = s->u[29] = 0;
    for (int i = 0; i < 4; i++) {
        u64 key = KEY(K_ARG, i);
        s->v[4 + i] = input_val(key, 4, 0);
        s->u[4 + i] = 0;
        if (g_nnode < MAXNODE) {
            g_node[g_nnode] = (node_t){.op = N_INPUT, .w = 4, .val = s->v[4 + i], .key = key};
            s->nd[4 + i] = g_nnode++;
        }
    }
    if (g_fill) {
        u64 key = KEY(K_UNSET, 0);
        u32 v = input_val(key, 4, 0);
        s->fill = 0;
        if (g_nnode < MAXNODE) {
            g_node[g_nnode] = (node_t){.op = N_INPUT, .w = 4, .val = v, .key = key};
            s->fill = g_nnode++;
        }
        for (int i = 1; i < 31; i++)
            if (i < 4 || (i > 7 && i < 28) || i == 30)
                s->v[i] = v, s->u[i] = 0, s->nd[i] = s->fill;
    }
    for (int r = 0; r < 32; r++) {
        s->gdu[r] = s->gcu[r] = 0;
        s->gdn[r] = 0;
        s->gd[r] = (u32)hash2(g_in->seed, 0x6000 + r);
        s->gc[r] = (u32)hash2(g_in->seed, 0x7000 + r);
        if (r == 7 || (r >= 16 && r <= 19))
            s->gd[r] &= 0xFFFF;
        if (r == 1 || r == 3 || r == 5 || (r >= 8 && r <= 11))
            s->gd[r] = (u32)(int16_t)s->gd[r];
    }
}

/* Undefined bits of a sum: everything from the lowest undefined bit up. */
static u32 uadd(u32 u) { return u ? u | -u : 0; }

static void trace_insn(side_t *s, u32 pc, u32 w)
{
    char b[80];
    mips_disasm(w, pc, b, sizeof(b));
    printf("  %s %08X  %s", s->draft ? "D" : "R", pc, b);
    printf("\n");
}

static int run_side(side_t *s, int maxstep, int trace)
{
    u32 pc = s->base, npc = pc + 4;
    int st;
    u32 *V = s->v, *U = s->u, *N = s->nd;
    while (1) {
        int i = (pc - s->base) / 4;
        if (pc < s->base || i >= s->n || (pc & 3)) {
            s->badpc = pc;
            snprintf(s->why, sizeof(s->why), "runs off to 0x%08X", pc);
            return ST_INVALID;
        }
        if (++s->steps > maxstep) {
            s->badpc = pc;
            snprintf(s->why, sizeof(s->why), "still running after %d instructions", s->steps - 1);
            return ST_TIMEOUT;
        }
        u32 w = s->code[i];
        s->cov[i] = 1;
        if (trace)
            trace_insn(s, pc, w);
        u32 op = w >> 26, rs = w >> 21 & 31, rt = w >> 16 & 31, rd = w >> 11 & 31, sa = w >> 6 & 31, fn = w & 63;
        s32 imm = (int16_t)w;
        u32 cur = pc, next = npc + 4;
        pc = npc;
        u32 a = V[rs], b = V[rt], ua = U[rs], ub = U[rt], na = N[rs], nb = N[rt];
        int br = -1, rel = 0;       /* br: 0 not taken, 1 taken */
        u32 bb = 0, nbb = 0, ubb = 0, tgt = 0;
/* a comparison kept in a register: a condition like a branch's */
#define CMP(rel, x, y, vx, vy, t) do { \
        int t_ = (t); \
        s->edge[i] |= 1 << t_; \
        if (((x) || (y)) && s->nbr < MAXBR) \
            s->br[s->nbr++] = (br_t){cur, (x), (y), (vx), (vy), (rel), t_}; \
    } while (0)
#define SET(r, x, y, z) do { u32 r_ = (r); if (r_) { V[r_] = (x); U[r_] = (y); N[r_] = (z); } } while (0)
        switch (op) {
        case 0:
            switch (fn) {
            case 0: SET(rd, b << sa, ub << sa, sa ? mk(N_SLL, nb, 0, b, sa, b << sa) : nb); break;
            case 2: SET(rd, b >> sa, ub >> sa, mk(N_SRL, nb, 0, b, sa, b >> sa)); break;
            case 3: SET(rd, (u32)((s32)b >> sa), (u32)((s32)ub >> sa), mk(N_SRA, nb, 0, b, sa, (u32)((s32)b >> sa))); break;
            case 4: SET(rd, b << (a & 31), (ua & 31) ? FULL : ub << (a & 31), mk(N_SLL, nb, na, b, a, b << (a & 31))); break;
            case 6: SET(rd, b >> (a & 31), (ua & 31) ? FULL : ub >> (a & 31), mk(N_SRL, nb, na, b, a, b >> (a & 31))); break;
            case 7: SET(rd, (u32)((s32)b >> (a & 31)), (ua & 31) ? FULL : (u32)((s32)ub >> (a & 31)),
                        mk(N_SRA, nb, na, b, a, (u32)((s32)b >> (a & 31)))); break;
            case 8:
                if (ua) {
                    s->badpc = cur;
                    snprintf(s->why, sizeof(s->why), "jump to an undefined address");
                    if (rs != 31)
                        return ST_UNDEF;
                }
                if (rs == 31) { /* return: the delay slot, then out */
                    u32 dw = s->code[i + 1];
                    s->steps++;
                    s->cov[i + 1] = 1;
                    if (trace)
                        trace_insn(s, pc, dw);
                    if (dw) { /* one plain instruction: a load of a saved register or the frame's release */
                        side_t *q = s;
                        u32 o2 = dw >> 26, r2 = dw >> 21 & 31, t2 = dw >> 16 & 31;
                        if (o2 == 9)
                            SET(t2, V[r2] + (int16_t)dw, uadd(U[r2]), 0);
                        else if (o2 >= 40 && o2 <= 43 && o2 != 42) {
                            int sw = o2 == 40 ? 1 : o2 == 41 ? 2 : 4;
                            u32 ad = q->gpabs && q->gpabs[i + 1] ? q->gpabs[i + 1] : V[r2] + (int16_t)dw;
                            st = check_addr(s, ad, U[r2], N[r2], sw, pc);
                            if (st != ST_DONE)
                                return st;
                            mem_store(s, ad, sw, V[t2], U[t2], N[t2], pc);
                        } else {
                            /* anything else: run it on its own */
                            u32 one[2] = {dw, 0x0000000D};
                            const u32 *cs = s->code, *cg = s->gpabs;
                            u32 cb = s->base, ga[2] = {cg ? cg[i + 1] : 0, 0};
                            int cn = s->n;
                            uint8_t *cc = s->cov, *ce = s->edge, tmp[2], tme[2];
                            s->code = one, s->gpabs = ga, s->base = pc, s->n = 2, s->cov = tmp, s->edge = tme;
                            st = run_side(s, maxstep, 0);
                            s->code = cs, s->gpabs = cg, s->base = cb, s->n = cn, s->cov = cc, s->edge = ce;
                            if (st != ST_TRAP)
                                return st;
                            s->why[0] = 0;
                        }
                    }
                    return ST_DONE;
                }
                /* a switch */
                if (s->nbr < MAXBR && na && g_node[na].op == N_LOADK)
                    s->br[s->nbr++] = (br_t){.pc = cur, .na = g_node[na].a, .va = g_node[na].va, .rel = 0xFF};
                next = a;
                break;
            case 9: {
                u32 dw = s->code[i + 1];
                (void)dw;
                if (ua) {
                    s->badpc = cur;
                    snprintf(s->why, sizeof(s->why), "call of an undefined address");
                    return ST_UNDEF;
                }
                if ((!func_at(a) && !in_slot(a)) || (a & 3)) {
                    st = bad_address(s, func_at(a) ? a : 0, na, cur);
                    return st;
                }
                V[32 + 0] = V[32]; /* the call happens after the delay slot */
                tgt = a;
                br = 2;
                break;
            }
            case 12: case 13:
                s->badpc = cur;
                snprintf(s->why, sizeof(s->why), "break");
                return ST_TRAP;
            case 16: SET(rd, V[32], U[32], N[32]); break;
            case 18: SET(rd, V[33], U[33], N[33]); break;
            case 17: V[32] = a, U[32] = ua, N[32] = na; break;
            case 19: V[33] = a, U[33] = ua, N[33] = na; break;
            case 24: {
                int64_t p = (int64_t)(s32)a * (s32)b;
                V[33] = (u32)p, V[32] = (u32)(p >> 32);
                U[33] = uadd(ua | ub), U[32] = ua | ub ? FULL : 0;
                N[33] = mk(N_MULLO, na, nb, a, b, V[33]), N[32] = mk(N_MULHI, na, nb, a, b, V[32]);
                break;
            }
            case 25: {
                u64 p = (u64)a * b;
                V[33] = (u32)p, V[32] = (u32)(p >> 32);
                U[33] = uadd(ua | ub), U[32] = ua | ub ? FULL : 0;
                N[33] = mk(N_MULLO, na, nb, a, b, V[33]), N[32] = mk(N_MULHIU, na, nb, a, b, V[32]);
                break;
            }
            case 26: case 27: {
                int un = fn == 27;
                u32 q, r;
                if (!b)
                    q = FULL, r = a;
                else if (!un && a == 0x80000000u && b == FULL)
                    q = a, r = 0;
                else if (un)
                    q = a / b, r = a % b;
                else
                    q = (u32)((s32)a / (s32)b), r = (u32)((s32)a % (s32)b);
                V[33] = q, V[32] = r;
                U[33] = U[32] = ua | ub ? FULL : 0;
                N[33] = mk(un ? N_DIVQU : N_DIVQ, na, nb, a, b, q), N[32] = mk(un ? N_DIVRU : N_DIVR, na, nb, a, b, r);
                break;
            }
            case 32: case 33:
                if (!rt)
                    SET(rd, a, ua, na);
                else if (!rs)
                    SET(rd, b, ub, nb);
                else
                    SET(rd, a + b, uadd(ua | ub), mk(N_ADD, na, nb, a, b, a + b));
                break;
            case 34: case 35:
                if (rs == rt)
                    SET(rd, 0, 0, 0);
                else
                    SET(rd, a - b, uadd(ua | ub), rt ? mk(N_SUB, na, nb, a, b, a - b) : na);
                break;
            case 36: SET(rd, a & b, (ua & ub) | (ua & b) | (ub & a), mk(N_AND, na, nb, a, b, a & b)); break;
            case 37:
                if (!rt)
                    SET(rd, a, ua, na);
                else if (!rs)
                    SET(rd, b, ub, nb);
                else
                    SET(rd, a | b, (ua & ub) | (ua & ~b) | (ub & ~a), mk(N_OR, na, nb, a, b, a | b));
                break;
            case 38: SET(rd, a ^ b, ua | ub, mk(N_XOR, na, nb, a, b, a ^ b)); break;
            case 39: SET(rd, ~(a | b), (ua & ub) | (ua & ~b) | (ub & ~a), mk(N_NOR, na, nb, a, b, ~(a | b))); break;
            case 42: CMP(R_LT, na, nb, a, b, (s32)a < (s32)b); SET(rd, (s32)a < (s32)b, ua | ub ? 1 : 0, mk(N_SLT, na, nb, a, b, (s32)a < (s32)b)); break;
            case 43: CMP(R_LTU, na, nb, a, b, a < b); SET(rd, a < b, ua | ub ? 1 : 0, mk(N_SLTU, na, nb, a, b, a < b)); break;
            default:
                s->badpc = cur;
                snprintf(s->why, sizeof(s->why), "unknown instruction");
                return ST_INVALID;
            }
            break;
        case 1:
            rel = rt & 1 ? R_GE : R_LT;
            if (rt & 16)
                return ST_INVALID;
            br = rel_holds(rel, a, 0);
            ub = 0;
            /* only the sign counts */
            if (!(ua & 0x80000000u))
                ua = 0;
            break;
        case 2: next = (cur & 0xF0000000) | (w & 0x3FFFFFF) << 2; break;
        case 3:
            tgt = (cur & 0xF0000000) | (w & 0x3FFFFFF) << 2;
            br = 2;
            break;
        case 4: rel = R_EQ, bb = b, nbb = nb, ubb = ub, br = a == b; break;
        case 5: rel = R_NE, bb = b, nbb = nb, ubb = ub, br = a != b; break;
        case 6: rel = R_LT, bb = 1, br = (s32)a < 1; break;
        case 7: rel = R_GE, bb = 1, br = (s32)a >= 1; break;
        case 8: case 9:
            if (s->gpabs && s->gpabs[i])
                SET(rt, s->gpabs[i], 0, 0);
            else if (!rs)
                SET(rt, (u32)imm, 0, 0);
            else
                SET(rt, a + imm, uadd(ua), imm ? mk(N_ADD, na, 0, a, (u32)imm, a + imm) : na);
            break;
        case 10: CMP(R_LT, na, 0, a, (u32)imm, (s32)a < imm); SET(rt, (s32)a < imm, ua ? 1 : 0, mk(N_SLT, na, 0, a, (u32)imm, (s32)a < imm)); break;
        case 11: CMP(R_LTU, na, 0, a, (u32)imm, a < (u32)imm); SET(rt, a < (u32)imm, ua ? 1 : 0, mk(N_SLTU, na, 0, a, (u32)imm, a < (u32)imm)); break;
        case 12: SET(rt, a & (w & 0xFFFF), ua & w & 0xFFFF, mk(N_AND, na, 0, a, w & 0xFFFF, a & (w & 0xFFFF))); break;
        case 13: SET(rt, a | (w & 0xFFFF), ua & ~(w & 0xFFFF), mk(N_OR, na, 0, a, w & 0xFFFF, a | (w & 0xFFFF))); break;
        case 14: SET(rt, a ^ (w & 0xFFFF), ua, mk(N_XOR, na, 0, a, w & 0xFFFF, a ^ (w & 0xFFFF))); break;
        case 15: SET(rt, w << 16, 0, 0); break;
        case 16: /* cop0: the status register */
            if (rs == 0)
                SET(rt, 0x40000401, 0, 0);
            break;
        case 18:
            if (rs & 16)
                gte_run(s, w, cur);
            else if (rs == 0) {
                u32 u, n, v = gte_get(s, rd, &u, &n);
                SET(rt, v, u, n);
            } else if (rs == 2)
                SET(rt, s->gc[rd], s->gcu[rd], 0);
            else if (rs == 4)
                gte_set(s, rd, b, ub, nb);
            else if (rs == 6)
                s->gc[rd] = b, s->gcu[rd] = ub;
            break;
        case 32: case 33: case 35: case 36: case 37: case 50: {
            int len = op == 32 || op == 36 ? 1 : op == 33 || op == 37 ? 2 : 4;
            u32 ad = a + imm, v, u, n;
            if (s->gpabs && s->gpabs[i])
                ad = s->gpabs[i], na = 0;
            st = check_addr(s, ad, ua, na, len, cur);
            if (st == ST_DONE && rs != 29 && !s->draft && ad - V[29] < 4096 && g_spill[(ad - V[29]) / 4])
                st = bad_address(s, ad, na, cur);
            if (st != ST_DONE)
                return st;
            if (imm && na)
                na = is_const(ad) ? mk(N_ADD, na, 0, a, (u32)imm, ad) : na;
            mem_load(s, ad, len, op == 32 || op == 33, na, cur, &v, &u, &n);
            if (op == 50)
                gte_set(s, rt, v, u, n);
            else
                SET(rt, v, u, n);
            break;
        }
        case 34: case 38: { /* lwl, lwr */
            u32 ad = a + imm, v, u, n, o = ad & 3;
            st = check_addr(s, ad & ~3u, ua, na, 4, cur);
            if (st != ST_DONE)
                return st;
            mem_load(s, ad & ~3u, 4, 0, 0, cur, &v, &u, &n);
            if (op == 34) {
                u32 k = 24 - o * 8, m = FULL << k;
                SET(rt, (b & ~m) | v << k, (ub & ~m) | u << k, 0);
            } else {
                u32 k = o * 8, m = FULL >> k;
                SET(rt, (b & ~m) | v >> k, (ub & ~m) | u >> k, 0);
            }
            break;
        }
        case 40: case 41: case 43: case 58: {
            int len = op == 40 ? 1 : op == 41 ? 2 : 4;
            u32 ad = a + imm;
            if (s->gpabs && s->gpabs[i])
                ad = s->gpabs[i], na = 0;
            st = check_addr(s, ad, ua, na, len, cur);
            if (st == ST_DONE && rs != 29 && !s->draft && ad - V[29] < 4096 && g_spill[(ad - V[29]) / 4])
                st = bad_address(s, ad, na, cur);
            if (st != ST_DONE)
                return st;
            if (is_text(ad)) {
                st = bad_address(s, ad, na, cur);
                return st == ST_RESTART ? st : ST_INVALID;
            }
            if (op == 58)
                b = gte_get(s, rt, &ub, &nb);
            mem_store(s, ad, len, b, ub, nb, cur);
            break;
        }
        case 42: case 46: { /* swl, swr */
            u32 ad = a + imm, o = ad & 3;
            st = check_addr(s, ad & ~3u, ua, na, 4, cur);
            if (st != ST_DONE)
                return st;
            for (u32 k = op == 42 ? 0 : o; k <= (op == 42 ? o : 3); k++) {
                u32 sh = op == 42 ? (3 - o + k) * 8 : (k - o) * 8;
                mem_store(s, (ad & ~3u) + k, 1, b >> sh & 0xFF, ub >> sh & 0xFF, 0, cur);
            }
            break;
        }
        default:
            s->badpc = cur;
            snprintf(s->why, sizeof(s->why), "unknown instruction");
            return ST_INVALID;
        }
        if (br == 2) { /* a call: the delay slot first */
            u32 dw = s->code[i + 1];
            if (dw) {
                u32 one[2] = {dw, 0x0000000D};
                const u32 *cs = s->code, *cg = s->gpabs;
                u32 cb = s->base, ga[2] = {cg ? cg[i + 1] : 0, 0};
                int cn = s->n;
                uint8_t *cc = s->cov, *ce = s->edge, tmp[2], tme[2];
                s->code = one, s->gpabs = ga, s->base = cur + 4, s->n = 2, s->cov = tmp, s->edge = tme;
                st = run_side(s, maxstep, trace);
                s->code = cs, s->gpabs = cg, s->base = cb, s->n = cn, s->cov = cc, s->edge = ce;
                if (st != ST_TRAP)
                    return st;
                s->why[0] = 0;
            }
            s->cov[i + 1] = 1;
            if (trace)
                printf("  %s   -> %s( %X, %X, %X, %X )\n", s->draft ? "D" : "R", fname(tgt) ? fname(tgt) : "?", V[4], V[5],
                       V[6], V[7]);
            st = do_call(s, tgt, cur);
            if (st != ST_DONE)
                return st;
            pc = cur + 8;
            npc = pc + 4;
            continue;
        }
        if (br >= 0) {
            if (ua | ubb) {
                /* a comparison whose defined bits already differ is decided */
                if (!((rel == R_EQ || rel == R_NE) && ((a ^ bb) & ~(ua | ubb)))) {
                    s->badpc = cur;
                    snprintf(s->why, sizeof(s->why), "branch on an undefined value");
                    return ST_UNDEF;
                }
            }
            if (!(op == 4 && !rs && !rt)) {
                s->edge[i] |= 1 << br;
                if ((na || nbb) && s->nbr < MAXBR)
                    s->br[s->nbr++] = (br_t){cur, na, nbb, a, bb, rel, br};
            } else
                s->edge[i] |= 2;
            if (br)
                next = cur + 4 + (imm << 2);
        }
        npc = next;
    }
}

/* ================================ comparing ================================ */

typedef struct {
    int kind;
    u32 rpc, dpc;
    int count, run, soft, strict;
    char text[600];
} diff_t;
#define MAXDIFF 24

typedef struct {
    int status;             /* 0 equal, 1 differs, 2 not tested */
    int runs, tried, soft;
    int ninsn, cinsn, nedge, cedge, trapedge;
    int dninsn, dcinsn;
    char uwhy[160];         /* the first place where retail itself uses an undefined value */
    int invalid, undef, timeout, trapped, endless;
    int mut, caught, maybe;
    u32 calls;
    char note[200];
    char text[24000];
    int tlen;
} result_t;

static diff_t g_diff[MAXDIFF];
static int g_ndiff;

static void out(result_t *r, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int k = vsnprintf(r->text + r->tlen, sizeof(r->text) - r->tlen, fmt, ap);
    va_end(ap);
    if (k > 0)
        r->tlen += k;
    if (r->tlen >= (int)sizeof(r->text))
        r->tlen = sizeof(r->text) - 1;
}

static void desc_addr(char *b, size_t n, u32 a, int depth);

static void desc_key(char *b, size_t n, u64 k, int depth)
{
    char t[100];
    switch (KKIND(k)) {
    case K_MEM: desc_addr(t, sizeof(t), (u32)k, depth + 1); snprintf(b, n, "[%s]", t); break;
    case K_UNSET: snprintf(b, n, "what is not set"); break;
    case K_ARG: snprintf(b, n, "arg%d", (int)(k & 7)); break;
    case K_SARG: snprintf(b, n, "arg%d", (int)(k & 0xFFFF) / 4); break;
    case K_RET: snprintf(b, n, "call#%d()", (int)(k & 0xFFFFFFFF)); break;
    case K_FILL: snprintf(b, n, "out(call#%d,arg%d)+0x%X", (int)(k >> 24 & 0xFFFFFFFF), (int)(k >> 20 & 15), (int)(k & 0xFFFFF)); break;
    case K_HAVOC: desc_addr(t, sizeof(t), (u32)k, depth + 1); snprintf(b, n, "[%s] after call#%d", t, (int)(k >> 32 & 0xFFFFFF)); break;
    case K_GTE: snprintf(b, n, "gte $%d", (int)(k & 31)); break;
    default: snprintf(b, n, "hw 0x%08X", (u32)k);
    }
}

static void desc_addr(char *b, size_t n, u32 a, int depth)
{
    if (in_slot(a) && depth < 5) {
        int i = (a - SLOT_LO) / SLOT_SZ;
        s32 off = (s32)((a - SLOT_LO) % SLOT_SZ) - (s32)SLOT_AT;
        char t[100] = "?";
        if (i < l_nslot)
            desc_key(t, sizeof(t), l_slotkey[i], depth + 1);
        snprintf(b, n, "%s%s0x%X", t, off < 0 ? "-" : "+", off < 0 ? -off : off);
        return;
    }
    if (in_stack(a)) {
        snprintf(b, n, "frame-0x%X", STK_TOP - a);
        return;
    }
    if (a >= DSECT && a < DSECT_HI) {
        snprintf(b, n, "our literal+0x%X", a & 0xFFFFF);
        return;
    }
    const char *best = NULL;
    u32 ba = 0;
    for (int i = 0; i < g_nvis; i++) {
        int lo = 0, hi = g_vis[i]->nsyms;
        while (lo < hi) {
            int m = (lo + hi) / 2;
            if (g_vis[i]->syms[m].a <= a)
                lo = m + 1;
            else
                hi = m;
        }
        if (lo && g_vis[i]->syms[lo - 1].a >= ba)
            ba = g_vis[i]->syms[lo - 1].a, best = g_vis[i]->syms[lo - 1].n;
    }
    if (best && a - ba < 0x20000)
        snprintf(b, n, a == ba ? "%s" : "%s+0x%X", best, a - ba);
    else
        snprintf(b, n, "0x%08X", a);
}

static int const_byte(side_t *s, u32 a, uint8_t *v)
{
    if (a >= DSECT && a < DSECT_HI) {
        int k = (a - DSECT) >> 20;
        u32 o = a & 0xFFFFF;
        if (!s->d || !s->d->sec[k] || o >= s->d->seclen[k])
            return 0;
        *v = s->d->sec[k][o];
        return 1;
    }
    const uint8_t *p = img_at(a, NULL);
    if (!p)
        return 0;
    *v = *p;
    return 1;
}

/* Same value? A pointer into the frame equals any pointer into the other's frame (its bytes are compared
   where they matter), a pointer to a literal one to the same bytes. */
static int same(u32 rv, u32 ru, u32 dv, u32 du, u32 mask)
{
    u32 m = mask & ~ru;
    if (du & m)
        return 0;
    if (!((rv ^ dv) & m))
        return 1;
    if (mask == FULL && !ru && !du) {
        if (in_stack(rv) && in_stack(dv))
            return 1;
        if (rv - R.base < (u32)R.n * 4 && dv - D.base < (u32)D.n * 4) /* a leftover of a switch's jump */
            return 1;
        if ((dv >= DSECT && dv < DSECT_HI) || (is_const(rv) && is_const(dv))) {
            for (int i = 0; i < 64; i++) {
                uint8_t x, y;
                int hx = const_byte(&R, rv + i, &x), hy = const_byte(&D, dv + i, &y);
                if (!hx || !hy)
                    return i >= 4;
                if (x != y)
                    return 0;
                if (!x && i)
                    return 1;
                if (!x && !i)
                    return 1;
            }
            return 1;
        }
    }
    return 0;
}

static int g_run;           /* number of the run being compared */
static int g_strict;

static void add_diff(int kind, int soft, u32 rpc, u32 dpc, const char *fmt, ...)
{
    soft |= g_fill;
    for (int i = 0; i < g_ndiff; i++)
        if (g_diff[i].kind == kind && g_diff[i].rpc == rpc && g_diff[i].dpc == dpc) {
            g_diff[i].count++;
            g_diff[i].soft &= soft;
            return;
        }
    if (g_ndiff == MAXDIFF)
        return;
    diff_t *d = &g_diff[g_ndiff++];
    memset(d, 0, sizeof(*d));
    d->kind = kind;
    d->rpc = rpc;
    d->dpc = dpc;
    d->count = 1;
    d->run = g_run;
    d->soft = soft;
    d->strict = g_strict;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(d->text, sizeof(d->text), fmt, ap);
    va_end(ap);
}

enum { DK_SEQ = 1, DK_ARG, DK_BYTES, DK_MEMCALL, DK_MEMEND, DK_RET, DK_GTE, DK_HW, DK_UNDEF, DK_BAD, DK_TIME, DK_MAYBE };

typedef struct {
    u32 rv, ru, rm, dv, du, dm, rpc, dpc;
    int bad;
} mc_t;
static mc_t *g_mc;
static int g_nmc, g_capmc, g_nbad;
static kvmap_t g_mcidx;

static mc_t *mc_get(u32 a)
{
    kv_t *k = kv_get(&g_mcidx, a, 1);
    if (!k->a) {
        if (g_nmc == g_capmc)
            g_mc = xrealloc(g_mc, (g_capmc = g_capmc ? g_capmc * 2 : 1024) * sizeof(mc_t));
        k->a = ++g_nmc;
        mc_t *m = &g_mc[g_nmc - 1];
        memset(m, 0, sizeof(*m));
        kv_t *iv = kv_get(&g_val, KEY(K_MEM, a), 0);
        int c = 0;
        const uint8_t *b = img_at(a, &c);
        m->rv = m->dv = iv ? iv->a : b && c ? rd32(b) : 0x5A5A5A5Au; /* never read by either: any value */
        k->b = a;
    }
    return &g_mc[k->a - 1];
}

static void mc_apply(const slog_t *l, int draft)
{
    mc_t *m = mc_get(l->addr);
    if (draft)
        m->dv = (m->dv & ~l->mask) | l->val, m->du = (m->du & ~l->mask) | l->undef, m->dm |= l->mask, m->dpc = l->pc;
    else
        m->rv = (m->rv & ~l->mask) | l->val, m->ru = (m->ru & ~l->mask) | l->undef, m->rm |= l->mask, m->rpc = l->pc;
    int bad = !same(m->rv, m->ru, m->dv, m->du, m->rm | m->dm);
    g_nbad += bad - m->bad;
    m->bad = bad;
}

static const char *stname(u32 pc, u32 base)
{
    static char b[4][32];
    static int k;
    char *p = b[k++ & 3];
    if (pc)
        snprintf(p, 32, "+0x%X", pc - base);
    else
        snprintf(p, 32, "never");
    return p;
}

static void bad_mem(int kind, int soft, const char *when, u32 only)
{
    for (u32 i = 0; i < g_mcidx.cap; i++) {
        kv_t *k = &g_mcidx.t[i];
        if (k->gen != g_mcidx.gen || !k->a)
            continue;
        mc_t *m = &g_mc[k->a - 1];
        if (!m->bad || (only && (u32)k->key != only))
            continue;
        char ad[200];
        u32 x = (m->rv ^ m->dv) & ~m->ru & (m->rm | m->dm);
        int o = x ? __builtin_ctz(x) / 8 : 0;
        desc_addr(ad, sizeof(ad), (u32)k->key + o, 0);
        add_diff(kind, soft, m->rpc, m->dpc, "%s: %s is 0x%X (stored at %s), ours 0x%X (stored at %s)%s", when, ad,
                 m->rv >> o * 8, stname(m->rpc, R.base), m->dv >> o * 8, stname(m->dpc, D.base),
                 m->du & ~m->ru & (m->rm | m->dm) ? ", undefined" : "");
        if (g_ndiff == MAXDIFF)
            return;
    }
}

/* The BIOS functions, whose stubs say nothing: how many arguments they take, and which are text or data
   they read (a bit per argument). */
static const struct { const char *name; int n, rd; } bios_fn[] = {
    {"strcat", 2, 3}, {"strncat", 3, 3}, {"strcmp", 2, 3}, {"strncmp", 3, 3}, {"strcpy", 2, 2}, {"strncpy", 3, 2},
    {"strlen", 1, 1}, {"strchr", 2, 1}, {"strrchr", 2, 1}, {"index", 2, 1}, {"rindex", 2, 1}, {"memcpy", 3, 0},
    {"memset", 3, 0}, {"memmove", 3, 0}, {"memcmp", 3, 0}, {"bcopy", 3, 0}, {"bzero", 2, 0}, {"bcmp", 3, 0},
    {"open", 2, 1}, {"lseek", 3, 0}, {"read", 3, 0}, {"write", 3, 0}, {"close", 1, 0}, {"ioctl", 3, 0},
    {"firstfile", 2, 1}, {"nextfile", 1, 0}, {"rename", 2, 3}, {"delete", 1, 1}, {"erase", 1, 1}, {"format", 1, 1},
    {"longjmp", 2, 0}, {"setjmp", 1, 0}, {"rand", 0, 0}, {"srand", 1, 0}, {"Load", 2, 1}, {"Exec", 3, 0},
    {"LoadExec", 3, 1}, {"_96_init", 0, 0}, {"_96_remove", 0, 0}, {"FlushCache", 0, 0}, {"OpenEvent", 4, 0},
    {"CloseEvent", 1, 0}, {"WaitEvent", 1, 0}, {"TestEvent", 1, 0}, {"EnableEvent", 1, 0}, {"DisableEvent", 1, 0},
    {"DeliverEvent", 2, 0}, {"UnDeliverEvent", 2, 0}, {"EnterCriticalSection", 0, 0}, {"ExitCriticalSection", 0, 0},
    {"ResetEntryInt", 0, 0}, {"HookEntryInt", 1, 0}, {"SetConf", 3, 0}, {"GetConf", 3, 0}, {"SetMem", 1, 0},
    {"InitCARD", 1, 0}, {"StartCARD", 0, 0}, {"StopCARD", 0, 0}, {"_bu_init", 0, 0}, {"_card_info", 1, 0},
    {"_card_load", 1, 0}, {"_card_clear", 1, 0}, {"_card_write", 3, 0}, {"_card_read", 3, 0}, {"_card_chan", 0, 0},
    {"_card_status", 1, 0}, {"_card_wait", 1, 0}, {"_new_card", 0, 0}, {"ChangeClearPAD", 1, 0}, {"SystemError", 2, 0},
    {"PAD_init", 2, 0}, {"PAD_dr", 0, 0}, {"InitPAD", 4, 0}, {"StartPAD", 0, 0}, {"StopPAD", 0, 0},
    {"ChangeClearRCnt", 2, 0}, {"toupper", 1, 0}, {"tolower", 1, 0}, {"puts", 1, 1}, {"Krom2RawAdd", 1, 0},
};
static int bios_args(u32 a, int *rd)
{
    const char *n = fname(a);
    for (unsigned i = 0; n && i < sizeof(bios_fn) / sizeof(*bios_fn); i++)
        if (!strcmp(bios_fn[i].name, n)) {
            *rd = bios_fn[i].rd;
            return bios_fn[i].n;
        }
    return -1;
}

/* The arguments of a call of unknown arity: how many a format string asks for, else -1. */
static int format_args(const ev_t *e, int *first)
{
    for (int i = 0; i < 8; i++) {
        uint8_t c;
        int n = 0, k = 0;
        if (e->u[i] || !const_byte(&R, e->v[i], &c))
            continue;
        for (; k < 200 && const_byte(&R, e->v[i] + k, &c) && c; k++) {
            if (c >= 0x80 || (c < 0x20 && c != '\n' && c != '\t'))
                break;
            uint8_t d = 0;
            const_byte(&R, e->v[i] + k + 1, &d);
            if (c == '%' && d == '%')
                k++;
            else if (c == '%')
                n++;
        }
        if (k && !c) {
            *first = i + 1;
            return n;
        }
    }
    return -1;
}

static int cmp_bytes(const ev_t *re, const ev_t *de, int i, s32 off, int n)
{
    /* the bytes a callee reads through argument i, both in the frames */
    if (re->snap[i] < 0 || de->snap[i] < 0 || off < 0)
        return -1;
    const uint8_t *r = R.snaps + (size_t)re->snap[i] * SNAP * 2, *d = D.snaps + (size_t)de->snap[i] * SNAP * 2;
    for (int k = off; k < off + n && k < SNAP; k++) {
        uint8_t ru = r[SNAP + k], du = d[SNAP + k];
        if ((du & ~ru) || ((r[k] ^ d[k]) & ~ru)) {
            /* a frame pointer inside: the word may be one */
            int w = k & ~3;
            u32 rv = rd32(r + w), dv = rd32(d + w);
            if (!rd32(r + SNAP + w) && !rd32(d + SNAP + w) && same(rv, 0, dv, 0, FULL))
                continue;
            return k;
        }
    }
    return -1;
}

/* Compare the two finished runs; the number of differences found. */
static int compare(func_t *f, u32 retmask, int endless)
{
    int before = g_ndiff, first = 1;
    kv_clear(&g_mcidx);
    g_nmc = g_nbad = 0;
    int lr = 0, ld = 0, n = R.nev < D.nev ? R.nev : D.nev;
    for (int i = 0; i < n; i++) {
        ev_t *re = &R.ev[i], *de = &D.ev[i];
        for (; lr < re->nlog; lr++)
            mc_apply(&R.log[lr], 0);
        for (; ld < de->nlog; ld++)
            mc_apply(&D.log[ld], 1);
        char rn[120], dn[120];
        if (re->type == EV_CALL)
            desc_addr(rn, sizeof(rn), re->what, 0);
        else
            snprintf(rn, sizeof(rn), re->type == EV_GTE ? "GTE command 0x%07X" : "write to 0x%08X", re->what);
        if (de->type == EV_CALL)
            desc_addr(dn, sizeof(dn), de->what, 0);
        else
            snprintf(dn, sizeof(dn), de->type == EV_GTE ? "GTE command 0x%07X" : "write to 0x%08X", de->what);
        if (re->type != de->type || re->what != de->what) {
            add_diff(DK_SEQ, 0, re->pc, de->pc, "step %d: retail %s at %s, ours %s at %s", i, rn, stname(re->pc, R.base),
                     dn, stname(de->pc, D.base));
            return g_ndiff - before + 1;
        }
        if (re->type == EV_HW) {
            if (!same(re->v[0], re->u[0], de->v[0], de->u[0], FULL))
                add_diff(DK_HW, 0, re->pc, de->pc, "step %d: %s: 0x%X, ours 0x%X", i, rn, re->v[0], de->v[0]), first = 0;
            continue;
        }
        if (re->type == EV_GTE) {
            if (re->v[0] != de->v[0] || (de->u[0] & ~re->u[0])) {
                int k = 1;
                while (k < 15 && re->v[k] == de->v[k])
                    k++;
                add_diff(DK_GTE, 0, re->pc, de->pc, "step %d: %s at %s: its input %d is 0x%X, ours 0x%X", i, rn,
                         stname(re->pc, R.base), k - 1, re->v[k], de->v[k]);
                return g_ndiff - before + 1;
            }
            continue;
        }
        sum_t *sm = summary(re->what, 0);
        int known = sm && !sm->unknown, va = -1, vf = 0, brd = 0, bios = known ? -1 : bios_args(re->what, &brd);
        if (bios < 0 && (!known || sm->variadic))
            va = format_args(re, &vf);
        for (int a = 0; a < 16; a++) {
            u32 dm = known ? sm->demand[a] : 0;
            int maybe = 0;
            if (bios >= 0)
                dm = a < bios ? FULL : 0;
            else if (va >= 0 && a >= vf && a < vf + va)
                dm = FULL;
            else if (va >= 0 && a < vf)
                dm = FULL;
            else if (!known || sm->variadic) {
                /* unknown arity: compare what both sides have set since the last call */
                if (re->u[a] || g_fill)
                    continue;
                if (a >= 4 && a > 4 && re->u[a - 1])
                    break; /* past the last stack argument there can be */
                if (!dm)
                    maybe = va < 0, dm = maybe ? FULL : 0;
            }
            if (!dm)
                continue;
            if (!same(re->v[a], re->u[a], de->v[a], de->u[a], dm)) {
                char x[160], y[160];
                snprintf(x, sizeof(x), "0x%X", re->v[a]);
                snprintf(y, sizeof(y), "0x%X", de->v[a]);
                if (valid(re->v[a]))
                    desc_addr(x, sizeof(x), re->v[a], 0);
                if (valid(de->v[a]))
                    desc_addr(y, sizeof(y), de->v[a], 0);
                add_diff(maybe ? DK_MAYBE + a : DK_ARG * 100 + a, maybe, re->pc, de->pc,
                         "step %d: %s at %s: argument %d is %s, ours %s%s%s", i, rn, stname(re->pc, R.base), a, x, y,
                         de->u[a] & dm & ~re->u[a] ? ", undefined" : "",
                         maybe ? " (the callee is unknown; it may not take it)" : "");
                if (!maybe)
                    first = 0;
                continue;
            }
            if (re->snap[a] >= 0 && de->snap[a] >= 0) {
                int bad = -1, soft = 0;
                if (known)
                    for (int k = 0; k < sm->nrd[a] && bad < 0; k++)
                        bad = cmp_bytes(re, de, a, sm->rd[a][k].off, sm->rd[a][k].n);
                if (bios >= 0 && !(brd >> a & 1))
                    ;
                else if (bad < 0 && (!known || sm->rdunk[a])) {
                    /* unknown extent: as far as both are filled in */
                    const uint8_t *r = R.snaps + (size_t)re->snap[a] * SNAP * 2 + SNAP;
                    const uint8_t *d = D.snaps + (size_t)de->snap[a] * SNAP * 2 + SNAP;
                    int k = 0;
                    while (k < 64 && !r[k] && !d[k])
                        k++;
                    if (d[0] && !r[0])
                        bad = 0;
                    else
                        bad = cmp_bytes(re, de, a, 0, k);
                    soft = bad >= 4;
                }
                if (bad >= 0) {
                    const uint8_t *r = R.snaps + (size_t)re->snap[a] * SNAP * 2;
                    const uint8_t *d = D.snaps + (size_t)de->snap[a] * SNAP * 2;
                    add_diff(DK_BYTES * 100 + a, soft, re->pc, de->pc,
                             "step %d: %s at %s: argument %d points at a local whose byte 0x%X is 0x%02X, ours 0x%02X%s%s", i,
                             rn, stname(re->pc, R.base), a, bad, r[bad], d[bad], d[SNAP + bad] & ~r[SNAP + bad] ? ", undefined" : "",
                             soft ? " (how far the callee reads is unknown)" : "");
                    if (!soft)
                        first = 0;
                }
            }
        }
        if (g_nbad && first) {
            char when[200];
            snprintf(when, sizeof(when), "step %d: when %s is called at %s", i, rn, stname(re->pc, R.base));
            if (bios >= 0)
                ; /* the BIOS does not look at the game's memory; what the arguments point at is checked at the end */
            else if (!known || sm->runk || sm->variadic)
                bad_mem(DK_MEMCALL, 1, when, 0);
            else {
                for (int k = 0; k < sm->nabsr; k++) {
                    kv_t *q = kv_get(&g_mcidx, (u32)sm->absr[k].off & ~3u, 0);
                    if (q && q->a && g_mc[q->a - 1].bad)
                        bad_mem(DK_MEMCALL, 0, when, (u32)q->key);
                }
                for (int a = 0; a < 16; a++) {
                    if (re->u[a] || in_stack(re->v[a]) || !valid(re->v[a]))
                        continue;
                    for (int k = 0; k < sm->nrd[a]; k++) {
                        kv_t *q = kv_get(&g_mcidx, (re->v[a] + sm->rd[a][k].off) & ~3u, 0);
                        if (q && q->a && g_mc[q->a - 1].bad)
                            bad_mem(DK_MEMCALL, 0, when, (u32)q->key);
                    }
                    if (sm->rdunk[a])
                        bad_mem(DK_MEMCALL, 1, when, 0);
                }
            }
        }
    }
    if (endless)
        return g_ndiff - before;
    if (R.nev != D.nev) {
        int ours = D.nev > R.nev;
        ev_t *e = ours ? &D.ev[n] : &R.ev[n];
        char nm[120];
        if (e->type == EV_CALL)
            desc_addr(nm, sizeof(nm), e->what, 0);
        else
            snprintf(nm, sizeof(nm), e->type == EV_GTE ? "GTE command 0x%07X" : "write to 0x%08X", e->what);
        add_diff(DK_SEQ, 0, ours ? 0 : e->pc, ours ? e->pc : 0, "step %d: %s %s at %s, %s is done", n, ours ? "ours" : "retail",
                 nm, stname(e->pc, ours ? D.base : R.base), ours ? "retail" : "ours");
        return g_ndiff - before + 1;
    }
    for (; lr < R.nlog; lr++)
        mc_apply(&R.log[lr], 0);
    for (; ld < D.nlog; ld++)
        mc_apply(&D.log[ld], 1);
    if (g_nbad)
        bad_mem(DK_MEMEND, 0, "at the end", 0);
    if (retmask && !same(R.v[2], R.u[2], D.v[2], D.u[2], retmask)) {
        add_diff(DK_RET, 0, 0, 0, "returns 0x%X, ours 0x%X%s", R.v[2], D.v[2], D.u[2] & retmask & ~R.u[2] ? ", undefined" : "");
    }
    return g_ndiff - before;
}

/* ================================ one function ================================ */

#define MAXQ 4096
static input_t *g_q;
static int g_nq;
static kvmap_t g_att;       /* edge -> attempts */


static void explore(side_t *s, const u32 *code)
{
    /* each branch of the run whose other side is open: a new input */
    static kvmap_t seen;
    kv_clear(&seen);
    int order = rnd() & 1;
    for (int k = 0; k < s->nbr; k++) {
        const br_t *b = &s->br[order ? s->nbr - 1 - k : k];
        int i = (b->pc - s->base) / 4;
        kv_t *sk = kv_get(&seen, b->pc, 1);
        if (sk->a >= 3)
            continue;
        if (b->rel == 0xFF) { /* the entries around the one taken */
            for (int dir = -1; dir <= 1; dir += 2)
                for (int j = dir < 0 ? 0 : 1; j < 300; j++) {
                    u32 ea = b->va + dir * j * 4;
                    uint8_t c[4];
                    int ok = 1;
                    for (int q = 0; q < 4; q++)
                        ok &= const_byte(s, ea + q, &c[q]);
                    u32 t = ok ? rd32(c) : 0;
                    if (!ok || t < s->base || t >= s->base + (u32)s->n * 4 || (t & 3))
                        break;
                    if (s->cov[(t - s->base) / 4] || g_nq >= MAXQ)
                        continue;
                    kv_t *at = kv_get(&g_att, KEY(9 + s->draft, (u64)t << 20 ^ b->pc), 1);
                    if (at->a >= 60)
                        continue;
                    at->a++;
                    input_t in = *g_in;
                    if (invert(&in, b->na, b->va, ea, 0))
                        g_q[g_nq++] = in;
                }
            sk->a++;
            continue;
        }
        if ((s->edge[i] >> !b->taken & 1) || g_nq >= MAXQ)
            continue;
        kv_t *at = kv_get(&g_att, KEY(9 + s->draft, b->pc), 1);
        if (at->a >= 400)
            continue;
        sk->a++;
        at->a++;
        static const uint8_t neg[] = {R_NE, R_EQ, R_GE, R_LT, R_GEU, R_LTU};
        input_t in = *g_in;
        if (solve(&in, b->taken ? neg[b->rel] : b->rel, b->na, b->va, b->nb, b->vb)) {
            g_q[g_nq++] = in;
            if (rnd() & 1 && g_nq < MAXQ) { /* the same condition in another state */
                in.seed = rnd();
                g_q[g_nq++] = in;
            }
        }
    }
}

/* How often a run passes each side of a branch: more than ever before counts as something new, so that a loop
   that has to go round five times is reached one round at a time. */
static int deeper(side_t *s)
{
    static kvmap_t cnt;
    int found = 0;
    kv_clear(&cnt);
    for (int k = 0; k < s->nbr; k++) {
        const br_t *b = &s->br[k];
        if (b->rel == 0xFF)
            continue;
        u64 key = (u64)b->pc << 1 | b->taken;
        kv_t *c = kv_get(&cnt, key, 1);
        if (++c->a > 40)
            continue;
        kv_t *m = kv_get(&g_att, KEY(11 + s->draft, key), 1);
        if (c->a > m->a)
            m->a = c->a, found = 1;
    }
    return found;
}

/* One condition of the run, any, turned around. */
static int flip(side_t *s, input_t *in)
{
    static const uint8_t neg[] = {R_NE, R_EQ, R_GE, R_LT, R_GEU, R_LTU};
    for (int k = 0; k < 4 && s->nbr; k++) {
        const br_t *b = &s->br[rnd() % 3 ? (u32)s->nbr - 1 - rnd() % (s->nbr < 6 ? s->nbr : 6) : rnd() % s->nbr];
        if (b->rel == 0xFF)
            continue;
        *in = *g_in;
        if (solve(in, b->taken ? neg[b->rel] : b->rel, b->na, b->va, b->nb, b->vb))
            return 1;
    }
    return 0;
}

static int covered(const side_t *s)
{
    int n = 0;
    for (int i = 0; i < s->n; i++)
        n += s->cov[i] + (s->edge[i] & 1) + (s->edge[i] >> 1 & 1);
    return n;
}

static void learn_reset(void)
{
    kv_clear(&l_ptr);
    kv_clear(&l_small);
    kv_clear(&l_hint);
    kv_clear(&l_touch);
    kv_clear(&l_ptrpc);
    kv_clear(&l_smallpc);
    kv_clear(&g_att);
    l_nslot = l_ntouched = l_usable = 0;
    g_nq = 0;
    g_ndiff = 0;
}

static void make_pool(const u32 *w, int n)
{
    static const u32 base[] = {0, 1, 2, 3, 4, 5, 7, 8, 16, 0x7FFF, 0x8000, 0xFFFF, 0x1000, 0xFFF, 100};
    g_npool = 0;
    for (unsigned i = 0; i < sizeof(base) / sizeof(*base); i++)
        g_pool[g_npool++] = base[i];
    for (int i = 0; i < n && g_npool < 500; i++) {
        u32 op = w[i] >> 26, rs = w[i] >> 21 & 31;
        if (((op == 9 || op == 13) && rs == 0) || op == 10 || op == 11 || op == 12) {
            u32 v = op == 12 || op == 13 ? w[i] & 0xFFFF : (u32)(s32)(int16_t)w[i];
            int have = 0;
            for (int k = 0; k < g_npool; k++)
                have |= g_pool[k] == v;
            if (!have)
                g_pool[g_npool++] = v;
        }
    }
}

/* Set up and run one side from input in; both sides see the same made-up values. */
static int one_side(side_t *s, int maxstep)
{
    side_reset(s);
    return run_side(s, maxstep, opt_trace == g_run);
}

/* Instruction i belongs to the assembler's checks after a division (a zero divisor, 0x80000000 / -1), not to the
   source: what never runs there is no gap. */
static int div_check(const uint8_t *b, int n, int i)
{
#define W(k) ((k) >= 0 && (k) < n ? rd32(b + (k) * 4) : 0)
    if ((W(i) & 0xFC00003F) == 0xD)
        return 1;
    for (int k = i - 3; k <= i; k++) /* li at,-1; bne r,at; lui at,0x8000; bne r,at; nop; break 6 */
        if (W(k) >> 16 == 0x2401 && (W(k) & 0xFFFF) == 0xFFFF && W(k + 2) == 0x3C018000 && k != i)
            return k == i - 1 || k == i - 3;
    return 0;
#undef W
}

/* Test function f (retail) against d; retmask: the bits of $v0 that count. Stops after maxruns finished
   runs, or early when stop is set and a difference is found. */
static void test_func(mod_t *m, func_t *f, draft_t *d, u32 retmask, int maxruns, int stop, result_t *res)
{
    const uint8_t *rb = img_at(f->raddr, NULL);
    int n = f->rsize / 4;
    u32 *rw = xcalloc(n + 2, 4);
    for (int i = 0; i < n; i++)
        rw[i] = rd32(rb + i * 4);
    R.draft = 0, D.draft = 1;
    R.code = rw, D.code = d->w;
    R.gpabs = NULL, D.gpabs = d->gpabs;
    R.base = f->raddr, D.base = DTEXT;
    R.n = n, D.n = d->n;
    R.gp = D.gp = m->gp;
    R.d = D.d = d;
    g_draft = d;
    for (int k = 0; k < 2; k++) {
        side_t *s = k ? &D : &R;
        free(s->cov);
        free(s->edge);
        s->cov = xcalloc(s->n + 2, 1);
        s->edge = xcalloc(s->n + 2, 1);
    }
    learn_reset();
    find_spills(rw, n);
    make_pool(rw, n);
    g_rng = 12345;
    if (!g_q)
        g_q = xcalloc(MAXQ, sizeof(input_t));
    if (!g_node)
        g_node = xcalloc(MAXNODE, sizeof(node_t));
    static input_t corpus[256];
    int ncorp = 0, last = 0, flipped = 0;
    u64 insns = 0;
    u64 budget = (u64)maxruns * 60000;
    int maxtry = maxruns * 5;
    for (g_run = 0; g_run < maxtry && res->runs < maxruns && insns < budget; g_run++) {
        input_t in;
        if (g_nq) { /* mostly the newest */
            int k = rnd() % 4 ? g_nq - 1 : (int)(rnd() % g_nq);
            in = g_q[k];
            g_q[k] = g_q[--g_nq];
        } else if (ncorp && rnd() % 3) {
            in = corpus[rnd() % ncorp];
            in.seed = rnd();
            if (in.nov && !(rnd() & 3))
                in.ov[rnd() % in.nov] = in.ov[in.nov - 1], in.nov--;
        } else
            in.seed = rnd(), in.nov = 0;
        if (res->runs > maxruns / 2 && res->runs - last > maxruns / 2 && g_nq <= flipped)
            break;
        if (flipped > g_nq)
            flipped = g_nq;
        g_in = &in;
        g_strict = R.strict = D.strict = (in.seed & 3) == 3;
        g_fill = (in.seed >> 9 & 7) == 5;
        int st = 0, sd = 0, tries = 0, endless = 0, drestart = 0;
        do {
            sd = 0;
            kv_clear(&g_val);
            g_norder = 0;
            g_nnode = 1;
            l_usable = l_ntouched;
            endless = res->endless || (!res->runs && res->timeout > 60 && res->timeout == res->tried);
            st = one_side(&R, !endless && !res->runs && res->timeout > 40 ? MAXSTEP * 10 : endless ? MAXSTEP / 3 : MAXSTEP);
            insns += R.steps;
            if (st == ST_TIMEOUT && endless && R.nev) {
                /* a function that never returns: as far as both got */
                st = one_side(&D, R.steps - 1);
                insns += D.steps;
                sd = st == ST_TIMEOUT ? ST_DONE : st;
                st = st == ST_RESTART ? st : ST_DONE;
                res->endless = 1;
                continue;
            }
            if (st == ST_DONE) {
                sd = one_side(&D, R.steps * 4 + 4000);
                insns += D.steps;
                if (sd == ST_RESTART)
                    st = sd;
            }
            if (st == ST_RESTART && sd == ST_RESTART && ++drestart > 40)
                st = ST_DONE, sd = ST_INVALID; /* ours keeps running into addresses that are none */
        } while (st == ST_RESTART && ++tries < 300 && insns < budget);
        insns += g_moved * 8;
        g_moved = 0;
        res->tried++;
        if (!res->runs && res->tried >= 400)
            break;
        static int lastcov;
        if (!g_run)
            lastcov = 0;
        int now = covered(&R) + covered(&D), deep = st != ST_RESTART && deeper(&R);
        if (st != ST_RESTART) {
            explore(&R, rw);
            if (st == ST_DONE)
                explore(&D, d->w);
            if (st == ST_DONE)
                for (int k = deep ? 4 : !g_nq && (g_run & 1); k > 0 && g_nq < MAXQ; k--)
                    if (flip(&R, &g_q[g_nq]))
                        g_nq++, flipped++;
        }
        if (st != ST_DONE) {
            res->invalid += st == ST_INVALID || st == ST_RESTART;
            if (st == ST_UNDEF && !res->undef++)
                snprintf(res->uwhy, sizeof(res->uwhy), "+0x%X: %s", R.badpc - R.base, R.why);
            res->timeout += st == ST_TIMEOUT;
            res->trapped += st == ST_TRAP;
            lastcov = now;
            if (opt_trace == g_run)
                printf("retail: %s at +0x%X\n", R.why, R.badpc - R.base);
            continue;
        }
        if (now > lastcov || deep) {
            if (now > lastcov)
                last = res->runs;
            corpus[ncorp < 256 ? ncorp++ : (int)(rnd() & 255)] = in;
            lastcov = now;
        }
        res->runs++;
        res->calls += R.nev;
        if (sd == ST_UNDEF)
            add_diff(DK_UNDEF, 0, 0, D.badpc, "ours at %s: %s; retail finishes", stname(D.badpc, D.base), D.why);
        else if (sd != ST_DONE)
            add_diff(sd == ST_TIMEOUT ? DK_TIME : DK_BAD, 0, 0, D.badpc, "ours at %s: %s; retail finishes", stname(D.badpc, D.base), D.why);
        if (sd == ST_DONE || sd == ST_UNDEF || sd == ST_INVALID) {
            int nd = g_ndiff;
            if (sd == ST_DONE)
                compare(f, retmask, endless);
            /* the inputs of the first run that shows a difference */
            for (int k = nd; k < g_ndiff; k++) {
                diff_t *q = &g_diff[k];
                size_t l = strlen(q->text);
                l += snprintf(q->text + l, sizeof(q->text) - l, "\n        with");
                int shown = 0;
                for (int j = 0; j < in.nov && shown < 8 && l < sizeof(q->text) - 80; j++, shown++) {
                    char kn[120];
                    desc_key(kn, sizeof(kn), in.ov[j].key, 0);
                    kv_t *kv = kv_get(&g_val, in.ov[j].key, 0);
                    if (kv)
                        l += snprintf(q->text + l, sizeof(q->text) - l, " %.70s=0x%X", kn, kv->a);
                }
                for (int j = 0; j < g_norder && shown < 8 && l < sizeof(q->text) - 80; j++) {
                    kv_t *kv = kv_get(&g_val, g_order[j], 0);
                    char kn[120];
                    if (!kv || in_slot(kv->a) || overridden(g_order[j]))
                        continue;
                    desc_key(kn, sizeof(kn), g_order[j], 0);
                    l += snprintf(q->text + l, sizeof(q->text) - l, " %.70s=0x%X", kn, kv->a);
                    shown++;
                }
            }
        }
        if (stop) {
            int hard = 0;
            for (int k = 0; k < g_ndiff; k++)
                hard |= !g_diff[k].soft;
            if (hard)
                break;
        }
    }
    /* coverage; a branch around a break (a division's checks) counts only its live side */
    for (int i = 0; i < n; i++) {
        u32 w = rw[i], op = w >> 26;
        if (div_check((const uint8_t *)rw, n, i))
            continue;
        if (w || R.cov[i])
            res->ninsn++, res->cinsn += R.cov[i];
        if (!(op == 1 || (op >= 4 && op <= 7)) || (op == 4 && !(w >> 16 & 0x3FF)))
            continue;
        int t = i + 1 + (int16_t)w;
        for (int k = 0; k < 2; k++) {
            int to = k ? t : i + 2;
            if (to >= 0 && to < n && (rw[to] & 0xFC00003F) == 0xD) {
                res->trapedge++;
                continue;
            }
            res->nedge++;
            res->cedge += R.edge[i] >> k & 1;
        }
    }
    for (int i = 0; i < d->n; i++)
        if ((d->w[i] || D.cov[i]) && !div_check((const uint8_t *)d->w, d->n, i))
            res->dninsn++, res->dcinsn += D.cov[i];
    for (int k = 0; k < g_ndiff; k++)
        if (g_diff[k].soft)
            res->soft++;
        else
            res->status = 1;
    if (!res->runs)
        res->status = 2, snprintf(res->note, sizeof(res->note), "no run finished (%d bad, %d undefined, %d long); at +0x%X: %s", res->invalid, res->undef, res->timeout, R.badpc - R.base, R.why);
    free(rw);
}

static void report(func_t *f, const draft_t *d, result_t *res)
{
    const uint8_t *rb = img_at(f->raddr, NULL);
    for (int pass = 0; pass < 2; pass++)
        for (int k = 0, shown = 0; k < g_ndiff && shown < (opt_v ? MAXDIFF : 4); k++) {
            if (g_diff[k].soft != pass)
                continue;
            shown++;
            out(res, "    %s%s (run %d; %d runs)%s\n", pass ? "perhaps: " : "", g_diff[k].text, g_diff[k].run, g_diff[k].count,
                g_diff[k].strict ? " [only after a callee changed a global]" : "");
            u32 pcs[2] = {g_diff[k].rpc, g_diff[k].dpc};
            for (int s = 0; s < 2; s++) {
                u32 base = s ? DTEXT : f->raddr;
                if (pcs[s] < base || pcs[s] >= base + 0x10000)
                    continue;
                char b[80];
                u32 o = pcs[s] - base;
                mips_disasm(s ? d->w[o / 4] : rd32(rb + o), pcs[s], b, sizeof(b));
                out(res, "        %s +0x%X  %s\n", s ? "ours  " : "retail", o, b);
            }
        }
    if (opt_learned) {
        for (u32 i = 0; i < l_ptr.cap; i++) {
            kv_t *k = &l_ptr.t[i];
            char a[200];
            if (k->gen != l_ptr.gen)
                continue;
            desc_key(a, sizeof(a), k->key, 0);
            out(res, "    pointer: %s%s\n", a, k->c ? " (into an array)" : "");
        }
        for (u32 i = 0; i < l_small.cap; i++) {
            kv_t *k = &l_small.t[i];
            char a[200];
            if (k->gen != l_small.gen)
                continue;
            desc_key(a, sizeof(a), k->key, 0);
            out(res, "    index: %s, level %d\n", a, k->a);
        }
        for (int i = 0; i < 4096; i++) {
            sum_t *q = g_sums[i];
            if (!q)
                continue;
            out(res, "    callee %s:%s%s%s%s%s%s", fname(q->addr) ? fname(q->addr) : "?", q->unknown ? " unknown" : "",
                q->variadic ? " variadic" : "", q->runk ? " reads anything" : "", q->wunk ? " writes anything" : "",
                q->gte ? " gte" : "", q->gtectl ? " gte control" : "");
            for (int a = 0; a < 16; a++)
                if (q->demand[a])
                    out(res, " arg%d %X%s%s", a, q->demand[a], q->nrd[a] || q->rdunk[a] ? " read" : "",
                        q->nwr[a] || q->wrunk[a] ? " written" : "");
            out(res, "\n");
        }
    }
    if (!opt_v)
        return;
    if (res->undef)
        out(res, "    left out because retail uses an undefined value, first at %s\n", res->uwhy);
    out(res, "    never taken in retail's code:\n");
    int any = 0;
    for (u32 i = 0; i < f->rsize / 4; i++) {
        u32 w = rd32(rb + i * 4), op = w >> 26;
        if (!(op == 1 || (op >= 4 && op <= 7)) || (op == 4 && !(w >> 16 & 0x3FF)) || (R.edge[i] & 3) == 3
            || div_check(rb, f->rsize / 4, i))
            continue;
        int t = i + 1 + (int16_t)w;
        char b[80];
        mips_disasm(w, f->raddr + i * 4, b, sizeof(b));
        for (int k = 0; k < 2; k++) {
            int to = k ? t : (int)i + 2;
            if ((R.edge[i] >> k & 1) || (to >= 0 && to < (int)f->rsize / 4 && (rd32(rb + to * 4) & 0xFC00003F) == 0xD))
                continue;
            out(res, "        +0x%X  %s: %s%s\n", i * 4, b, k ? "taken" : "not taken", R.edge[i] ? "" : " (never reached)");
            any = 1;
        }
    }
    if (!any)
        out(res, "        none\n");
    any = 0;
    for (int i = 0; i < d->n; i++) {
        int k = i;
        while (k < d->n && !D.cov[k] && d->w[k] && !div_check((const uint8_t *)d->w, d->n, k))
            k++;
        if (k > i)
            out(res, "%s +0x%X..+0x%X", any++ ? "," : "    never run in our code:", i * 4, k * 4), i = k;
    }
    if (any)
        out(res, "\n");
}

/* ================================ which functions ================================ */

typedef struct {
    char *mod, *unit, *obj, *name;
    int parked;
    u32 retmask;            /* 0: void; ~0 */
} job_t;
static job_t *g_job;
static int g_njob;

/* The bits of $v0 the definition of name in f returns. */
static u32 ret_mask(const srcfile_t *f, const char *name)
{
    for (int i = 0; i < f->nfn; i++) {
        if (strcmp(f->fn[i].name, name))
            continue;
        u32 m = FULL;
        int isvoid = 0, ptr = 0;
        for (int t = f->fn[i].head; t < f->fn[i].open; t++) {
            if (tok_is(&f->tok[t], "("))
                break;
            if (tok_is(&f->tok[t], "void"))
                isvoid = 1;
            if (tok_is(&f->tok[t], "*"))
                ptr = 1;
            if (tok_is(&f->tok[t], "s16") || tok_is(&f->tok[t], "u16") || tok_is(&f->tok[t], "short"))
                m = 0xFFFF;
            if (tok_is(&f->tok[t], "s8") || tok_is(&f->tok[t], "u8") || tok_is(&f->tok[t], "char"))
                m = 0xFF;
        }
        return ptr ? FULL : isvoid ? 0 : m;
    }
    return FULL;
}

static void add_job(const char *mod, const char *unit, const char *name, int parked, u32 mask)
{
    g_job = xrealloc(g_job, (g_njob + 1) * sizeof(job_t));
    char *stem = xstrndup(unit, strlen(unit) - 2);
    g_job[g_njob++] = (job_t){xstrdup(mod), xstrdup(unit), xasprintf("build/us-nm/%s/%s.o", mod, stem), xstrdup(name), parked, mask};
    free(stem);
}

/* The units of the modules asked for (all when none): every parked function, or with all every C one too. */
static void collect(const strvec_t *mods, const strvec_t *names, int all)
{
    strvec_t files = {0}, orig = {0};
    static const char *const sfx[] = {".c", NULL};
    list_files("src", sfx, &files);
    read_all_orig_asm(&orig);
    for (int i = 0; i < files.n; i++) {
        char mod[64];
        if (sscanf(files.v[i], "src/%63[^/]/", mod) != 1)
            continue;
        if (mods->n && sv_find(mods, mod) < 0)
            continue;
        char *t = (char *)read_file(files.v[i], NULL);
        int has = t && strstr(t, "\nINCLUDE_ASM(");
        if (!has && !all && !names->n) {
            free(t);
            continue;
        }
        srcfile_t *f = src_load(files.v[i]);
        strvec_t parked = {0};
        for (char *p = t; (p = strstr(p, "\nINCLUDE_ASM(")); p++) {
            char nm[128];
            const char *c = strchr(p, ',');
            if (c && sscanf(c + 1, " %127[A-Za-z0-9_]", nm) == 1)
                sv_push(&parked, nm);
        }
        for (int k = 0; k < parked.n; k++)
            if (!all && sv_find(&orig, parked.v[k]) < 0 && (!names->n || sv_find(names, parked.v[k]) >= 0))
                add_job(mod, files.v[i], parked.v[k], 1, ret_mask(f, parked.v[k]));
        if (all || names->n)
            for (int k = 0; k < f->nfn; k++)
                if (sv_find(&parked, f->fn[k].name) < 0 && (all ? !names->n || sv_find(names, f->fn[k].name) >= 0
                                                                : sv_find(names, f->fn[k].name) >= 0))
                    add_job(mod, files.v[i], f->fn[k].name, 0, ret_mask(f, f->fn[k].name));
        free(t);
    }
}

/* ---- mutants ---- */

/* Change one covered instruction of w; 0 if instruction i has no mutant. what: a description. */
static int mutate(const draft_t *d, const uint8_t *cov, u32 *w, int i, char *what, size_t n, const mod_t *m)
{
    u32 x = w[i], op = x >> 26, fn = x & 63, rs = x >> 21 & 31, rt = x >> 16 & 31, y = x;
    int kind = rnd() % 3;
    const char *k = NULL;
    if (!cov[i] || !x || (rt == 29 && op == 9))
        return 0;
    int saved = rs == 29 && ((rt >= 16 && rt <= 23) || rt >= 30);
    switch (op) {
    case 0:
        if (fn == 0 || fn == 2 || fn == 3) {
            if (kind == 0 && fn == 3)
                y = x ^ 1, k = "sra -> srl";
            else
                y = x ^ 0x40, k = "shift by one more or less";
        } else if (fn == 33 && rt && rs)
            y = x ^ 2, k = "addu -> subu";
        else if (fn == 35)
            y = x ^ 2, k = "subu -> addu";
        else if (fn == 36 || (fn == 37 && rt && rs))
            y = x ^ 1, k = "and <-> or";
        else if (fn == 42 || fn == 43)
            y = x ^ 1, k = "slt <-> sltu";
        else if (fn == 33 || fn == 37)
            y = 0, k = "a move left out";
        break;
    case 1: y = x ^ 0x10000, k = "branch turned around"; break;
    case 4: if (rs || rt) y = x ^ 0x04000000, k = "branch turned around"; break;
    case 5: case 6: case 7: y = x ^ 0x04000000, k = "branch turned around"; break;
    case 3: {
        func_t *f = m->byaddr[rnd() % m->nbyaddr];
        y = (x & 0xFC000000) | (f->raddr >> 2 & 0x3FFFFFF);
        k = "another callee";
        break;
    }
    case 9: case 10: case 11:
        if (d->rel[i])
            break;
        y = (x & 0xFFFF0000) | ((x + (rnd() & 1 ? 1 : -1) * (1 << rnd() % 4)) & 0xFFFF), k = "another constant";
        break;
    case 12: case 13: case 14:
        if (!d->rel[i])
            y = x ^ 1u << rnd() % 12, k = "another constant";
        break;
    case 15: if (!d->rel[i]) y = x ^ 1, k = "another constant"; break;
    case 32: case 33: case 36: case 37:
        if (kind == 0) {
            y = x ^ 0x10000000, k = "signed <-> unsigned load";
            break;
        } /* fall through */
    case 35: case 50:
        if (saved || d->rel[i])
            break;
        y = (x & 0xFFFF0000) | ((x + (rnd() & 1 ? 1 : -1) * (op == 35 || op == 50 ? 4 : op == 33 || op == 37 ? 2 : 1)) & 0xFFFF);
        k = "another field read";
        break;
    case 40: case 41: case 43: case 58:
        if (saved)
            break;
        if (kind || d->rel[i])
            y = 0, k = "a store left out";
        else
            y = (x & 0xFFFF0000) | ((x + (op == 40 ? 1 : op == 41 ? 2 : 4)) & 0xFFFF), k = "another field written";
        break;
    case 18: if (rs & 16) y = x ^ 0x80000, k = "another GTE command flag"; break;
    }
    if (!k || y == x)
        return 0;
    char a[80], b[80];
    mips_disasm(x, DTEXT + i * 4, a, sizeof(a));
    mips_disasm(y, DTEXT + i * 4, b, sizeof(b));
    snprintf(what, n, "+0x%X %s: %s => %s", i * 4, k, a, b);
    w[i] = y;
    return 1;
}

/* ================================ main ================================ */

static void run_job(const job_t *j, result_t *res, int mutants)
{
    static mod_t *lastm;
    mod_t *m = mod_get(j->mod);
    if (m != lastm) {
        set_visible(m);
        sums_clear();
        lastm = m;
    }
    func_t *f = module_func(&m->m, j->name);
    char err[256];
    if (!f || !f->has_raddr || !img_at(f->raddr, NULL)) {
        res->status = 4; /* an inline helper, not a function of retail */
        snprintf(res->note, sizeof(res->note), "no retail address");
        return;
    }
    if (sv_find(&m->m.orig_asm, j->name) >= 0) {
        res->status = 2;
        snprintf(res->note, sizeof(res->note), "original asm");
        return;
    }
    draft_t *d = draft_load(m, j->obj, j->name, err);
    if (!d) {
        res->status = 2;
        snprintf(res->note, sizeof(res->note), "%s", err);
        return;
    }
    test_func(m, f, d, j->retmask, opt_runs, 0, res);
    report(f, d, res);
    if (mutants && res->status == 0) {
        uint8_t *cov = xcalloc(d->n + 2, 1);
        memcpy(cov, D.cov, d->n);
        u32 *orig = d->w;
        u64 save = hash2(f->raddr, 77);
        for (int k = 0, t = 0; k < mutants && t < mutants * 40; t++) {
            char what[240];
            d->w = xcalloc(d->n + 1, 4);
            memcpy(d->w, orig, d->n * 4);
            g_rng = save;
            int ok = mutate(d, cov, d->w, rnd() % d->n, what, sizeof(what), m);
            save = g_rng;
            if (ok) {
                static result_t r2;
                memset(&r2, 0, sizeof(r2));
                test_func(m, f, d, j->retmask, opt_runs, 1, &r2);
                res->mut++;
                k++;
                if (r2.status == 1)
                    res->caught++;
                else if (r2.soft)
                    res->maybe++;
                else
                    out(res, "    not caught in %s: %s\n", j->name, what);
            }
            free(d->w);
        }
        d->w = orig;
        free(cov);
    }
}

int main(int argc, char **argv)
{
    int targets = 0, all = 0, procs = 8, mutants = 0, step = 1, c;
    strvec_t mods = {0}, names = {0};
    while ((c = getopt(argc, argv, "tvcLn:j:m:M:S:r:")) != -1)
        switch (c) {
        case 't': targets = 1; break;
        case 'v': opt_v = 1; break;
        case 'c': all = 1; break;
        case 'L': opt_learned = 1; break;
        case 'n': opt_runs = atoi(optarg); break;
        case 'j': procs = atoi(optarg); break;
        case 'm': sv_push(&mods, optarg); break;
        case 'M': mutants = atoi(optarg); all = 1; break;
        case 'S': step = atoi(optarg); break;
        case 'r': opt_trace = atoi(optarg); procs = 1; break;
        default: fprintf(stderr, "usage: equiv [-t] [-v] [-L] [-c] [-n runs] [-j procs] [-m module]... [-M mutants] [-S step] [-r run] [function...]\n"); return 2;
        }
    for (int i = optind; i < argc; i++)
        sv_push(&names, argv[i]);
    collect(&mods, &names, all);
    if (step > 1) {
        int k = 0;
        for (int i = 0; i < g_njob; i++)
            if (mix(i) % step == 0)
                g_job[k++] = g_job[i];
        g_njob = k;
    }
    if (!g_njob) {
        printf("equiv: no such function\n");
        return 2;
    }
    if (targets) {
        strvec_t t = {0};
        for (int i = 0; i < g_njob; i++) {
            char *e = xasprintf("build/%s.elf", g_job[i].mod);
            if (sv_find(&t, e) < 0)
                sv_push(&t, e);
            if (sv_find(&t, g_job[i].obj) < 0)
                sv_push(&t, g_job[i].obj);
        }
        sv_push(&t, "build/main.elf");
        for (int i = 0; i < t.n; i++)
            printf("%s\n", t.v[i]);
        return 0;
    }
    result_t *res = mmap(NULL, sizeof(result_t) * g_njob, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    int *next = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (procs > g_njob)
        procs = g_njob;
    mod_get("main");
    fflush(stdout);
    if (procs <= 1)
        for (int i = 0; i < g_njob; i++)
            run_job(&g_job[i], &res[i], mutants);
    else {
        for (int p = 0; p < procs; p++)
            if (!fork()) {
                int i;
                while ((i = __sync_fetch_and_add(next, 1)) < g_njob) {
                    snprintf(res[i].note, sizeof(res[i].note), "the tester crashed");
                    res[i].status = 3;
                    result_t *r = xcalloc(1, sizeof(*r));
                    run_job(&g_job[i], r, mutants);
                    res[i] = *r;
                    free(r);
                }
                _exit(0);
            }
        while (wait(NULL) > 0)
            ;
    }
    int cnt[5] = {0}, mut = 0, caught = 0, maybe = 0, perhaps = 0;
    static const char *const word[] = {"equal", "DIFFERS", "untested", "CRASHED", "inline"};
    for (int i = 0; i < g_njob; i++) {
        result_t *r = &res[i];
        cnt[r->status]++;
        if (r->status == 4 && !names.n)
            continue;
        mut += r->mut;
        caught += r->caught;
        maybe += r->maybe;
        perhaps += r->status == 0 && r->soft;
        if (all && !opt_v && !names.n && r->status == 0 && r->caught + r->maybe == r->mut && !r->soft)
            continue;
        printf("%-9s %s %s", word[r->status], g_job[i].mod, g_job[i].name);
        if (r->status >= 2)
            printf(": %s\n", r->note);
        else {
            printf(": %d runs, instructions %d/%d, branches %d/%d", r->runs, r->cinsn, r->ninsn, r->cedge, r->nedge);
            if (r->dcinsn != r->dninsn)
                printf(", ours %d/%d", r->dcinsn, r->dninsn);
            if (r->endless)
                printf(", never returns: compared for %d steps", MAXSTEP / 3);
            if (r->invalid + r->undef + r->timeout + r->trapped)
                printf(" (left out: %d bad, %d undefined, %d long, %d trapped)", r->invalid, r->undef, r->timeout, r->trapped);
            if (r->mut)
                printf(", mutants %d/%d", r->caught + r->maybe, r->mut);
            printf("\n");
        }
        fwrite(r->text, 1, r->tlen, stdout);
    }
    long ci = 0, ni = 0, ce = 0, ne = 0;
    for (int i = 0; i < g_njob; i++)
        ci += res[i].cinsn, ni += res[i].ninsn, ce += res[i].cedge, ne += res[i].nedge;
    printf("equiv: %d functions: %d equal, %d differ, %d untested", g_njob - cnt[4], cnt[0], cnt[1], cnt[2] + cnt[3]);
    if (perhaps)
        printf(" (%d of the equal ones with a perhaps)", perhaps);
    if (ni && ne)
        printf("; retail's instructions run %.1f%%, branch sides taken %.1f%%", 100.0 * ci / ni, 100.0 * ce / ne);
    printf("\n");
    if (mut)
        printf("equiv: %d of %d mutants caught (%.1f%%), %d of them as a perhaps\n", caught + maybe, mut,
               100.0 * (caught + maybe) / mut, maybe);
    return cnt[1] || cnt[3];
}
