/* csrc.c -- lexer and light structural parser for the project's C sources and headers.

   No preprocessing: every branch of an #if is kept, except code the project parks (inside a
   NON_MATCHING branch) and #if 0 blocks. INCLUDE_ASM / INCLUDE_RODATA lines are parked too. */
#include "common.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int tok_is(const tok_t *t, const char *s)
{
    return (int)strlen(s) == t->len && memcmp(t->s, s, t->len) == 0;
}

static const char *const puncts[] = {
    "<<=", ">>=", "...", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&", "||",
    "+=", "-=", "*=", "/=", "%=", "&=", "^=", "|=", "##", NULL,
};

typedef struct {
    tok_t *v;
    int n, cap;
} tokvec_t;

static void tv_push(tokvec_t *tv, tok_t t)
{
    if (tv->n == tv->cap) {
        tv->cap = tv->cap ? tv->cap * 2 : 1024;
        tv->v = xrealloc(tv->v, tv->cap * sizeof(tok_t));
    }
    tv->v[tv->n++] = t;
}

/* Lex text [s, e) into tokens; comments go to coms when given. Directives are not handled here. */
static const char *lex_one(const char *s, const char *e, const char *base, int *line, tok_t *t)
{
    memset(t, 0, sizeof(*t));
    t->s = s;
    t->off = (int)(s - base);
    t->line = *line;
    t->fn = -1;
    t->match = -1;
    if (isalpha((unsigned char)*s) || *s == '_' || *s == '$') {
        while (s < e && (isalnum((unsigned char)*s) || *s == '_' || *s == '$'))
            s++;
        t->kind = T_ID;
    } else if (isdigit((unsigned char)*s) || (*s == '.' && s + 1 < e && isdigit((unsigned char)s[1]))) {
        while (s < e) {
            if ((*s == 'e' || *s == 'E' || *s == 'p' || *s == 'P') && s + 1 < e && (s[1] == '+' || s[1] == '-'))
                s += 2;
            else if (isalnum((unsigned char)*s) || *s == '_' || *s == '.')
                s++;
            else
                break;
        }
        t->kind = T_NUM;
    } else if (*s == '"' || *s == '\'') {
        char q = *s++;
        while (s < e && *s != q && *s != '\n') {
            if (*s == '\\' && s + 1 < e) {
                if (s[1] == '\n')
                    (*line)++;
                s++;
            }
            s++;
        }
        if (s < e && *s == q)
            s++;
        t->kind = q == '"' ? T_STR : T_CHR;
    } else {
        int k;
        for (k = 0; puncts[k]; k++) {
            size_t n = strlen(puncts[k]);
            if ((size_t)(e - s) >= n && memcmp(s, puncts[k], n) == 0) {
                s += n;
                break;
            }
        }
        if (!puncts[k])
            s++;
        t->kind = T_PUNCT;
    }
    t->len = (int)(s - t->s);
    return s;
}

typedef struct {
    int nm;    /* 1: the true branch is the NON_MATCHING one; 2: the else branch is */
    int zero;  /* #if 0 */
    int branch;/* 1 in the true branch */
} cond_t;

static int cond_skipped(const cond_t *c, int n)
{
    for (int i = 0; i < n; i++) {
        if (c[i].nm == 1 && c[i].branch)
            return 1;
        if (c[i].nm == 2 && !c[i].branch)
            return 1;
        if (c[i].zero && c[i].branch)
            return 1;
    }
    return 0;
}

static int word_at(const char *s, const char *w)
{
    size_t n = strlen(w);
    return strncmp(s, w, n) == 0 && !(isalnum((unsigned char)s[n]) || s[n] == '_');
}

static void add_comment(srcfile_t *f, int *cap, int line, int endline, int off, int endoff, const char *s, size_t n)
{
    if (f->ncom == *cap) {
        *cap = *cap ? *cap * 2 : 256;
        f->com = xrealloc(f->com, *cap * sizeof(comment_t));
    }
    comment_t *c = &f->com[f->ncom++];
    c->line = line;
    c->endline = endline;
    c->off = off;
    c->endoff = endoff;
    c->text = xstrndup(s, n);
}

static void lex_file(srcfile_t *f)
{
    const char *base = f->text, *s = base, *e = base + strlen(base);
    int line = 1, bol = 1, ccap = 0, dcap = 0;
    tokvec_t tv = {0}, mv = {0};
    cond_t cond[64];
    int ncond = 0;

    while (s < e) {
        if (*s == '\n') {
            line++;
            bol = 1;
            s++;
            continue;
        }
        if (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\f' || *s == '\v') {
            s++;
            continue;
        }
        if (*s == '\\' && s + 1 < e && s[1] == '\n') {
            s += 2;
            line++;
            continue;
        }
        if (s[0] == '/' && s + 1 < e && s[1] == '*') {
            int l0 = line;
            const char *c0 = s;
            s += 2;
            while (s < e && !(s[0] == '*' && s + 1 < e && s[1] == '/')) {
                if (*s == '\n')
                    line++;
                s++;
            }
            s = s < e ? s + 2 : e;
            add_comment(f, &ccap, l0, line, (int)(c0 - base), (int)(s - base), c0 + 2,
                        (size_t)(s - c0) >= 4 ? (size_t)(s - c0 - 4) : 0);
            continue;
        }
        if (s[0] == '/' && s + 1 < e && s[1] == '/') {
            const char *c0 = s;
            while (s < e && *s != '\n')
                s++;
            add_comment(f, &ccap, line, line, (int)(c0 - base), (int)(s - base), c0 + 2, s - c0 - 2);
            continue;
        }
        if (*s == '#' && bol) {
            /* Directive: the logical line, comments stripped (but recorded). */
            int l0 = line;
            char *buf = xmalloc(e - s + 1);
            int bn = 0;
            s++;
            while (s < e && *s != '\n') {
                if (*s == '\\' && s + 1 < e && s[1] == '\n') {
                    s += 2;
                    line++;
                    buf[bn++] = ' ';
                } else if (s[0] == '/' && s + 1 < e && s[1] == '*') {
                    int cl = line;
                    const char *c0 = s;
                    s += 2;
                    while (s < e && !(s[0] == '*' && s + 1 < e && s[1] == '/')) {
                        if (*s == '\n')
                            line++;
                        s++;
                    }
                    s = s < e ? s + 2 : e;
                    add_comment(f, &ccap, cl, line, (int)(c0 - base), (int)(s - base), c0 + 2,
                                (size_t)(s - c0) >= 4 ? (size_t)(s - c0 - 4) : 0);
                    buf[bn++] = ' ';
                } else if (s[0] == '/' && s + 1 < e && s[1] == '/') {
                    const char *c0 = s;
                    while (s < e && *s != '\n')
                        s++;
                    add_comment(f, &ccap, line, line, (int)(c0 - base), (int)(s - base), c0 + 2, s - c0 - 2);
                } else {
                    buf[bn++] = *s++;
                }
            }
            buf[bn] = 0;
            char *d = buf;
            while (*d == ' ' || *d == '\t')
                d++;
            int skipped = cond_skipped(cond, ncond);
            if (word_at(d, "if") || word_at(d, "ifdef") || word_at(d, "ifndef")) {
                cond_t c = {0, 0, 1};
                int ifndef = word_at(d, "ifndef"), ifdef = word_at(d, "ifdef");
                char *arg = d + (ifndef ? 6 : ifdef ? 5 : 2);
                while (*arg == ' ' || *arg == '\t')
                    arg++;
                if (strstr(arg, "NON_MATCHING")) {
                    int neg = ifndef || (!ifdef && strchr(arg, '!'));
                    c.nm = neg ? 2 : 1;
                } else if (!ifdef && !ifndef) {
                    char *z = arg;
                    while (*z == '(' || *z == ' ')
                        z++;
                    if (*z == '0') {
                        char *q = z + 1;
                        while (*q == ')' || *q == ' ' || *q == '\t')
                            q++;
                        if (!*q) {
                            c.zero = 1;
                            if (!skipped) {
                                f->if0_lines = xrealloc(f->if0_lines, (f->nif0 + 1) * sizeof(int));
                                f->if0_lines[f->nif0++] = l0;
                            }
                        }
                    }
                }
                if (ncond < 64)
                    cond[ncond++] = c;
            } else if (word_at(d, "else") || word_at(d, "elif")) {
                if (ncond) {
                    cond[ncond - 1].branch = 0;
                    if (word_at(d, "elif"))
                        cond[ncond - 1].zero = 0;
                }
            } else if (word_at(d, "endif")) {
                if (ncond)
                    ncond--;
            }
            if (!skipped) {
                if (f->ndir == dcap) {
                    dcap = dcap ? dcap * 2 : 64;
                    f->dir = xrealloc(f->dir, dcap * sizeof(directive_t));
                }
                directive_t *dv = &f->dir[f->ndir++];
                memset(dv, 0, sizeof(*dv));
                dv->line = l0;
                dv->text = xstrdup(d);
                if (word_at(d, "define")) {
                    char *p = d + 6;
                    while (*p == ' ' || *p == '\t')
                        p++;
                    char *q = p;
                    while (isalnum((unsigned char)*q) || *q == '_')
                        q++;
                    dv->macro = xstrndup(p, q - p);
                    dv->is_func_macro = *q == '(';
                    if (*q == '(') {
                        while (*q && *q != ')')
                            q++;
                        if (*q)
                            q++;
                    }
                    /* Body tokens; offsets are not meaningful for them. */
                    dv->body_tok = mv.n;
                    const char *bs = q, *be = q + strlen(q);
                    int bl = l0;
                    while (bs < be) {
                        if (isspace((unsigned char)*bs)) {
                            bs++;
                            continue;
                        }
                        tok_t t;
                        bs = lex_one(bs, be, base, &bl, &t);
                        t.line = l0;
                        t.off = -1;
                        t.s = xstrndup(t.s, t.len); /* buf is freed below */
                        tv_push(&mv, t);
                    }
                    dv->body_ntok = mv.n - dv->body_tok;
                }
            }
            free(buf);
            continue;
        }
        bol = 0;
        tok_t t;
        s = lex_one(s, e, base, &line, &t);
        if (!cond_skipped(cond, ncond))
            tv_push(&tv, t);
    }
    f->tok = tv.v;
    f->ntok = tv.n;
    f->mtok = mv.v;
    f->nmtok = mv.n;
}

/* Drop INCLUDE_ASM(...) and INCLUDE_RODATA(...) at file scope, recording the parked names. */
static void park_include_asm(srcfile_t *f)
{
    int o = 0, depth = 0;
    for (int i = 0; i < f->ntok; i++) {
        tok_t *t = &f->tok[i];
        if (tok_is(t, "{"))
            depth++;
        else if (tok_is(t, "}"))
            depth--;
        if (depth == 0 && t->kind == T_ID && (tok_is(t, "INCLUDE_ASM") || tok_is(t, "INCLUDE_RODATA")) &&
            i + 1 < f->ntok && tok_is(&f->tok[i + 1], "(")) {
            int j = i + 2, pd = 1;
            const tok_t *last = NULL;
            for (; j < f->ntok && pd; j++) {
                if (tok_is(&f->tok[j], "("))
                    pd++;
                else if (tok_is(&f->tok[j], ")"))
                    pd--;
                else if (f->tok[j].kind == T_ID)
                    last = &f->tok[j];
            }
            if (j < f->ntok && tok_is(&f->tok[j], ";"))
                j++;
            if (last && tok_is(t, "INCLUDE_ASM")) {
                char *n = xstrndup(last->s, last->len);
                sv_push(&f->parked, n);
                free(n);
            }
            i = j - 1;
            continue;
        }
        f->tok[o++] = *t;
    }
    f->ntok = o;
}

static int is_kw_stmt(const tok_t *t)
{
    static const char *const kw[] = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", NULL};
    for (int i = 0; kw[i]; i++)
        if (tok_is(t, kw[i]))
            return 1;
    return 0;
}

static int is_tag_kw(const tok_t *t)
{
    return tok_is(t, "struct") || tok_is(t, "union") || tok_is(t, "enum");
}

/* Brackets, brace kinds and function definitions. */
static void structure(srcfile_t *f)
{
    tok_t *T = f->tok;
    int n = f->ntok;
    int *stack = xmalloc((n + 1) * sizeof(int));
    int sp = 0, depth = 0, fcap = 0, cur_fn = -1;

    for (int i = 0; i < n; i++) {
        tok_t *t = &T[i];
        t->depth = depth;
        t->fn = cur_fn;
        if (tok_is(t, "(") || tok_is(t, "[")) {
            stack[sp++] = i;
        } else if (tok_is(t, ")") || tok_is(t, "]")) {
            if (sp && !tok_is(&T[stack[sp - 1]], "{")) {
                int o = stack[--sp];
                T[o].match = i;
                t->match = o;
            }
        } else if (tok_is(t, "{")) {
            const tok_t *p = i ? &T[i - 1] : NULL;
            int enclosing = -1;
            for (int k = sp - 1; k >= 0; k--)
                if (tok_is(&T[stack[k]], "{")) {
                    enclosing = stack[k];
                    break;
                }
            int inparen = sp && !tok_is(&T[stack[sp - 1]], "{");
            if (p && tok_is(p, "="))
                t->brace = BR_INIT;
            else if (enclosing >= 0 && T[enclosing].brace == BR_INIT)
                t->brace = BR_INIT;
            else if (p && (is_tag_kw(p) || (i >= 2 && p->kind == T_ID && is_tag_kw(&T[i - 2]))))
                t->brace = BR_AGG;
            else if (depth == 0 && !inparen && p && (tok_is(p, ")") || tok_is(p, ";")))
                t->brace = BR_FUNC;
            else
                t->brace = BR_BLOCK;

            if (t->brace == BR_FUNC) {
                /* Find the header: back to the previous file-scope ';' or '}' (K&R: across param decls). */
                int close = i - 1;
                if (tok_is(&T[close], ";")) {
                    /* K&R: find a file-scope ')' followed by a type token. */
                    int k = close;
                    while (k > 0 && !(tok_is(&T[k], ")") && T[k].depth == 0 && k + 1 < i &&
                                      T[k + 1].kind == T_ID))
                        k--;
                    close = k;
                }
                int hs = close;
                while (hs > 0) {
                    const tok_t *q = &T[hs - 1];
                    if (q->depth == 0 && (tok_is(q, ";") || tok_is(q, "}")))
                        break;
                    hs--;
                }
                char *name = NULL;
                if (tok_is(&T[close], ")") && T[close].match > 0 && T[T[close].match - 1].kind == T_ID)
                    name = xstrndup(T[T[close].match - 1].s, T[T[close].match - 1].len);
                for (int k = hs; !name && k < close; k++)
                    if (T[k].kind == T_ID && tok_is(&T[k + 1], "(") && !is_kw_stmt(&T[k]))
                        name = xstrndup(T[k].s, T[k].len);
                if (!name)
                    name = xstrdup("?");
                if (f->nfn == fcap) {
                    fcap = fcap ? fcap * 2 : 64;
                    f->fn = xrealloc(f->fn, fcap * sizeof(cfunc_t));
                }
                cfunc_t *cf = &f->fn[f->nfn];
                cf->name = name;
                cf->head = hs;
                cf->open = i;
                cf->close = -1;
                cf->line = T[hs].line;
                cur_fn = f->nfn++;
                for (int k = hs; k <= i; k++)
                    T[k].fn = cur_fn;
            }
            stack[sp++] = i;
            depth++;
        } else if (tok_is(t, "}")) {
            /* Unwind unmatched ( [ first. */
            while (sp && !tok_is(&T[stack[sp - 1]], "{"))
                sp--;
            if (sp) {
                int o = stack[--sp];
                T[o].match = i;
                t->match = o;
                t->brace = T[o].brace;
                if (T[o].brace == BR_FUNC && cur_fn >= 0) {
                    f->fn[cur_fn].close = i;
                    cur_fn = -1;
                }
            }
            if (depth)
                depth--;
            t->depth = depth;
        }
    }
    if (cur_fn >= 0)
        f->fn[cur_fn].close = n - 1;
    free(stack);
}

srcfile_t *src_load(const char *path)
{
    srcfile_t *f = xcalloc(1, sizeof(*f));
    f->path = xstrdup(path);
    f->text = (char *)read_file(path, NULL);
    if (!f->text)
        die("cannot read %s", path);
    size_t n = strlen(path);
    f->is_header = n > 2 && strcmp(path + n - 2, ".h") == 0;
    f->is_sdk = strncmp(path, "include/psyq/", 13) == 0;
    lex_file(f);
    park_include_asm(f);
    structure(f);
    return f;
}
