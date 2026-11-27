/* progress.c -- progress report with both headline numbers, per module and per unit:
     matched under the rules: defined in C, bytes MATCH, and no [match] rule finding;
     bytes matched:           defined in C and bytes MATCH, whatever the rules say.
   ORIGINAL-ASM functions (the module's list: config/original_asm.<m>.txt, for main config/original_asm.txt)
   are left out of both and of the totals. A C definition counts for a module when it is in the source file
   of the module's object that defines the function: src/<m>/, or a unit of another module that this module
   links as well (config/<m>.yaml, dir: ../main).

   usage: progress [-m module]... (default: main) */
#include "common.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *unit;
    int nf, nb_f, nr_f;          /* functions: total, bytes matched, matched under the rules */
    uint64_t sz, nb_b, nr_b;     /* bytes */
} tally_t;

static void pct_line(const char *label, int n, int d, uint64_t bn, uint64_t bd)
{
    printf("  %-24s %5d / %-5d functions (%5.1f%%)   %8llu / %-8llu bytes (%5.1f%%)\n", label, n, d,
           d ? 100.0 * n / d : 0.0, (unsigned long long)bn, (unsigned long long)bd, bd ? 100.0 * bn / bd : 0.0);
}

static void print_tally(const tally_t *t)
{
    pct_line("matched under the rules", t->nr_f, t->nf, t->nr_b, t->sz);
    pct_line("bytes matched", t->nb_f, t->nf, t->nb_b, t->sz);
}

static void do_module(const char *mod, ruleset_t *rs, strvec_t *cnames, strvec_t *cfiles)
{
    module_t m;
    module_init(&m, mod);
    module_load(&m);

    tally_t total = {.unit = "total"};
    tally_t *units = xcalloc(m.nfunc + 1, sizeof(tally_t));
    int nunits = 0;
    strvec_t pending = {0}, differ = {0}, orig = {0};

    for (int i = 0; i < m.nfunc; i++) {
        func_t *f = &m.funcs[i];
        uint32_t size = f->has_raddr ? f->rsize : f->bsize;
        if (f->orig_asm) {
            char *s = xasprintf("%-28s 0x%08X  0x%X bytes", f->name, f->raddr, size);
            sv_push(&orig, s);
            free(s);
            continue;
        }
        const char *unit = f->unit ? f->unit : "(no object)";
        tally_t *u = NULL;
        for (int k = 0; k < nunits; k++)
            if (!strcmp(units[k].unit, unit))
                u = &units[k];
        if (!u) {
            u = &units[nunits++];
            u->unit = unit;
        }
        u->nf++;
        u->sz += size;
        total.nf++;
        total.sz += size;

        int ci = -1;
        for (int k = 0; k < cnames->n && ci < 0 && f->unit; k++)
            if (!strcmp(cnames->v[k], f->name) && !strcmp(cfiles->v[k], f->unit))
                ci = k;
        if (ci < 0)
            continue; /* INCLUDE_ASM or assembly: not matched */
        diffres_t d = func_diff(&m, f, 0, NULL);
        if (!d.ok) {
            char *s = d.error ? xasprintf("%-28s %s", f->name, d.msg)
                              : xasprintf("%-28s %s  %d of %d words differ", f->name, cfiles->v[ci], d.ndiff, d.nwords);
            sv_push(&differ, s);
            free(s);
            continue;
        }
        u->nb_f++;
        u->nb_b += size;
        total.nb_f++;
        total.nb_b += size;
        const finding_t *x = rules_blocking(rs, cfiles->v[ci], f->name);
        if (x) {
            char *s = xasprintf("%-28s %s:%d: %s %s", f->name, x->file, x->line, x->rule, x->msg);
            sv_push(&pending, s);
            free(s);
            continue;
        }
        u->nr_f++;
        u->nr_b += size;
        total.nr_f++;
        total.nr_b += size;
    }

    printf("module %s (%s)\n", mod, m.exe_path);
    print_tally(&total);
    for (int k = 0; k < nunits; k++) {
        printf(" unit %s\n", units[k].unit);
        print_tally(&units[k]);
    }
    printf(" MATCH-PENDING (bytes match, a [match] rule fails): %d\n", pending.n);
    for (int k = 0; k < pending.n; k++)
        printf("   %s\n", pending.v[k]);
    printf(" C functions whose bytes do not match: %d\n", differ.n);
    for (int k = 0; k < differ.n; k++)
        printf("   %s\n", differ.v[k]);
    printf(" ORIGINAL-ASM (%s; excluded from both numbers): %d\n", m.orig_asm_path, orig.n);
    for (int k = 0; k < orig.n; k++)
        printf("   %s\n", orig.v[k]);
    for (int k = 0; k < m.orig_asm.n; k++)
        if (!module_func(&m, m.orig_asm.v[k]))
            printf("   %-28s (listed, but not a function of this module)\n", m.orig_asm.v[k]);
    free(units);
}

int main(int argc, char **argv)
{
    strvec_t mods = {0};
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-m") && i + 1 < argc)
            sv_push(&mods, argv[++i]);
        else {
            fprintf(stderr, "usage: progress [-m module]...\n");
            return 2;
        }
    }
    if (!mods.n)
        sv_push(&mods, "main");
    strvec_t orig = {0}, cnames = {0}, cfiles = {0};
    read_all_orig_asm(&orig);
    ruleset_t rs;
    rules_run(&rs, &orig);
    rules_c_functions(&rs, &cnames, &cfiles);
    for (int i = 0; i < mods.n; i++)
        do_module(mods.v[i], &rs, &cnames, &cfiles);
    return 0;
}
