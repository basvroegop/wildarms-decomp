/* common.h -- shared declarations for the campaign tools (fdiff, rulecheck, progress). */
#ifndef TOOLS_COMMON_H
#define TOOLS_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* ---- util.c ---- */
void *xmalloc(size_t n);
void *xcalloc(size_t n, size_t m);
void *xrealloc(void *p, size_t n);
char *xstrdup(const char *s);
char *xstrndup(const char *s, size_t n);
char *xasprintf(const char *fmt, ...);
void die(const char *fmt, ...);
uint8_t *read_file(const char *path, size_t *len); /* NUL-terminated; NULL if missing */
int file_exists(const char *path);

typedef struct {
    char **v;
    int n, cap;
} strvec_t;
void sv_push(strvec_t *sv, const char *s); /* copies s */
int sv_find(const strvec_t *sv, const char *s);

/* Recursively list files under dir whose names end in one of the suffixes (sorted). */
void list_files(const char *dir, const char *const *suffixes, strvec_t *out);

/* Tiny string-keyed hash map to an int or pointer. */
typedef struct {
    char **keys;
    void **vals;
    int cap, n;
} map_t;
void map_put(map_t *m, const char *key, void *val);
void *map_get(const map_t *m, const char *key);
int map_has(const map_t *m, const char *key);

/* ---- elf.c: ELF32 little-endian (MIPS) ---- */
#define ELF_STT_OBJECT 1
#define ELF_STT_FUNC 2
#define ELF_SHN_UNDEF 0
#define ELF_SHN_ABS 0xFFF1

typedef struct {
    const char *name;
    uint32_t value, size;
    uint8_t type, bind;
    uint16_t shndx;
} elfsym_t;

typedef struct {
    const char *name;
    uint32_t type, flags, addr, off, size, link, info, entsize;
} elfsec_t;

typedef struct {
    uint32_t off;
    uint32_t type;
    uint32_t sym;
} elfrel_t;

typedef struct {
    const char *path;
    uint8_t *data;
    size_t len;
    int nsec;
    elfsec_t *sec;
    int nsym;
    elfsym_t *sym;
} elf_t;

elf_t *elf_load(const char *path); /* NULL if missing; dies if malformed */
void elf_free(elf_t *e);
/* Bytes at a virtual address inside an allocated PROGBITS section, or NULL. */
const uint8_t *elf_vaddr_bytes(const elf_t *e, uint32_t addr, uint32_t len);
/* Relocations (REL) that apply to section index shndx. Caller frees *out. */
int elf_rels_for(const elf_t *e, int shndx, elfrel_t **out);

static inline uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static inline uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }

/* ---- mips.c ---- */
/* Disassemble one R3000 instruction at pc into buf (GNU-ish syntax). */
void mips_disasm(uint32_t insn, uint32_t pc, char *buf, size_t bufsz);
/* Mask of the bits a relocation of this MIPS type may change. */
uint32_t mips_reloc_mask(uint32_t rtype);

/* ---- module.c: one splat module (main, ...) ---- */
typedef struct {
    const char *name;
    uint32_t baddr, bsize;  /* built address and size (build/<m>.elf) */
    uint32_t raddr, rsize;  /* retail address and size */
    int has_raddr;
    const char *unit;       /* source of the object that defines it, e.g. src/main/sys_main.c */
    const char *obj;        /* build/<m>/....o */
    int orig_asm;           /* listed in the module's ORIGINAL-ASM list (orig_asm_path) */
} func_t;

typedef struct {
    const char *name;       /* main */
    const char *elf_path;   /* build/main.elf */
    const char *exe_path;   /* extracted/WILDARMS.EXE */
    const char *syms_path;  /* config/symbols.main.txt */
    const char *yaml_path;  /* config/main.yaml */
    const char *build_dir;  /* build/main */
    const char *orig_asm_path; /* config/original_asm.txt (main), config/original_asm.<m>.txt */
    uint32_t vram, rom;     /* file offset = vaddr - vram + rom */
    int have_vram;
    elf_t *elf;
    uint8_t *exe;
    size_t exe_len;
    map_t symfile;          /* name -> (uintptr_t)addr+1 from symbols file */
    strvec_t orig_asm;
    func_t *funcs;          /* sorted by built address */
    int nfunc;
    map_t byname;           /* name -> func_t* */
} module_t;

/* config/original_asm.<module>.txt, or config/original_asm.txt for main (module.c). */
const char *orig_asm_path(const char *module);
/* The names of every config/original_asm*.txt list. */
void read_all_orig_asm(strvec_t *out);

/* Fill defaults from the module name and parse its yaml; then module_load reads everything. */
void module_init(module_t *m, const char *name);
void module_load(module_t *m);
func_t *module_func(module_t *m, const char *name);

typedef struct {
    int ok;                 /* 1 = byte-identical at the retail address with the retail size */
    int error;              /* 1 = could not compare (msg says why) */
    char msg[160];
    int nwords;             /* words compared: max(retail, built) / 4 */
    int ndiff;              /* differing words, missing words included */
    int nreloc;             /* of ndiff, words that differ only inside a relocated field */
    int shifted;            /* built address != retail address */
    int size_differs;
} diffres_t;

/* Compare; with verbose, print an instruction listing of f to out. */
diffres_t func_diff(module_t *m, func_t *f, int verbose, FILE *out);

/* ---- eu.c: the EU cross-check's shared parts (eucheck, why; method in eucheck.c's header) ---- */
typedef struct {
    uint32_t vram;
    uint32_t *w;
    int n;
} image_t;

typedef struct {
    int exact, slots, frameonly, ndiff, nwords, missing;
    int frame_ours, frame_ret;
} cmp_t;

/* One US function for the counterpart search: in us_i, us_n (words in the US image); out eu_i (-1: none),
   eu_n, ratio. */
typedef struct {
    const char *name;
    int us_i, us_n;
    int eu_i, eu_n;
    float ratio;
} cpf_t;

typedef struct {
    elf_t *e;
    map_t sym;              /* function name -> elfsym_t* */
    elfrel_t **rels;
    int *nrels;
} obj_t;

extern const char *eu_debug; /* a function name: print its counterpart options */
char *eu_file(const char *us_path); /* the EU file of a module's US file, NULL if none */
int eu_image_load(image_t *im, const char *path, uint32_t vram, uint32_t rom);
uint32_t eu_mop(uint32_t w);        /* the opcode alone (registers, immediates ignored) */
int eu_is_mem(uint32_t op);
int eu_mem_size(uint32_t op);
int eu_frame_of(const uint32_t *w, int n);  /* addiu sp,sp,-N in the first 8 words: N */
void eu_retail_masks(const uint32_t *w, int n, uint32_t *mask);
int eu_stack_gap(const uint32_t *w, int n); /* unread stack bytes; -1 unknown */
int eu_lcs_words(const uint32_t *a, int n, const uint32_t *b, int m);
void eu_counterparts(cpf_t *cp, int n, const image_t *us, const image_t *eu);
obj_t *eu_obj_get(const char *path); /* cached; NULL if missing */
/* A function's words and relocation masks in an object (caller frees); 0 if not there. */
int eu_obj_func(const char *path, const char *name, uint32_t **w, uint32_t **mask, int *n);
/* Delay slots canonicalised (eucheck.c); returns the new length. */
int eu_canon(const uint32_t *w, const uint32_t *mask, int n, uint32_t *ow, uint32_t *om);
/* ours (b, relocation masks) against retail r; slots: compare the canonical forms (EU). */
cmp_t eu_compare(const uint32_t *b, const uint32_t *mask, int nb, const uint32_t *r, int nr, int slots);
int eu_retail_same(const uint32_t *a, int na, const uint32_t *b, int nb);
char *eu_obj_in(const module_t *m, const char *obj, const char *dir); /* build/<m>/x.o -> build/<dir>/<m>/x.o */
const char *eu_short_class(int dus, int deu, int have_eu);  /* frame shortfall: source/artefact/mixed/... */
const char *eu_gap_class(int gus, int geu, int have_eu);    /* unread bytes: source/artefact/mixed/no-eu */
void eu_cmp_str(char *buf, size_t n, const cmp_t *c);

/* ---- csrc.c: lexer and parser for the C sources ---- */
enum { T_ID, T_NUM, T_STR, T_CHR, T_PUNCT };

typedef struct {
    int kind;
    int line;
    int len;
    const char *s;
    int off;                /* byte offset in file text */
    int depth;              /* brace depth before this token */
    int fn;                 /* index of the enclosing function in srcfile_t.fn, -1 at file scope */
    int brace;              /* for '{' / '}': BR_BLOCK, BR_INIT, BR_AGG, BR_FUNC */
    int match;              /* index of the matching bracket */
} tok_t;

enum { BR_NONE, BR_BLOCK, BR_INIT, BR_AGG, BR_FUNC };

typedef struct {
    int line, endline;
    int off, endoff;
    char *text;             /* without delimiters */
} comment_t;

typedef struct {
    int line;
    char *text;             /* logical line, continuations joined, comments removed */
    char *macro;            /* for #define: the macro name */
    int body_tok, body_ntok;/* for #define: tokens of the body, in srcfile_t.mtok */
    int is_func_macro;
} directive_t;

typedef struct {
    char *name;
    int line;               /* line of the first header token */
    int head;               /* first token of the definition (return type) */
    int open, close;        /* body braces */
} cfunc_t;

typedef struct {
    char *path;
    char *text;
    int is_header;
    int is_sdk;             /* include/psyq/: SDK headers taken verbatim */
    tok_t *tok;
    int ntok;
    tok_t *mtok;            /* tokens of #define bodies */
    int nmtok;
    comment_t *com;
    int ncom;
    directive_t *dir;
    int ndir;
    cfunc_t *fn;
    int nfn;
    strvec_t parked;        /* INCLUDE_ASM names and functions inside NON_MATCHING regions */
    int *if0_lines;         /* lines of #if 0 */
    int nif0;
} srcfile_t;

int tok_is(const tok_t *t, const char *s);
srcfile_t *src_load(const char *path); /* lex + find functions */

/* ---- rules.c ---- */
typedef struct {
    const char *file;
    int line;
    const char *rule;       /* "R17" */
    int is_match;           /* [match] vs advisory */
    const char *func;       /* NULL at file scope */
    const char *subject;    /* file-scope [match] finding: the identifier whose users it blocks */
    char *msg;
} finding_t;

typedef struct {
    srcfile_t **files;
    int nfiles;
    finding_t *f;
    int nf, cap;
    strvec_t orig_asm;      /* functions exempt from R18 */
} ruleset_t;

/* Scan src/ and include/ under root and run every rule. */
void rules_run(ruleset_t *rs, const strvec_t *orig_asm);

/* Does C function `name` (file `path`) have a [match] finding, directly or via a subject it uses?
   Returns the first such finding or NULL. */
const finding_t *rules_blocking(const ruleset_t *rs, const char *path, const char *name);
/* All C-defined (not parked) functions in src/: parallel arrays of name and file. */
void rules_c_functions(const ruleset_t *rs, strvec_t *names, strvec_t *files);

/* Read a list file: one name per line, '#' comments, blank lines ignored. Missing file = empty. */
void read_name_list(const char *path, strvec_t *out);

#endif /* TOOLS_COMMON_H */
