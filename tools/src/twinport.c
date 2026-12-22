/* twinport.c -- twin porter: copy a C-matched function into the units of its asm twins.

   usage: twinport [-n] [-v] [-m pattern]... [-s size] [-j jobs] SRC:FUNC [DST:FUNC]...
          twinport [-n] [-v] [-m pattern]... [-s size] [-j jobs] -a

   SRC:FUNC is a function defined in C that matches under the rules (module:function, e.g.
   cdstg027:func_8015F93C). Its twins are the functions with the same retail bytes once the fields a
   relocation covers are masked (the masks twins and fdiff use). Given DST:FUNC targets, only those are
   tried; else every asm twin in the modules that match -m (default: all modules). With -a, every twin
   group that has a C member matched under the rules and asm members is ported, from its first C member.

   Per target:
   1. The relocations of both functions (from their built objects) are paired by offset and type. Each
      named symbol of the source (callee, global, the function itself) maps to the target symbol at the
      same address: the target relocation's symbol, or, when the two addends differ, the target's
      symbol at that address. A jump table or literal the source C makes itself (a .rodata section
      symbol) pairs with the target's own table in its .s, or with an INCLUDE_RODATA that only this
      function uses, which is then dropped.
   2. The source definition (with its banner comment) replaces the target's INCLUDE_ASM, with every
      mapped name renamed (comments too).
   3. The target unit's header (include/<m>/<unit>.h, created if missing) gets the prototype or extern
      of each referenced symbol it cannot see yet, copied from the source's declaration and renamed;
      a declaration that comes from a shared header becomes an #include of that header instead. A
      function no header of the source declares (a handler defined before its table) gets a prototype
      made from the head of its C definition in the source unit. A function the source calls with no
      declaration in sight at all (an R25 exception: no prototype, as retail's call shows) stays
      undeclared in the target too.
   4. The modules are rebuilt; a target is kept only if its module builds, the function is byte-exact,
      the module's byte gate (config/checksums.sha1) passes and the rule checker has no [match] finding
      for it. Otherwise its unit and header are restored byte for byte, and the module is rebuilt.

   Report, one line per target: exact (kept), differs, pending (a [match] rule), no build (compile or
   link error) or not portable (why). Exit status 1 if a target was not kept.

   -n          dry run: plan and print the edits, write nothing
   -v          with -n: the new definition and header lines; otherwise the listing of a differing target
   -m pattern  modules to search for twins (fnmatch, repeatable; default all)
   -s size     -a: only functions of at least size bytes (default 0x10: not the empty functions)
   -j jobs     make -j (default 12)
   -T          self-test of the restore path: every planned definition gets a compile error

   Run it through make (make twinport A="..."), which builds everything first. */
#include "common.h"

#include <ctype.h>
#include <fnmatch.h>
#include <signal.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define R_MIPS_32 2
#define R_MIPS_26 4
#define R_MIPS_HI16 5
#define R_MIPS_LO16 6
#define STT_SECTION 3
#define STB_LOCAL 0

enum { P_PLAN, P_NOTPORT, P_NOBUILD, P_DIFFERS, P_PENDING, P_EXACT };
static const char *const pst_name[] = {"planned", "not portable", "no build", "differs", "pending", "exact"};

/* ---------------------------------------------------------------- module set */

typedef struct {
    const char *name;
    module_t *m;    /* loaded lazily */
    map_t syms;     /* name -> elfsym_t* of the linked ELF (globals and locals by name) */
} mod_t;

static strvec_t g_modnames;
static mod_t *g_mods;
static int g_nmods;
static int g_jobs = 12;
static int g_selftest;

static mod_t *mod_get(const char *name)
{
    for (int i = 0; i < g_nmods; i++)
        if (!strcmp(g_mods[i].name, name)) {
            mod_t *x = &g_mods[i];
            if (!x->m) {
                x->m = xcalloc(1, sizeof(module_t));
                module_init(x->m, x->name);
                module_load(x->m);
                for (int k = 0; k < x->m->elf->nsym; k++) {
                    elfsym_t *s = &x->m->elf->sym[k];
                    if (s->name[0] && s->type != STT_SECTION && s->shndx != ELF_SHN_UNDEF &&
                        !map_has(&x->syms, s->name))
                        map_put(&x->syms, s->name, s);
                }
            }
            return x;
        }
    return NULL;
}

/* Forget a module's loaded state (after a rebuild). */
static void mod_reset(mod_t *x)
{
    x->m = NULL; /* leaked: the tool is short-lived */
    memset(&x->syms, 0, sizeof(x->syms));
}

static void list_modules(void)
{
    static const char *const suf[] = {".yaml", NULL};
    strvec_t files = {0};
    list_files("config", suf, &files);
    for (int i = 0; i < files.n; i++) {
        const char *b = strrchr(files.v[i], '/');
        b = b ? b + 1 : files.v[i];
        char *n = xstrndup(b, strlen(b) - 5);
        sv_push(&g_modnames, n);
        free(n);
    }
    g_nmods = g_modnames.n;
    g_mods = xcalloc(g_nmods, sizeof(mod_t));
    for (int i = 0; i < g_nmods; i++)
        g_mods[i].name = g_modnames.v[i];
}

/* ---------------------------------------------------------------- objects and relocations */

typedef struct {
    uint32_t off;      /* from the function start */
    uint32_t type;
    const char *sym;   /* symbol name; for a section symbol the section's name */
    int local;         /* section symbol or STB_LOCAL */
    const char *secname; /* section the symbol is defined in (object) */
    int32_t addend;
} rel_t;

typedef struct {
    elf_t *o;
    elfsym_t *fs;      /* the function's symbol */
    rel_t *r;
    int nr;
} fobj_t;

static int cmp_rel(const void *a, const void *b)
{
    const rel_t *x = a, *y = b;
    if (x->off != y->off)
        return x->off < y->off ? -1 : 1;
    return (int)x->type - (int)y->type;
}

static int32_t sext16(uint32_t v) { return (int16_t)(v & 0xFFFF); }

/* The function's relocations in its built object, with names and addends. 0 if not found. */
static int fobj_load(fobj_t *fo, const char *obj, const char *fname)
{
    memset(fo, 0, sizeof(*fo));
    fo->o = elf_load(obj);
    if (!fo->o)
        return 0;
    for (int i = 0; i < fo->o->nsym; i++) {
        elfsym_t *s = &fo->o->sym[i];
        if (s->type == ELF_STT_FUNC && s->shndx && s->shndx < fo->o->nsec && !strcmp(s->name, fname)) {
            fo->fs = s;
            break;
        }
    }
    if (!fo->fs)
        return 0;
    elfrel_t *rr;
    int n = elf_rels_for(fo->o, fo->fs->shndx, &rr);
    const elfsec_t *sec = &fo->o->sec[fo->fs->shndx];
    fo->r = xcalloc(n + 1, sizeof(rel_t));
    for (int k = 0; k < n; k++) {
        if (rr[k].off < fo->fs->value || rr[k].off >= fo->fs->value + fo->fs->size)
            continue;
        rel_t *x = &fo->r[fo->nr++];
        x->off = rr[k].off - fo->fs->value;
        x->type = rr[k].type;
        elfsym_t *s = rr[k].sym < (uint32_t)fo->o->nsym ? &fo->o->sym[rr[k].sym] : NULL;
        if (s && s->type == STT_SECTION) {
            x->sym = s->shndx < fo->o->nsec ? fo->o->sec[s->shndx].name : "?";
            x->local = 1;
        } else if (s) {
            x->sym = s->name;
            x->local = s->bind == STB_LOCAL;
        } else
            x->sym = "?";
        x->secname = s && s->shndx && s->shndx < fo->o->nsec ? fo->o->sec[s->shndx].name : "";
        /* raw field, the addend in a REL object */
        x->addend = (int32_t)rd32(fo->o->data + sec->off + rr[k].off);
    }
    free(rr);
    qsort(fo->r, fo->nr, sizeof(rel_t), cmp_rel);
    /* addends: HI16 with its LO16, a lone LO16 with the HI16 before it */
    int32_t *raw = xcalloc(fo->nr + 1, sizeof(int32_t));
    for (int k = 0; k < fo->nr; k++)
        raw[k] = fo->r[k].addend;
    for (int k = 0; k < fo->nr; k++) {
        rel_t *x = &fo->r[k];
        uint32_t w = (uint32_t)raw[k];
        if (x->type == R_MIPS_HI16) {
            int32_t lo = 0;
            for (int j = k + 1; j < fo->nr; j++)
                if (fo->r[j].type == R_MIPS_LO16 && !strcmp(fo->r[j].sym, x->sym)) {
                    lo = sext16(raw[j]);
                    break;
                }
            x->addend = (int32_t)((w & 0xFFFF) << 16) + lo;
        } else if (x->type == R_MIPS_LO16) {
            int32_t hi = 0;
            for (int j = k - 1; j >= 0; j--)
                if (fo->r[j].type == R_MIPS_HI16 && !strcmp(fo->r[j].sym, x->sym)) {
                    hi = (int32_t)(((uint32_t)raw[j] & 0xFFFF) << 16);
                    break;
                }
            x->addend = hi + sext16(w);
        } else if (x->type == R_MIPS_26)
            x->addend = (int32_t)((w & 0x3FFFFFF) << 2);
        else if (x->type != R_MIPS_32)
            x->addend = sext16(w);
    }
    free(raw);
    return 1;
}

/* Retail words with the relocated fields masked (twins.c's key). NULL if outside the file. */
static uint32_t *masked_words(module_t *m, func_t *f, const fobj_t *fo)
{
    uint32_t roff = f->raddr - m->vram + m->rom;
    if (!f->has_raddr || f->raddr < m->vram || (uint64_t)roff + f->rsize > m->exe_len || f->rsize < 4)
        return NULL;
    int n = f->rsize / 4;
    uint32_t *w = xcalloc(n, sizeof(uint32_t));
    for (int i = 0; i < n; i++)
        w[i] = rd32(m->exe + roff + i * 4);
    for (int k = 0; k < fo->nr; k++)
        if (fo->r[k].off / 4 < (uint32_t)n)
            w[fo->r[k].off / 4] &= ~mips_reloc_mask(fo->r[k].type);
    return w;
}

/* ---------------------------------------------------------------- text helpers */

static int is_idc(int c) { return isalnum(c) || c == '_'; }

static int has_word(const char *text, const char *w)
{
    size_t n = strlen(w);
    for (const char *p = strstr(text, w); p; p = strstr(p + 1, w))
        if ((p == text || !is_idc((unsigned char)p[-1])) && !is_idc((unsigned char)p[n]))
            return 1;
    return 0;
}

typedef struct {
    strvec_t from, to;
} ren_t;

static const char *ren_get(const ren_t *r, const char *s, size_t n)
{
    for (int i = 0; i < r->from.n; i++)
        if (strlen(r->from.v[i]) == n && !strncmp(r->from.v[i], s, n))
            return r->to.v[i];
    return NULL;
}

/* Every identifier of text that the map renames, renamed (strings and comments included). */
static char *rename_text(const char *text, const ren_t *r)
{
    size_t cap = strlen(text) * 2 + 64, n = 0;
    char *out = xmalloc(cap);
    for (const char *p = text; *p;) {
        if (is_idc((unsigned char)*p) && (p == text || !is_idc((unsigned char)p[-1]))) {
            const char *e = p;
            while (is_idc((unsigned char)*e))
                e++;
            const char *to = isdigit((unsigned char)*p) ? NULL : ren_get(r, p, e - p);
            const char *s = to ? to : p;
            size_t len = to ? strlen(to) : (size_t)(e - p);
            if (n + len + 1 > cap)
                out = xrealloc(out, cap = (n + len + 1) * 2);
            memcpy(out + n, s, len);
            n += len;
            p = e;
        } else {
            if (n + 2 > cap)
                out = xrealloc(out, cap *= 2);
            out[n++] = *p++;
        }
    }
    out[n] = 0;
    return out;
}

/* Is this a placeholder symbol name (func_/D_/jtbl_ + 8 hex digits)? */
static int is_placeholder(const char *s, size_t n)
{
    size_t p = !strncmp(s, "func_", 5) ? 5 : !strncmp(s, "D_", 2) ? 2 : !strncmp(s, "jtbl_", 5) ? 5 : 0;
    if (!p || n != p + 8)
        return 0;
    for (size_t i = p; i < n; i++)
        if (!isxdigit((unsigned char)s[i]))
            return 0;
    return 1;
}

/* Text with s inserted at offset at. */
static char *str_insert(const char *text, size_t at, const char *s)
{
    size_t a = strlen(text), b = strlen(s);
    char *o = xmalloc(a + b + 1);
    memcpy(o, text, at);
    memcpy(o + at, s, b);
    memcpy(o + at + b, text + at, a - at + 1);
    return o;
}

static char *str_replace_range(const char *text, size_t at, size_t len, const char *s)
{
    size_t a = strlen(text), b = strlen(s);
    char *o = xmalloc(a - len + b + 1);
    memcpy(o, text, at);
    memcpy(o + at, s, b);
    memcpy(o + at + b, text + at + len, a - at - len + 1);
    return o;
}

/* Offset of the start of the line that contains p. */
static size_t line_start(const char *text, size_t p)
{
    while (p > 0 && text[p - 1] != '\n')
        p--;
    return p;
}

static size_t line_end(const char *text, size_t p) /* past the '\n' */
{
    while (text[p] && text[p] != '\n')
        p++;
    return text[p] ? p + 1 : p;
}

/* The INCLUDE_ASM/INCLUDE_RODATA line of name: offset of the line, or -1. */
static long find_include_line(const char *text, const char *macro, const char *name)
{
    char *key = xasprintf(", %s);", name);
    long r = -1;
    for (const char *p = strstr(text, key); p; p = strstr(p + 1, key)) {
        size_t ls = line_start(text, p - text);
        const char *q = text + ls;
        while (*q == ' ' || *q == '\t')
            q++;
        if (!strncmp(q, macro, strlen(macro)) && q[strlen(macro)] == '(') {
            r = (long)ls;
            break;
        }
    }
    free(key);
    return r;
}

/* Depth of #if nesting at offset (only #if/#ifdef/#ifndef/#endif counted). */
static int pp_depth_at(const char *text, size_t at)
{
    int d = 0;
    for (size_t p = 0; p < at;) {
        size_t e = line_end(text, p);
        const char *q = text + p;
        while (*q == ' ' || *q == '\t')
            q++;
        if (*q == '#') {
            q++;
            while (*q == ' ')
                q++;
            if (!strncmp(q, "if", 2))
                d++;
            else if (!strncmp(q, "endif", 5) && d)
                d--;
        }
        p = e;
    }
    return d;
}

/* ---------------------------------------------------------------- headers and includes */

/* Resolve an #include name to a path in the tree, or NULL. */
static char *resolve_include(const char *name, const char *from)
{
    static const char *const dirs[] = {"include/", "include/psyq/", "src/", NULL};
    for (int i = 0; dirs[i]; i++) {
        char *p = xasprintf("%s%s", dirs[i], name);
        if (file_exists(p))
            return p;
        free(p);
    }
    if (from) {
        const char *sl = strrchr(from, '/');
        char *p = xasprintf("%.*s/%s", sl ? (int)(sl - from) : 1, sl ? from : ".", name);
        if (file_exists(p))
            return p;
        free(p);
    }
    return NULL;
}

/* The names of a file's #include lines, in order. */
static void include_names(const char *text, strvec_t *out)
{
    for (size_t p = 0; text[p];) {
        size_t e = line_end(text, p);
        const char *q = text + p;
        while (*q == ' ' || *q == '\t')
            q++;
        if (*q == '#') {
            q++;
            while (*q == ' ')
                q++;
            if (!strncmp(q, "include", 7)) {
                q += 7;
                while (*q == ' ')
                    q++;
                char close = *q == '<' ? '>' : *q == '"' ? '"' : 0;
                const char *z = close ? strchr(q + 1, close) : NULL;
                if (z && z < text + e) {
                    char *n = xstrndup(q + 1, z - q - 1);
                    sv_push(out, n);
                    free(n);
                }
            }
        }
        p = e;
    }
}

/* Transitive include closure of path (paths), path itself first. text overrides the file's content. */
static void include_closure(const char *path, const char *text, strvec_t *out)
{
    if (sv_find(out, path) >= 0)
        return;
    sv_push(out, path);
    char *t = text ? xstrdup(text) : (char *)read_file(path, NULL);
    if (!t)
        return;
    strvec_t names = {0};
    include_names(t, &names);
    for (int i = 0; i < names.n; i++) {
        char *p = resolve_include(names.v[i], path);
        if (p)
            include_closure(p, NULL, out);
        free(p);
    }
    free(t);
}

/* Text of a file, or the overriding text for it. */
typedef struct {
    strvec_t path;
    strvec_t text;
} vfs_t;

static const char *vfs_text(vfs_t *v, const char *path)
{
    int i = sv_find(&v->path, path);
    if (i >= 0)
        return v->text.v[i];
    char *t = (char *)read_file(path, NULL);
    sv_push(&v->path, path);
    sv_push(&v->text, t ? t : "");
    free(t);
    return v->text.v[v->path.n - 1];
}

/* Is offset p (on the line that starts at ls) inside a // or block comment that starts on that line? */
static int after_comment(const char *text, size_t ls, size_t p)
{
    for (size_t i = ls; i + 1 < p; i++)
        if (text[i] == '/' && (text[i + 1] == '/' || text[i + 1] == '*'))
            return 1;
    return 0;
}

/* A copy of C text with comments and string literals blanked (newlines kept). */
static char *strip_comments(const char *text)
{
    char *o = xstrdup(text);
    for (char *q = o; *q;) {
        if (q[0] == '/' && q[1] == '/') {
            while (*q && *q != '\n')
                *q++ = ' ';
        } else if (q[0] == '/' && q[1] == '*') {
            *q++ = ' ';
            *q++ = ' ';
            while (*q && !(q[0] == '*' && q[1] == '/')) {
                if (*q != '\n')
                    *q = ' ';
                q++;
            }
            if (*q) {
                *q++ = ' ';
                *q++ = ' ';
            }
        } else if (*q == '"' || *q == '\'') {
            char d = *q++;
            while (*q && *q != d && *q != '\n') {
                if (*q == '\\' && q[1])
                    *q++ = ' ';
                *q++ = ' ';
            }
            if (*q == d)
                q++;
        } else
            q++;
    }
    return o;
}

/* The code of a declaration (up to its ';'), whitespace collapsed: for comparing two of them. */
static char *decl_code(const char *d)
{
    char *o = xmalloc(strlen(d) + 1);
    size_t n = 0;
    int sp = 0;
    for (const char *q = d; *q && *q != ';'; q++) {
        if (isspace((unsigned char)*q)) {
            sp = n > 0;
            continue;
        }
        if (sp && (is_idc((unsigned char)*q) && n && is_idc((unsigned char)o[n - 1])))
            o[n++] = ' ';
        sp = 0;
        o[n++] = *q;
    }
    o[n] = 0;
    return o;
}

/* A declaration of name in text: the whole statement (lines), or NULL. Function prototypes (name
   followed by '(' and ending in ';' before any '{') and extern declarations count. */
static char *find_decl(const char *text, const char *name)
{
    size_t n = strlen(name);
    for (const char *p = strstr(text, name); p; p = strstr(p + 1, name)) {
        if ((p > text && is_idc((unsigned char)p[-1])) || is_idc((unsigned char)p[n]))
            continue;
        size_t ls = line_start(text, p - text);
        const char *q = text + ls;
        while (*q == ' ' || *q == '\t')
            q++;
        if (*q == '/' || *q == '#' || *q == '*' || q != text + ls)
            continue; /* comments, directives, indented (struct members, bodies) */
        /* the statement: up to ';' (stop at '{' or '=': a definition) */
        const char *e = q;
        int paren = 0;
        while (*e && !(*e == ';' && paren == 0) && *e != '{' && !(*e == '=' && paren == 0)) {
            if (*e == '(')
                paren++;
            else if (*e == ')')
                paren--;
            e++;
        }
        if (*e != ';' || p >= e || after_comment(text, ls, p - text))
            continue;
        const char *a = p + n;
        while (*a == ' ')
            a++;
        int is_extern = !strncmp(q, "extern", 6) && !is_idc((unsigned char)q[6]);
        if (!is_extern && *a != '(')
            continue;
        if (strncmp(q, "typedef", 7) == 0)
            continue;
        size_t le = line_end(text, e - text);
        return xstrndup(text + ls, le - ls);
    }
    return NULL;
}

/* Is name declared (or defined) in any file of the list (texts through the vfs)? */
static int declared_in(vfs_t *v, const strvec_t *files, const char *name, const char *self_text)
{
    for (int i = 0; i < files->n; i++) {
        const char *t = i == 0 && self_text ? self_text : vfs_text(v, files->v[i]);
        if (!has_word(t, name))
            continue;
        char *d = find_decl(t, name);
        if (d) {
            free(d);
            return 1;
        }
        /* a definition at file scope: "type name(" or "type name[...] =" / "type name =" */
        size_t n = strlen(name);
        for (const char *p = strstr(t, name); p; p = strstr(p + 1, name)) {
            if ((p > t && is_idc((unsigned char)p[-1])) || is_idc((unsigned char)p[n]))
                continue;
            size_t ls = line_start(t, p - t);
            if (t[ls] == ' ' || t[ls] == '\t' || t[ls] == '/' || t[ls] == '#' || t[ls] == '*')
                continue;
            if (after_comment(t, ls, p - t))
                continue;
            if (!strncmp(t + ls, "INCLUDE_", 8))
                continue;
            return 1;
        }
    }
    return 0;
}

/* Does any file of the list declare or define name in its code (comments and strings blanked)? */
static int declared_in_code(vfs_t *v, const strvec_t *files, const char *name)
{
    for (int i = 0; i < files->n; i++) {
        const char *t = vfs_text(v, files->v[i]);
        if (!has_word(t, name))
            continue;
        char *c = strip_comments(t);
        strvec_t one = {0};
        sv_push(&one, files->v[i]);
        int seen = declared_in(v, &one, name, c);
        free(c);
        if (seen)
            return 1;
    }
    return 0;
}

/* Names a file defines that a body could use: macros, typedefs, struct/union/enum tags, enum constants
   and functions with bodies (static inline helpers). */
/* the text of #define name in path (whitespace runs as one blank), or NULL */
static const char *macro_text(const char *path, const char *name)
{
    if (!file_exists(path))
        return NULL;
    srcfile_t *f = src_load(path);
    for (int i = 0; i < f->ndir; i++)
        if (f->dir[i].macro && !strcmp(f->dir[i].macro, name)) {
            const char *t = f->dir[i].text;
            char *o = xmalloc(strlen(t) + 1), *w = o;
            int blank = 0;
            for (; *t; t++)
                if (isspace((unsigned char)*t))
                    blank = 1;
                else {
                    if (blank && w > o)
                        *w++ = ' ';
                    blank = 0;
                    *w++ = *t;
                }
            *w = 0;
            return o;
        }
    return NULL;
}

static int file_defines(const char *path, const char *name)
{
    if (!file_exists(path))
        return 0;
    srcfile_t *f = src_load(path);
    size_t n = strlen(name);
    for (int i = 0; i < f->ndir; i++)
        if (f->dir[i].macro && !strcmp(f->dir[i].macro, name))
            return 1;
    for (int i = 0; i < f->nfn; i++)
        if (!strcmp(f->fn[i].name, name))
            return 2;
    for (int i = 0; i + 1 < f->ntok; i++) {
        tok_t *t = &f->tok[i];
        if (t->kind != T_ID || (size_t)t->len != n || strncmp(t->s, name, n))
            continue;
        if (t->fn >= 0)
            continue;
        tok_t *pv = i ? &f->tok[i - 1] : NULL;
        tok_t *nx = &f->tok[i + 1];
        /* typedef name: "} name ;" or "typedef ... name ;" at depth 0 */
        if (t->depth == 0 && tok_is(nx, ";") && pv && (tok_is(pv, "}") || pv->kind == T_ID || tok_is(pv, "*"))) {
            for (int k = i - 1; k >= 0 && f->tok[k].depth == 0 && !tok_is(&f->tok[k], ";"); k--)
                if (tok_is(&f->tok[k], "typedef"))
                    return 3;
            if (pv && tok_is(pv, "}")) {
                for (int k = i - 1; k >= 0; k--)
                    if (f->tok[k].depth == 0 && tok_is(&f->tok[k], ";"))
                        break;
                    else if (tok_is(&f->tok[k], "typedef"))
                        return 3;
            }
        }
        /* tag: struct name { */
        if (pv && (tok_is(pv, "struct") || tok_is(pv, "union") || tok_is(pv, "enum")) && tok_is(nx, "{"))
            return 4;
        /* enum constant: inside an enum's braces, followed by '=' ',' or '}' */
        if (t->depth > 0 && (tok_is(nx, "=") || tok_is(nx, ",") || tok_is(nx, "}"))) {
            for (int k = i - 1; k >= 0; k--)
                if (tok_is(&f->tok[k], "{")) {
                    if (k >= 1 && (tok_is(&f->tok[k - 1], "enum") ||
                                   (k >= 2 && tok_is(&f->tok[k - 2], "enum"))))
                        return 5;
                    break;
                }
        }
    }
    return 0;
}

/* ---------------------------------------------------------------- plans */

typedef struct {
    const char *path;
    char *old;      /* NULL: did not exist */
    char *new_text;
} edit_t;

typedef struct {
    const char *smod, *sname, *dmod, *dname;
    func_t *sf, *df;
    int status;
    char why[600];
    char note[400];  /* names in comments without a counterpart in the target */
    ren_t ren;
    edit_t ed[2];   /* unit .c, unit .h */
    int ned;
    int round;
    char *defn;     /* -v: the new definition */
    char *hlines;   /* -v: what the header got */
} plan_t;

static plan_t *g_plan;
static int g_nplan;

static void notport(plan_t *p, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void notport(plan_t *p, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(p->why, sizeof(p->why), fmt, ap);
    va_end(ap);
    p->status = P_NOTPORT;
}

static int ren_add(plan_t *p, const char *from, const char *to)
{
    for (int i = 0; i < p->ren.from.n; i++)
        if (!strcmp(p->ren.from.v[i], from)) {
            if (strcmp(p->ren.to.v[i], to)) {
                notport(p, "%s stands for two target symbols, %s and %s", from, p->ren.to.v[i], to);
                return 0;
            }
            return 1;
        }
    sv_push(&p->ren.from, from);
    sv_push(&p->ren.to, to);
    return 1;
}

/* A named target symbol at address a, preferring globals with the name of a function or datum. */
static const char *sym_at(mod_t *x, uint32_t a)
{
    const char *best = NULL;
    for (int k = 0; k < x->m->elf->nsym; k++) {
        elfsym_t *s = &x->m->elf->sym[k];
        if (s->value != a || !s->name[0] || s->type == STT_SECTION || s->shndx == ELF_SHN_UNDEF)
            continue;
        if (s->name[0] == '.' || strchr(s->name, '.'))
            continue;
        if (!best || (s->bind != STB_LOCAL && s->type != 0))
            best = s->name;
    }
    return best;
}

/* Users of sym in the module's asm and sources other than the given files. */
static const char *other_user(const char *mod, const char *sym, const char *skip1, const char *skip2,
                              const char *unit_c)
{
    static const char *const suf[] = {".s", NULL};
    static char found[512];
    char *dir = xasprintf("asm/%s", mod);
    strvec_t files = {0};
    list_files(dir, suf, &files);
    free(dir);
    for (int i = 0; i < files.n; i++) {
        if ((skip1 && !strcmp(files.v[i], skip1)) || (skip2 && !strcmp(files.v[i], skip2)))
            continue;
        char *t = (char *)read_file(files.v[i], NULL);
        int hit = t && has_word(t, sym);
        free(t);
        if (hit) {
            snprintf(found, sizeof(found), "%s", files.v[i]);
            return found;
        }
    }
    /* C text besides the INCLUDE_RODATA line */
    char *t = (char *)read_file(unit_c, NULL);
    if (t) {
        long l = find_include_line(t, "INCLUDE_RODATA", sym);
        if (l >= 0) {
            size_t e = line_end(t, l);
            memmove(t + l, t + e, strlen(t + e) + 1);
        }
        int hit = has_word(t, sym);
        free(t);
        if (hit) {
            snprintf(found, sizeof(found), "%s", unit_c);
            return found;
        }
    }
    return NULL;
}

/* The asm folder of an INCLUDE_ASM line: INCLUDE_ASM("asm/m/nonmatchings/u", f); */
static char *include_folder(const char *line)
{
    const char *a = strchr(line, '"');
    const char *b = a ? strchr(a + 1, '"') : NULL;
    return a && b ? xstrndup(a + 1, b - a - 1) : NULL;
}

/* The definition of a C function with the comments directly before it (its banner). */
static char *source_definition(const char *path, const char *name, srcfile_t **out)
{
    srcfile_t *f = src_load(path);
    *out = f;
    for (int i = 0; i < f->nfn; i++) {
        cfunc_t *c = &f->fn[i];
        if (strcmp(c->name, name) || c->close < 0)
            continue;
        int start = f->tok[c->head].off;
        int end = f->tok[c->close].off + 1;
        for (;;) {
            int best = -1;
            for (int k = 0; k < f->ncom; k++)
                if (f->com[k].endoff <= start && (best < 0 || f->com[k].endoff > f->com[best].endoff))
                    best = k;
            if (best < 0)
                break;
            int nl = 0, ok = 1;
            for (int q = f->com[best].endoff; q < start; q++) {
                if (f->text[q] == '\n')
                    nl++;
                else if (!isspace((unsigned char)f->text[q]))
                    ok = 0;
            }
            /* a comment's own line ending is not part of endoff for // comments */
            if (!ok || nl > 1)
                break;
            start = f->com[best].off;
        }
        start = line_start(f->text, start);
        return xasprintf("%.*s\n", end - start, f->text + start);
    }
    return NULL;
}

/* A prototype made from the head of name's C definition in path (return type through the parameter
   list, then ';'), for a function no header declares (handlers defined before their table). NULL for
   no definition, a static function or a K&R definition (parameter declarations after the list). */
static char *proto_from_definition(const char *path, const char *name)
{
    srcfile_t *f = src_load(path);
    for (int i = 0; i < f->nfn; i++) {
        cfunc_t *c = &f->fn[i];
        if (strcmp(c->name, name) || c->open < 0)
            continue;
        int start = f->tok[c->head].off, end = f->tok[c->open].off;
        while (end > start && isspace((unsigned char)f->text[end - 1]))
            end--;
        if (end <= start || f->text[end - 1] != ')' || !strncmp(f->text + start, "static", 6))
            return NULL;
        if (line_start(f->text, start) != (size_t)start)
            return NULL;
        return xasprintf("%.*s;\n", end - start, f->text + start);
    }
    return NULL;
}

/* Offset of name's C definition (its head) in path, or -1. */
static long defn_offset(const char *path, const char *name)
{
    srcfile_t *f = src_load(path);
    for (int i = 0; i < f->nfn; i++)
        if (!strcmp(f->fn[i].name, name) && f->fn[i].open >= 0)
            return f->tok[f->fn[i].head].off;
    return -1;
}

/* Section of a target symbol in the linked module: "past" (absolute: the undefined-symbols list),
   ".rodata", ".data" ... */
static const char *target_section(mod_t *x, const char *sym)
{
    elfsym_t *s = map_get(&x->syms, sym);
    if (!s || s->shndx == ELF_SHN_ABS || s->shndx >= 0xFF00)
        return "past";
    const char *n = s->shndx < x->m->elf->nsec ? x->m->elf->sec[s->shndx].name : "";
    if (strstr(n, "rodata"))
        return ".rodata";
    if (strstr(n, "bss"))
        return ".bss";
    return ".data";
}

static const char *block_comment(const char *sec)
{
    if (!strcmp(sec, "past"))
        return "// this unit's data past the program image (its bss; the modules do not model it yet)\n";
    if (!strcmp(sec, ".rodata"))
        return "// this unit's .rodata (still asm)\n";
    return "// this unit's .data (still asm)\n";
}

/* Insert a prototype line into a unit header. */
static char *header_add_proto(const char *h, const char *line)
{
    const char *m = strstr(h, "\nint  main(");
    if (!m)
        m = strstr(h, "\nint main(");
    if (m)
        return str_insert(h, m - h + 1, line);
    /* after the last prototype line */
    long last = -1;
    for (size_t p = 0; h[p];) {
        size_t e = line_end(h, p);
        if (h[p] != ' ' && h[p] != '/' && h[p] != '#' && h[p] != '\n' && memchr(h + p, '(', e - p) &&
            strncmp(h + p, "extern", 6)) {
            /* a prototype over several lines ends at its ';' */
            while (h[e] && !memchr(h + p, ';', e - p)) {
                p = e;
                e = line_end(h, p);
            }
            last = e;
        }
        p = e;
    }
    if (last >= 0)
        return str_insert(h, last, line);
    const char *b = strstr(h, "\n// this unit's");
    if (b)
        return str_insert(h, b - h + 1, xasprintf("%s\n", line));
    const char *en = strstr(h, "\n#endif");
    size_t at = en ? (size_t)(en - h + 1) : strlen(h);
    return str_insert(h, at, xasprintf("%s\n", line));
}

/* The address in the name an extern line declares (D_XXXXXXXX before its ';'), or 0. */
static uint32_t decl_addr(const char *line)
{
    const char *e = line;
    while (*e && *e != ';' && *e != '\n')
        e++;
    for (const char *q = line; q + 10 <= e; q++)
        if (q[0] == 'D' && q[1] == '_' && (q == line || !is_idc((unsigned char)q[-1])) && is_placeholder(q, 10) &&
            !is_idc((unsigned char)q[10]))
            return strtoul(q + 2, NULL, 16);
    return 0;
}

/* Insert an extern line at the end of the header block that starts with comment. */
static char *header_add_extern(const char *h, const char *comment, const char *line)
{
    const char *b = strstr(h, comment);
    if (b) {
        /* in address order among the block's placeholder data (D_XXXXXXXX), else at its end */
        uint32_t a = decl_addr(line);
        size_t p = b - h + strlen(comment);
        while (h[p] && h[p] != '\n' && strncmp(h + p, "#endif", 6)) {
            uint32_t q = decl_addr(h + p);
            if (a && q && q > a && !strncmp(h + p, "extern", 6))
                break;
            p = line_end(h, p);
        }
        return str_insert(h, p, line);
    }
    const char *en = strstr(h, "\n#endif");
    size_t at = en ? (size_t)(en - h + 1) : strlen(h);
    int blank = at >= 2 && h[at - 1] == '\n' && h[at - 2] == '\n';
    return str_insert(h, at, xasprintf("%s%s%s\n", blank ? "" : "\n", comment, line));
}

/* Add #include "name" after the last #include of a C file. */
static char *c_add_include(const char *c, const char *name)
{
    long last = -1;
    for (size_t p = 0; c[p];) {
        size_t e = line_end(c, p);
        if (!strncmp(c + p, "#include", 8))
            last = e;
        p = e;
    }
    char *line = xasprintf("#include \"%s\"\n", name);
    char *r = str_insert(c, last >= 0 ? (size_t)last : 0, line);
    free(line);
    return r;
}

/* Add #include <name> (sdk) or "name" before the unit's own header include (the last #include of a
   unit), or after the last #include. */
static char *c_add_include_name(const char *c, const char *name, int sdk)
{
    long last = -1, lastq = -1;
    for (size_t p = 0; c[p];) {
        size_t e = line_end(c, p);
        if (!strncmp(c + p, "#include", 8)) {
            last = e;
            if (strchr(c + p, '"') && strchr(c + p, '"') < c + e)
                lastq = p;
            else
                lastq = -1;
        }
        p = e;
    }
    char *line = sdk ? xasprintf("#include <%s>\n", name) : xasprintf("#include \"%s\"\n", name);
    size_t at = sdk && lastq >= 0 ? (size_t)lastq : last >= 0 ? (size_t)last : 0;
    char *r = str_insert(c, at, line);
    free(line);
    return r;
}

static const char *include_rel(const char *path)
{
    if (!strncmp(path, "include/psyq/", 13))
        return path + 13;
    if (!strncmp(path, "include/", 8))
        return path + 8;
    if (!strncmp(path, "src/", 4))
        return path + 4;
    return path;
}

static int is_keyword(const char *s, size_t n)
{
    static const char *const kw[] = {"auto", "break", "case", "char", "const", "continue", "default", "do",
                                     "double", "else", "enum", "extern", "float", "for", "goto", "if", "int",
                                     "long", "register", "return", "short", "signed", "sizeof", "static",
                                     "struct", "switch", "typedef", "union", "unsigned", "void", "volatile",
                                     "while", "inline", "__inline__", "__asm__", "asm", NULL};
    for (int i = 0; kw[i]; i++)
        if (strlen(kw[i]) == n && !strncmp(kw[i], s, n))
            return 1;
    return 0;
}

/* The literals a C definition makes go to .rodata where the compiler meets the function. A map
   unit keeps its INCLUDE_RODATA lines (the map data) at its end; when the definition at offset
   def now makes a literal that retail has after that data, the lines move before the code, after
   the last #include, as in src/cdstg098/map_098_vassims_lab.c. Only when every INCLUDE_RODATA line follows def. */
static char *rodata_before_code(const char *c, size_t def)
{
    size_t first = 0;
    int n = 0;
    for (size_t p = 0; c[p];) {
        size_t e = line_end(c, p);
        if (!strncmp(c + p, "INCLUDE_RODATA(", 15)) {
            if (p < def)
                return xstrdup(c);
            if (!n++)
                first = p;
        }
        p = e;
    }
    if (!n)
        return xstrdup(c);
    (void)first;
    /* the lines, in order, and the text without them */
    size_t len = strlen(c);
    char *rest = xmalloc(len + 1), *lines = xmalloc(len * 2 + 256);
    size_t rn = 0, ln = 0;
    for (size_t p = 0; c[p];) {
        size_t e = line_end(c, p);
        if (!strncmp(c + p, "INCLUDE_RODATA(", 15)) {
            memcpy(lines + ln, c + p, e - p);
            ln += e - p;
            lines[ln++] = '\n';
            /* drop one blank line after it */
            if (c[e] == '\n')
                e++;
        } else {
            memcpy(rest + rn, c + p, e - p);
            rn += e - p;
        }
        p = e;
    }
    rest[rn] = 0;
    lines[ln] = 0;
    while (rn > 1 && rest[rn - 1] == '\n' && rest[rn - 2] == '\n')
        rest[--rn] = 0;
    long last = -1;
    for (size_t p = 0; rest[p];) {
        size_t e = line_end(rest, p);
        if (!strncmp(rest + p, "#include", 8))
            last = e;
        p = e;
    }
    char *block = xasprintf("\n// the map data (main reads it through the descriptor at its start); the literals of "
                            "the C\n// functions follow it in .rodata\n\n%s", lines);
    char *r = str_insert(rest, last >= 0 ? (size_t)last : 0, block);
    free(rest);
    free(lines);
    free(block);
    return r;
}

/* The twin in module x of function f of module y (masked retail bytes), if there is exactly one. */
static const char *twin_in(mod_t *y, func_t *f, mod_t *x)
{
    fobj_t fo;
    if (!f->obj || !fobj_load(&fo, f->obj, f->name))
        return NULL;
    uint32_t *w = masked_words(y->m, f, &fo);
    elf_free(fo.o);
    if (!w)
        return NULL;
    const char *hit = NULL;
    int n = 0;
    for (int j = 0; j < x->m->nfunc; j++) {
        func_t *g = &x->m->funcs[j];
        if (g->rsize != f->rsize || !g->obj || !g->has_raddr || g->orig_asm)
            continue;
        fobj_t go;
        if (!fobj_load(&go, g->obj, g->name))
            continue;
        uint32_t *v = masked_words(x->m, g, &go);
        elf_free(go.o);
        if (v && !memcmp(v, w, f->rsize)) {
            hit = g->name;
            n++;
        }
        free(v);
    }
    free(w);
    return n == 1 ? hit : NULL;
}

static void comment_names(plan_t *p, const char *defn, mod_t *sx, mod_t *dx)
{
    for (const char *q = defn; *q;) {
        if (!(is_idc((unsigned char)*q) && (q == defn || !is_idc((unsigned char)q[-1])))) {
            q++;
            continue;
        }
        const char *e = q;
        while (is_idc((unsigned char)*e))
            e++;
        if (is_placeholder(q, e - q) && !ren_get(&p->ren, q, e - q)) {
            char *id = xstrndup(q, e - q);
            elfsym_t *s = map_get(&sx->syms, id);
            /* the source program's own symbol (not one of main's, which every program sees) */
            if (s && s->value >= sx->m->vram && strcmp(p->smod, p->dmod)) {
                func_t *f = module_func(sx->m, id);
                const char *t = f ? twin_in(sx, f, dx) : NULL;
                if (t) {
                    sv_push(&p->ren.from, id);
                    sv_push(&p->ren.to, t);
                } else if (strlen(p->note) + strlen(id) + 20 < sizeof(p->note)) {
                    strcat(p->note, p->note[0] ? ", " : "comments name ");
                    strcat(p->note, id);
                }
            }
            free(id);
        }
        q = e;
    }
}

static void build_plan(plan_t *p, ruleset_t *rs)
{
    mod_t *sx = mod_get(p->smod), *dx = mod_get(p->dmod);
    if (!sx || !dx) {
        notport(p, "no module %s", !sx ? p->smod : p->dmod);
        return;
    }
    p->sf = module_func(sx->m, p->sname);
    p->df = module_func(dx->m, p->dname);
    if (!p->sf || !p->df) {
        notport(p, "%s is not a function of %s", !p->sf ? p->sname : p->dname, !p->sf ? p->smod : p->dmod);
        return;
    }
    func_t *sf = p->sf, *df = p->df;
    /* the source: C, exact, no [match] finding */
    if (!sf->unit || strlen(sf->unit) < 2 || strcmp(sf->unit + strlen(sf->unit) - 2, ".c")) {
        notport(p, "source %s is not in a C unit", p->sname);
        return;
    }
    diffres_t d = func_diff(sx->m, sf, 0, NULL);
    if (!d.ok) {
        notport(p, "source %s:%s is not byte-exact", p->smod, p->sname);
        return;
    }
    srcfile_t *ssrc;
    char *defn = source_definition(sf->unit, p->sname, &ssrc);
    if (!defn) {
        notport(p, "source %s is not defined in C in %s", p->sname, sf->unit);
        return;
    }
    const finding_t *bf = rules_blocking(rs, sf->unit, p->sname);
    if (bf) {
        notport(p, "source is MATCH-PENDING (%s: %s)", bf->rule, bf->msg);
        return;
    }
    /* the target: INCLUDE_ASM in a C unit of its own module, outside any #if */
    char *unitdir = xasprintf("src/%s/", p->dmod);
    if (!df->unit || strncmp(df->unit, unitdir, strlen(unitdir)) || strcmp(df->unit + strlen(df->unit) - 2, ".c")) {
        notport(p, "target is not in a C unit of %s (%s)", p->dmod, df->unit ? df->unit : "no object");
        return;
    }
    const char *c_path = df->unit;
    char *ctext = (char *)read_file(c_path, NULL);
    long il = find_include_line(ctext, "INCLUDE_ASM", p->dname);
    if (il < 0) {
        notport(p, "no INCLUDE_ASM of %s in %s (already C?)", p->dname, c_path);
        return;
    }
    if (pp_depth_at(ctext, il)) {
        notport(p, "the INCLUDE_ASM of %s is inside an #if (a parked draft): port by hand", p->dname);
        return;
    }
    size_t ile = line_end(ctext, il);
    char *iline = xstrndup(ctext + il, ile - il);
    char *folder = include_folder(iline);
    char *dasm = xasprintf("%s/%s.s", folder ? folder : "?", p->dname);
    char *dunit = folder && strrchr(folder, '/') ? xstrdup(strrchr(folder, '/') + 1) : NULL;
    if (!dunit) {
        notport(p, "cannot read the INCLUDE_ASM folder in %s", c_path);
        return;
    }

    /* relocations */
    fobj_t so, dob;
    if (!sf->obj || !fobj_load(&so, sf->obj, p->sname)) {
        notport(p, "no object for %s", p->sname);
        return;
    }
    if (!df->obj || !fobj_load(&dob, df->obj, p->dname)) {
        notport(p, "no object for %s", p->dname);
        return;
    }
    if (sf->rsize != df->rsize) {
        notport(p, "sizes differ (0x%X, 0x%X)", sf->rsize, df->rsize);
        return;
    }
    uint32_t *sw = masked_words(sx->m, sf, &so), *dw = masked_words(dx->m, df, &dob);
    if (!sw || !dw || memcmp(sw, dw, sf->rsize)) {
        notport(p, "not a twin: the masked retail bytes differ");
        return;
    }
    if (so.nr != dob.nr) {
        notport(p, "relocation counts differ (%d, %d)", so.nr, dob.nr);
        return;
    }
    strvec_t drop = {0};
    if (!ren_add(p, p->sname, p->dname))
        return;
    for (int k = 0; k < so.nr; k++) {
        rel_t *a = &so.r[k], *b = &dob.r[k];
        if (a->off != b->off || a->type != b->type) {
            notport(p, "relocations differ at +0x%X", a->off < b->off ? a->off : b->off);
            return;
        }
        if (a->local) {
            /* a table or literal the source C makes itself, or a local label */
            if (b->local) {
                if (strcmp(a->secname, b->secname) && !(strstr(a->secname, "text") && strstr(b->secname, "text"))) {
                    notport(p, "+0x%X: local symbols in %s and %s", a->off, a->secname, b->secname);
                    return;
                }
                continue;
            }
            if (!strstr(a->secname, "rodata")) {
                notport(p, "+0x%X: the source refers to local %s data (static?) where the target has %s", a->off,
                        a->secname, b->sym);
                return;
            }
            char *own = (char *)read_file(dasm, NULL);
            char *lab = xasprintf("dlabel %s\n", b->sym);
            int mine = own && strstr(own, lab);
            free(own);
            free(lab);
            if (mine)
                continue;
            if (find_include_line(ctext, "INCLUDE_RODATA", b->sym) < 0) {
                notport(p, "+0x%X: the source's own rodata pairs with %s, which is not this unit's INCLUDE_RODATA",
                        a->off, b->sym);
                return;
            }
            char *rs_path = xasprintf("%s/%s.s", folder, b->sym);
            const char *u = other_user(p->dmod, b->sym, rs_path, dasm, c_path);
            if (u) {
                notport(p, "+0x%X: the rodata %s is also used by %s", a->off, b->sym, u);
                return;
            }
            if (sv_find(&drop, b->sym) < 0)
                sv_push(&drop, b->sym);
            continue;
        }
        if (b->local) {
            notport(p, "+0x%X: %s pairs with a local symbol (%s) in the target", a->off, a->sym, b->sym);
            return;
        }
        const char *to = b->sym;
        if (a->addend != b->addend) {
            elfsym_t *ys = map_get(&dx->syms, b->sym);
            if (!ys) {
                notport(p, "+0x%X: %s+%d against %s+%d, and %s has no address", a->off, a->sym, a->addend, b->sym,
                        b->addend, b->sym);
                return;
            }
            uint32_t want = ys->value + b->addend - a->addend;
            to = sym_at(dx, want);
            if (!to) {
                notport(p, "+0x%X: %s+%d against %s+%d: %s has no symbol at 0x%08X", a->off, a->sym, a->addend,
                        b->sym, b->addend, p->dmod, want);
                return;
            }
        }
        if (!ren_add(p, a->sym, to))
            return;
    }

    /* every mapped name the target needs must be in the body (not hidden in a macro) */
    for (int i = 0; i < p->ren.from.n; i++)
        if (strcmp(p->ren.from.v[i], p->ren.to.v[i]) && !has_word(strip_comments(defn), p->ren.from.v[i])) {
            notport(p, "%s is not named in the body (a macro or helper outside it refers to it)", p->ren.from.v[i]);
            return;
        }

    /* names the comments use (handlers, data) that the code does not: the target's twin of a
       source function, by masked bytes; else noted in the report */
    comment_names(p, defn, sx, dx);

    /* identifiers of the body that only the source's own files define */
    strvec_t sinc = {0}, dinc = {0};
    include_closure(sf->unit, NULL, &sinc);
    char *code = strip_comments(defn);
    for (const char *q = code; *q;) {
        if (is_idc((unsigned char)*q) && !isdigit((unsigned char)*q) && (q == code || !is_idc((unsigned char)q[-1]))) {
            const char *e = q;
            while (is_idc((unsigned char)*e))
                e++;
            size_t n = e - q;
            if (!is_keyword(q, n) && !ren_get(&p->ren, q, n)) {
                char *id = xstrndup(q, n);
                int kind = file_defines(sf->unit, id);
                if (kind && strcmp(id, p->sname)) {
                    notport(p, "the body uses %s, which %s defines: move it to a header first", id, sf->unit);
                    return;
                }
                char *priv = xasprintf("include/%s/", p->smod);
                for (int k = 1; k < sinc.n; k++)
                    if (!strncmp(sinc.v[k], priv, strlen(priv)) && strcmp(p->smod, p->dmod) &&
                        file_defines(sinc.v[k], id)) {
                        /* a macro the target's own headers define the same way (each overlay its own MIN) */
                        const char *mt = macro_text(sinc.v[k], id);
                        if (mt) {
                            if (!dinc.n)
                                include_closure(df->unit, NULL, &dinc);
                            int same = 0;
                            for (int d = 0; d < dinc.n && !same; d++) {
                                const char *dt = macro_text(dinc.v[d], id);
                                same = dt && !strcmp(dt, mt);
                            }
                            if (same)
                                continue;
                        }
                        notport(p, "the body uses %s, which %s defines: move it to a shared header first", id,
                                sinc.v[k]);
                        return;
                    }
                free(priv);
                free(id);
            }
            q = e;
        } else
            q++;
    }

    /* the source's own #includes whose macros, types or functions the body uses */
    strvec_t need_inc = {0};
    {
        strvec_t names = {0};
        char *st = (char *)read_file(sf->unit, NULL);
        include_names(st, &names);
        free(st);
        for (int k = 0; k < names.n; k++) {
            char *hp = resolve_include(names.v[k], sf->unit);
            if (!hp)
                continue;
            char *priv = xasprintf("include/%s/", p->smod);
            int private = !strncmp(hp, priv, strlen(priv));
            free(priv);
            if (private)
                continue;
            char *ht = (char *)read_file(hp, NULL);
            int used = 0;
            for (const char *q = code; *q && !used;) {
                if (is_idc((unsigned char)*q) && !isdigit((unsigned char)*q) &&
                    (q == code || !is_idc((unsigned char)q[-1]))) {
                    const char *e = q;
                    while (is_idc((unsigned char)*e))
                        e++;
                    char *id = xstrndup(q, e - q);
                    if (!is_keyword(q, e - q) && has_word(ht, id)) {
                        char *d = find_decl(ht, id);
                        used = d || file_defines(hp, id);
                        free(d);
                    }
                    free(id);
                    q = e;
                } else
                    q++;
            }
            free(ht);
            if (used)
                sv_push(&need_inc, names.v[k]);
            free(hp);
        }
    }

    /* the new texts */
    char *newdef = rename_text(defn, &p->ren);
    if (g_selftest)
        newdef = xasprintf("%s#error twinport self-test\n", newdef);
    char *newc = str_replace_range(ctext, il, ile - il, newdef);
    for (int i = 0; i < drop.n; i++) {
        long l = find_include_line(newc, "INCLUDE_RODATA", drop.v[i]);
        if (l < 0)
            continue;
        size_t e = line_end(newc, l);
        if (newc[e] == '\n')
            e++;
        newc = str_replace_range(newc, l, e - l, "");
    }
    if (drop.n)
        newc = rodata_before_code(newc, il);
    char *h_path = xasprintf("include/%s/%s.h", p->dmod, dunit);
    char *htext = (char *)read_file(h_path, NULL);
    char *h_old = htext ? xstrdup(htext) : NULL;
    if (!htext) {
        char *g = xasprintf("%s_%s_H", p->dmod, dunit);
        for (char *q = g; *q; q++)
            *q = toupper((unsigned char)*q);
        htext = xasprintf("// %s.h -- what %s's unit %s defines (%s; placeholder names, R7)\n\n#ifndef %s\n"
                          "#define %s\n\n#include \"cdstg/cdstg.h\"\n\n#endif /* %s */\n",
                          dunit, p->dmod, dunit, c_path, g, g, g);
        if (strncmp(p->dmod, "cdstg", 5)) {
            free(htext);
            htext = xasprintf("// %s.h -- what %s's unit %s defines (%s; placeholder names, R7)\n\n#ifndef %s\n"
                              "#define %s\n\n#include \"common.h\"\n\n#endif /* %s */\n",
                              dunit, p->dmod, dunit, c_path, g, g, g);
        }
    }
    {
        strvec_t have = {0};
        include_closure(c_path, newc, &have);
        for (int k = 0; k < need_inc.n; k++) {
            char *hp = resolve_include(need_inc.v[k], sf->unit);
            if (hp && sv_find(&have, hp) < 0) {
                newc = c_add_include_name(newc, need_inc.v[k], need_inc.v[k][0] != '<' &&
                                          !strncmp(hp, "include/psyq/", 13));
                sv_push(&have, hp);
            }
            free(hp);
        }
    }
    char *hrel = xasprintf("%s/%s.h", p->dmod, dunit);
    {
        strvec_t names = {0};
        include_names(newc, &names);
        if (sv_find(&names, hrel) < 0)
            newc = c_add_include(newc, hrel);
    }
    /* what the target can see: its unit (new text), its header (new text), their includes */
    vfs_t vfs = {0};
    sv_push(&vfs.path, h_path);
    sv_push(&vfs.text, htext);
    char *hl = xstrdup("");
    for (int i = 0; i < p->ren.from.n; i++) {
        const char *x = p->ren.from.v[i], *y = p->ren.to.v[i];
        /* the include set changes as includes are added: recompute */
        dinc.n = 0;
        include_closure(c_path, newc, &dinc);
        if (sv_find(&dinc, h_path) < 0)
            sv_push(&dinc, h_path);
        /* the source's declaration */
        char *decl = NULL;
        const char *from = NULL;
        for (int k = 1; k < sinc.n && !decl; k++) {
            const char *t = vfs_text(&vfs, sinc.v[k]);
            decl = find_decl(t, x);
            from = sinc.v[k];
        }
        /* no header declares it (a handler defined before its table): the prototype comes from the
           source definition, and goes into the target's unit header */
        int from_defn = 0;
        if (!decl && (decl = proto_from_definition(sf->unit, x)))
            from_defn = 1;
        char *priv = xasprintf("include/%s/", p->smod);
        int is_private = decl && (from_defn || !strncmp(from, priv, strlen(priv)));
        free(priv);
        char *nd = NULL;
        if (is_private) {
            nd = rename_text(decl, &p->ren);
            /* a comment that names the source program's own symbols is dropped */
            char *cm = strstr(nd, "//");
            if (cm) {
                int foreign = 0;
                for (const char *q = cm; *q && *q != '\n'; q++)
                    if (is_idc((unsigned char)*q) && (q == cm || !is_idc((unsigned char)q[-1]))) {
                        const char *e = q;
                        while (is_idc((unsigned char)*e))
                            e++;
                        if (is_placeholder(q, e - q)) {
                            char *id = xstrndup(q, e - q);
                            if (!map_has(&dx->syms, id))
                                foreign = 1;
                            free(id);
                        }
                        q = e - 1;
                    }
                if (foreign) {
                    char *z = cm;
                    while (z > nd && z[-1] == ' ')
                        z--;
                    *z = 0;
                    nd = xasprintf("%s\n", nd);
                }
            }
        }
        /* a function the target's own unit defines in C: defined before the target, it needs
           nothing; after it, its prototype comes from its own definition, not from the source's
           (the twin's callee may differ in return type: an implicit int, a void) */
        if (strcmp(y, p->dname)) {
            long off = defn_offset(c_path, y);
            if (off >= 0 && off < il)
                continue;
            char *own = off >= 0 ? proto_from_definition(c_path, y) : NULL;
            if (own) {
                nd = own;
                is_private = 1;
                if (!decl)
                    decl = own;
            }
        }
        /* a declaration the target's unit header already has: replaced when the source's differs
           (an earlier placeholder prototype) */
        char *old = find_decl(htext, y);
        if (old) {
            if (nd && strcmp(decl_code(old), decl_code(nd))) {
                char *at = strstr(htext, old);
                htext = str_replace_range(htext, at - htext, strlen(old), nd);
                vfs.text.v[0] = htext;
                hl = xasprintf("%s%s  (was: %s", hl, nd, old);
            }
            continue;
        }
        /* the target's own unit text must not count its new definition as a declaration of itself,
           and its other uses (handler tables) only when they come before: use the header set */
        int seen = 0;
        for (int k = 1; k < dinc.n && !seen; k++) {
            strvec_t one = {0};
            sv_push(&one, dinc.v[k]);
            seen = declared_in(&vfs, &one, y, NULL);
        }
        if (seen)
            continue;
        if (!decl) {
            /* the source sees no declaration of x at all (its unit and every file it includes): it
               calls x without a prototype (an R25 exception, e.g. func_8006C6A0), and so does the
               target; the byte gate decides whether the target's view agrees */
            if (!declared_in_code(&vfs, &sinc, x)) {
                hl = xasprintf("%s(%s: called without a prototype, as in the source)\n", hl, y);
                continue;
            }
            notport(p, "no declaration of %s in a header the source includes, and no C definition with a "
                       "prototype in %s", x, sf->unit);
            return;
        }
        if (!is_private) {
            const char *rel = include_rel(from);
            newc = c_add_include(newc, rel);
            hl = xasprintf("%s#include \"%s\" (in %s)\n", hl, rel, c_path);
            continue;
        }
        int is_ext = !strncmp(nd, "extern", 6);
        if (is_ext)
            htext = header_add_extern(htext, block_comment(target_section(dx, y)), nd);
        else
            htext = header_add_proto(htext, nd);
        vfs.text.v[0] = htext;
        hl = xasprintf("%s%s", hl, nd);
    }
    p->ed[0].path = c_path;
    p->ed[0].old = ctext;
    p->ed[0].new_text = newc;
    p->ed[1].path = h_path;
    p->ed[1].old = h_old;
    p->ed[1].new_text = htext;
    p->ned = h_old && !strcmp(h_old, htext) ? 1 : 2;
    p->defn = newdef;
    p->hlines = hl;
    free(unitdir);
}

/* ---------------------------------------------------------------- applying */

static volatile sig_atomic_t g_applying;

static void write_text(const char *path, const char *text)
{
    FILE *f = fopen(path, "wb");
    if (!f)
        die("cannot write %s", path);
    fputs(text, f);
    fclose(f);
}

static void plan_apply(plan_t *p)
{
    for (int i = 0; i < p->ned; i++)
        write_text(p->ed[i].path, p->ed[i].new_text);
}

static void plan_revert(plan_t *p)
{
    for (int i = 0; i < p->ned; i++) {
        if (p->ed[i].old)
            write_text(p->ed[i].path, p->ed[i].old);
        else
            unlink(p->ed[i].path);
    }
}

static plan_t **g_live;
static int g_nlive;

static void on_signal(int sig)
{
    for (int i = 0; i < g_nlive; i++)
        plan_revert(g_live[i]);
    fprintf(stderr, "twinport: interrupted, %d target(s) restored\n", g_nlive);
    _exit(128 + sig);
}

static int run(const char *cmd)
{
    int r = system(cmd);
    return r;
}

/* The [match] findings of the rule checker (a separate process: rules.c keeps global state), without
   line numbers, so that a finding moved by an insertion is the same finding. */
static void rule_findings(strvec_t *out)
{
    out->n = 0;
    FILE *f = popen("build/tools/rulecheck -q 2>/dev/null", "r");
    if (!f)
        die("cannot run build/tools/rulecheck");
    char line[2048];
    while (fgets(line, sizeof(line), f)) {
        char *a = strchr(line, ':');
        char *b = a ? strchr(a + 1, ':') : NULL;
        if (!b)
            continue;
        char *k = xasprintf("%.*s%s", (int)(a - line), line, b);
        sv_push(out, k);
        free(k);
    }
    pclose(f);
}

/* A finding new since the baseline that is in one of the plan's files or names its function. */
static const char *new_finding(const strvec_t *base, const strvec_t *now, const plan_t *p)
{
    for (int i = 0; i < now->n; i++) {
        if (sv_find(base, now->v[i]) >= 0)
            continue;
        const char *l = now->v[i];
        for (int k = 0; k < p->ned; k++) {
            size_t n = strlen(p->ed[k].path);
            if (!strncmp(l, p->ed[k].path, n) && l[n] == ':')
                return l;
        }
        char *fn = xasprintf(" %s:", p->dname);
        int hit = strstr(l, fn) != NULL;
        free(fn);
        if (hit)
            return l;
    }
    return NULL;
}

static void make_modules(const strvec_t *mods, const char *log)
{
    if (!mods->n)
        return;
    size_t cap = 256;
    for (int i = 0; i < mods->n; i++)
        cap += strlen(mods->v[i]) + 16;
    char *cmd = xmalloc(cap + strlen(log) + 64);
    int n = sprintf(cmd, "env -u MAKEFLAGS -u MFLAGS -u MAKELEVEL make -k -j%d", g_jobs);
    for (int i = 0; i < mods->n; i++)
        n += sprintf(cmd + n, " build/%s.exe", mods->v[i]);
    sprintf(cmd + n, " >%s 2>&1", log);
    run(cmd);
    free(cmd);
}

static int module_built(const char *mod)
{
    char *cmd = xasprintf("env -u MAKEFLAGS -u MFLAGS -u MAKELEVEL make -q build/%s.exe >/dev/null 2>&1", mod);
    int r = run(cmd);
    free(cmd);
    return r == 0;
}

static int module_gate(const char *mod)
{
    char *cmd = xasprintf("grep -F ' build/%s.exe' config/checksums.sha1 | grep -q . && "
                          "grep -F ' build/%s.exe' config/checksums.sha1 | sha1sum -c --status", mod, mod);
    int r = run(cmd);
    free(cmd);
    return r == 0;
}

/* The first compiler or linker error of a module build. */
static void build_error(const char *mod, char *buf, size_t n)
{
    char *cmd = xasprintf("env -u MAKEFLAGS -u MFLAGS -u MAKELEVEL make build/%s.exe 2>&1 | "
                          "grep -vE '^(cpp |mips-linux-gnu-(ld|as|objcopy) -|build/tools/)' | "
                          "grep -m1 -iE 'error|undefined reference|:[0-9]+: ' | cut -c1-300",
                          mod);
    FILE *f = popen(cmd, "r");
    buf[0] = 0;
    if (f) {
        if (!fgets(buf, n, f))
            buf[0] = 0;
        pclose(f);
    }
    size_t l = strlen(buf);
    if (l && buf[l - 1] == '\n')
        buf[l - 1] = 0;
    free(cmd);
}

/* ---------------------------------------------------------------- discovery */

typedef struct {
    mod_t *x;
    func_t *f;
    uint32_t *w;
    int nw;
    int c;     /* 1: C matched under the rules; 0: asm (INCLUDE_ASM in a C unit); -1: other */
} cand_t;

/* All candidates (C or INCLUDE_ASM functions, not ORIGINAL-ASM) of the modules matching the patterns. */
static cand_t *collect(const strvec_t *pats, uint32_t minsize, uint32_t onlysize, ruleset_t *rs, int *ncand)
{
    strvec_t cn = {0}, cf = {0};
    rules_c_functions(rs, &cn, &cf);
    map_t cdef = {0};
    for (int k = 0; k < cn.n; k++) {
        char *key = xasprintf("%s:%s", cf.v[k], cn.v[k]);
        map_put(&cdef, key, (void *)1);
        free(key);
    }
    cand_t *c = NULL;
    int n = 0, cap = 0;
    for (int i = 0; i < g_nmods; i++) {
        int hit = !pats->n;
        for (int k = 0; k < pats->n && !hit; k++)
            hit = !fnmatch(pats->v[k], g_mods[i].name, 0);
        if (!hit)
            continue;
        mod_t *x = mod_get(g_mods[i].name);
        for (int j = 0; j < x->m->nfunc; j++) {
            func_t *f = &x->m->funcs[j];
            if (f->orig_asm || !f->has_raddr || f->rsize < 4 || f->rsize < minsize || !f->obj || !f->unit)
                continue;
            if (onlysize && f->rsize != onlysize)
                continue;
            if (n == cap)
                c = xrealloc(c, (cap = cap ? cap * 2 : 1024) * sizeof(cand_t));
            cand_t *e = &c[n];
            memset(e, 0, sizeof(*e));
            e->x = x;
            e->f = f;
            char *key = xasprintf("%s:%s", f->unit, f->name);
            if (map_has(&cdef, key)) {
                diffres_t d = func_diff(x->m, f, 0, NULL);
                e->c = d.ok && !rules_blocking(rs, f->unit, f->name) ? 1 : -1;
            } else {
                size_t ul = strlen(f->unit);
                e->c = ul > 2 && !strcmp(f->unit + ul - 2, ".c") ? 0 : -1;
            }
            free(key);
            if (e->c < 0)
                continue;
            fobj_t fo;
            if (!fobj_load(&fo, f->obj, f->name))
                continue;
            e->w = masked_words(x->m, f, &fo);
            elf_free(fo.o);
            free(fo.r);
            if (!e->w)
                continue;
            e->nw = f->rsize / 4;
            n++;
        }
    }
    *ncand = n;
    return c;
}

static void add_plan(const char *sm, const char *sn, const char *dm, const char *dn)
{
    g_plan = xrealloc(g_plan, (g_nplan + 1) * sizeof(plan_t));
    plan_t *p = &g_plan[g_nplan++];
    memset(p, 0, sizeof(*p));
    p->smod = xstrdup(sm);
    p->sname = xstrdup(sn);
    p->dmod = xstrdup(dm);
    p->dname = xstrdup(dn);
}

static int split_ref(const char *s, char **mod, char **fn)
{
    const char *c = strchr(s, ':');
    if (!c)
        return 0;
    *mod = xstrndup(s, c - s);
    *fn = xstrdup(c + 1);
    return 1;
}

static void usage(void)
{
    fprintf(stderr, "usage: twinport [-n] [-v] [-m pattern]... [-s size] [-j jobs] SRC:FUNC [DST:FUNC]...\n"
                    "       twinport [-n] [-v] [-m pattern]... [-s size] [-j jobs] -a\n");
    exit(2);
}

int main(int argc, char **argv)
{
    int dry = 0, verbose = 0, all = 0;
    uint32_t minsize = 0x10;
    strvec_t pats = {0}, refs = {0};
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-n"))
            dry = 1;
        else if (!strcmp(argv[i], "-v"))
            verbose = 1;
        else if (!strcmp(argv[i], "-a"))
            all = 1;
        else if (!strcmp(argv[i], "-T"))
            g_selftest = 1;
        else if (!strcmp(argv[i], "-m") && i + 1 < argc)
            sv_push(&pats, argv[++i]);
        else if (!strcmp(argv[i], "-s") && i + 1 < argc)
            minsize = strtoul(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "-j") && i + 1 < argc)
            g_jobs = atoi(argv[++i]);
        else if (argv[i][0] == '-')
            usage();
        else
            sv_push(&refs, argv[i]);
    }
    if (all == !!refs.n)
        usage();
    list_modules();
    strvec_t orig = {0};
    read_all_orig_asm(&orig);
    ruleset_t rs;
    rules_run(&rs, &orig);

    /* targets */
    if (all) {
        int n;
        cand_t *c = collect(&pats, minsize, 0, &rs, &n);
        int *done = xcalloc(n, sizeof(int));
        for (int i = 0; i < n; i++) {
            if (done[i])
                continue;
            int src = -1;
            for (int j = i; j < n; j++)
                if (!done[j] && c[j].nw == c[i].nw && !memcmp(c[j].w, c[i].w, c[i].nw * 4)) {
                    done[j] = 1 + (j == i);
                    if (c[j].c == 1 && src < 0)
                        src = j;
                }
            if (src < 0)
                continue;
            for (int j = i; j < n; j++)
                if (c[j].c == 0 && c[j].nw == c[i].nw && !memcmp(c[j].w, c[i].w, c[i].nw * 4))
                    add_plan(c[src].x->name, c[src].f->name, c[j].x->name, c[j].f->name);
        }
    } else {
        char *sm, *sn;
        if (!split_ref(refs.v[0], &sm, &sn))
            usage();
        if (refs.n > 1) {
            for (int i = 1; i < refs.n; i++) {
                char *dm, *dn;
                if (!split_ref(refs.v[i], &dm, &dn))
                    usage();
                add_plan(sm, sn, dm, dn);
            }
        } else {
            mod_t *sx = mod_get(sm);
            if (!sx)
                die("no module %s", sm);
            func_t *sf = module_func(sx->m, sn);
            if (!sf)
                die("%s is not a function of %s", sn, sm);
            int n;
            cand_t *c = collect(&pats, 0, sf->rsize, &rs, &n);
            fobj_t so;
            if (!sf->obj || !fobj_load(&so, sf->obj, sn))
                die("no object for %s", sn);
            uint32_t *sw = masked_words(sx->m, sf, &so);
            if (!sw)
                die("%s: no retail bytes", sn);
            for (int j = 0; j < n; j++)
                if (c[j].c == 0 && c[j].nw == (int)(sf->rsize / 4) && !memcmp(c[j].w, sw, sf->rsize))
                    add_plan(sm, sn, c[j].x->name, c[j].f->name);
            if (!g_nplan)
                printf("%s:%s: no asm twins%s\n", sm, sn, pats.n ? " in the modules given" : "");
        }
    }

    /* plans */
    for (int i = 0; i < g_nplan; i++)
        build_plan(&g_plan[i], &rs);

    if (dry) {
        for (int i = 0; i < g_nplan; i++) {
            plan_t *p = &g_plan[i];
            printf("%s:%s <- %s:%s  %s%s%s\n", p->dmod, p->dname, p->smod, p->sname,
                   p->status == P_NOTPORT ? "not portable: " : "portable",
                   p->status == P_NOTPORT ? p->why : "", "");
            if (p->status != P_PLAN)
                continue;
            for (int k = 0; k < p->ren.from.n; k++)
                if (strcmp(p->ren.from.v[k], p->ren.to.v[k]))
                    printf("    %s -> %s\n", p->ren.from.v[k], p->ren.to.v[k]);
            if (verbose) {
                printf("  --- %s\n%s", p->ed[0].path, p->defn);
                if (p->hlines[0])
                    printf("  --- %s\n%s", p->ed[1].path, p->hlines);
            }
        }
        return 0;
    }

    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);
    signal(SIGSEGV, on_signal);
    signal(SIGABRT, on_signal);
    strvec_t base = {0};
    rule_findings(&base);
    g_live = xcalloc(g_nplan + 1, sizeof(plan_t *));
    system("mkdir -p build/twinport");

    /* rounds: at most one target per module per round (a module's gate then speaks for one target) */
    strvec_t touched = {0};
    for (int round = 0;; round++) {
        strvec_t mods = {0};
        g_nlive = 0;
        for (int i = 0; i < g_nplan; i++) {
            plan_t *p = &g_plan[i];
            if (p->status != P_PLAN || sv_find(&mods, p->dmod) >= 0)
                continue;
            if (round) {
                /* rebuild the plan against the files as earlier rounds left them */
                memset(&p->ren, 0, sizeof(p->ren));
                p->note[0] = 0;
                p->ned = 0;
                build_plan(p, &rs);
                if (p->status != P_PLAN)
                    continue;
            }
            sv_push(&mods, p->dmod);
            p->round = round;
            g_live[g_nlive++] = p;
        }
        if (!mods.n)
            break;
        for (int i = 0; i < g_nlive; i++)
            plan_apply(g_live[i]);
        for (int i = 0; i < mods.n; i++)
            if (sv_find(&touched, mods.v[i]) < 0)
                sv_push(&touched, mods.v[i]);
        make_modules(&mods, "build/twinport/make.log");
        strvec_t now = {0};
        rule_findings(&now);
        int nkept = 0;
        for (int i = 0; i < g_nlive; i++) {
            plan_t *p = g_live[i];
            if (!module_built(p->dmod)) {
                char err[320];
                build_error(p->dmod, err, sizeof(err));
                p->status = P_NOBUILD;
                snprintf(p->why, sizeof(p->why), "%s", err[0] ? err : "the module does not build");
            } else {
                mod_t *dx = mod_get(p->dmod);
                mod_reset(dx);
                dx = mod_get(p->dmod);
                func_t *f = module_func(dx->m, p->dname);
                diffres_t d = f ? func_diff(dx->m, f, 0, NULL) : (diffres_t){0};
                if (!f || !d.ok) {
                    p->status = P_DIFFERS;
                    if (f)
                        snprintf(p->why, sizeof(p->why), "%d of %d words differ%s", d.ndiff, d.nwords,
                                 d.size_differs ? " (size)" : "");
                    else
                        snprintf(p->why, sizeof(p->why), "not in the built module");
                    if (verbose && f) {
                        printf("--- %s:%s\n", p->dmod, p->dname);
                        func_diff(dx->m, f, 1, stdout);
                    }
                } else if (!module_gate(p->dmod)) {
                    p->status = P_DIFFERS;
                    snprintf(p->why, sizeof(p->why), "the function is exact, but the byte gate of %s fails",
                             p->dmod);
                } else {
                    const char *bf = new_finding(&base, &now, p);
                    if (bf) {
                        p->status = P_PENDING;
                        snprintf(p->why, sizeof(p->why), "%s", bf);
                        p->why[strcspn(p->why, "\n")] = 0;
                    } else {
                        p->status = P_EXACT;
                        nkept++;
                    }
                }
            }
            if (p->status != P_EXACT)
                plan_revert(p);
        }
        (void)nkept;
        g_nlive = 0;
    }

    /* rebuild what was restored, and check every touched module's gate */
    if (touched.n) {
        make_modules(&touched, "build/twinport/make2.log");
        for (int i = 0; i < touched.n; i++)
            if (!module_built(touched.v[i]) || !module_gate(touched.v[i]))
                fprintf(stderr, "twinport: WARNING: %s does not pass its byte gate after the run\n", touched.v[i]);
    }

    int bad = 0, cnt[6] = {0};
    for (int i = 0; i < g_nplan; i++) {
        plan_t *p = &g_plan[i];
        cnt[p->status]++;
        bad += p->status != P_EXACT;
        char who[96];
        snprintf(who, sizeof(who), "%s:%s", p->dmod, p->dname);
        printf("%-26s <- %s:%s  %s%s%s%s%s\n", who, p->smod, p->sname, pst_name[p->status], p->why[0] ? ": " : "",
               p->why, p->note[0] ? "; " : "", p->note);
    }
    printf("%d targets: %d exact (kept), %d differs, %d pending, %d no build, %d not portable\n", g_nplan,
           cnt[P_EXACT], cnt[P_DIFFERS], cnt[P_PENDING], cnt[P_NOBUILD], cnt[P_NOTPORT]);
    return bad ? 1 : 0;
}
