/* why.c -- one-shot wall diagnosis of a draft: make why F=<function> [M=<module>] [V=1].

   usage: why [-t] [-v] [-m module] function

   The function's unit is compiled the way make drafts / eucheck compile the drafts (NON_MATCHING on, every
   INCLUDE_ASM left out), so the draft stands in for the parked asm; a function already in C is taken as it
   is. The Makefile makes the objects (-t prints them):
     build/why/<m>/<unit>.o      ours under 2.7.2, with cc1's dumps next to it: <unit>.i.greg (global
                                 allocation: the order it allocates in, the dispositions), <unit>.i.lreg
                                 (per pseudo: uses, live length, calls crossed, block), <unit>.i.loop (the
                                 loop pass: bivs, givs and what it did with each), and <unit>.g.s, the same
                                 unit compiled with -g, whose sdb .def lines give every variable's register
                                 or stack home
     build/eu-nm/<m>/<unit>.o    ours under cdk, the EU compiler (eucheck's object)

   The report:
   1. US: the words off against the US file, relocated fields masked: positional, as make diff counts, and
      the LCS residue, as eucheck counts. The first differing instruction, ours | US, with context.
   2. EU: the EU counterpart (eucheck's search, eu.c) against ours under cdk (delay slots canonicalised, as
      eucheck), also with stack offsets masked; the verdict: residue in both = a source spelling, US only =
      2.7.2 codegen (cdk compiles this source to EU's code).
   3. Registers: the user variables, matched to their pseudos (the reg/v pseudos are numbered in declaration
      order, as sdb lists the variables; an alignment checks mode and register), with ours register or
      stack home, the register retail uses in its place (ours and retail aligned on opcodes, every register
      field counted), and global-alloc's numbers: uses, live length, calls crossed, priority
      floor_log2(uses) * uses / live * 10000 (global.c's allocno_compare; checked against the dump's
      order) and the position in its allocation order. Local-alloc pseudos (live in one block) say so.
   4. Loops: per loop of -dL, its size in real insns, the bivs and every giv decision (reduced to a new
      register, combined with another giv, "not worth while, X vs Y").
   5. Frame: ours, US, EU and ours under cdk, unread bytes, and eucheck's class when ours is short.

   -t: only print the make targets the report needs (the module's elf, the two objects). -v: the full
   listings (ours | US, ours@cdk | EU); marks: '*' differs, 'b' only a branch offset, 'r' only a relocated
   field. The module defaults to the unit's directory under src/; the EU counterpart is searched among the
   function's 40 neighbours on each side (eucheck searches the whole module; WHY_FULLCP=1 does that too). */
#include "common.h"

#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const char *const regname[32] = {"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2",
                                        "t3",   "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5",
                                        "s6",   "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"};

static void usage(void)
{
    fprintf(stderr, "usage: why [-t] [-v] [-m module] function\n"
                    "  -t  print the make targets the report needs and stop\n"
                    "  -v  full listings: ours | US and ours@cdk | EU\n");
    exit(2);
}

/* ---- finding the unit ---- */

/* Is p inside a block comment of text? */
static int in_comment(const char *text, const char *p)
{
    int in = 0;
    for (const char *c = text; c < p; c++) {
        if (!in && c[0] == '/' && c[1] == '*')
            in = 1, c++;
        else if (in && c[0] == '*' && c[1] == '/')
            in = 0, c++;
    }
    return in;
}

/* Does text define name in C or park it? 1 a C definition, 2 parked without a draft, 3 parked with a draft
   (INCLUDE_ASM and a definition), 0 neither. */
static int unit_has(const char *text, const char *name)
{
    size_t nl = strlen(name);
    int def = 0, inc = 0;
    for (const char *p = strstr(text, name); p; p = strstr(p + 1, name)) {
        if ((p > text && (isalnum((uint8_t)p[-1]) || p[-1] == '_')) || isalnum((uint8_t)p[nl]) || p[nl] == '_')
            continue;
        const char *bol = p;
        while (bol > text && bol[-1] != '\n')
            bol--;
        const char *eol = strchr(p, '\n');
        if (!eol)
            eol = p + strlen(p);
        if (!strncmp(bol, "INCLUDE_ASM(", 12)) {
            inc = 1;
            continue;
        }
        /* a definition: at file scope (first column), name followed by '(', line not ending in ';' */
        if (isspace((uint8_t)*bol) || *bol == '/' || *bol == '*' || *bol == '#' || in_comment(text, p))
            continue;
        const char *q = p + nl;
        while (*q == ' ')
            q++;
        if (*q != '(')
            continue;
        const char *e = eol;
        while (e > p && isspace((uint8_t)e[-1]))
            e--;
        if (e > p && e[-1] == ';')
            continue;
        def = 1;
    }
    return inc ? (def ? 3 : 2) : def ? 1 : 0;
}

/* The unit (src/<dir>/<x>.c) of name; the module from -m or the unit's directory. */
static void find_unit(const char *name, const char *mod, char **unit, char **module, int *kind)
{
    strvec_t files = {0}, hits = {0};
    static const char *const sfx[] = {".c", NULL};
    list_files("src", sfx, &files);
    int kinds[256], nk = 0;
    for (int i = 0; i < files.n; i++) {
        char *t = (char *)read_file(files.v[i], NULL);
        int k = t ? unit_has(t, name) : 0;
        free(t);
        if (k && nk < 256) {
            sv_push(&hits, files.v[i]);
            kinds[nk++] = k;
        }
    }
    if (!hits.n) {
        printf("why: %s is in no unit under src/\n", name);
        exit(1);
    }
    int pick = -1;
    if (mod) {
        char *pre = xasprintf("src/%s/", mod);
        for (int i = 0; i < hits.n; i++)
            if (!strncmp(hits.v[i], pre, strlen(pre)))
                pick = i;
        free(pre);
        if (pick < 0 && hits.n == 1)
            pick = 0; /* a unit of another module this one links (dir: ../main) */
    } else if (hits.n == 1)
        pick = 0;
    if (pick < 0) {
        printf("why: %s is in several units; give M=<module>:", name);
        for (int i = 0; i < hits.n; i++)
            printf(" %s", hits.v[i]);
        printf("\n");
        exit(1);
    }
    *unit = xstrdup(hits.v[pick]);
    *kind = kinds[pick];
    if (mod)
        *module = xstrdup(mod);
    else {
        const char *d = hits.v[pick] + 4, *sl = strchr(d, '/');
        *module = xstrndup(d, sl - d);
    }
}

/* build/<dir>/<m>/<unit without .c><ext> */
static char *build_path(const char *dir, const char *m, const char *unit, const char *ext)
{
    size_t n = strlen(unit);
    return xasprintf("build/%s/%s/%.*s%s", dir, m, (int)(n - 2), unit, ext);
}

/* ---- dumps ---- */

/* The ";; Function name" section of a cc1 dump (a copy), or NULL. */
static char *dump_section(const char *path, const char *name)
{
    char *t = (char *)read_file(path, NULL);
    if (!t)
        return NULL;
    char *key = xasprintf(";; Function %s\n", name);
    char *p = strstr(t, key);
    char *r = NULL;
    if (p) {
        char *e = strstr(p + strlen(key), "\n;; Function ");
        r = e ? xstrndup(p, e - p + 1) : xstrdup(p);
    }
    free(key);
    free(t);
    return r;
}

#define MAXP 8192
#define CP_NEAR 40

typedef struct {
    int seen;         /* a "Register N used" line */
    int refs, live, calls, block; /* block: -1 = lives across blocks (global-alloc) */
    int user;         /* reg/v */
    char mode[4];
    int hard;         /* disposition, -1 none */
    int order;        /* position in global-alloc's order, 0 = not allocated by it */
    int pri;
    int var;          /* the sdb variable, -1 */
} pseudo_t;

static pseudo_t P[MAXP];
static int g_norder;

static int floor_log2(int n)
{
    int k = -1;
    while (n) {
        n >>= 1;
        k++;
    }
    return k;
}

static void parse_lreg(const char *s)
{
    for (const char *l = s; l && *l; l = strchr(l, '\n') ? strchr(l, '\n') + 1 : NULL) {
        int r, n, len;
        if (!strncmp(l, "Register ", 9) && sscanf(l, "Register %d used %d times across %d insns", &r, &n, &len) == 3 &&
            r >= 0 && r < MAXP) {
            const char *eol = strchr(l, '\n');
            char *line = eol ? xstrndup(l, eol - l) : xstrdup(l);
            pseudo_t *p = &P[r];
            p->seen = 1;
            p->refs = n;
            p->live = len;
            p->block = -1;
            char *b = strstr(line, " in block ");
            if (b)
                p->block = atoi(b + 10);
            char *c = strstr(line, "crosses ");
            if (c)
                p->calls = atoi(c + 8);
            free(line);
        }
    }
    /* the user variables, with their modes, from the RTL */
    for (const char *q = strstr(s, "(reg/v:"); q; q = strstr(q + 1, "(reg/v:")) {
        char mode[8] = "", win[32];
        int r;
        snprintf(win, sizeof(win), "%.31s", q); /* sscanf measures its whole input */
        if (sscanf(win, "(reg/v:%7[A-Z] %d)", mode, &r) == 2 && r >= 64 && r < MAXP) {
            P[r].user = 1;
            snprintf(P[r].mode, sizeof(P[r].mode), "%s", mode);
        }
    }
}

static void parse_greg(const char *s)
{
    for (int i = 0; i < MAXP; i++)
        P[i].hard = -1;
    const char *o = strstr(s, "regs to allocate:");
    if (o) {
        o += strlen("regs to allocate:");
        const char *eol = strchr(o, '\n');
        int k = 0;
        while (o < eol) {
            char *end;
            long r = strtol(o, &end, 10);
            if (end == o)
                break;
            if (r >= 0 && r < MAXP)
                P[r].order = ++k;
            o = end;
        }
        g_norder = k;
    }
    const char *d = strstr(s, ";; Register dispositions:");
    if (d) {
        d = strchr(d, '\n') + 1;
        const char *end = strstr(d, "\n\n");
        while (d && (!end || d < end)) {
            int r, h, used;
            char win[32];
            snprintf(win, sizeof(win), "%.31s", d);
            if (sscanf(win, "%d in %d%n", &r, &h, &used) == 2) {
                if (r >= 0 && r < MAXP)
                    P[r].hard = h;
                d += used;
            } else if (*d == ' ' || *d == '\n' || *d == '\t')
                d++;
            else
                break;
        }
    }
    for (int r = 0; r < MAXP; r++)
        if (P[r].seen && P[r].live > 0) {
            int n = P[r].refs;
            P[r].pri = (int)(((double)(floor_log2(n) * n) / P[r].live) * 10000);
        }
}

/* ---- the sdb variables of the -g compile ---- */

typedef struct {
    char *name;
    int val, scl, type, size, dim;
    int pseudo;       /* matched reg/v pseudo, 0 none */
    int retail;       /* the register retail uses in its place, -1 unknown */
    int rcount, rtotal;
} var_t;

static var_t V[1024];
static int g_nvar, g_gframe;

static int fieldi(const char *line, const char *key, int *out)
{
    const char *p = strstr(line, key);
    if (!p)
        return 0;
    *out = (int)strtol(p + strlen(key), NULL, 0);
    return 1;
}

/* The instruction lines of name in a cc1 .s ($L labels numbered alike), for the -g check. */
static strvec_t insn_lines(const char *text, const char *name)
{
    strvec_t out = {0};
    char *key = xasprintf("\t.ent\t%s\n", name);
    const char *p = strstr(text, key);
    char *endkey = xasprintf("\t.end\t%s\n", name);
    const char *e = p ? strstr(p, endkey) : NULL;
    for (const char *l = p; l && l < e; l = strchr(l, '\n') + 1) {
        const char *eol = strchr(l, '\n');
        if (l[0] == '\t' && islower((uint8_t)l[1]))
            sv_push(&out, xstrndup(l, eol - l));
    }
    free(key);
    free(endkey);
    return out;
}

static void parse_sdb(const char *text, const char *name)
{
    char *key = xasprintf("\t.ent\t%s\n", name), *endkey = xasprintf("\t.end\t%s\n", name);
    const char *p = strstr(text, key);
    const char *e = p ? strstr(p, endkey) : NULL;
    for (const char *l = p; l && l < e && g_nvar < 1024; l = strchr(l, '\n') + 1) {
        const char *eol = strchr(l, '\n');
        char *line = xstrndup(l, eol - l);
        int fr;
        if (sscanf(line, "\t.frame\t$sp,%d", &fr) == 1)
            g_gframe = fr;
        if (!strncmp(line, "\t.def\t", 6) && line[6] != '.') {
            char *semi = strchr(line + 6, ';');
            var_t v = {0};
            v.name = xstrndup(line + 6, semi ? semi - (line + 6) : 0);
            fieldi(line, ".val\t", &v.val);
            fieldi(line, ".scl\t", &v.scl);
            fieldi(line, ".type\t", &v.type);
            fieldi(line, ".size\t", &v.size);
            v.dim = strstr(line, ".dim\t") != NULL;
            v.retail = -1;
            if (v.scl == 1 || v.scl == 4 || v.scl == 9 || v.scl == 17)
                V[g_nvar++] = v;
            else
                free(v.name);
        }
        free(line);
    }
    free(key);
    free(endkey);
}

static int var_inreg(const var_t *v) { return v->scl == 4 || v->scl == 17; }

/* The mode sdb's type implies: "" none (an aggregate in memory), "*" any. */
static const char *type_mode(const var_t *v)
{
    int derived = (v->type >> 4) & 3, base = v->type & 15;
    if (v->dim || derived == 3 || derived == 2)
        return "";
    if (derived == 1)
        return "SI";
    switch (base) {
    case 2: case 12: return "QI";
    case 3: case 13: return "HI";
    case 4: case 5: case 10: case 14: case 15: return "SI";
    case 6: return "SF";
    case 7: return "DF";
    case 8: case 9: return v->size <= 4 || var_inreg(v) ? "*" : "";
    }
    return "*";
}

static int pair_score(const var_t *v, const pseudo_t *p)
{
    const char *tm = type_mode(v);
    if (!*tm)
        return -1;
    int s;
    if (var_inreg(v)) {
        if (p->hard != v->val)
            return -1;
        s = 4;
    } else {
        if (p->hard >= 0)
            return -1;
        s = 1;
    }
    if (strcmp(tm, "*") && strcmp(tm, p->mode))
        s -= 2;
    return s;
}

/* The monotone alignment of the variables (sdb order) and the reg/v pseudos (number order). */
static void match_vars(void)
{
    int up[MAXP], nu = 0;
    for (int r = 64; r < MAXP; r++)
        if (P[r].user)
            up[nu++] = r;
    int a = g_nvar, b = nu;
    int *S = xcalloc((size_t)(a + 1) * (b + 1), sizeof(int));
#define SC(i, j) S[(size_t)(i) * (b + 1) + (j)]
    for (int i = a - 1; i >= 0; i--)
        for (int j = b - 1; j >= 0; j--) {
            int best = SC(i + 1, j) > SC(i, j + 1) ? SC(i + 1, j) : SC(i, j + 1);
            int s = pair_score(&V[i], &P[up[j]]);
            if (s > 0 && s + SC(i + 1, j + 1) > best)
                best = s + SC(i + 1, j + 1);
            SC(i, j) = best;
        }
    for (int i = 0, j = 0; i < a && j < b;) {
        int s = pair_score(&V[i], &P[up[j]]);
        if (s > 0 && SC(i, j) == s + SC(i + 1, j + 1)) {
            V[i].pseudo = up[j];
            P[up[j]].var = i;
            i++;
            j++;
        } else if (SC(i, j) == SC(i + 1, j))
            i++;
        else
            j++;
    }
#undef SC
    free(S);
}

static const char *pseudo_name(int r)
{
    static char buf[4][48];
    static int k;
    k = (k + 1) & 3;
    if (r >= 0 && r < MAXP && P[r].var >= 0 && P[r].user)
        snprintf(buf[k], sizeof(buf[k]), "%s", V[P[r].var].name);
    else
        snprintf(buf[k], sizeof(buf[k]), "reg %d", r);
    return buf[k];
}

/* Names in an RTL fragment: (reg/v:SI 79) -> wrapX. */
static char *name_rtl(const char *s)
{
    size_t cap = strlen(s) * 2 + 64, n = 0;
    char *o = xmalloc(cap);
    while (*s) {
        int r, used = 0;
        char mode[8];
        if (*s == '(' && sscanf(s, "(reg/v:%7[A-Z] %d)%n", mode, &r, &used) == 2 && used && r < MAXP && P[r].var >= 0) {
            n += snprintf(o + n, cap - n, "%s", V[P[r].var].name);
            s += used;
            continue;
        }
        if (n + 2 < cap)
            o[n++] = *s;
        s++;
    }
    o[n] = 0;
    return o;
}

/* ---- instructions ---- */

/* The general registers an instruction names, in a fixed order per opcode (so that two instructions with
   the same eu_mop line up field by field). */
static int gpr_fields(uint32_t w, int *f)
{
    uint32_t op = w >> 26, rs = (w >> 21) & 31, rt = (w >> 16) & 31, rd = (w >> 11) & 31, fn = w & 0x3F;
    int n = 0;
    if (w == 0)
        return 0;
    switch (op) {
    case 0:
        if (fn <= 3) { f[n++] = rd; f[n++] = rt; }                    /* sll srl sra */
        else if (fn <= 7) { f[n++] = rd; f[n++] = rt; f[n++] = rs; }  /* sllv ... */
        else if (fn == 8) f[n++] = rs;                                /* jr */
        else if (fn == 9) { f[n++] = rd; f[n++] = rs; }               /* jalr */
        else if (fn == 0x10 || fn == 0x12) f[n++] = rd;               /* mfhi mflo */
        else if (fn == 0x11 || fn == 0x13) f[n++] = rs;               /* mthi mtlo */
        else if (fn >= 0x18 && fn <= 0x1B) { f[n++] = rs; f[n++] = rt; }
        else if (fn >= 0x20) { f[n++] = rd; f[n++] = rs; f[n++] = rt; }
        break;
    case 1: case 6: case 7:
        f[n++] = rs;
        break;
    case 2: case 3:
        break;
    case 4: case 5:
        f[n++] = rs; f[n++] = rt;
        break;
    case 0x0F:
        f[n++] = rt;
        break;
    case 0x10: case 0x12:
        if (!(w >> 25 & 1) && (rs == 0 || rs == 2 || rs == 4 || rs == 6))
            f[n++] = rt;                                               /* mfc mtc cfc ctc */
        break;
    case 0x32: case 0x3A:
        f[n++] = rs;                                                   /* lwc2 swc2 */
        break;
    default:
        if (op >= 8 && op <= 0x0E) { f[n++] = rt; f[n++] = rs; }
        else if (op >= 0x20 && op <= 0x2E) { f[n++] = rt; f[n++] = rs; }
        break;
    }
    return n;
}

static void disasm(uint32_t w, uint32_t pc, char *buf, size_t n) { mips_disasm(w, pc, buf, n); }

/* Opcode LCS of a against b: pairs (ia[k], ib[k]) of aligned words with equal eu_mop. */
static int align_ops(const uint32_t *a, int na, const uint32_t *b, int nb, int *ia, int *ib)
{
    uint16_t *L = xcalloc((size_t)(na + 1) * (nb + 1), sizeof(uint16_t));
#define LL(i, j) L[(size_t)(i) * (nb + 1) + (j)]
    for (int i = na - 1; i >= 0; i--)
        for (int j = nb - 1; j >= 0; j--)
            LL(i, j) = eu_mop(a[i]) == eu_mop(b[j]) ? LL(i + 1, j + 1) + 1
                       : LL(i + 1, j) > LL(i, j + 1) ? LL(i + 1, j) : LL(i, j + 1);
    int k = 0;
    for (int i = 0, j = 0; i < na && j < nb;) {
        if (eu_mop(a[i]) == eu_mop(b[j]) && LL(i, j) == LL(i + 1, j + 1) + 1) {
            ia[k] = i;
            ib[k] = j;
            k++;
            i++;
            j++;
        } else if (LL(i + 1, j) >= LL(i, j + 1))
            i++;
        else
            j++;
    }
#undef LL
    free(L);
    return k;
}

/* Residue with stack offsets masked as well (canonical forms, as eucheck's compare). */
static int resid_nosp(const uint32_t *b, const uint32_t *mask, int nb, const uint32_t *r, int nr)
{
    uint32_t *x = xmalloc((nb + 1) * 4), *xm = xmalloc((nb + 1) * 4);
    uint32_t *y = xmalloc((nr + 1) * 4), *ym = xmalloc((nr + 1) * 4), *rm = xmalloc((nr + 1) * 4);
    int nx = eu_canon(b, mask, nb, x, xm), ny = eu_canon(r, NULL, nr, y, ym);
    eu_retail_masks(y, ny, rm);
    for (int i = 0; i < nx; i++) {
        x[i] &= ~(xm[i] | (i < ny ? rm[i] : 0));
        if (((x[i] >> 21) & 31) == 29 && (eu_is_mem(x[i] >> 26) || (x[i] >> 26) == 9))
            x[i] &= ~0xFFFFu;
    }
    for (int i = 0; i < ny; i++) {
        y[i] &= ~(rm[i] | (i < nx ? xm[i] : 0));
        if (((y[i] >> 21) & 31) == 29 && (eu_is_mem(y[i] >> 26) || (y[i] >> 26) == 9))
            y[i] &= ~0xFFFFu;
    }
    int big = nx > ny ? nx : ny, d = big - eu_lcs_words(x, nx, y, ny);
    free(x); free(xm); free(y); free(ym); free(rm);
    return d;
}

static int is_branch(uint32_t w)
{
    uint32_t op = w >> 26;
    return op == 1 || (op >= 4 && op <= 7);
}

/* The words that differ (as make diff counts them) and the first one that differs in more than a branch
   offset (a branch whose target moved with the code after it is not where the code diverges). */
static int first_diff(const uint32_t *w, const uint32_t *mk, int n, const uint32_t *r, int nr, int *ndiff)
{
    int first = -1, big = n > nr ? n : nr;
    *ndiff = 0;
    for (int i = 0; i < big; i++) {
        uint32_t x = i < n && i < nr ? (w[i] ^ r[i]) & ~(mk ? mk[i] : 0) : 1;
        if (x) {
            ++*ndiff;
            if (first < 0 && !(i < n && i < nr && is_branch(w[i]) && !(x & 0xFFFF0000)))
                first = i;
        }
    }
    return first;
}

static void listing(const char *ta, const uint32_t *w, const uint32_t *mk, int n, const char *tb, const uint32_t *r,
                    int nr, uint32_t rpc, int from, int to)
{
    printf("        %-36s %s\n", ta, tb);
    for (int i = from; i < to; i++) {
        char a[64] = "", b[64] = "";
        if (i < n)
            disasm(w[i], 4 * i, a, sizeof(a));
        if (i < nr)
            disasm(r[i], rpc + 4 * i, b, sizeof(b));
        uint32_t x = i < n && i < nr ? (w[i] ^ r[i]) & ~(mk ? mk[i] : 0) : 1;
        int rl = !x && i < n && i < nr && w[i] != r[i], bo = x && i < n && i < nr && is_branch(w[i]) && !(x & 0xFFFF0000);
        printf("  %c %4X  %-36s %s\n", bo ? 'b' : x ? '*' : rl ? 'r' : ' ', 4 * i, a, b);
    }
}

/* What lives in hard register h over the function: its variables, and temporaries for a caller-saved one
   (which variable holds it at a given instruction the dumps do not say). */
static char *names_in(int h)
{
    char buf[256] = "";
    size_t n = 0;
    for (int i = 0; i < g_nvar; i++)
        if (var_inreg(&V[i]) && V[i].val == h && !strstr(buf, V[i].name) && n + strlen(V[i].name) + 16 < sizeof(buf))
            n += snprintf(buf + n, sizeof(buf) - n, "%s%s", n ? ", " : "", V[i].name);
    int saved = (h >= 16 && h <= 23) || h == 30;
    if (!saved)
        n += snprintf(buf + n, sizeof(buf) - n, "%stemporaries", n ? ", " : "");
    return xstrdup(n ? buf : "nothing named");
}

static int count_calls(const uint32_t *w, int n)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        c += (w[i] >> 26) == 3 || ((w[i] >> 26) == 0 && (w[i] & 0x3F) == 9);
    return c;
}

/* ---- loops ---- */

typedef struct {
    int insn, src, newreg, mult;
    int addr;          /* a dest address giv */
    char *add;
    int kind;          /* 0 none, 1 reduced, 2 combined, 3 not worth while */
    int into, reg, x, y;
    int done;
} giv_t;

static void loop_report(const char *sec)
{
    if (!sec) {
        printf("  (no loop dump)\n");
        return;
    }
    int nloop = 0;
    const char *l = sec;
    while (l && *l) {
        const char *start = !strncmp(l, "Loop from ", 10) ? l : strstr(l, "\nLoop from ");
        if (!start)
            break;
        if (*start == '\n')
            start++;
        const char *next = strstr(start + 1, "\nLoop from ");
        const char *end = next ? next + 1 : start + strlen(start);
        int a, b, real;
        if (sscanf(start, "Loop from %d to %d: %d real insns", &a, &b, &real) != 3) {
            l = end;
            continue;
        }
        nloop++;
        giv_t *g = xcalloc(4096, sizeof(giv_t));
        int ng = 0;
        char bivs_v[1024] = "", bivs_x[1024] = "", inits[1024] = "", elim[1024] = "";
        size_t nv = 0, nx = 0, ni = 0, ne = 0;
        for (const char *p = start; p < end; p = strchr(p, '\n') + 1) {
            const char *eol = strchr(p, '\n');
            char *line = xstrndup(p, eol - p);
            int i1, i2, r, x, y;
            if (ng < 4096 && sscanf(line, "Insn %d: giv reg %d src reg %d", &i1, &r, &x) == 3) {
                giv_t *v = &g[ng++];
                v->insn = i1; v->newreg = r; v->src = x;
                char *m = strstr(line, " mult ");
                v->mult = m ? atoi(m + 6) : 0;
                char *ad = strstr(line, " add ");
                v->add = name_rtl(ad ? ad + 5 : "?");
            } else if (ng < 4096 && sscanf(line, "Insn %d: dest address src reg %d", &i1, &x) == 2) {
                giv_t *v = &g[ng++];
                v->insn = i1; v->src = x; v->addr = 1;
                char *m = strstr(line, " mult ");
                v->mult = m ? atoi(m + 6) : 0;
                char *ad = strstr(line, " add ");
                v->add = name_rtl(ad ? ad + 5 : "?");
            } else if (sscanf(line, "giv at %d combined with giv at %d", &i1, &i2) == 2) {
                for (int k = 0; k < ng; k++)
                    if (g[k].insn == i1) { g[k].kind = 2; g[k].into = i2; }
            } else if (strstr(line, " reduced to ") && sscanf(line, "giv at %d", &i1) == 1) {
                char *q = strstr(line, "(reg:SI ");
                for (int k = 0; k < ng; k++)
                    if (g[k].insn == i1 && g[k].kind != 2) { g[k].kind = 1; g[k].reg = q ? atoi(q + 8) : -1; }
            } else if (sscanf(line, "giv of insn %d not worth while, %d vs %d", &i1, &x, &y) == 3) {
                for (int k = 0; k < ng; k++)
                    if (g[k].insn == i1) { g[k].kind = 3; g[k].x = x; g[k].y = y; }
            } else if (strstr(line, ": biv verified") && sscanf(line, "Reg %d", &r) == 1) {
                if (nv < sizeof(bivs_v) - 64)
                    nv += snprintf(bivs_v + nv, sizeof(bivs_v) - nv, "%s%s", nv ? ", " : "", pseudo_name(r));
            } else if (strstr(line, ": biv discarded") && sscanf(line, "Reg %d", &r) == 1) {
                if (P[r].user && nx < sizeof(bivs_x) - 64)
                    nx += snprintf(bivs_x + nx, sizeof(bivs_x) - nx, "%s%s", nx ? ", " : "", pseudo_name(r));
            } else if (sscanf(line, "Biv %d initialized at insn %d", &r, &i1) == 2) {
                char *iv = strstr(line, "initial value ");
                char *nm = name_rtl(iv ? iv + 14 : "?");
                if (ni < sizeof(inits) - 96)
                    ni += snprintf(inits + ni, sizeof(inits) - ni, "%s%s = %s", ni ? ", " : "", pseudo_name(r), nm);
                free(nm);
            } else if (strstr(line, " can be eliminated") && sscanf(line, "biv %d", &r) == 1) {
                if (ne < sizeof(elim) - 64)
                    ne += snprintf(elim + ne, sizeof(elim) - ne, "%s%s", ne ? ", " : "", pseudo_name(r));
            }
            free(line);
        }
        printf("  loop %d: insns %d..%d, %d real insns\n", nloop, a, b, real);
        if (nv)
            printf("    bivs: %s\n", bivs_v);
        if (ni)
            printf("    initial values: %s\n", inits);
        if (ne)
            printf("    biv eliminated: %s\n", elim);
        if (nx)
            printf("    user variables discarded as bivs: %s\n", bivs_x);
        /* the final register of a combined giv: its target's */
        for (int k = 0; k < ng; k++)
            if (g[k].kind == 2)
                for (int q = 0; q < ng; q++)
                    if (g[q].insn == g[k].into) {
                        g[k].reg = g[q].kind == 1 ? g[q].reg : -1;
                        break;
                    }
        for (int k = 0; k < ng; k++) {
            if (g[k].done)
                continue;
            /* not worth while, and the lone ones: each on its own line */
            int cnt = 1, lo = g[k].insn, hi = g[k].insn;
            if (g[k].kind != 3)
                for (int q = k + 1; q < ng; q++)
                    if (!g[q].done && g[q].kind != 3 && g[q].src == g[k].src && g[q].addr == g[k].addr &&
                        ((g[q].kind == 0) == (g[k].kind == 0)) && g[q].reg == g[k].reg) {
                        cnt++;
                        if (g[q].insn < lo) lo = g[q].insn;
                        if (g[q].insn > hi) hi = g[q].insn;
                    }
            const char *what = g[k].addr ? "dest address" : "giv";
            char dec[96];
            if (g[k].kind == 3)
                snprintf(dec, sizeof(dec), "NOT WORTH WHILE, %d vs %d", g[k].x, g[k].y);
            else if (g[k].kind == 0)
                snprintf(dec, sizeof(dec), "left (no reduction)");
            else if (g[k].reg >= 0)
                snprintf(dec, sizeof(dec), "reduced to reg %d", g[k].reg);
            else
                snprintf(dec, sizeof(dec), "combined");
            if (cnt == 1) {
                if (g[k].addr)
                    printf("    insn %-5d %s of %s + %s: %s\n", g[k].insn, what, pseudo_name(g[k].src), g[k].add, dec);
                else
                    printf("    insn %-5d giv reg %d = %s * %d + %s: %s\n", g[k].insn, g[k].newreg,
                           pseudo_name(g[k].src), g[k].mult, g[k].add, dec);
                g[k].done = 1;
            } else {
                printf("    %d %s givs of %s (insns %d..%d): %s\n", cnt, g[k].addr ? "dest address" : "plain",
                       pseudo_name(g[k].src), lo, hi, dec);
                for (int q = k; q < ng; q++)
                    if (!g[q].done && g[q].kind != 3 && g[q].src == g[k].src && g[q].addr == g[k].addr &&
                        ((g[q].kind == 0) == (g[k].kind == 0)) && g[q].reg == g[k].reg)
                        g[q].done = 1;
            }
        }
        for (int k = 0; k < ng; k++)
            free(g[k].add);
        free(g);
        l = end;
    }
    if (!nloop)
        printf("  no loops\n");
}

/* ---- main ---- */

int main(int argc, char **argv)
{
    const char *mod = NULL, *fn = NULL;
    int targets = 0, verbose = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-t"))
            targets = 1;
        else if (!strcmp(argv[i], "-v"))
            verbose = 1;
        else if (!strcmp(argv[i], "-m") && i + 1 < argc)
            mod = argv[++i];
        else if (argv[i][0] == '-' || fn)
            usage();
        else
            fn = argv[i];
    }
    if (!fn) {
        printf("why: give a function: make why F=<function> [M=<module>]\n");
        return 1;
    }
    char *unit, *mname;
    int kind;
    find_unit(fn, mod, &unit, &mname, &kind);
    char *why_o = build_path("why", mname, unit, ".o"), *eu_o = build_path("eu-nm", mname, unit, ".o");
    if (targets) {
        printf("build/%s.elf %s %s\n", mname, why_o, eu_o);
        return 0;
    }

    module_t m;
    module_init(&m, mname);
    module_load(&m);
    func_t *f = module_func(&m, fn);
    if (!f || !f->has_raddr) {
        printf("why: %s is not a function of module %s (stale build? run make)\n", fn, mname);
        return 1;
    }
    image_t us = {0};
    if (!eu_image_load(&us, m.exe_path, m.vram, m.rom))
        die("%s: cannot read", m.exe_path);
    int ri = (f->raddr - us.vram) / 4, nr = f->rsize / 4;
    const uint32_t *r = us.w + ri;

    uint32_t *w, *mk;
    int n;
    printf("why %s (module %s, %s, %s)\n", fn, mname, unit, kind == 1 ? "C" : kind == 3 ? "draft" : "asm only");
    if (kind == 2) {
        printf("  no draft: the function is only INCLUDE_ASM\n");
        return 1;
    }
    if (!eu_obj_func(why_o, fn, &w, &mk, &n)) {
        printf("  %s has no %s: the unit did not compile (build/why/make.log)\n", why_o, fn);
        return 1;
    }

    /* ---- 1. US ---- */
    int npos, i0 = first_diff(w, mk, n, r, nr, &npos);
    cmp_t cu = eu_compare(w, mk, n, r, nr, 0);
    printf("\n1. US (2.7.2): ");
    if (cu.exact)
        printf("exact, %d words\n", nr);
    else {
        printf("%d of %d words differ (positional, as make diff), residue %d (LCS, as eucheck)%s\n", npos,
               n > nr ? n : nr, cu.ndiff, n != nr ? xasprintf("; ours %d words, US %d", n, nr) : "");
        printf("   first divergence at +0x%X:\n", 4 * i0);
        int from = i0 - 4 < 0 ? 0 : i0 - 4, big = n > nr ? n : nr;
        listing("ours", w, mk, n, "US", r, nr, f->raddr, from, i0 + 7 < big ? i0 + 7 : big);
    }

    /* ---- 2. EU ---- */
    printf("\n2. EU (cdk): ");
    char *eupath = eu_file(m.exe_path);
    image_t eu = {0};
    int have_eu = 0, eu_i = -1, eu_n = 0, same_as_us = 0, relinked = 0, rebuilt = 0;
    float ratio = 0;
    cmp_t ce = {0};
    int nosp_eu = -1, nosp_us = -1;
    uint32_t *we = NULL, *mke = NULL;
    int ne = 0;
    if (!eupath || !eu_image_load(&eu, eupath, m.vram, m.rom))
        printf("no EU file (%s)\n", eupath ? eupath : "-");
    else {
        rebuilt = us.n != eu.n || memcmp(us.w, eu.w, us.n * 4) != 0;
        cpf_t *cp = xcalloc(m.nfunc + 1, sizeof(cpf_t));
        int nu = 0, me = -1;
        for (int i = 0; i < m.nfunc; i++) {
            func_t *g = &m.funcs[i];
            if (!g->has_raddr || g->raddr < us.vram || (g->raddr - us.vram) / 4 + g->rsize / 4 > (uint32_t)us.n ||
                g->rsize < 4)
                continue;
            if (g == f)
                me = nu;
            cp[nu].name = g->name;
            cp[nu].us_i = (g->raddr - us.vram) / 4;
            cp[nu].us_n = g->rsize / 4;
            nu++;
        }
        /* eucheck searches the whole module (6 s for main); the function and its CP_NEAR neighbours on each
           side give the same chain around it in a fraction of that (WHY_FULLCP=1: the whole module). Only a
           neighbourhood whose every counterpart has the US bytes is searched again in full, as the test for
           a module relinked for EU needs every function. */
        int lo = 0, hi = nu;
        if (rebuilt && me >= 0 && !getenv("WHY_FULLCP")) {
            lo = me - CP_NEAR < 0 ? 0 : me - CP_NEAR;
            hi = me + CP_NEAR + 1 > nu ? nu : me + CP_NEAR + 1;
        }
        for (int pass = 0; pass < 2; pass++) {
            if (rebuilt)
                eu_counterparts(cp + lo, hi - lo, &us, &eu);
            else
                for (int u = 0; u < nu; u++) {
                    cp[u].eu_i = cp[u].us_i;
                    cp[u].eu_n = cp[u].us_n;
                    cp[u].ratio = 1;
                }
            int ncp = 0, nsame = 0;
            for (int u = lo; u < hi; u++)
                if (cp[u].eu_i >= 0) {
                    ncp++;
                    nsame += eu_retail_same(us.w + cp[u].us_i, cp[u].us_n, eu.w + cp[u].eu_i, cp[u].eu_n);
                }
            relinked = rebuilt && ncp && nsame == ncp;
            if (!relinked || (lo == 0 && hi == nu))
                break;
            lo = 0;
            hi = nu;
        }
        if (me >= 0 && cp[me].eu_i >= 0) {
            eu_i = cp[me].eu_i;
            eu_n = cp[me].eu_n;
            ratio = cp[me].ratio;
            same_as_us = eu_retail_same(r, nr, eu.w + eu_i, eu_n);
        }
        if (!rebuilt)
            printf("none: the EU file equals the US file (no second answer key)\n");
        else if (relinked)
            printf("none: the module was only relinked for EU (code = US, no second answer key)\n");
        else if (eu_i < 0)
            printf("no EU counterpart found\n");
        else if (!eu_obj_func(eu_o, fn, &we, &mke, &ne))
            printf("counterpart 0x%08X (ratio %.2f), but ours under cdk did not compile (build/why/make.log)\n",
                   eu.vram + 4 * eu_i, ratio);
        else {
            have_eu = 1;
            ce = eu_compare(we, mke, ne, eu.w + eu_i, eu_n, 1);
            nosp_eu = resid_nosp(we, mke, ne, eu.w + eu_i, eu_n);
            nosp_us = resid_nosp(w, mk, n, r, nr);
            char s[16];
            eu_cmp_str(s, sizeof(s), &ce);
            printf("counterpart 0x%08X (ratio %.2f%s): %s%s; with stack offsets masked %d words (US %d)\n",
                   eu.vram + 4 * eu_i, ratio, same_as_us ? ", EU bytes = US bytes" : "",
                   ce.exact ? "exact" : ce.slots ? "exact but for delay slots" : ce.frameonly ? "only stack offsets differ" : s,
                   ce.exact || ce.slots || ce.frameonly ? "" : xasprintf(" off of %d", ce.nwords), nosp_eu, nosp_us);
            if (!ce.exact) {
                int nd, e0 = first_diff(we, mke, ne, eu.w + eu_i, eu_n, &nd);
                if (e0 >= 0) {
                    char a[64] = "", b[64] = "";
                    if (e0 < ne)
                        disasm(we[e0], 4 * e0, a, sizeof(a));
                    if (e0 < eu_n)
                        disasm(eu.w[eu_i + e0], eu.vram + 4 * (eu_i + e0), b, sizeof(b));
                    printf("   first positional difference at +0x%X: ours@cdk %s | EU %s\n", 4 * e0, a, b);
                }
            }
        }
        free(cp);
    }
    /* the verdict */
    printf("   verdict: ");
    if (cu.exact)
        printf("ours matches US\n");
    else if (!have_eu)
        printf("no EU evidence\n");
    else if (ce.exact || ce.slots)
        printf("US-only residue -> 2.7.2 codegen: cdk compiles this source to EU's code, so the spelling is likely "
               "the original's; look at what 2.7.2 decides differently (registers, loops below)\n");
    else if (ce.frameonly || nosp_eu == 0)
        printf("EU differs only in stack offsets (%d words) -> the US residue (%d words) is 2.7.2 codegen; the "
               "frame is a separate question (5.)\n", ce.ndiff, cu.ndiff);
    else if (count_calls(we, ne) != count_calls(eu.w + eu_i, eu_n))
        printf("no clear EU signal: EU's code makes %d calls, ours under cdk %d, so EU's source changed here (EU off "
               "by %d words, US by %d)\n", count_calls(eu.w + eu_i, eu_n), count_calls(we, ne), ce.ndiff, cu.ndiff);
    else if (ce.ndiff > 4 * cu.ndiff + 16)
        printf("no clear EU signal: EU is off by %d words where US is off by %d; EU's source probably changed here "
               "(counterpart ratio %.2f)\n", ce.ndiff, cu.ndiff, ratio);
    else if (ce.nwords && 2 * ce.ndiff > ce.nwords)
        printf("residue in both, but EU is off by more than half (%d of %d): no clear EU signal (counterpart "
               "ratio %.2f)\n", ce.ndiff, ce.nwords, ratio);
    else
        printf("residue in US and EU (%d and %d words%s) -> source spelling: the same source gives both "
               "compilers' differences\n", cu.ndiff, ce.ndiff, cu.ndiff == ce.ndiff ? ", the same size" : "");

    /* ---- 3. registers ---- */
    printf("\n3. Registers (ours under 2.7.2; retail: the register US uses in its place)\n");
    for (int i = 0; i < MAXP; i++)
        P[i].var = -1;
    char *greg = dump_section(build_path("why", mname, unit, ".i.greg"), fn);
    char *lreg = dump_section(build_path("why", mname, unit, ".i.lreg"), fn);
    char *gs = (char *)read_file(build_path("why", mname, unit, ".g.s"), NULL);
    char *s0 = (char *)read_file(build_path("why", mname, unit, ".s"), NULL);
    if (!greg || !lreg || !gs || !s0)
        printf("  dumps missing (%s)\n", build_path("why", mname, unit, ".i.greg"));
    else {
        parse_lreg(lreg);
        parse_greg(greg);
        parse_sdb(gs, fn);
        match_vars();
        /* the -g compile must give the same code */
        strvec_t a = insn_lines(gs, fn), b = insn_lines(s0, fn);
        int same = a.n == b.n;
        for (int i = 0; i < a.n && same; i++)
            same = !strcmp(a.v[i], b.v[i]);
        if (!same)
            printf("  warning: the -g compile gives other code (%d against %d lines): the variable homes come "
                   "from it\n", a.n, b.n);
        /* the allocation order against the priorities */
        int bad = 0, prev = 1 << 30;
        for (int k = 1; k <= g_norder; k++)
            for (int q = 64; q < MAXP; q++)
                if (P[q].order == k) {
                    if (P[q].pri > prev)
                        bad++;
                    prev = P[q].pri;
                }
        if (bad)
            printf("  note: %d places where the dump's allocation order does not follow the computed priority "
                   "(a multi-word pseudo?)\n", bad);

        /* ours against retail, aligned on opcodes: which retail register stands where ours has each one */
        int *ia = xcalloc(n + 1, sizeof(int)), *ib = xcalloc(n + 1, sizeof(int));
        int na = align_ops(w, n, r, nr, ia, ib);
        static int cnt[32][32], tot[32];
        for (int k = 0; k < na; k++) {
            int fa[4], fb[4];
            int ka = gpr_fields(w[ia[k]], fa), kb = gpr_fields(r[ib[k]], fb);
            for (int q = 0; q < ka && q < kb; q++) {
                cnt[fa[q]][fb[q]]++;
                tot[fa[q]]++;
            }
        }
        int maps[32];
        for (int h = 0; h < 32; h++) {
            maps[h] = -1;
            int best = -1;
            for (int q = 0; q < 32; q++)
                if (cnt[h][q] > best) {
                    best = cnt[h][q];
                    maps[h] = q;
                }
            if (!tot[h])
                maps[h] = -1;
        }
        printf("  aligned %d of %d instructions on opcodes\n", na, n);
        /* at the first divergence */
        if (!cu.exact && i0 >= 0 && i0 < n && i0 < nr) {
            int fa[4], fb[4];
            if (eu_mop(w[i0]) == eu_mop(r[i0])) {
                int ka = gpr_fields(w[i0], fa), kb = gpr_fields(r[i0], fb), any = 0;
                for (int q = 0; q < ka && q < kb; q++)
                    if (fa[q] != fb[q]) {
                        char *x = names_in(fa[q]), *y = names_in(fb[q]);
                        printf("  at +0x%X: ours $%s [%s] where US has $%s [ours: %s]\n", 4 * i0, regname[fa[q]], x,
                               regname[fb[q]], y);
                        free(x);
                        free(y);
                        any = 1;
                    }
                if (!any)
                    printf("  at +0x%X: the same registers; an immediate or offset differs\n", 4 * i0);
            } else
                printf("  at +0x%X: a different instruction (schedule or selection), not a register choice\n",
                       4 * i0);
        }
        /* the registers that do not map to themselves */
        int nmis = 0;
        for (int h = 1; h < 32; h++)
            if (maps[h] >= 0 && maps[h] != h && h != 29 && h != 28) {
                char *x = names_in(h);
                printf("  %s$%s -> US $%s in %d of %d aligned uses (%s)\n", nmis ? "" : "register map: ",
                       regname[h], regname[maps[h]], cnt[h][maps[h]], tot[h], x);
                free(x);
                nmis++;
            }
        if (!nmis)
            printf("  every register maps to itself over the function (by its most frequent counterpart)\n");
        /* every aligned instruction whose registers differ */
        int nrd = 0;
        for (int k = 0; k < na; k++) {
            int fa[4], fb[4];
            int ka = gpr_fields(w[ia[k]], fa), kb = gpr_fields(r[ib[k]], fb);
            char d[96] = "";
            size_t dn = 0;
            for (int q = 0; q < ka && q < kb; q++)
                if (fa[q] != fb[q])
                    dn += snprintf(d + dn, sizeof(d) - dn, " $%s/$%s", regname[fa[q]], regname[fb[q]]);
            if (!dn)
                continue;
            if (nrd < 12) {
                char a[64];
                disasm(w[ia[k]], 4 * ia[k], a, sizeof(a));
                printf("  %s +0x%-4X %-36s ours/US:%s\n", nrd ? "   " : "aligned, registers differ:\n     ", 4 * ia[k],
                       a, d);
            }
            nrd++;
        }
        if (nrd > 12)
            printf("     ... %d more\n", nrd - 12);
        /* who hands out the registers that differ: global-alloc (an allocno got it) or local-alloc only */
        if (nrd) {
            int dset[32] = {0}, nglob = 0;
            for (int k = 0; k < na; k++) {
                int fa[4], fb[4];
                int ka = gpr_fields(w[ia[k]], fa), kb = gpr_fields(r[ib[k]], fb);
                for (int q = 0; q < ka && q < kb; q++)
                    if (fa[q] != fb[q])
                        dset[fa[q]] = dset[fb[q]] = 1;
            }
            printf("  the registers that differ hold:");
            int nreg = 0;
            for (int h = 1; h < 32; h++)
                if (dset[h]) {
                    char held[160] = "";
                    size_t hn = 0;
                    for (int q = 64; q < MAXP; q++)
                        if (P[q].order && P[q].hard == h && P[q].user && P[q].var >= 0 && hn + 40 < sizeof(held))
                            hn += snprintf(held + hn, sizeof(held) - hn, "%s%s", hn ? "," : "", V[P[q].var].name);
                    nreg++;
                    nglob += hn > 0;
                    printf(" $%s [%s]", regname[h], hn ? held : "temporaries");
                }
            printf("\n   -> %s\n", nglob == nreg ? "named variables from global-alloc: its order (the priorities below) "
                                                   "decides who gets which"
                                 : nglob ? "named variables and temporaries: partly global-alloc's order, partly the "
                                           "temporaries' (local-alloc, operand ties)"
                                         : "temporaries only: local-alloc's choice or an operand tie (which operand "
                                           "a result is tied to), not the variables' priorities");
        }

        /* the variables */
        printf("  %-12s %6s %-9s %-6s %5s %5s %5s %7s %s\n", "variable", "pseudo", "ours", "US", "uses", "live",
               "calls", "prio", "global-alloc order");
        int *ord = xcalloc(g_nvar + 1, sizeof(int)), no = 0;
        for (int pass = 0; pass < 3; pass++)
            for (int i = 0; i < g_nvar; i++) {
                int p = V[i].pseudo, cls = p && P[p].order ? 0 : p && P[p].seen ? 1 : 2;
                if (cls == pass)
                    ord[no++] = i;
            }
        for (int pass = 0; pass < 1; pass++) {
            /* globals in allocation order */
            for (int a1 = 0; a1 < no; a1++)
                for (int a2 = a1 + 1; a2 < no; a2++) {
                    int p1 = V[ord[a1]].pseudo, p2 = V[ord[a2]].pseudo;
                    if (p1 && p2 && P[p1].order && P[p2].order && P[p2].order < P[p1].order) {
                        int t = ord[a1];
                        ord[a1] = ord[a2];
                        ord[a2] = t;
                    }
                }
        }
        /* the copies of an inline helper's variables (three or more of one name, none off): one line */
        int *copies = xcalloc(no + 1, sizeof(int));
        for (int k = 0; k < no; k++) {
            int c = 0, off = 0, first = -1;
            for (int q = 0; q < no; q++)
                if (!strcmp(V[ord[q]].name, V[ord[k]].name)) {
                    var_t *u = &V[ord[q]];
                    c++;
                    off |= var_inreg(u) && u->val < 32 && maps[u->val] >= 0 && maps[u->val] != u->val;
                    if (first < 0)
                        first = q;
                }
            copies[k] = c >= 3 && !off ? (first == k ? c : -1) : 0;
        }
        for (int k = 0; k < no; k++) {
            var_t *v = &V[ord[k]];
            int p = v->pseudo;
            if (copies[k] < 0)
                continue;
            if (copies[k] > 0) {
                int lo = 1 << 30, hi = 0;
                for (int q = 0; q < no; q++)
                    if (!strcmp(V[ord[q]].name, v->name) && V[ord[q]].pseudo && P[V[ord[q]].pseudo].order) {
                        int o = P[V[ord[q]].pseudo].order;
                        lo = o < lo ? o : lo;
                        hi = o > hi ? o : hi;
                    }
                char *nm = xasprintf("%s (x%d)", v->name, copies[k]);
                printf("  %-12s %6s %-9s %-6s %5s %5s %5s %7s %s\n", nm, "", "same", "as US", "", "", "", "",
                       hi ? xasprintf("#%d..#%d of %d (copies of an inline helper's variable)", lo, hi, g_norder)
                          : "(copies of an inline helper's variable)");
                free(nm);
                continue;
            }
            char home[24], ret[16] = "", pseudo[12] = "-", uses[8] = "", live[8] = "", calls[8] = "", pri[12] = "",
                                order[40] = "";
            if (var_inreg(v))
                snprintf(home, sizeof(home), "$%s", v->val >= 0 && v->val < 32 ? regname[v->val] : "?");
            else
                snprintf(home, sizeof(home), "sp+0x%X", (g_gframe + v->val) & 0xFFFF);
            if (var_inreg(v) && v->val >= 0 && v->val < 32 && maps[v->val] >= 0)
                snprintf(ret, sizeof(ret), "$%s", regname[maps[v->val]]);
            int mark = var_inreg(v) && v->val < 32 && maps[v->val] >= 0 && maps[v->val] != v->val;
            if (p) {
                snprintf(pseudo, sizeof(pseudo), "%d", p);
                if (P[p].seen) {
                    snprintf(uses, sizeof(uses), "%d", P[p].refs);
                    snprintf(live, sizeof(live), "%d", P[p].live);
                    snprintf(calls, sizeof(calls), "%d", P[p].calls);
                    if (P[p].order)
                        snprintf(pri, sizeof(pri), "%d", P[p].pri);
                }
                if (P[p].order)
                    snprintf(order, sizeof(order), "#%d of %d", P[p].order, g_norder);
                else if (P[p].seen && P[p].block >= 0)
                    snprintf(order, sizeof(order), "local-alloc (block %d)", P[p].block);
            } else
                snprintf(order, sizeof(order), "(no pseudo matched)");
            printf("%c %-12s %6s %-9s %-6s %5s %5s %5s %7s %s\n", mark ? '*' : ' ', v->name, pseudo, home, ret, uses,
                   live, calls, pri, order);
        }
        free(ord);
        free(copies);
        /* the global allocnos competing for the registers that do not line up */
        if (nmis) {
            printf("  global-alloc order for the registers that differ (pseudo -> ours, prio):\n   ");
            int col = 0;
            for (int k = 1; k <= g_norder; k++)
                for (int q = 64; q < MAXP; q++)
                    if (P[q].order == k && P[q].hard >= 0 && P[q].hard < 32 && maps[P[q].hard] >= 0 &&
                        maps[P[q].hard] != P[q].hard) {
                        char *x = xasprintf(" #%d %s->$%s %d", k, pseudo_name(q), regname[P[q].hard], P[q].pri);
                        if (col + strlen(x) > 100) {
                            printf("\n   ");
                            col = 0;
                        }
                        printf("%s", x);
                        col += strlen(x);
                        free(x);
                    }
            printf("\n");
        }
        free(ia);
        free(ib);
    }

    /* ---- 4. loops ---- */
    printf("\n4. Loops (cc1 -dL)\n");
    loop_report(dump_section(build_path("why", mname, unit, ".i.loop"), fn));

    /* ---- 5. frame ---- */
    int fo = eu_frame_of(w, n), fu = eu_frame_of(r, nr), gu = eu_stack_gap(r, nr);
    printf("\n5. Frame: ours %d, US %d", fo, fu);
    int fe = -1, foe = -1, ge = -1;
    if (eu_i >= 0 && rebuilt && !relinked) {
        fe = eu_frame_of(eu.w + eu_i, eu_n);
        ge = eu_stack_gap(eu.w + eu_i, eu_n);
        printf(" | EU %d", fe);
        if (have_eu) {
            foe = eu_frame_of(we, ne);
            printf(", ours@cdk %d", foe);
        }
    }
    printf("; unread bytes US %d%s\n", gu, ge >= 0 ? xasprintf(", EU %d", ge) : "");
    int dus = fo - fu, deu = have_eu ? foe - fe : 0;
    if (dus < 0) {
        const char *c = eu_short_class(dus, deu, have_eu);
        printf("   ours is %d bytes short under 2.7.2%s: %s (make eucheck's class; source = the room is in the "
               "original source, artefact = a 2.7.2 phantom slot of this spelling, mixed = some of each)\n",
               -dus, have_eu ? xasprintf(", %d under cdk", -deu) : "", c ? c : "-");
    } else if (dus > 0)
        printf("   ours is %d bytes larger under 2.7.2%s\n", dus, have_eu ? xasprintf(", %+d under cdk", deu) : "");
    else if (have_eu && deu)
        printf("   equal under 2.7.2, but %+d bytes under cdk\n", deu);
    else
        printf("   the frames agree\n");
    if (dus >= 0 && gu >= 8)
        printf("   US leaves %d bytes unread (eucheck's gap class: %s)\n", gu,
               eu_gap_class(gu, ge, eu_i >= 0 && rebuilt && !relinked));

    if (verbose) {
        printf("\nours | US\n");
        listing("ours", w, mk, n, "US", r, nr, f->raddr, 0, n > nr ? n : nr);
        if (have_eu) {
            printf("\nours@cdk | EU\n");
            listing("ours@cdk", we, mke, ne, "EU", eu.w + eu_i, eu_n, eu.vram + 4 * eu_i, 0, ne > eu_n ? ne : eu_n);
        }
    }
    return 0;
}
