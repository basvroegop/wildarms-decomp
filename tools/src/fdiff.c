/* fdiff.c -- per-function byte check: a function's bytes in build/<module>.elf against the retail EXE.

   usage: fdiff [-m module]... [-v] [-a | function...]
   A named function is checked in every given module that has it. Without functions, checks every function
   defined in C in a source file the module links (src/<module>/, or a unit of another module it links as
   well), per module. Exit status 1 if any differs. */
#include "common.h"

#include <stdlib.h>
#include <string.h>

static void usage(void)
{
    fprintf(stderr, "usage: fdiff [-m module]... [-v] [-a | function...]\n"
                    "  -a         every function symbol of the built module (a self-test against the gate)\n"
                    "  -m module  splat module, repeatable (default main): build/<m>.elf, config/<m>.yaml, symbols.<m>.txt\n"
                    "  -v         instruction listing: '*' differs, 'r' differs only in a relocated field\n");
    exit(2);
}

static int report(module_t *m, func_t *f, int verbose)
{
    if (verbose)
        printf("%s: retail 0x%08X size 0x%X | built 0x%08X size 0x%X\n", f->name, f->raddr, f->rsize, f->baddr,
               f->bsize);
    diffres_t d = func_diff(m, f, verbose, stdout);
    if (d.error) {
        printf("%-28s ERROR      %s\n", f->name, d.msg);
        return 1;
    }
    if (d.ok)
        printf("%-28s MATCH      0x%08X  0x%X bytes", f->name, f->raddr, f->rsize);
    else {
        printf("%-28s DIFFERS    0x%08X  0x%X bytes  %d of %d words differ", f->name, f->raddr, f->rsize, d.ndiff,
               d.nwords);
        if (d.nreloc)
            printf(" (%d only in relocated fields)", d.nreloc);
    }
    if (d.size_differs)
        printf("  [size: built 0x%X, retail 0x%X]", f->bsize, f->rsize);
    if (d.shifted)
        printf("  [built at 0x%08X, %+d bytes from retail: a size change upstream]", f->baddr,
               (int)(f->baddr - f->raddr));
    printf("\n");
    return !d.ok;
}

int main(int argc, char **argv)
{
    strvec_t mods = {0};
    int verbose = 0, every = 0, i;
    for (i = 1; i < argc && argv[i][0] == '-'; i++) {
        if (!strcmp(argv[i], "-v"))
            verbose = 1;
        else if (!strcmp(argv[i], "-a"))
            every = 1;
        else if (!strcmp(argv[i], "-m") && i + 1 < argc)
            sv_push(&mods, argv[++i]);
        else
            usage();
    }
    if (!mods.n)
        sv_push(&mods, "main");
    module_t *m = xcalloc(mods.n, sizeof(module_t));
    for (int k = 0; k < mods.n; k++) {
        module_init(&m[k], mods.v[k]);
        module_load(&m[k]);
    }

    /* What to check, per module: named functions in every module that has them; else each module's C. */
    strvec_t *names = xcalloc(mods.n, sizeof(strvec_t));
    int bad = 0, nmatch = 0, ntotal = 0;
    if (every) {
        for (int k = 0; k < mods.n; k++)
            for (int j = 0; j < m[k].nfunc; j++)
                sv_push(&names[k], m[k].funcs[j].name);
    } else if (i < argc) {
        for (; i < argc; i++) {
            int found = 0;
            for (int k = 0; k < mods.n; k++)
                if (module_func(&m[k], argv[i])) {
                    sv_push(&names[k], argv[i]);
                    found = 1;
                }
            if (!found) {
                printf("%-28s ERROR      not a function in any module (stale build? run make)\n", argv[i]);
                bad++;
                ntotal++;
            }
        }
    } else {
        ruleset_t rs;
        strvec_t orig = {0}, all = {0}, files = {0};
        read_all_orig_asm(&orig);
        rules_run(&rs, &orig);
        rules_c_functions(&rs, &all, &files);
        for (int k = 0; k < mods.n; k++)
            for (int j = 0; j < all.n; j++) {
                func_t *f = module_func(&m[k], all.v[j]);
                if (f && f->unit && !strcmp(files.v[j], f->unit))
                    sv_push(&names[k], all.v[j]);
            }
    }
    int printed = 0;
    for (int k = 0; k < mods.n; k++) {
        if (mods.n > 1 && names[k].n)
            printf("%smodule %s (%s)\n", printed++ ? "\n" : "", mods.v[k], m[k].exe_path);
        for (int j = 0; j < names[k].n; j++) {
            func_t *f = module_func(&m[k], names[k].v[j]);
            ntotal++;
            if (!f) {
                printf("%-28s ERROR      not a function in %s (stale build? run make)\n", names[k].v[j], m[k].elf_path);
                bad++;
                continue;
            }
            int r = report(&m[k], f, verbose);
            bad += r;
            nmatch += !r;
            if (verbose && j + 1 < names[k].n)
                printf("\n");
        }
    }
    if (ntotal > 1)
        printf("%d functions: %d MATCH, %d not\n", ntotal, nmatch, bad);
    return bad ? 1 : 0;
}
