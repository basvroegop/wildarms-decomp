/* elf.c -- minimal ELF32 little-endian reader: sections, symbols, REL relocations. */
#include "common.h"

#include <stdlib.h>
#include <string.h>

#define SHT_SYMTAB 2
#define SHT_REL 9
#define SHT_PROGBITS 1
#define SHF_ALLOC 2

static const char *strat(const elf_t *e, const elfsec_t *strtab, uint32_t off)
{
    if (!strtab || off >= strtab->size)
        return "";
    return (const char *)e->data + strtab->off + off;
}

elf_t *elf_load(const char *path)
{
    size_t len;
    uint8_t *d = read_file(path, &len);
    if (!d)
        return NULL;
    if (len < 52 || memcmp(d, "\177ELF", 4) != 0 || d[4] != 1 || d[5] != 1)
        die("%s: not an ELF32 little-endian file", path);
    elf_t *e = xcalloc(1, sizeof(*e));
    e->path = path;
    e->data = d;
    e->len = len;
    uint32_t shoff = rd32(d + 0x20);
    uint16_t shentsize = rd16(d + 0x2E), shnum = rd16(d + 0x30), shstrndx = rd16(d + 0x32);
    if (shoff + (size_t)shnum * shentsize > len || shentsize < 40)
        die("%s: bad section header table", path);
    e->nsec = shnum;
    e->sec = xcalloc(shnum, sizeof(elfsec_t));
    for (int i = 0; i < shnum; i++) {
        const uint8_t *s = d + shoff + i * shentsize;
        elfsec_t *x = &e->sec[i];
        x->type = rd32(s + 4);
        x->flags = rd32(s + 8);
        x->addr = rd32(s + 12);
        x->off = rd32(s + 16);
        x->size = rd32(s + 20);
        x->link = rd32(s + 24);
        x->info = rd32(s + 28);
        x->entsize = rd32(s + 36);
        if (x->type != 8 /* NOBITS */ && (size_t)x->off + x->size > len)
            die("%s: section %d out of range", path, i);
        x->name = (const char *)(uintptr_t)rd32(s); /* resolved below */
    }
    elfsec_t *shstr = shstrndx < shnum ? &e->sec[shstrndx] : NULL;
    for (int i = 0; i < shnum; i++)
        e->sec[i].name = strat(e, shstr, (uint32_t)(uintptr_t)e->sec[i].name);
    for (int i = 0; i < shnum; i++) {
        elfsec_t *st = &e->sec[i];
        if (st->type != SHT_SYMTAB)
            continue;
        elfsec_t *str = st->link < (uint32_t)shnum ? &e->sec[st->link] : NULL;
        int n = st->size / 16;
        e->sym = xrealloc(e->sym, (e->nsym + n) * sizeof(elfsym_t));
        for (int k = 0; k < n; k++) {
            const uint8_t *s = d + st->off + k * 16;
            elfsym_t *y = &e->sym[e->nsym + k];
            y->name = strat(e, str, rd32(s));
            y->value = rd32(s + 4);
            y->size = rd32(s + 8);
            y->type = s[12] & 15;
            y->bind = s[12] >> 4;
            y->shndx = rd16(s + 14);
        }
        e->nsym += n;
        break; /* one symbol table */
    }
    return e;
}

void elf_free(elf_t *e)
{
    if (!e)
        return;
    free(e->data);
    free(e->sec);
    free(e->sym);
    free(e);
}

const uint8_t *elf_vaddr_bytes(const elf_t *e, uint32_t addr, uint32_t len)
{
    for (int i = 0; i < e->nsec; i++) {
        const elfsec_t *s = &e->sec[i];
        if (s->type != SHT_PROGBITS || !(s->flags & SHF_ALLOC))
            continue;
        if (addr >= s->addr && (uint64_t)addr + len <= (uint64_t)s->addr + s->size)
            return e->data + s->off + (addr - s->addr);
    }
    return NULL;
}

int elf_rels_for(const elf_t *e, int shndx, elfrel_t **out)
{
    int n = 0, cap = 0;
    elfrel_t *r = NULL;
    for (int i = 0; i < e->nsec; i++) {
        const elfsec_t *s = &e->sec[i];
        if (s->type != SHT_REL || (int)s->info != shndx)
            continue;
        int k = s->size / 8;
        for (int j = 0; j < k; j++) {
            if (n == cap) {
                cap = cap ? cap * 2 : 256;
                r = xrealloc(r, cap * sizeof(*r));
            }
            const uint8_t *p = e->data + s->off + j * 8;
            uint32_t info = rd32(p + 4);
            r[n].off = rd32(p);
            r[n].type = info & 0xFF;
            r[n].sym = info >> 8;
            n++;
        }
    }
    *out = r;
    return n;
}
