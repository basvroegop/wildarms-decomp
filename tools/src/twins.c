/* twins.c -- twin finder: functions with the same retail bytes in every module, relocated fields masked.

   usage: twins [-p] [-m pattern]... [-n min] [-s size] [-L] [-q] module...

   For every function of every given module, the retail bytes are taken with the fields that a relocation
   of the built object covers masked out (jal targets, %hi/%lo immediates, $gp-relative offsets: the same
   masks fdiff uses for "only in relocated fields"). Functions with equal masked bytes and equal size form
   a group. Every byte gate is green, so the built objects' relocations sit exactly on retail's words.

   Output, one line per group and one per member, every line starting with the group id (grep G0042):
     G0042 0x0058 x127  C 1  pending 0  asm 126
     G0042 0x0058 C        cdstg000:func_8015F3D0  src/cdstg000/103D0.c
     G0042 0x0058 asm      cdstg001:func_80154378  src/cdstg001/5384.c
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
   -q          group lines only */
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
static void mask_object(const char *obj, entry_t *ent, int n)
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
            if (w < e->nwords)
                e->words[w] &= ~mips_reloc_mask(x->type);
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

static void usage(void)
{
    fprintf(stderr, "usage: twins [-p] [-m pattern]... [-n min] [-s size] [-L] [-q] module...\n");
    exit(2);
}

int main(int argc, char **argv)
{
    strvec_t pats = {0}, mods = {0};
    int port = 0, minn = 2, lib = 0, quiet = 0;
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
        else if (!strcmp(argv[i], "-s") && i + 1 < argc)
            minsize = strtoul(argv[++i], NULL, 0);
        else if (argv[i][0] == '-')
            usage();
        else
            sv_push(&mods, argv[i]);
    }
    if (!mods.n)
        usage();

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
            mask_object(objs.v[j], ent + base, nent - base);
        for (int j = base; j < nent; j++)
            ent[j].hash = fnv(ent[j].words, ent[j].nwords, ent[j].f->rsize);
        /* the module's ELF and retail file are no longer needed */
    }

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
