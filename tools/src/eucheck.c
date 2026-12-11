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

enum { K_ASM, K_C, K_DRAFT, K_ORIG };
static const char *const kind_name[] = {"asm", "C", "draft", "orig"};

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
    if (!eu_image_load(&us, m.exe_path, m.vram, m.rom))
        die("%s: cannot read", m.exe_path);
    if (!eupath || !eu_image_load(&eu, eupath, m.vram, m.rom)) {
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
        char *p1 = eu_obj_in(&m, x->f->obj, "us-nm"), *p2 = eu_obj_in(&m, x->f->obj, "eu-nm");
        obj_t *o1 = p1 ? eu_obj_get(p1) : NULL, *o2 = p2 ? eu_obj_get(p2) : NULL;
        if ((o1 && map_has(&o1->sym, x->f->name)) || (o2 && map_has(&o2->sym, x->f->name)))
            x->kind = K_DRAFT;
    }

    if (rebuilt) {
        cpf_t *cp = xcalloc(nu + 1, sizeof(cpf_t));
        for (int u = 0; u < nu; u++) {
            cp[u].name = uf[u].f->name;
            cp[u].us_i = uf[u].us_i;
            cp[u].us_n = uf[u].us_n;
        }
        eu_counterparts(cp, nu, &us, &eu);
        for (int u = 0; u < nu; u++) {
            uf[u].eu_i = cp[u].eu_i;
            uf[u].eu_n = cp[u].eu_n;
            uf[u].ratio = cp[u].ratio;
        }
        free(cp);
    } else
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
        x->frame_us = eu_frame_of(uw, x->us_n);
        x->gap_us = eu_stack_gap(uw, x->us_n);
        if (x->eu_i >= 0) {
            const uint32_t *ew = eu.w + x->eu_i;
            x->frame_eu = eu_frame_of(ew, x->eu_n);
            x->gap_eu = eu_stack_gap(ew, x->eu_n);
            x->same_as_us = eu_retail_same(uw, x->us_n, ew, x->eu_n);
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
            char *pus = x->kind == K_C ? xstrdup(x->f->obj ? x->f->obj : "") : eu_obj_in(&m, x->f->obj, "us-nm");
            char *peu = eu_obj_in(&m, x->f->obj, x->kind == K_C ? "eu" : "eu-nm");
            if (pus && eu_obj_func(pus, x->f->name, &w, &mk, &n)) {
                x->have_us = 1;
                x->us = eu_compare(w, mk, n, uw, x->us_n, 0);
                free(w);
                free(mk);
            }
            if (has_eu && rebuilt && peu && eu_obj_func(peu, x->f->name, &w, &mk, &n)) {
                x->have_eu = 1;
                x->eu = eu_compare(w, mk, n, ew, x->eu_n, 1);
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
        const char *sc = (x->have_us && rebuilt) ? eu_short_class(dus, deu, x->have_eu) : NULL;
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
                eu_cmp_str(su, sizeof(su), &x->us);
            if (x->have_eu)
                eu_cmp_str(se, sizeof(se), &x->eu);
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
            eu_cmp_str(se, sizeof(se), &x->eu);
            sv_push(&L->a, xasprintf("%-8s %-24s %-6s of %3d words  frame EU %3d ours %3d  r%.2f%s", name, x->f->name,
                                     se, x->eu.nwords, x->eu.frame_ret, x->eu.frame_ours, x->ratio,
                                     x->same_as_us ? "  EU = US bytes" : ""));
        }
        /* (b) open functions with a stack shortfall or unread stack bytes */
        if (!matched && x->kind != K_ORIG) {
            const char *cls = NULL, *why = NULL;
            if (x->have_us && dus < 0) {
                cls = eu_short_class(dus, deu, x->have_eu);
                why = "frame";
            } else if (!x->have_us && x->gap_us >= 8) {
                cls = eu_gap_class(x->gap_us, x->gap_eu, has_eu);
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
            eu_cmp_str(su, sizeof(su), &x->us);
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
    eu_debug = getenv("EUCHECK_DEBUG");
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
