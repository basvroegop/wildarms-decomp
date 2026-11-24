/* fdiff.c -- per-function byte check: a function's bytes in build/<module>.elf against the retail EXE.

   usage: fdiff [-m module] [-v] [-a | function...]
   Without functions, checks every function defined in C under src/. Exit status 1 if any differs. */
#include "common.h"

#include <stdlib.h>
#include <string.h>

static void usage(void)
{
    fprintf(stderr, "usage: fdiff [-m module] [-v] [-a | function...]\n"
                    "  -a         every function symbol of the built module (a self-test against the gate)\n"
                    "  -m module  splat module (default main): build/<m>.elf, config/<m>.yaml, config/symbols.<m>.txt\n"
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
    const char *mod = "main";
    int verbose = 0, every = 0, i;
    for (i = 1; i < argc && argv[i][0] == '-'; i++) {
        if (!strcmp(argv[i], "-v"))
            verbose = 1;
        else if (!strcmp(argv[i], "-a"))
            every = 1;
        else if (!strcmp(argv[i], "-m") && i + 1 < argc)
            mod = argv[++i];
        else
            usage();
    }
    module_t m;
    module_init(&m, mod);
    module_load(&m);

    strvec_t names = {0}, files = {0};
    if (every) {
        for (int k = 0; k < m.nfunc; k++)
            sv_push(&names, m.funcs[k].name);
    } else if (i < argc) {
        for (; i < argc; i++)
            sv_push(&names, argv[i]);
    } else {
        ruleset_t rs;
        strvec_t all = {0};
        rules_run(&rs, &m.orig_asm);
        rules_c_functions(&rs, &all, &files);
        char *pre = xasprintf("src/%s/", mod);
        for (int k = 0; k < all.n; k++)
            if (!strncmp(files.v[k], pre, strlen(pre)))
                sv_push(&names, all.v[k]);
        free(pre);
    }
    int bad = 0, nmatch = 0;
    for (int k = 0; k < names.n; k++) {
        func_t *f = module_func(&m, names.v[k]);
        if (!f) {
            printf("%-28s ERROR      not a function in %s (stale build? run make)\n", names.v[k], m.elf_path);
            bad++;
            continue;
        }
        int r = report(&m, f, verbose);
        bad += r;
        nmatch += !r;
        if (verbose && k + 1 < names.n)
            printf("\n");
    }
    if (names.n > 1)
        printf("%d functions: %d MATCH, %d not\n", names.n, nmatch, bad);
    return bad ? 1 : 0;
}
