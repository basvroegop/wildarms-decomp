/* module.c -- one splat module: built ELF, retail EXE, retail addresses and the per-function diff. */
#include "common.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/* Value of "key: value" on a yaml line, or NULL. */
static char *yaml_value(const char *line, const char *key)
{
    while (*line == ' ' || *line == '-')
        line++;
    size_t k = strlen(key);
    if (strncmp(line, key, k) != 0 || line[k] != ':')
        return NULL;
    const char *v = line + k + 1;
    while (*v == ' ')
        v++;
    const char *e = v;
    while (*e && *e != '\n' && *e != '#')
        e++;
    while (e > v && (e[-1] == ' ' || e[-1] == '\r'))
        e--;
    return xstrndup(v, e - v);
}

/* ORIGINAL-ASM lists: config/original_asm.<module>.txt per module; the main module's list predates the
   other modules and is config/original_asm.txt (an original_asm.main.txt, if one is ever made, wins). */
const char *orig_asm_path(const char *module)
{
    char *own = xasprintf("config/original_asm.%s.txt", module);
    if (file_exists(own) || strcmp(module, "main") != 0)
        return own;
    free(own);
    return "config/original_asm.txt";
}

/* Every module's list, for the rules (R18 exemptions hold wherever the function is defined). */
void read_all_orig_asm(strvec_t *out)
{
    static const char *const suf[] = {".txt", NULL};
    strvec_t files = {0};
    list_files("config", suf, &files);
    for (int i = 0; i < files.n; i++) {
        const char *b = strrchr(files.v[i], '/');
        b = b ? b + 1 : files.v[i];
        if (!strncmp(b, "original_asm.", 13))
            read_name_list(files.v[i], out);
    }
}

void module_init(module_t *m, const char *name)
{
    memset(m, 0, sizeof(*m));
    m->name = name;
    m->elf_path = xasprintf("build/%s.elf", name);
    m->syms_path = xasprintf("config/symbols.%s.txt", name);
    m->yaml_path = xasprintf("config/%s.yaml", name);
    m->build_dir = xasprintf("build/%s", name);
    m->orig_asm_path = orig_asm_path(name);

    /* target_path, and the first segment with a vram: its start is the file offset of that vram. */
    char *y = (char *)read_file(m->yaml_path, NULL);
    if (!y)
        return;
    uint32_t last_start = 0;
    int have_start = 0;
    for (char *line = y; line && *line;) {
        char *nl = strchr(line, '\n');
        char *v;
        if (!m->exe_path && (v = yaml_value(line, "target_path")))
            m->exe_path = v;
        else if ((v = yaml_value(line, "start"))) {
            last_start = strtoul(v, NULL, 0);
            have_start = 1;
            free(v);
        } else if (!m->have_vram && (v = yaml_value(line, "vram"))) {
            if (have_start) {
                m->vram = strtoul(v, NULL, 0);
                m->rom = last_start;
                m->have_vram = 1;
            }
            free(v);
        }
        line = nl ? nl + 1 : NULL;
    }
    free(y);
}

/* "name = 0x80012345; // ..." lines. */
static void read_symfile(module_t *m, map_t *funcstarts)
{
    char *t = (char *)read_file(m->syms_path, NULL);
    if (!t)
        return;
    for (char *line = strtok(t, "\n"); line; line = strtok(NULL, "\n")) {
        char *s = line;
        while (isspace((unsigned char)*s))
            s++;
        if (!(isalpha((unsigned char)*s) || *s == '_'))
            continue;
        char *e = s;
        while (isalnum((unsigned char)*e) || *e == '_' || *e == '.')
            e++;
        char *q = e;
        while (*q == ' ' || *q == '\t')
            q++;
        if (*q != '=')
            continue;
        char *end;
        unsigned long a = strtoul(q + 1, &end, 0);
        if (end == q + 1)
            continue;
        char *name = xstrndup(s, e - s);
        map_put(&m->symfile, name, (void *)(uintptr_t)(a + 1));
        if (strstr(end, "type:func"))
            map_put(funcstarts, name, (void *)(uintptr_t)(a + 1));
        free(name);
    }
    free(t);
}

/* Retail address: the symbols file, else the hex in a func_XXXXXXXX name. The symbols file comes first:
   a unit another module links as well keeps that module's names here (func_80062804 at 0x8001ACD8 in boot). */
static int retail_addr(module_t *m, const char *name, uint32_t *out)
{
    void *v = map_get(&m->symfile, name);
    if (v) {
        *out = (uint32_t)((uintptr_t)v - 1);
        return 1;
    }
    if (strncmp(name, "func_", 5) == 0 && strlen(name) == 13) {
        int ok = 1;
        for (int i = 5; i < 13; i++)
            ok &= isxdigit((unsigned char)name[i]) != 0;
        if (ok) {
            *out = strtoul(name + 5, NULL, 16);
            return 1;
        }
    }
    return 0;
}

static int cmp_baddr(const void *a, const void *b)
{
    const func_t *x = a, *y = b;
    return x->baddr < y->baddr ? -1 : x->baddr > y->baddr ? 1 : strcmp(x->name, y->name);
}

static int cmp_u32(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return x < y ? -1 : x > y;
}

/* Which object defines each function: walk build/<m>/ for .o files. */
static void map_units(module_t *m)
{
    static const char *const suf[] = {".o", NULL};
    strvec_t objs = {0};
    list_files(m->build_dir, suf, &objs);
    size_t bl = strlen(m->build_dir);
    for (int i = 0; i < objs.n; i++) {
        elf_t *o = elf_load(objs.v[i]);
        if (!o)
            continue;
        /* build/main/src/main/sys_main.o -> src/main/sys_main.c (or .s / .bin by what exists) */
        char *rel = xstrdup(objs.v[i] + bl + 1);
        rel[strlen(rel) - 2] = 0;
        char *unit = NULL;
        static const char *const exts[] = {"", ".c", ".s", ".bin"};
        for (int k = 0; k < 4 && !unit; k++) {
            char *p = xasprintf("%s%s", rel, exts[k]);
            if (k && file_exists(p))
                unit = p;
            else
                free(p);
        }
        if (!unit)
            unit = xstrdup(rel);
        free(rel);
        for (int k = 0; k < o->nsym; k++) {
            elfsym_t *s = &o->sym[k];
            if (s->type != ELF_STT_FUNC || s->shndx == ELF_SHN_UNDEF || s->shndx >= 0xFF00)
                continue;
            func_t *f = map_get(&m->byname, s->name);
            if (f && !f->unit) {
                f->unit = unit;
                f->obj = objs.v[i];
            }
        }
        elf_free(o);
    }
}

void module_load(module_t *m)
{
    m->elf = elf_load(m->elf_path);
    if (!m->elf)
        die("%s not found: build first (tools/dk make)", m->elf_path);
    if (!m->exe_path)
        die("%s: no target_path", m->yaml_path);
    if (!m->have_vram)
        die("%s: no segment with start and vram", m->yaml_path);
    m->exe = read_file(m->exe_path, &m->exe_len);
    if (!m->exe)
        die("%s not found", m->exe_path);

    map_t funcstarts = {0};
    read_symfile(m, &funcstarts);
    read_name_list(m->orig_asm_path, &m->orig_asm);

    /* Every defined, sized function symbol of the built module. */
    m->funcs = xcalloc(m->elf->nsym, sizeof(func_t));
    for (int i = 0; i < m->elf->nsym; i++) {
        elfsym_t *s = &m->elf->sym[i];
        if (s->type != ELF_STT_FUNC || s->shndx == ELF_SHN_UNDEF || s->shndx >= 0xFF00 || !s->size)
            continue;
        if (map_has(&m->byname, s->name))
            continue;
        func_t *f = &m->funcs[m->nfunc++];
        f->name = s->name;
        f->baddr = s->value;
        f->bsize = s->size;
        f->has_raddr = retail_addr(m, s->name, &f->raddr);
        f->orig_asm = sv_find(&m->orig_asm, s->name) >= 0;
    }
    qsort(m->funcs, m->nfunc, sizeof(func_t), cmp_baddr);
    for (int i = 0; i < m->nfunc; i++)
        map_put(&m->byname, m->funcs[i].name, &m->funcs[i]);

    /* Retail size: up to the next retail function start (functions and type:func symbols). */
    uint32_t *starts = xcalloc(m->nfunc + funcstarts.n + 1, sizeof(uint32_t));
    int ns = 0;
    for (int i = 0; i < m->nfunc; i++)
        if (m->funcs[i].has_raddr)
            starts[ns++] = m->funcs[i].raddr;
    for (int i = 0; i < funcstarts.cap; i++)
        if (funcstarts.keys[i])
            starts[ns++] = (uint32_t)((uintptr_t)funcstarts.vals[i] - 1);
    qsort(starts, ns, sizeof(uint32_t), cmp_u32);
    for (int i = 0; i < m->nfunc; i++) {
        func_t *f = &m->funcs[i];
        f->rsize = f->bsize;
        if (!f->has_raddr)
            continue;
        int lo = 0, hi = ns;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (starts[mid] <= f->raddr)
                lo = mid + 1;
            else
                hi = mid;
        }
        if (lo < ns)
            f->rsize = starts[lo] - f->raddr;
        /* Alignment padding: zero words after the built end belong to no function (splat puts
           them after endlabel), so they are not part of the retail function either. */
        uint32_t roff = f->raddr - m->vram + m->rom;
        if (f->raddr >= m->vram && (uint64_t)roff + f->rsize <= m->exe_len)
            while (f->rsize > f->bsize && f->rsize >= 4 && rd32(m->exe + roff + f->rsize - 4) == 0)
                f->rsize -= 4;
    }
    free(starts);
    map_units(m);
}

func_t *module_func(module_t *m, const char *name) { return map_get(&m->byname, name); }

/* The last object read for relocations, kept: most functions live in a few large objects. */
static struct {
    const char *path;
    elf_t *elf;
    map_t sym;          /* name -> elfsym_t* (FUNC) */
    elfrel_t **rels;    /* per section index */
    int *nrels;
} g_obj;

static void obj_cache(const char *path)
{
    if (g_obj.path && strcmp(g_obj.path, path) == 0)
        return;
    if (g_obj.elf) {
        for (int i = 0; i < g_obj.elf->nsec; i++)
            free(g_obj.rels[i]);
        free(g_obj.rels);
        free(g_obj.nrels);
        for (int i = 0; i < g_obj.sym.cap; i++)
            free(g_obj.sym.keys[i]);
        free(g_obj.sym.keys);
        free(g_obj.sym.vals);
        elf_free(g_obj.elf);
        memset(&g_obj, 0, sizeof(g_obj));
    }
    g_obj.path = path;
    g_obj.elf = elf_load(path);
    if (!g_obj.elf)
        return;
    g_obj.rels = xcalloc(g_obj.elf->nsec, sizeof(elfrel_t *));
    g_obj.nrels = xcalloc(g_obj.elf->nsec, sizeof(int));
    for (int i = 0; i < g_obj.elf->nsec; i++)
        g_obj.nrels[i] = elf_rels_for(g_obj.elf, i, &g_obj.rels[i]);
    for (int i = 0; i < g_obj.elf->nsym; i++) {
        elfsym_t *s = &g_obj.elf->sym[i];
        if (s->type == ELF_STT_FUNC && s->shndx && s->shndx < g_obj.elf->nsec)
            map_put(&g_obj.sym, s->name, s);
    }
}

/* Relocation masks for f's words, from the object that defines it (zero where none). */
static uint32_t *reloc_masks(const func_t *f, int nwords)
{
    uint32_t *mask = xcalloc(nwords, sizeof(uint32_t));
    if (!f->obj)
        return mask;
    obj_cache(f->obj);
    elfsym_t *s = g_obj.elf ? map_get(&g_obj.sym, f->name) : NULL;
    if (!s)
        return mask;
    elfrel_t *r = g_obj.rels[s->shndx];
    for (int k = 0; k < g_obj.nrels[s->shndx]; k++) {
        if (r[k].off < s->value || r[k].off >= s->value + s->size)
            continue;
        int w = (r[k].off - s->value) / 4;
        if (w < nwords)
            mask[w] |= mips_reloc_mask(r[k].type);
    }
    return mask;
}

diffres_t func_diff(module_t *m, func_t *f, int verbose, FILE *out)
{
    diffres_t d = {0};
    if (!f->has_raddr) {
        d.error = 1;
        snprintf(d.msg, sizeof(d.msg), "no retail address (not func_XXXXXXXX and not in %s)", m->syms_path);
        return d;
    }
    uint32_t roff = f->raddr - m->vram + m->rom;
    if (f->raddr < m->vram || (uint64_t)roff + f->rsize > m->exe_len) {
        d.error = 1;
        snprintf(d.msg, sizeof(d.msg), "retail address 0x%08X is outside %s", f->raddr, m->exe_path);
        return d;
    }
    const uint8_t *rb = m->exe + roff;
    const uint8_t *bb = elf_vaddr_bytes(m->elf, f->baddr, f->bsize);
    if (!bb) {
        d.error = 1;
        snprintf(d.msg, sizeof(d.msg), "built bytes at 0x%08X not found in %s", f->baddr, m->elf_path);
        return d;
    }
    d.shifted = f->baddr != f->raddr;
    d.size_differs = f->bsize != f->rsize;
    uint32_t big = f->bsize > f->rsize ? f->bsize : f->rsize;
    d.nwords = (big + 3) / 4;
    uint32_t *mask = reloc_masks(f, d.nwords);
    for (int i = 0; i < d.nwords; i++) {
        uint32_t o = i * 4;
        int hr = o + 4 <= f->rsize, hb = o + 4 <= f->bsize;
        uint32_t rw = hr ? rd32(rb + o) : 0, bw = hb ? rd32(bb + o) : 0;
        int differ = !hr || !hb || rw != bw;
        int relonly = differ && hr && hb && mask[i] && ((rw ^ bw) & ~mask[i]) == 0;
        if (differ) {
            d.ndiff++;
            d.nreloc += relonly;
        }
        if (verbose) {
            char ra[64] = "", ba[64] = "";
            if (hr)
                mips_disasm(rw, f->raddr + o, ra, sizeof(ra));
            if (hb)
                mips_disasm(bw, f->baddr + o, ba, sizeof(ba));
            char rws[12] = "--------", bws[12] = "--------";
            if (hr)
                snprintf(rws, sizeof(rws), "%08X", rw);
            if (hb)
                snprintf(bws, sizeof(bws), "%08X", bw);
            fprintf(out, "%c %4X  %s  %-34s | %s  %s\n", !differ ? ' ' : relonly ? 'r' : '*', o, rws, ra, bws, ba);
        }
    }
    free(mask);
    d.ok = d.ndiff == 0 && !d.size_differs;
    return d;
}
