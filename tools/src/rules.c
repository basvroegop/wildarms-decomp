/* rules.c -- the decomp-code-rules checker: the [match] rows of R1, R2, R4, R17, R18 and the
   advisory findings R7, R25, R33, R35, R37 (catalogue: "Making [match] mechanical").

   Each check is deliberately narrow, so genuine code passes: hardware volatile with a
   "// volatile: <evidence>" note, empty loop bodies, "case X: ;", SDK headers (include/psyq/) taken
   verbatim, and the parking mechanism (INCLUDE_ASM, NON_MATCHING branches, include/include_asm.h). */
#include "common.h"

#include <ctype.h>
#include <regex.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Findings                                                            */

static ruleset_t *g_rs;
static map_t g_typedefs; /* typedef names seen in any file */

static void add(const srcfile_t *f, int line, const char *rule, int is_match, const char *func,
                const char *subject, const char *fmt, ...)
{
    ruleset_t *rs = g_rs;
    if (f->is_sdk)
        return; /* SDK headers (include/psyq/) are vendor material: never a finding of ours */
    if (rs->nf == rs->cap) {
        rs->cap = rs->cap ? rs->cap * 2 : 256;
        rs->f = xrealloc(rs->f, rs->cap * sizeof(finding_t));
    }
    finding_t *x = &rs->f[rs->nf++];
    x->file = f->path;
    x->line = line;
    x->rule = rule;
    x->is_match = is_match;
    x->func = func;
    x->subject = subject ? xstrdup(subject) : NULL;
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    x->msg = xmalloc(n + 1);
    va_start(ap, fmt);
    vsnprintf(x->msg, n + 1, fmt, ap);
    va_end(ap);
}

/* ------------------------------------------------------------------ */
/* Token helpers                                                       */

static char *tstr(const tok_t *t) { return xstrndup(t->s, t->len); }

/* Tokens [s, e) joined by single spaces; token `skip` replaced by "@"; [..] contents dropped if dims. */
static char *tokjoin(const tok_t *T, int s, int e, int skip, int drop_dims)
{
    size_t cap = 64, n = 0;
    char *b = xmalloc(cap);
    b[0] = 0;
    int in_dim = 0;
    for (int i = s; i < e; i++) {
        const char *p = T[i].s;
        int len = T[i].len;
        if (drop_dims) {
            if (tok_is(&T[i], "["))
                in_dim++;
            else if (tok_is(&T[i], "]"))
                in_dim--;
            else if (in_dim)
                continue;
        }
        if (i == skip) {
            p = "@";
            len = 1;
        }
        if (n + len + 2 > cap) {
            cap = (n + len + 2) * 2;
            b = xrealloc(b, cap);
        }
        if (n)
            b[n++] = ' ';
        memcpy(b + n, p, len);
        n += len;
        b[n] = 0;
    }
    return b;
}

static int in_set(const tok_t *t, const char *const *set)
{
    for (int i = 0; set[i]; i++)
        if (tok_is(t, set[i]))
            return 1;
    return 0;
}

static const char *const k_storage[] = {"typedef", "extern", "static", "auto", "register", "inline",
                                        "__inline__", "__inline", "__extension__", NULL};
static const char *const k_type[] = {"void", "char", "short", "int", "long", "float", "double",
                                     "signed", "unsigned", "__signed__", NULL};
static const char *const k_qual[] = {"const", "volatile", "__const", "__volatile__", NULL};
static const char *const k_asm[] = {"asm", "__asm", "__asm__", NULL};
static const char *const k_byte[] = {"char", "u8", "s8", "u_char", "BYTE", "UBYTE", "uint8", "uint8_t",
                                     "int8", "int8_t", "uchar", NULL};

static int td_has(const tok_t *t)
{
    char buf[128];
    if (t->len >= (int)sizeof(buf))
        return 0;
    memcpy(buf, t->s, t->len);
    buf[t->len] = 0;
    return map_has(&g_typedefs, buf);
}

static int is_operand_end(const tok_t *t)
{
    return t->kind == T_ID || t->kind == T_NUM || t->kind == T_STR || t->kind == T_CHR ||
           tok_is(t, ")") || tok_is(t, "]") || tok_is(t, "++") || tok_is(t, "--");
}

/* Matching brackets for a token range that structure() did not see (macro bodies). */
static void compute_match(tok_t *T, int s, int e)
{
    int st[256], sp = 0;
    for (int i = s; i < e; i++) {
        T[i].match = -1;
        if (tok_is(&T[i], "(") || tok_is(&T[i], "[") || tok_is(&T[i], "{")) {
            if (sp < 256)
                st[sp++] = i;
        } else if ((tok_is(&T[i], ")") || tok_is(&T[i], "]") || tok_is(&T[i], "}")) && sp) {
            int o = st[--sp];
            T[o].match = i;
            T[i].match = o;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Declarations                                                        */

typedef struct {
    int name;        /* token of the declared name, -1 when abstract */
    int s, e;        /* declarator tokens, initializer excluded */
    int is_func;     /* name directly followed by '(' */
    int nptr;
    int vol_obj;     /* the declared object itself is volatile */
    int vol_any;
} dcl_t;

typedef struct {
    int ss, se;      /* specifier tokens */
    int is_typedef, is_extern, has_type, vol_spec;
    int agg, agg_open; /* struct/union/enum keyword and its body '{', or -1 */
    int nd;
    dcl_t d[32];
} decl_t;

/* Parse [s, e) as a declaration. strict: an unknown identifier is a type only if it is a typedef. */
static int parse_decl(const tok_t *T, int s, int e, int strict, decl_t *D)
{
    memset(D, 0, sizeof(*D));
    D->agg = D->agg_open = -1;
    int i = s, storage = 0;
    while (i < e) {
        const tok_t *t = &T[i];
        if (in_set(t, k_storage)) {
            storage = 1;
            D->is_typedef |= tok_is(t, "typedef");
            D->is_extern |= tok_is(t, "extern");
            i++;
        } else if (in_set(t, k_type)) {
            D->has_type = 1;
            i++;
        } else if (in_set(t, k_qual)) {
            if (tok_is(t, "volatile") || tok_is(t, "__volatile__"))
                D->vol_spec = 1;
            i++;
        } else if (tok_is(t, "struct") || tok_is(t, "union") || tok_is(t, "enum")) {
            D->has_type = 1;
            D->agg = i++;
            if (i < e && T[i].kind == T_ID)
                i++;
            if (i < e && tok_is(&T[i], "{") && T[i].match > i && T[i].match < e) {
                D->agg_open = i;
                i = T[i].match + 1;
            }
        } else if (tok_is(t, "__attribute__")) {
            i++;
            if (i < e && tok_is(&T[i], "(") && T[i].match > i)
                i = T[i].match + 1;
        } else if (t->kind == T_ID && !D->has_type &&
                   (td_has(t) ||
                    (!strict && i + 1 < e && (T[i + 1].kind == T_ID || tok_is(&T[i + 1], "*"))))) {
            D->has_type = 1;
            i++;
        } else {
            break;
        }
    }
    D->ss = s;
    D->se = i;
    if (!D->has_type && !storage)
        return 0;
    while (i < e && D->nd < 32) {
        int ds = i, de = i;
        while (de < e && !tok_is(&T[de], ",")) {
            if ((tok_is(&T[de], "(") || tok_is(&T[de], "[") || tok_is(&T[de], "{")) && T[de].match > de)
                de = T[de].match;
            de++;
        }
        int eq = ds;
        while (eq < de && !tok_is(&T[eq], "=")) {
            if ((tok_is(&T[eq], "(") || tok_is(&T[eq], "[")) && T[eq].match > eq)
                eq = T[eq].match;
            eq++;
        }
        dcl_t *d = &D->d[D->nd++];
        memset(d, 0, sizeof(*d));
        d->name = -1;
        d->s = ds;
        d->e = eq;
        int vol_after = 0;
        for (int k = ds; k < eq; k++) {
            const tok_t *t = &T[k];
            if (tok_is(t, "*")) {
                if (d->name < 0) {
                    d->nptr++;
                    vol_after = 0;
                }
            } else if (tok_is(t, "volatile") || tok_is(t, "__volatile__")) {
                d->vol_any = 1;
                if (d->name < 0 && d->nptr)
                    vol_after = 1;
            } else if (t->kind == T_ID && d->name < 0 && !in_set(t, k_qual) && !tok_is(t, "__attribute__")) {
                d->name = k;
                d->is_func = k + 1 < eq && tok_is(&T[k + 1], "(");
            }
        }
        d->vol_any |= D->vol_spec;
        d->vol_obj = (D->vol_spec && d->nptr == 0) || vol_after;
        i = de < e ? de + 1 : e;
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/* Per-function index: identifiers used, casts                          */

typedef struct {
    srcfile_t *f;
    int idx;
    map_t ids;
} fninfo_t;

static fninfo_t *g_fi;
static int g_nfi;
static map_t g_fi_by_key; /* "path:name" -> fninfo_t* */

static void index_functions(ruleset_t *rs)
{
    int total = 0;
    for (int i = 0; i < rs->nfiles; i++)
        total += rs->files[i]->nfn;
    g_fi = xcalloc(total, sizeof(fninfo_t));
    for (int i = 0; i < rs->nfiles; i++) {
        srcfile_t *f = rs->files[i];
        for (int k = 0; k < f->nfn; k++) {
            fninfo_t *fi = &g_fi[g_nfi++];
            fi->f = f;
            fi->idx = k;
            cfunc_t *cf = &f->fn[k];
            for (int t = cf->head; t <= cf->close && t < f->ntok; t++)
                if (f->tok[t].kind == T_ID) {
                    char *s = tstr(&f->tok[t]);
                    map_put(&fi->ids, s, (void *)1);
                    free(s);
                }
            char *key = xasprintf("%s:%s", f->path, cf->name);
            map_put(&g_fi_by_key, key, fi);
            free(key);
        }
    }
}

/* A comment containing `needle` on `line`, or standing on its own line(s) right above it
   (a trailing comment of the previous line belongs to that line, not to this one). */
static int note_near(const srcfile_t *f, int line, const char *needle)
{
    for (int i = 0; i < f->ncom; i++) {
        const comment_t *c = &f->com[i];
        int here = c->line <= line && c->endline >= line;
        int above = c->endline == line - 1;
        if (above) {
            const char *p = f->text + c->off;
            while (p > f->text && (p[-1] == ' ' || p[-1] == '\t'))
                p--;
            above = p == f->text || p[-1] == '\n';
        }
        if ((here || above) && strstr(c->text, needle))
            return 1;
    }
    return 0;
}

/* A "volatile:" note that cites surviving source, "<file>.c:<line>" or "<file>.h:<line>" (any case):
   the only evidence that admits a volatile local (AGENTS.md, R17 and surviving source) */
static int note_cites_source(const srcfile_t *f, int line)
{
    for (int i = 0; i < f->ncom; i++) {
        const comment_t *c = &f->com[i];
        int here = c->line <= line && c->endline >= line;
        int above = c->endline == line - 1;
        if (above) {
            const char *p = f->text + c->off;
            while (p > f->text && (p[-1] == ' ' || p[-1] == '\t'))
                p--;
            above = p == f->text || p[-1] == '\n';
        }
        const char *v = (here || above) ? strstr(c->text, "volatile:") : NULL;
        if (!v)
            continue;
        for (const char *q = v; *q; q++) {
            if (q[0] != '.' || !strchr("cChH", q[1]) || q[2] != ':' || !isdigit((unsigned char)q[3]))
                continue;
            if (q > v && (isalnum((unsigned char)q[-1]) || q[-1] == '_'))
                return 1;
        }
    }
    return 0;
}

/* The program a file belongs to on its own: the directory under src/ or include/ when it names one
   module (boot, opening, ut0, cdefNN, cdgdNN, cdstgNNN), else NULL (main's and other shared files,
   which every program may include). Globals of two different programs never meet in one link, and
   the overlays reuse each other's addresses, so R2 compares them only within one program. */
static int module_of(const char *path, char *out, size_t n)
{
    const char *p = strstr(path, "src/");
    const char *q = strstr(path, "include/");
    if (q && (!p || q < p))
        p = q + 8;
    else if (p)
        p += 4;
    else
        return 0;
    const char *e = strchr(p, '/');
    if (!e || (size_t)(e - p) >= n)
        return 0;
    memcpy(out, p, e - p);
    out[e - p] = 0;
    static const struct { const char *pre; int digits; } k[] = {
        {"boot", 0}, {"opening", 0}, {"ut", 1}, {"cdef", 2}, {"cdgd", 2}, {"cdstg", 3}};
    for (size_t i = 0; i < sizeof k / sizeof k[0]; i++) {
        size_t l = strlen(k[i].pre);
        if (strncmp(out, k[i].pre, l) != 0 || strlen(out) != l + k[i].digits)
            continue;
        int ok = 1;
        for (const char *c = out + l; *c; c++)
            ok &= isdigit((unsigned char)*c) != 0;
        if (ok)
            return 1;
    }
    return 0;
}

static int other_programs(const char *pa, const char *pb)
{
    char ma[32], mb[32];
    return module_of(pa, ma, sizeof ma) && module_of(pb, mb, sizeof mb) && strcmp(ma, mb) != 0;
}

/* ------------------------------------------------------------------ */
/* R1 and R2 indexes                                                   */

typedef struct {
    const srcfile_t *f;
    int line;
    char *key;    /* "struct TAG" or typedef name */
    char *subject;
    char *body;
} tdef_t;

typedef struct {
    const srcfile_t *f;
    int line;
    strvec_t names;   /* tag and typedef names */
    strvec_t members; /* normalized member declarations */
    int is_union;
} agg_t;

typedef struct {
    const srcfile_t *f;
    int line;
    char *name;
    char *type;
    int is_extern;
} gdecl_t;

static tdef_t *g_td;
static int g_ntd, g_ctd;
static agg_t *g_agg;
static int g_nagg, g_cagg;
static gdecl_t *g_gd;
static int g_ngd, g_cgd;
static map_t g_tagkw; /* tag -> "struct"/"union"/"enum" (first seen) */

static void push_tdef(const srcfile_t *f, int line, const char *key, const char *subject, char *body)
{
    if (g_ntd == g_ctd) {
        g_ctd = g_ctd ? g_ctd * 2 : 128;
        g_td = xrealloc(g_td, g_ctd * sizeof(tdef_t));
    }
    tdef_t *t = &g_td[g_ntd++];
    t->f = f;
    t->line = line;
    t->key = xstrdup(key);
    t->subject = xstrdup(subject);
    t->body = body;
}

static void push_gdecl(const srcfile_t *f, int line, char *name, char *type, int is_extern)
{
    if (g_ngd == g_cgd) {
        g_cgd = g_cgd ? g_cgd * 2 : 128;
        g_gd = xrealloc(g_gd, g_cgd * sizeof(gdecl_t));
    }
    gdecl_t *g = &g_gd[g_ngd++];
    g->f = f;
    g->line = line;
    g->name = name;
    g->type = type;
    g->is_extern = is_extern;
}

/* Members of the aggregate body at '{' index o. */
static void agg_members(const srcfile_t *f, int o, strvec_t *out)
{
    const tok_t *T = f->tok;
    int c = T[o].match;
    int s = o + 1;
    for (int i = o + 1; i <= c; i++) {
        if (i < c && (tok_is(&T[i], "{") || tok_is(&T[i], "(") || tok_is(&T[i], "[")) && T[i].match > i) {
            i = T[i].match;
            continue;
        }
        if (i == c || tok_is(&T[i], ";")) {
            if (i > s) {
                decl_t D;
                if (parse_decl(T, s, i, 0, &D) && D.nd) {
                    char *spec = tokjoin(T, D.ss, D.se, -1, 0);
                    for (int k = 0; k < D.nd; k++) {
                        char *dc = tokjoin(T, D.d[k].s, D.d[k].e, -1, 0);
                        char *m = xasprintf("%s %s", spec, dc);
                        sv_push(out, m);
                        free(m);
                        free(dc);
                    }
                    free(spec);
                }
            }
            s = i + 1;
        }
    }
}

/* Aggregates, typedefs, tag keywords and file-scope object declarations of one file. */
static void index_types(srcfile_t *f)
{
    const tok_t *T = f->tok;
    for (int i = 0; i + 1 < f->ntok; i++) {
        if ((tok_is(&T[i], "struct") || tok_is(&T[i], "union") || tok_is(&T[i], "enum")) && T[i + 1].kind == T_ID) {
            char *tag = tstr(&T[i + 1]);
            char *kw = tstr(&T[i]);
            const char *prev = map_get(&g_tagkw, tag);
            if (!prev)
                map_put(&g_tagkw, tag, kw);
            else if (strcmp(prev, kw) != 0)
                add(f, T[i].line, "R1", 1, T[i].fn >= 0 ? f->fn[T[i].fn].name : NULL, tag,
                    "tag '%s' used as '%s' here but as '%s' elsewhere", tag, kw, prev);
            free(tag);
        }
    }
    /* Aggregate bodies anywhere. */
    for (int i = 0; i < f->ntok; i++) {
        if (!tok_is(&T[i], "{") || T[i].brace != BR_AGG || T[i].match <= i)
            continue;
        /* "struct TAG {" or "struct {" */
        int kwi = T[i - 1].kind == T_ID && i >= 2 &&
                          (tok_is(&T[i - 2], "struct") || tok_is(&T[i - 2], "union") || tok_is(&T[i - 2], "enum"))
                      ? i - 2
                      : i - 1;
        if (tok_is(&T[kwi], "enum"))
            continue;
        if (g_nagg == g_cagg) {
            g_cagg = g_cagg ? g_cagg * 2 : 128;
            g_agg = xrealloc(g_agg, g_cagg * sizeof(agg_t));
        }
        agg_t *a = &g_agg[g_nagg++];
        memset(a, 0, sizeof(*a));
        a->f = f;
        a->line = T[i].line;
        a->is_union = tok_is(&T[kwi], "union");
        if (kwi == i - 2) {
            char *tag = tstr(&T[i - 1]);
            sv_push(&a->names, tag);
            char *key = xasprintf("%s %s", a->is_union ? "union" : "struct", tag);
            push_tdef(f, T[i].line, key, tag, tokjoin(T, i, T[i].match + 1, -1, 0));
            free(key);
            free(tag);
        }
        agg_members(f, i, &a->members);
    }
    /* File-scope declarations. */
    int i = 0;
    while (i < f->ntok) {
        if (T[i].fn >= 0) {
            int c = f->fn[T[i].fn].close;
            i = c > i ? c + 1 : i + 1;
            continue;
        }
        int s = i, e = i;
        while (e < f->ntok && T[e].fn < 0 && !tok_is(&T[e], ";")) {
            if ((tok_is(&T[e], "(") || tok_is(&T[e], "[") || tok_is(&T[e], "{")) && T[e].match > e)
                e = T[e].match;
            e++;
        }
        if (e < f->ntok && T[e].fn >= 0) { /* not a declaration: let the loop reach the function */
            i = e;
            continue;
        }
        decl_t D;
        if (parse_decl(T, s, e, 0, &D)) {
            for (int k = 0; k < D.nd; k++) {
                dcl_t *d = &D.d[k];
                if (d->name < 0)
                    continue;
                char *name = tstr(&T[d->name]);
                if (D.is_typedef) {
                    char *spec = tokjoin(T, D.ss, D.se, -1, 0);
                    /* drop the leading "typedef" so the body is the type itself */
                    char *dc = tokjoin(T, d->s, d->e, d->name, 1);
                    char *body = xasprintf("%s %s", spec, dc);
                    push_tdef(f, T[d->name].line, name, name, body);
                    free(spec);
                    free(dc);
                    if (D.agg_open >= 0)
                        for (int a = g_nagg - 1; a >= 0; a--)
                            if (g_agg[a].f == f && g_agg[a].line == T[D.agg_open].line) {
                                sv_push(&g_agg[a].names, name);
                                break;
                            }
                    free(name);
                } else if (!d->is_func) {
                    /* type without storage class words */
                    size_t cap = 64, n = 0;
                    char *ty = xmalloc(cap);
                    ty[0] = 0;
                    for (int t = D.ss; t < D.se; t++) {
                        if (in_set(&T[t], k_storage))
                            continue;
                        char *w = tokjoin(T, t, t + 1, -1, 0);
                        size_t wl = strlen(w);
                        if (n + wl + 2 > cap) {
                            cap = (n + wl + 2) * 2;
                            ty = xrealloc(ty, cap);
                        }
                        n += sprintf(ty + n, "%s%s", n ? " " : "", w);
                        free(w);
                    }
                    char *dc = tokjoin(T, d->s, d->e, d->name, 1);
                    char *full = xasprintf("%s %s", ty, dc);
                    free(ty);
                    free(dc);
                    push_gdecl(f, T[d->name].line, name, full, D.is_extern);
                } else {
                    free(name);
                }
            }
        }
        i = e + 1;
    }
}

static void check_r1_r2(ruleset_t *rs)
{
    /* R1: one name, two files, different bodies. */
    map_t seen = {0};
    for (int i = 0; i < g_ntd; i++) {
        tdef_t *a = &g_td[i];
        for (int j = 0; j < i; j++) {
            tdef_t *b = &g_td[j];
            if (b->f == a->f || strcmp(a->key, b->key) != 0 || strcmp(a->body, b->body) == 0)
                continue;
            if (other_programs(a->f->path, b->f->path))
                continue; /* two programs, never linked together */
            if (a->f->is_sdk && b->f->is_sdk)
                continue; /* the SDK's own headers are vendor material, not reconstructed source */
            if (map_has(&seen, a->key))
                break;
            map_put(&seen, a->key, (void *)1);
            if (a->f->is_sdk) { /* report on our side of an SDK clash */
                tdef_t *t = a; a = b; b = t;
            }
            add(a->f, a->line, "R1", 1, NULL, a->subject, "type '%s' is also defined in %s:%d with a different body",
                a->key, b->f->path, b->line);
            break;
        }
    }
    /* R1: a struct whose fields copy a prefix of another struct's, read through a cast. */
    for (int a = 0; a < g_nagg; a++) {
        agg_t *A = &g_agg[a];
        if (!A->members.n || !A->names.n)
            continue;
        /* A prefix of one or two members named only by offset (unk_0, unk_2) is shared by chance
           with any struct that starts with the same types: the names say nothing about kinship. */
        if (A->members.n <= 2) {
            int named = 0;
            for (int k = 0; k < A->members.n; k++) {
                const char *m = A->members.v[k], *u = strstr(m, "unk_");
                if (!u || (u > m && (isalnum((unsigned char)u[-1]) || u[-1] == '_')))
                    named = 1;
            }
            if (!named)
                continue;
        }
        for (int b = 0; b < g_nagg; b++) {
            agg_t *B = &g_agg[b];
            if (a == b || B->is_union != A->is_union || B->members.n <= A->members.n || !B->names.n)
                continue;
            if (A->f->is_sdk && B->f->is_sdk)
                continue; /* two SDK types (POLY_FT3 and POLY_FT4): vendor layouts, not a copied prefix */
            int k;
            for (k = 0; k < A->members.n; k++)
                if (strcmp(A->members.v[k], B->members.v[k]) != 0)
                    break;
            if (k < A->members.n)
                continue;
            /* A cast to A in a function that names B, or a cast to B in one that names A. */
            for (int fi = 0; fi < g_nfi; fi++) {
                srcfile_t *f = g_fi[fi].f;
                cfunc_t *cf = &f->fn[g_fi[fi].idx];
                const tok_t *T = f->tok;
                for (int t = cf->open; t < cf->close; t++) {
                    if (!tok_is(&T[t], "("))
                        continue;
                    int u = t + 1;
                    if (tok_is(&T[u], "struct") || tok_is(&T[u], "union"))
                        u++;
                    if (T[u].kind != T_ID || !tok_is(&T[u + 1], "*"))
                        continue;
                    int v = u + 1;
                    while (tok_is(&T[v], "*"))
                        v++;
                    if (!tok_is(&T[v], ")"))
                        continue;
                    char *ty = tstr(&T[u]);
                    const agg_t *other = NULL;
                    if (sv_find(&A->names, ty) >= 0)
                        other = B;
                    else if (sv_find(&B->names, ty) >= 0)
                        other = A;
                    int hit = 0;
                    for (int n = 0; other && n < other->names.n && !hit; n++)
                        hit = map_has(&g_fi[fi].ids, other->names.v[n]);
                    if (hit)
                        add(f, T[t].line, "R1", 1, cf->name, NULL,
                            "'%s' copies the leading fields of '%s' and is accessed through a cast to '%s'",
                            A->names.v[0], B->names.v[0], ty);
                    free(ty);
                }
            }
        }
    }
    /* R2: one global, different types. */
    map_t done = {0};
    for (int i = 0; i < g_ngd; i++) {
        gdecl_t *a = &g_gd[i];
        for (int j = 0; j < i; j++) {
            gdecl_t *b = &g_gd[j];
            if (strcmp(a->name, b->name) != 0 || strcmp(a->type, b->type) == 0 || map_has(&done, a->name))
                continue;
            if (a->f->is_sdk && b->f->is_sdk)
                continue; /* the SDK's own headers are vendor material, not reconstructed source */
            /* a user ruling recorded at the declaration (AGENTS.md, decision I) */
            if (note_near(a->f, a->line, "RULE-EXCEPTION: R2") || note_near(b->f, b->line, "RULE-EXCEPTION: R2"))
                continue;
            if (other_programs(a->f->path, b->f->path))
                continue; /* two programs, never linked together */
            map_put(&done, a->name, (void *)1);
            if (a->f->is_sdk) { /* report on our side of an SDK clash */
                gdecl_t *t = a; a = b; b = t;
            }
            add(a->f, a->line, "R2", 1, NULL, a->name, "'%s' declared as '%s' here and as '%s' at %s:%d", a->name,
                a->type, b->type, b->f->path, b->line);
            break;
        }
    }
    /* R2: an extern of a global outside a header (file scope; local externs are handled per function). */
    for (int i = 0; i < g_ngd; i++) {
        gdecl_t *g = &g_gd[i];
        if (g->is_extern && !g->f->is_header && !note_near(g->f, g->line, "RULE-EXCEPTION: R2"))
            add(g->f, g->line, "R2", 1, NULL, g->name, "extern '%s' outside a header: declare it once in its header",
                g->name);
    }
    (void)rs;
}

/* ------------------------------------------------------------------ */
/* R4: offset casts                                                    */

/* T[c] == "(": a byte-pointer cast "( [signed|unsigned] char * )"? Returns index of ')' or -1. */
static int byte_cast(const tok_t *T, int c, int e)
{
    int i = c + 1;
    if (i < e && (tok_is(&T[i], "unsigned") || tok_is(&T[i], "signed") || tok_is(&T[i], "const")))
        i++;
    if (i >= e || !in_set(&T[i], k_byte))
        return -1;
    i++;
    if (i >= e || !tok_is(&T[i], "*"))
        return -1;
    i++;
    if (i < e && tok_is(&T[i], ")"))
        return i;
    return -1;
}

/* Index after a postfix/primary expression starting at i, or -1. */
static int primary_end(const tok_t *T, int i, int e)
{
    while (i < e && (tok_is(&T[i], "&") || tok_is(&T[i], "*")))
        i++;
    if (i >= e)
        return -1;
    if (T[i].kind == T_ID || T[i].kind == T_NUM)
        i++;
    else if (tok_is(&T[i], "(") && T[i].match > i)
        i = T[i].match + 1;
    else
        return -1;
    for (;;) {
        if (i + 1 < e && (tok_is(&T[i], "->") || tok_is(&T[i], ".")) && T[i + 1].kind == T_ID)
            i += 2;
        else if (i < e && (tok_is(&T[i], "[") || tok_is(&T[i], "(")) && T[i].match > i)
            i = T[i].match + 1;
        else
            break;
    }
    return i;
}

static int is_const_operand(const tok_t *T, int s, int e)
{
    while (s < e && tok_is(&T[s], "(") && T[s].match == e - 1) {
        s++;
        e--;
    }
    if (e - s == 1 && T[s].kind == T_NUM)
        return 1;
    if (e - s == 1 && T[s].kind == T_ID) {
        for (int k = 0; k < T[s].len; k++)
            if (islower((unsigned char)T[s].s[k]))
                return 0;
        return 1;
    }
    if (e - s >= 2 && tok_is(&T[s], "sizeof"))
        return 1;
    return 0;
}

/* Scan [s, e) for *(T *)((u8 *)p + N) and ((T *)((u8 *)p + N))->m. Calls back with the line. */
static int find_offset_casts(const tok_t *T, int s, int e, int any_offset, int *lines, int maxl)
{
    int n = 0;
    for (int c = s + 1; c < e && n < maxl; c++) {
        if (!tok_is(&T[c], "("))
            continue;
        int cc = byte_cast(T, c, e);
        if (cc < 0)
            continue;
        int g = c - 1; /* the group around the arithmetic */
        if (!tok_is(&T[g], "(") || T[g].match <= cc || T[g].match >= e)
            continue;
        int gm = T[g].match;
        int k = primary_end(T, cc + 1, gm);
        if (k < 0 || k >= gm || !(tok_is(&T[k], "+") || tok_is(&T[k], "-")) || k + 1 >= gm)
            continue;
        if (!any_offset && !is_const_operand(T, k + 1, gm))
            continue;
        /* a pointer cast right before the group */
        if (g - 1 < s || !tok_is(&T[g - 1], ")"))
            continue;
        int cm = T[g - 1].match;
        if (cm < s || cm >= g - 1 || !tok_is(&T[g - 2], "*"))
            continue;
        int deref = cm - 1 >= s && tok_is(&T[cm - 1], "*") && !(cm - 2 >= s && is_operand_end(&T[cm - 2]));
        int member = cm - 1 >= s && tok_is(&T[cm - 1], "(") && T[cm - 1].match == gm + 1 && gm + 2 < e &&
                     (tok_is(&T[gm + 2], "->") || tok_is(&T[gm + 2], "["));
        if (deref || member)
            lines[n++] = T[c].line;
    }
    return n;
}

/* Scan [s, e) for an indexed pointer cast of an address, ( ( T * )&x )[i]: a second view of x's
   storage through a cast (R4; decision C wants a union member). Returns the number of lines found. */
static int find_addr_index_casts(const tok_t *T, int s, int e, int *lines, int maxl)
{
    int n = 0;
    for (int g = s; g + 1 < e && n < maxl; g++) {
        if (!tok_is(&T[g], "(") || !tok_is(&T[g + 1], "("))
            continue;
        int gm = T[g].match;
        if (gm <= g || gm + 1 >= e || !tok_is(&T[gm + 1], "["))
            continue;
        int j = g + 2;
        while (j < gm && T[j].kind == T_ID)
            j++;
        if (j == g + 2 || j >= gm || !tok_is(&T[j], "*"))
            continue;
        while (j < gm && tok_is(&T[j], "*"))
            j++;
        if (j + 1 >= gm || !tok_is(&T[j], ")") || T[g + 1].match != j || !tok_is(&T[j + 1], "&"))
            continue;
        if (primary_end(T, j + 1, gm) != gm)
            continue;
        lines[n++] = T[g].line;
    }
    return n;
}

/* ------------------------------------------------------------------ */
/* R7 placeholders                                                     */

static regex_t g_ph[16];
static int g_nph;

static void ph_init(void)
{
    /* AGENTS.md profile: func_[0-9A-F]{8}, D_[0-9A-F]{8}, jtbl_, unk_, sp[0-9A-F]+, var\d+, temp_\w+, FUN_, DAT_
       and splat's names (labels, jump-table labels). */
    static const char *const pats[] = {
        "^func_[0-9A-Fa-f]{8}", "^D_[0-9A-Fa-f]{8}", "^jtbl_", "unk_", "^sp[0-9A-F]+$", "^var[0-9]+$",
        "^temp_[A-Za-z0-9_]+", "^FUN_", "^DAT_", "^L[0-9A-F]{8}$", "^jlabel", "^\\.L", NULL,
    };
    for (int i = 0; pats[i]; i++)
        if (regcomp(&g_ph[g_nph], pats[i], REG_EXTENDED | REG_NOSUB) == 0)
            g_nph++;
}

/* The catalogue's address-like identifier: \b[A-Za-z_]*?_?(?=[0-9a-fA-F]*[0-9])[0-9a-fA-F]{6,8}\b,
   i.e. a digit-free prefix followed by a 6-8 character hex run that holds a digit. */
static int address_like(const char *s)
{
    size_t n = strlen(s);
    for (size_t k = 6; k <= 8 && k <= n; k++) {
        const char *tail = s + n - k;
        int ok = 1, digit = 0;
        for (size_t i = 0; i < k; i++) {
            ok &= isxdigit((unsigned char)tail[i]) != 0;
            digit |= isdigit((unsigned char)tail[i]) != 0;
        }
        for (const char *p = s; ok && p < tail; p++)
            ok &= isalpha((unsigned char)*p) || *p == '_';
        if (ok && digit)
            return 1;
    }
    return 0;
}

static int is_placeholder(const char *s)
{
    for (int i = 0; i < g_nph; i++)
        if (regexec(&g_ph[i], s, 0, NULL, 0) == 0)
            return 1;
    return address_like(s);
}

/* ------------------------------------------------------------------ */
/* Function bodies                                                     */

static int is_r36(const srcfile_t *f, int line)
{
    return note_near(f, line, "R36") || note_near(f, line, "BUG");
}

/* The newlines of the file's text from offset a to b. */
static int newlines(const srcfile_t *f, int a, int b)
{
    int n = 0;
    for (; a < b; a++)
        n += f->text[a] == '\n';
    return n;
}

/* The note between a function's header comment and the function: a block of whole-line // comments
   that ends with comment k, stands directly above offset `below`, and opens with one of the labels
   R36, BUG (R36's other label) or RULE-EXCEPTION. Returns the block's first comment, -1 when
   comment k ends no such block: any other comment is the header comment, or in its place. */
static int note_run(const srcfile_t *f, int k, int below)
{
    if (k < 0 || newlines(f, f->com[k].endoff, below) > 1)
        return -1;
    int first = -1;
    for (; k >= 0; k--) {
        const comment_t *c = &f->com[k];
        if (strncmp(f->text + c->off, "//", 2) || (c->off > 0 && f->text[c->off - 1] != '\n'))
            break;
        if (first >= 0 && c->endline != f->com[first].line - 1)
            break;
        first = k;
    }
    if (first < 0)
        return -1;
    const char *t = f->com[first].text;
    t += strspn(t, " \t");
    return !strncmp(t, "R36", 3) || !strncmp(t, "BUG", 3) || !strncmp(t, "RULE-EXCEPTION", 14) ? first : -1;
}

static void check_function(srcfile_t *f, int fi_index, int sdk)
{
    tok_t *T = f->tok;
    cfunc_t *cf = &f->fn[fi_index];
    const char *fn = cf->name;
    int o = cf->open, c = cf->close;
    if (c <= o)
        return;
    int exempt_asm = sv_find(&g_rs->orig_asm, fn) >= 0;

    /* paren depth per token */
    int *pd = xcalloc(c - o + 1, sizeof(int));
    for (int i = o + 1, d = 0; i < c; i++) {
        if (tok_is(&T[i], "("))
            d++;
        pd[i - o] = d;
        if (tok_is(&T[i], ")") && d)
            d--;
    }

    /* do-loop tails: the 'while' after a do body */
    char *dotail = xcalloc(c - o + 1, 1);
    for (int i = o + 1; i < c; i++)
        if (tok_is(&T[i], "do") && tok_is(&T[i + 1], "{") && T[i + 1].match > 0 && T[i + 1].match + 1 < c &&
            tok_is(&T[T[i + 1].match + 1], "while"))
            dotail[T[i + 1].match + 1 - o] = 1;

    /* Locals: declarations at statement starts. */
    char *declname = xcalloc(c - o + 1, 1); /* tokens that are a local's own declarator name */
    typedef struct {
        int tok;
        int line;
        int r36;
    } local_t;
    local_t *loc = xcalloc(c - o + 1, sizeof(local_t));
    int nloc = 0;
    for (int i = o + 1; i < c; i++) {
        const tok_t *p = &T[i - 1];
        int start = (tok_is(p, "{") && (p->brace == BR_BLOCK || p->brace == BR_FUNC)) ||
                    (tok_is(p, ";") && pd[i - 1 - o] == 0) || (tok_is(p, "}") && p->brace == BR_BLOCK);
        if (!start || pd[i - o] != 0)
            continue;
        int e = i;
        while (e < c && !tok_is(&T[e], ";") && !tok_is(&T[e], "{")) {
            if ((tok_is(&T[e], "(") || tok_is(&T[e], "[")) && T[e].match > e)
                e = T[e].match;
            e++;
        }
        /* a struct body inside the declaration */
        if (e < c && tok_is(&T[e], "{") && T[e].brace == BR_AGG) {
            e = T[e].match;
            while (e < c && !tok_is(&T[e], ";"))
                e++;
        } else if (e < c && tok_is(&T[e], "{") && T[e].brace == BR_INIT) {
            e = T[e].match;
            while (e < c && !tok_is(&T[e], ";"))
                e++;
        }
        decl_t D;
        if (!parse_decl(T, i, e, 1, &D) || D.is_typedef)
            continue;
        if (D.is_extern) {
            add(f, T[i].line, "R25", 0, fn, NULL, "local extern declaration: put the prototype in a header");
            for (int k = 0; k < D.nd; k++)
                if (D.d[k].name >= 0 && !D.d[k].is_func) {
                    char *nm = tstr(&T[D.d[k].name]);
                    add(f, T[i].line, "R2", 1, fn, NULL, "extern '%s' inside a function: declare it once in its header",
                        nm);
                    free(nm);
                }
            continue;
        }
        for (int k = 0; k < D.nd; k++) {
            dcl_t *d = &D.d[k];
            if (d->name < 0 || d->is_func)
                continue;
            declname[d->name - o] = 1;
            loc[nloc].tok = d->name;
            loc[nloc].line = T[d->name].line;
            loc[nloc].r36 = is_r36(f, T[d->name].line);
            nloc++;
            char *nm = tstr(&T[d->name]);
            if (d->vol_obj && !sdk && !note_cites_source(f, T[d->name].line))
                add(f, T[d->name].line, "R17", 1, fn, NULL,
                    "volatile local '%s' (allowed only with a '// volatile: <file>.c:<line>' note "
                    "citing surviving source)", nm);
            else if (d->vol_any && !sdk && !note_near(f, T[d->name].line, "volatile:"))
                add(f, T[d->name].line, "R17", 1, fn, NULL,
                    "volatile in local '%s' without a '// volatile: <evidence>' note", nm);
            free(nm);
        }
        /* volatile tokens of this declaration were handled; mark them */
        for (int k = i; k < e; k++)
            if (tok_is(&T[k], "volatile") || tok_is(&T[k], "__volatile__"))
                declname[k - o] = 2;
        i = e - 1 > i ? e - 1 : i;
    }

    /* Unused locals. */
    for (int l = 0; l < nloc; l++) {
        const tok_t *nt = &T[loc[l].tok];
        int used = 0;
        for (int i = cf->head; i <= c && !used; i++) {
            if (i == loc[l].tok || T[i].kind != T_ID || T[i].len != nt->len || memcmp(T[i].s, nt->s, nt->len))
                continue;
            if (i > 0 && (tok_is(&T[i - 1], "->") || tok_is(&T[i - 1], ".")))
                continue;
            used = 1;
        }
        if (!used && !loc[l].r36 && !sdk) {
            char *nm = tstr(nt);
            add(f, loc[l].line, "R17", 1, fn, NULL, "local '%s' is never used", nm);
            free(nm);
        }
    }

    /* Statement-level checks. */
    for (int i = o + 1; i < c; i++) {
        tok_t *t = &T[i];
        int line = t->line;
        if (in_set(t, k_asm) && !exempt_asm)
            add(f, line, "R18", 1, fn, NULL, "inline assembly '%.*s' in a C function", t->len, t->s);
        if (sdk)
            continue;
        if ((tok_is(t, "volatile") || tok_is(t, "__volatile__")) && declname[i - o] != 2 &&
            !note_near(f, line, "volatile:"))
            add(f, line, "R17", 1, fn, NULL, "volatile without a '// volatile: <evidence>' note");

        int is_ctl = tok_is(t, "if") || tok_is(t, "for") || tok_is(t, "switch") || (tok_is(t, "while") && !dotail[i - o]);
        if (is_ctl && tok_is(&T[i + 1], "(") && T[i + 1].match > 0) {
            int a = T[i + 1].match + 1;
            int loop = !tok_is(t, "if") && !tok_is(t, "switch");
            if (tok_is(&T[a], ";")) {
                if (!loop)
                    add(f, line, "R17", 1, fn, NULL, "empty 'if' body");
            } else if (tok_is(&T[a], "{")) {
                if (!loop && !tok_is(t, "switch") && T[a].match == a + 1)
                    add(f, line, "R17", 1, fn, NULL, "empty 'if' block");
            } else if (!tok_is(t, "switch")) {
                add(f, line, "R35", 0, fn, NULL, "'%.*s' body without braces", t->len, t->s);
            }
        }
        if (tok_is(t, "else")) {
            const tok_t *a = &T[i + 1];
            if (tok_is(a, ";"))
                add(f, line, "R17", 1, fn, NULL, "empty 'else' body");
            else if (tok_is(a, "{")) {
                if (a->match == i + 2)
                    add(f, line, "R17", 1, fn, NULL, "empty 'else' block");
            } else if (!tok_is(a, "if"))
                add(f, line, "R35", 0, fn, NULL, "'else' body without braces");
        }
        if (tok_is(t, "do") && !tok_is(&T[i + 1], "{"))
            add(f, line, "R35", 0, fn, NULL, "'do' body without braces");
        if (tok_is(t, "while") && dotail[i - o] && tok_is(&T[i + 1], "(") && tok_is(&T[i + 2], "0") &&
            tok_is(&T[i + 3], ")"))
            add(f, line, "R17", 1, fn, NULL, "'do { } while (0)' outside a macro");

        /* bare ';' and empty standalone blocks */
        if (tok_is(t, ";") && pd[i - o] == 0) {
            const tok_t *p = &T[i - 1];
            if (tok_is(p, ";") || (tok_is(p, "{") && (p->brace == BR_BLOCK || p->brace == BR_FUNC)) ||
                (tok_is(p, "}") && p->brace == BR_BLOCK))
                add(f, line, "R17", 1, fn, NULL, "bare ';' statement");
        }
        if (tok_is(t, "{") && t->brace == BR_BLOCK && t->match == i + 1) {
            const tok_t *p = &T[i - 1];
            if (tok_is(p, ";") || (tok_is(p, "{") && (p->brace == BR_BLOCK || p->brace == BR_FUNC)) ||
                (tok_is(p, "}") && p->brace == BR_BLOCK))
                add(f, line, "R17", 1, fn, NULL, "empty block");
        }

        /* + 0 and * 1 */
        if ((tok_is(t, "+") || tok_is(t, "*")) && is_operand_end(&T[i - 1]) &&
            tok_is(&T[i + 1], tok_is(t, "+") ? "0" : "1"))
            add(f, line, "R17", 1, fn, NULL, "'%.*s %s' does nothing", t->len, t->s, tok_is(t, "+") ? "0" : "1");

        /* self-assignment: LHS = RHS; with identical tokens */
        if (tok_is(t, "=")) {
            int ls = i;
            /* the lvalue: identifiers, members, derefs, subscripts and parenthesized groups */
            while (ls - 1 > o) {
                const tok_t *q = &T[ls - 1];
                if ((tok_is(q, ")") || tok_is(q, "]")) && q->match > o) {
                    const tok_t *kw = &T[q->match - 1];
                    if (tok_is(q, ")") &&
                        (tok_is(kw, "if") || tok_is(kw, "while") || tok_is(kw, "for") || tok_is(kw, "switch")))
                        break;
                    ls = q->match;
                    continue;
                }
                if (q->kind == T_ID && ls < i && T[ls].kind == T_ID) {
                    ls = i; /* "type name = ...": a declaration, not an assignment */
                    break;
                }
                if (q->kind == T_ID || q->kind == T_NUM || tok_is(q, "->") || tok_is(q, ".") || tok_is(q, "*"))
                    ls--;
                else
                    break;
            }
            int re = i + 1;
            while (re < c && !tok_is(&T[re], ";") && !tok_is(&T[re], ",") && !tok_is(&T[re], ")")) {
                if ((tok_is(&T[re], "(") || tok_is(&T[re], "[")) && T[re].match > re)
                    re = T[re].match;
                re++;
            }
            if (i - ls > 0 && i - ls == re - (i + 1)) {
                int same = 1;
                for (int k = 0; k < i - ls && same; k++)
                    same = T[ls + k].len == T[i + 1 + k].len && !memcmp(T[ls + k].s, T[i + 1 + k].s, T[ls + k].len);
                /* decision V: a store of a field to itself that EU proves the original had, with the note */
                if (same && !note_near(f, line, "RULE-EXCEPTION: R17"))
                    add(f, line, "R17", 1, fn, NULL, "self-assignment");
            }
        }
    }

    /* Probe comments inside the body. */
    if (!sdk)
        for (int k = 0; k < f->ncom; k++) {
            const comment_t *cm = &f->com[k];
            if (cm->off < T[o].off || cm->off > T[c].off)
                continue;
            const char *s = cm->text;
            while (*s == ' ' || *s == '\t' || *s == '*')
                s++;
            if (strncasecmp(s, "probe", 5) == 0 && !isalpha((unsigned char)s[5]))
                add(f, cm->line, "R17", 1, fn, NULL, "statement marked as a probe");
        }

    /* R4 offset casts. */
    int lines[64];
    int n = find_offset_casts(T, o + 1, c, 0, lines, 64);
    for (int k = 0; k < n && !sdk; k++)
        add(f, lines[k], "R4", 1, fn, NULL, "fixed offset through a byte-pointer cast: use a typed member");

    /* R4 indexed views through a cast, ( ( T * )&x )[i]. */
    n = find_addr_index_casts(T, o + 1, c, lines, 64);
    for (int k = 0; k < n && !sdk; k++)
        add(f, lines[k], "R4", 1, fn, NULL, "indexed view through a pointer cast, ((T *)&x)[i]: use a union member");

    /* R4 word copies through a cast, *( T * )&x, loose in a function body. Decision K allows them only
       inside one named macro per pattern (a #define, which is not part of a function body here). */
    if (!sdk)
        for (int i = o + 1; i + 5 < c; i++) {
            if (!tok_is(&T[i], "*") || !tok_is(&T[i + 1], "("))
                continue;
            int j = i + 2;
            while (j < c && (T[j].kind == T_ID) && !tok_is(&T[j], "*"))
                j++;
            if (j == i + 2 || !tok_is(&T[j], "*") || !tok_is(&T[j + 1], ")") || !tok_is(&T[j + 2], "&"))
                continue;
            add(f, T[i].line, "R4", 1, fn, NULL,
                "word copy through a cast outside a macro: decision K allows it only inside one named macro");
        }

    if (!sdk) {
        /* R7 placeholders in the function, its locals and parameters, and what it references. */
        map_t seen = {0};
        for (int i = cf->head; i <= c; i++) {
            if (T[i].kind != T_ID)
                continue;
            char *s = tstr(&T[i]);
            if (!map_has(&seen, s) && is_placeholder(s)) {
                map_put(&seen, s, (void *)1);
                add(f, T[i].line, "R7", 0, fn, NULL, "placeholder name '%s' (open naming work)", s);
            }
            free(s);
        }
        for (int i = 0; i < seen.cap; i++)
            free(seen.keys[i]);
        free(seen.keys);
        free(seen.vals);

        /* R33 header comment, above any note lines (note_run) */
        int hoff = T[cf->head].off;
        int prev_end = cf->head > 0 ? T[cf->head - 1].off + T[cf->head - 1].len : 0;
        int k = f->ncom - 1;
        while (k >= 0 && f->com[k].endoff > hoff)
            k--;
        for (int n0; (n0 = note_run(f, k, hoff)) >= 0 && f->com[n0].off >= prev_end; k = n0 - 1)
            hoff = f->com[n0].off;
        const comment_t *hc = k >= 0 && f->com[k].off >= prev_end ? &f->com[k] : NULL;
        int ok = 0;
        if (hc) {
            int dir_between = 0;
            for (int d = 0; d < f->ndir; d++)
                if (f->dir[d].line > hc->endline && f->dir[d].line < cf->line)
                    dir_between = 1;
            ok = newlines(f, hc->endoff, hoff) <= 2 && !dir_between;
        }
        if (!ok)
            add(f, cf->line, "R33", 0, fn, NULL, "no header comment above the function");
        else if (!strstr(hc->text, fn))
            add(f, cf->line, "R33", 0, fn, NULL, "header comment does not name the function");
    }
    free(pd);
    free(dotail);
    free(declname);
    free(loc);
}

/* ------------------------------------------------------------------ */
/* File scope                                                          */

static int is_infra(const srcfile_t *f) { return strcmp(f->path, "include/include_asm.h") == 0; }

static void check_file_scope(srcfile_t *f)
{
    tok_t *T = f->tok;
    int sdk = f->is_sdk;

    /* volatile and padding members, asm at file scope */
    for (int i = 0; i < f->ntok; i++) {
        tok_t *t = &T[i];
        if (t->fn >= 0)
            continue;
        if (in_set(t, k_asm) && !sdk && !is_infra(f))
            add(f, t->line, "R18", 1, NULL, NULL, "inline assembly at file scope");
        if (sdk)
            continue;
        if ((tok_is(t, "volatile") || tok_is(t, "__volatile__")) && !note_near(f, t->line, "volatile:")) {
            /* subject: the declaration's first declarator, else the aggregate tag */
            int s = i, e = i;
            while (s > 0 && T[s - 1].fn < 0 && !(T[s - 1].depth == 0 && (tok_is(&T[s - 1], ";") || tok_is(&T[s - 1], "}"))))
                s--;
            while (e < f->ntok && !(T[e].depth == 0 && tok_is(&T[e], ";")))
                e++;
            char *subj = NULL;
            decl_t D;
            if (parse_decl(T, s, e, 0, &D)) {
                if (D.nd && D.d[0].name >= 0)
                    subj = tstr(&T[D.d[0].name]);
                else if (D.agg >= 0 && T[D.agg + 1].kind == T_ID)
                    subj = tstr(&T[D.agg + 1]);
            }
            if (subj)
                add(f, t->line, "R17", 1, NULL, subj, "volatile in '%s' without a '// volatile: <evidence>' note",
                    subj);
            else
                add(f, t->line, "R17", 1, NULL, NULL, "volatile without a '// volatile: <evidence>' note");
            free(subj);
        }
    }
    /* padding members (in any aggregate body outside the SDK) */
    static regex_t pad_re;
    static int pad_ok;
    if (!pad_ok)
        pad_ok = regcomp(&pad_re, "(^| |\\*)_?pad[0-9]*( |$)", REG_EXTENDED | REG_NOSUB) == 0 ? 1 : -1;
    if (!sdk && pad_ok > 0)
        for (int a = 0; a < g_nagg; a++) {
            agg_t *A = &g_agg[a];
            if (A->f != f)
                continue;
            for (int m = 0; m < A->members.n; m++) {
                /* normalized "type declarator" text, tokens separated by spaces: "u8 pad [ 4 ]" */
                const char *s = A->members.v[m];
                if (strchr(s, '{'))
                    continue; /* a nested aggregate is checked on its own */
                if (regexec(&pad_re, s, 0, NULL, 0) == 0)
                    add(f, A->line, "R17", 1, NULL, A->names.n ? A->names.v[0] : NULL, "padding member in '%s': '%s'",
                        A->names.n ? A->names.v[0] : "(anonymous)", s);
            }
        }

    /* Macro bodies: offset macros (R4), assembly (R18). */
    if (!sdk && !is_infra(f))
        for (int d = 0; d < f->ndir; d++) {
            directive_t *dv = &f->dir[d];
            if (!dv->macro || !dv->body_ntok)
                continue;
            tok_t *M = f->mtok;
            int s = dv->body_tok, e = s + dv->body_ntok;
            compute_match(M, s, e);
            int has_offsetof = 0, has_asm = 0;
            for (int k = s; k < e; k++) {
                has_offsetof |= tok_is(&M[k], "offsetof");
                has_asm |= in_set(&M[k], k_asm);
            }
            int lines[4];
            if (!has_offsetof && find_offset_casts(M, s, e, 1, lines, 4))
                add(f, dv->line, "R4", 1, NULL, dv->macro, "offset macro '%s': use a typed member", dv->macro);
            if (find_addr_index_casts(M, s, e, lines, 4) && !note_near(f, dv->line, "RULE-EXCEPTION: R4"))
                add(f, dv->line, "R4", 1, NULL, dv->macro,
                    "macro '%s' indexes a pointer cast of an address, ((T *)&x)[i]: use a union member", dv->macro);
            if (has_asm && strncmp(dv->macro, "gte_", 4) != 0)
                add(f, dv->line, "R18", 1, NULL, dv->macro, "macro '%s' expands to inline assembly", dv->macro);
        }

    /* R37 */
    if (!sdk)
        for (int k = 0; k < f->nif0; k++)
            add(f, f->if0_lines[k], "R37", 0, NULL, NULL, "'#if 0' block: dead code belongs in version control");
}

/* ------------------------------------------------------------------ */
/* Driver                                                              */

static void collect_typedefs(srcfile_t *f)
{
    const tok_t *T = f->tok;
    for (int i = 0; i < f->ntok; i++) {
        if (!tok_is(&T[i], "typedef"))
            continue;
        int e = i;
        while (e < f->ntok && !(tok_is(&T[e], ";") && T[e].depth == T[i].depth)) {
            if ((tok_is(&T[e], "(") || tok_is(&T[e], "[") || tok_is(&T[e], "{")) && T[e].match > e)
                e = T[e].match;
            e++;
        }
        decl_t D;
        if (parse_decl(T, i, e, 0, &D))
            for (int k = 0; k < D.nd; k++)
                if (D.d[k].name >= 0) {
                    char *n = tstr(&T[D.d[k].name]);
                    map_put(&g_typedefs, n, (void *)1);
                    free(n);
                }
    }
}

static int cmp_finding(const void *a, const void *b)
{
    const finding_t *x = a, *y = b;
    int c = strcmp(x->file, y->file);
    if (c)
        return c;
    if (x->line != y->line)
        return x->line - y->line;
    return strcmp(x->rule, y->rule);
}

void rules_run(ruleset_t *rs, const strvec_t *orig_asm)
{
    memset(rs, 0, sizeof(*rs));
    g_rs = rs;
    if (orig_asm)
        for (int i = 0; i < orig_asm->n; i++)
            sv_push(&rs->orig_asm, orig_asm->v[i]);
    static const char *const csuf[] = {".c", NULL}, *const hsuf[] = {".h", NULL};
    strvec_t paths = {0};
    list_files("src", csuf, &paths);
    list_files("include", hsuf, &paths);
    rs->files = xcalloc(paths.n, sizeof(srcfile_t *));
    for (int i = 0; i < paths.n; i++)
        rs->files[rs->nfiles++] = src_load(paths.v[i]);
    /* typedef names from the SDK headers and all other files; built-ins of the dialect */
    for (int i = 0; i < rs->nfiles; i++)
        collect_typedefs(rs->files[i]);
    ph_init();
    index_functions(rs);
    for (int i = 0; i < rs->nfiles; i++)
        index_types(rs->files[i]);
    check_r1_r2(rs);
    for (int i = 0; i < rs->nfiles; i++) {
        srcfile_t *f = rs->files[i];
        for (int k = 0; k < f->nfn; k++)
            check_function(f, k, f->is_sdk);
        check_file_scope(f);
    }
    qsort(rs->f, rs->nf, sizeof(finding_t), cmp_finding);
}

const finding_t *rules_blocking(const ruleset_t *rs, const char *path, const char *name)
{
    char *key = xasprintf("%s:%s", path, name);
    fninfo_t *fi = map_get(&g_fi_by_key, key);
    free(key);
    for (int i = 0; i < rs->nf; i++) {
        const finding_t *x = &rs->f[i];
        if (!x->is_match)
            continue;
        if (x->func && strcmp(x->func, name) == 0 && strcmp(x->file, path) == 0)
            return x;
        if (!x->func && x->subject && fi && map_has(&fi->ids, x->subject))
            return x;
    }
    return NULL;
}

void rules_c_functions(const ruleset_t *rs, strvec_t *names, strvec_t *files)
{
    for (int i = 0; i < rs->nfiles; i++) {
        srcfile_t *f = rs->files[i];
        if (f->is_header)
            continue;
        for (int k = 0; k < f->nfn; k++) {
            if (strcmp(f->fn[k].name, "?") == 0)
                continue;
            sv_push(names, f->fn[k].name);
            sv_push(files, f->path);
        }
    }
}
