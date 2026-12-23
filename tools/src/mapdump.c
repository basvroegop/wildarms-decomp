/* mapdump.c -- readable listings of the map data in BIN\CDSTG.BIN: the descriptor, the tables, the
   scripts and the texts of the 127 maps (make maps; the format is in reports/mapdata.md).

   usage: mapdump [-c] [-o dir] [-m pattern]... [map...]

   Reads the user's own files: the map programs make blobs cuts out (build/blobs/CDSTG_<nnn>.BIN), the
   whole archive for the resource block after a program (extracted/CDSTG.BIN, left out when missing) and
   WILDARMS.EXE for the command table, the operator table and the names of items, places and so on. The
   listings hold the game's own content: they go to build/maps/ (never committed), one file per map, with
   the totals over all maps in summary.txt.

   A map is given as cdstg005, 005 or 5 (make maps M=cdstg005); without one, all.

   -o dir      where the listings go (default build/maps)
   -m pattern  only modules matching the pattern (fnmatch: 'cdstg00*'), repeatable
   -c          check only: write no listing, print the coverage and the round trip per map

   The interpreter is the specification. A command's name is that of its handler in main's table scriptCmds
   (Fld_ScrLet: "Let"), read from the EXE and named by config/symbols.main.txt; its operands are what the
   handler reads (src/main/fld_script.c). Expressions are those of exprOps (src/main/fld_expr.c), the text
   codes those of Menu_RunTextCode (src/main/menu_text.c), the moves those of Fld_ActorMoves and
   Fld_StepLeaderScript.

   How a map is decoded: from every offset main or the program can start at (the tables kindScripts,
   rectScripts and scripts, the timer's script), the commands are followed through jumps, calls, branches
   and loops. What an address operand (ExprAddr) or the program's own code points at is a text or a data
   record. What nothing points at is decoded too when it reads as whole commands or as one text up to the
   next known byte, but it is marked "not reached" and counted apart; the rest stays raw bytes.

   The round trip: the listing of the script part (from "script data" to "end of script data") is
   assembled again, from its text alone: labels get their addresses from where they come to lie, not from
   the printed address column. The result must equal the retail bytes. So the check covers the printing
   as well as the decoding; ".byte" lines are copied, and counted in the coverage as raw. */

#include "common.h"

#include <ctype.h>
#include <fnmatch.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define NMAPS       128
#define BASE        0x8014F000u     /* where a program is loaded: Sys_GetResource( -4 ) */
#define DESC        0x40            /* its descriptor (Fld_LoadMapData) */
#define ENTRY_SIZE  0x91000
#define RES_OFF     0x15000         /* the images, resource -5 */
#define SOUND_OFF   0x59000         /* the VAB bodies, resource -11 */
#define MAIN_VRAM   0x80011420u
#define MAIN_ROM    0x800

/* ---- strings that grow ---- */

typedef struct {
    char *p;
    size_t n, cap;
} sbuf_t;

static void sb_putn(sbuf_t *s, const char *t, size_t n)
{
    if (s->n + n > 64u << 20) die("a listing over 64 MB: a loop that does not end?");
    if (s->n + n + 1 > s->cap) {
        s->cap = (s->n + n + 1) * 2 + 64;
        s->p = xrealloc(s->p, s->cap);
    }
    memcpy(s->p + s->n, t, n);
    s->n += n;
    s->p[s->n] = 0;
}

static void sb_printf(sbuf_t *s, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void sb_printf(sbuf_t *s, const char *fmt, ...)
{
    char tmp[512];
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    if (n < (int)sizeof tmp) {
        sb_putn(s, tmp, n);
    } else {
        char *big = xmalloc(n + 1);
        va_start(ap, fmt);
        vsnprintf(big, n + 1, fmt, ap);
        va_end(ap);
        sb_putn(s, big, n);
        free(big);
    }
}

static void sb_clear(sbuf_t *s)
{
    s->n = 0;
    if (s->p) s->p[0] = 0;
}

static const char *sb_str(const sbuf_t *s) { return s->p ? s->p : ""; }

/* ---- symbols and WILDARMS.EXE ---- */

typedef struct {
    uint32_t addr;
    char *name;
} sym_t;

typedef struct {
    sym_t *v;
    int n, cap;
    map_t byname; /* name -> (uintptr_t)addr */
} syms_t;

static int cmp_sym(const void *a, const void *b)
{
    const sym_t *x = a, *y = b;
    return x->addr < y->addr ? -1 : x->addr > y->addr;
}

/* Lines "name = 0x80012345;" of a splat symbol file; names splat made up from an address are left out. */
static void read_syms(const char *path, syms_t *s)
{
    char *text = (char *)read_file(path, NULL), *line, *save = NULL;

    if (!text) die("cannot read %s", path);
    for (line = strtok_r(text, "\n", &save); line; line = strtok_r(NULL, "\n", &save)) {
        char name[128];
        unsigned addr;

        if (sscanf(line, "%127[A-Za-z0-9_] = 0x%x", name, &addr) != 2) continue;
        if (!strncmp(name, "D_8", 3) || !strncmp(name, "func_8", 6) || !strncmp(name, "jtbl_", 5)) continue;
        if (s->n == s->cap) s->v = xrealloc(s->v, (s->cap = s->cap * 2 + 64) * sizeof *s->v);
        s->v[s->n].addr = addr;
        s->v[s->n++].name = xstrdup(name);
        map_put(&s->byname, name, (void *)(uintptr_t)addr);
    }
    free(text);
    qsort(s->v, s->n, sizeof *s->v, cmp_sym);
}

static const char *sym_at(const syms_t *s, uint32_t addr)
{
    int lo = 0, hi = s->n;

    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (s->v[mid].addr < addr) lo = mid + 1;
        else hi = mid;
    }
    return lo < s->n && s->v[lo].addr == addr ? s->v[lo].name : NULL;
}

static syms_t mainsyms;
static uint8_t *exe;
static size_t exe_len;

static const uint8_t *exe_at(uint32_t addr, uint32_t len)
{
    uint32_t off = addr - MAIN_VRAM + MAIN_ROM;

    return addr >= MAIN_VRAM && off + len <= exe_len ? exe + off : NULL;
}

static uint32_t main_addr(const char *name)
{
    uint32_t a = (uint32_t)(uintptr_t)map_get(&mainsyms.byname, name);

    if (!a) die("config/symbols.main.txt has no %s", name);
    return a;
}

/* String i of a main table of char pointers, skip bytes in (a palette byte, a type byte); NULL for none. */
static const char *table_str(const char *table, int i, int max, int skip)
{
    static char buf[64];
    const uint8_t *p = i >= 0 && i < max ? exe_at(main_addr(table) + i * 4, 4) : NULL;
    int n = 0;

    if (!p || !(p = exe_at(rd32(p), 64))) return NULL;
    for (p += skip; *p && n < 60; p++) {
        if (*p >= 0x20 && *p < 0x7F) buf[n++] = *p;
    }
    buf[n] = 0;
    return n ? buf : NULL;
}

static const char *char_name(int i)
{
    const uint8_t *p = i >= 0 && i < 3 ? exe_at(main_addr("charNames") + i * 17, 17) : NULL;

    return p ? (const char *)p : NULL;
}

static const char *item_name(int i) { return table_str("itemNames", i, 256, 1); }

/* ---- the commands and the operators ---- */

/* The operands of a command, one letter each:
     b w     signed byte, 16-bit value       B x t   unsigned byte, 16-bit (hex), 24-bit (hex)
     a       an actor id (Fld_FindActor)     o O     a script offset; O: 0 for none
     e l     an expression; one that is set  c       a 32-bit code address
     k K u   signed byte, 16-bit, unsigned byte with a word for the values in words
     s m     a text; the moves of the actor named before
     i p r   lists: bytes to 0xFF, tile pairs to 0xFFFF, image records to 0xFFFF
   What follows depends on the first operands for some commands: cmd_tail. */
typedef struct {
    int v;
    const char *word;
} word_t;

typedef struct {
    const char *fn;     /* the handler, without Fld_Scr */
    const char *fmt;
    const word_t *words;
} cmddef_t;

static const word_t goto_words[] = {
    { 0xFA, "place_fa" }, { 0xFB, "place_fb" }, { 0xFC, "copy_area" }, { 0xFD, "area_once" },
    { 0xFE, "area" }, { 0xFF, "place" }, { 0, NULL }
};
static const word_t wait_words[] = {
    { -1, "fade" }, { -2, "all_moves" }, { -3, "scroll" }, { -4, "anim" }, { -6, "area" },
    { -7, "tint" }, { -8, "tile_anims" }, { -9, "leader" }, { -13, "moves" }, { -14, "tint2" },
    { -15, "clip" }, { -16, "target" }, { -17, "party_menu" }, { -18, "xa" }, { 0, NULL }
};
static const word_t screen_words[] = {
    { 0, "fade0" }, { 1, "fade1" }, { -1, "fade" }, { -3, "scroll" }, { -5, "shake" },
    { -10, "move" }, { -11, "turn" }, { -12, "tint" }, { -15, "clip" }, { 0, NULL }
};
static const word_t tiles_words[] = {
    { 0xFF, "copy" }, { 0xFE, "images" }, { 0, "off" }, { 1, "loop" }, { 2, "once" }, { 0, NULL }
};
static const word_t menu_words[] = {
    { -1, "PARTY" }, { 1, "CARD_FILES" }, { 2, "NAME" }, { 3, "SHOP_BUY" }, { 4, "SHOP_SELL" },
    { 5, "ICON_EDITOR" }, { 6, "WINDOW_EDITOR" }, { 7, "ARM_UPGRADE" }, { 8, "MAGIC_GUILD" },
    { 9, "CARD_SAVE" }, { 10, "RELOAD" }, { 11, "CONTROLLER" }, { 12, "MAGIC_MAP" }, { 13, "SAVER" },
    { 14, "BEST_RUNNERS" }, { 0, NULL }
};
static const word_t tint_words[] = {
    { 0, "fade_out" }, { 1, "fade_in" }, { -1, "colour" }, { -2, "end" }, { 0, NULL }
};

static const cmddef_t cmddefs[] = {
    { "Return", "", NULL },             { "Call", "o", NULL },
    { "End", "", NULL },                { "PlaceTextBox", "B", NULL },
    { "CloseTextBox", "", NULL },       { "Text", "s", NULL },
    { "Let", "l", NULL },               { "Jump", "o", NULL },
    { "Break", "o", NULL },             { "If", "eo", NULL },
    { "While", "eo", NULL },            { "GoTo", "uxxb", goto_words },
    { "Wait", "K", wait_words },        { "ShowActor", "a", NULL },
    { "PlaceActors", "awwbbwb", NULL }, { "Animate", "awB", NULL },
    { "Moves", "am", NULL },            { "Screen", "k", screen_words },
    { "Encounter", "bwBt", NULL },      { "OpenMenu", "k", menu_words },
    { "MapProgram", "b", NULL },        { "CallCode", "c", NULL },
    { "Tint", "ak", tint_words },       { "Tiles", "u", tiles_words },
    { "MoveActor", "abwwww", NULL },    { "BreakActor", "aB", NULL },
    { "SetTarget", "aww", NULL },       { "Window", "bw", NULL },
    { "Timer", "wwwwO", NULL },         { "Sound", "t", NULL },
    { "Music", "t", NULL },             { "Vehicle", "bb", NULL },
    { "Ending", "", NULL },             { "SetEntrance", "xxb", NULL },
    { "Nop", "", NULL },                { "Restart", "", NULL },
    { "AnimTile", "BB", NULL },
};

/* What a command reads after its fixed operands, given their values (v, n of them). */
static const char *cmd_tail(const char *fn, const int *v)
{
    if (!strcmp(fn, "PlaceTextBox")) return v[0] == 3 ? "xwwww" : "";
    if (!strcmp(fn, "GoTo")) return v[0] >= 0xFC && v[0] <= 0xFE ? "b" : "";
    if (!strcmp(fn, "Wait")) return v[0] == -4 || v[0] == -7 || v[0] == -14 || v[0] == -13 ? "a" : "";
    if (!strcmp(fn, "Tint")) return v[1] == -1 ? "BBB" : "";
    if (!strcmp(fn, "Tiles")) return v[0] == 0xFF ? "p" : v[0] == 0xFE ? "r" : "i";
    if (!strcmp(fn, "Window")) return v[0] ? "wwwww" : "";
    if (!strcmp(fn, "Vehicle")) return v[1] >= 0 ? "bwwb" : "";
    if (!strcmp(fn, "OpenMenu")) {
        switch (v[0]) {
        case 8: case 9: return "B";
        case 2: return "BB";
        case 3: return "i";
        }
        return "";
    }
    if (!strcmp(fn, "Screen")) {
        switch (v[0]) {
        case -1: return "BBBBBBBB";
        case -3: return "www";
        case -5: return "BB";
        case -10: case -11: return "bbb";
        case -12: return "BBBwB";
        case -15: return "wwb";
        }
        return "";
    }
    return "";
}

/* The operators. kind: 2 two operands, 1 one (prefix), 'c' constant, 'a' address, 'n' a name alone,
   's' a name alone that can be set, 'i' name[operand] that can be set, 'p' the party, 'h' "holds it" */
typedef struct {
    const char *fn;     /* the handler, without Fld_Expr */
    char kind;
    const char *text;
} exprdef_t;

static const exprdef_t exprdefs[] = {
    { "Eq", 2, "==" }, { "Ne", 2, "!=" }, { "Gt", 2, ">" }, { "Ge", 2, ">=" }, { "Lt", 2, "<" },
    { "Le", 2, "<=" }, { "And", 2, "&" }, { "Or", 2, "|" }, { "Xor", 2, "^" }, { "Not", 1, "!" },
    { "Add", 2, "+" }, { "Sub", 2, "-" }, { "Mul", 2, "*" }, { "Div", 2, "/" }, { "Mod", 2, "%" },
    { "Const", 'c', "" }, { "Addr", 'a', "addr" }, { "Rand", 'n', "rand" }, { "PartySize", 'n', "partySize" },
    { "Result", 's', "result" }, { "Gella", 's', "gella" }, { "Var", 'i', "var" }, { "Flag", 'i', "flag" },
    { "Level", 'i', "level" }, { "Exp", 'i', "exp" }, { "CharFlags", 'i', "states" },
    { "Party", 'p', "party" }, { "Item", 'h', "item" }, { "Spell", 'h', "spell" }, { "Arm", 'h', "arm" },
    { "FastDraw", 'h', "fastDraw" }, { "Tool", 'h', "tool" },
};

static const cmddef_t *cmds[64];    /* by opcode, from scriptCmds */
static int ncmds;
static const exprdef_t *exprs[64];  /* by operator byte, from exprOps */
static int nexprs;

/* The two tables of the EXE, their handlers named by the symbol file. */
static void load_tables(void)
{
    uint32_t a = main_addr("scriptCmds"), b = main_addr("exprOps");
    int i, j;

    ncmds = (b - a) / 4;    /* exprOps follows it directly */
    if (ncmds > 64) die("scriptCmds and exprOps are not neighbours");
    for (i = 0; i < ncmds; i++) {
        const uint8_t *p = exe_at(a + i * 4, 4);
        const char *n = p ? sym_at(&mainsyms, rd32(p)) : NULL;

        for (j = 0; n && j < (int)(sizeof cmddefs / sizeof *cmddefs); j++) {
            if (!strncmp(n, "Fld_Scr", 7) && !strcmp(n + 7, cmddefs[j].fn)) cmds[i] = &cmddefs[j];
        }
        if (!cmds[i]) die("scriptCmds[%d] (%s): no operand format for it", i, n ? n : "no name");
    }
    for (i = 0; i < 64; i++) {
        const uint8_t *p = exe_at(b + i * 4, 4);
        uint32_t f = p ? rd32(p) : 0;
        const char *n = sym_at(&mainsyms, f);

        if (f == 0) continue;
        for (j = 0; n && j < (int)(sizeof exprdefs / sizeof *exprdefs); j++) {
            if (!strncmp(n, "Fld_Expr", 8) && !strcmp(n + 8, exprdefs[j].fn)) exprs[i] = &exprdefs[j];
        }
        if (!exprs[i]) break;   /* past the table: what follows is no operator */
        nexprs = i + 1;
    }
}

/* The names of the script variables that main or a map program gives a meaning (scriptBlock_t and the
   loose words after it, include/main/game_state.h). */
static const char *var_name(int n)
{
    static char buf[24];

    if (n >= 55 && n <= 74) { sprintf(buf, "texts[%d]", n - 55); return buf; }
    if (n >= 76 && n <= 80) { sprintf(buf, "bestTimes[%d]", n - 76); return buf; }
    switch (n) {
    case 49: return "arrival";
    case 50: return "entrance";
    case 51: return "commonScript";
    case 52: return "scene";
    case 53: return "walkOnly";
    case 54: return "battleScript";
    case 75: return "menuChar";
    case 100: return "wonMap";
    case 101: return "monstersBeaten";
    case 102: return "returnArea";
    case 103: return "showGella";
    case 104: return "encounterSound";
    case 105: return "timerSound";
    case 106: return "breakScriptForced";
    }
    return NULL;
}

/* The flags main itself sets or clears (Fld_StartActorScript's callers, main()). */
static const char *flag_name(int n)
{
    switch (n) {
    case -1: return "the actor's showFlag";
    case -2: return "the actor's hideFlag";
    case 0x1E0: return "started by a button";
    case 0x1E1: return "started by a chest or an item";
    case 0x1E2: return "started: broken or landed";
    case 0x1E4: return "started by an item used";
    case 0x1E5: return "started by a touch";
    case 0x1E6: return "started: touch ended";
    case 0x1E7: return "started by a tool";
    case 0x1E8: return "started: lifted";
    case 0x1EA: return "started by a dash";
    case 0x1EB: return "the map was just loaded";
    case 0x1FC: return "disc demo";
    case 0x1FD: return "demo";
    case 0x1FE: return "a save was just loaded";
    case 0x1FF: return "files from the disc";
    }
    return NULL;
}

/* ---- one map ---- */

/* What a byte of the map data is. */
enum {
    K_UNKNOWN, K_DESC, K_TABLE, K_SCRIPT, K_MOVES, K_TEXT, K_DEAD, K_RECORD, K_SOUND, K_CONST, K_MARK, K_PAD,
    K_COUNT
};
static const char *const kind_names[K_COUNT] = {
    "unknown", "descriptor", "tables", "commands", "moves", "texts", "not reached", "records", "sounds",
    "program constants", "self-pointer words", "padding"
};

/* What starts at an offset of the script part. */
enum { I_NONE, I_CMD, I_TEXT, I_RECORD, I_DEAD_CMD, I_DEAD_TEXT };

typedef struct {
    int n;                  /* the map */
    uint8_t *d;
    uint32_t len, text;     /* the program, and where its code starts */
    syms_t syms;
    uint32_t desc[18];      /* the pointer table as file offsets; 0 for NULL */
    uint8_t *kind;          /* K_* per byte, [DESC, text) */
    uint8_t *item;          /* I_* per byte: what starts here */
    uint32_t *isize;        /* its size */
    uint8_t *label;         /* something points here: 1 script, 2 address operand, 4 program */
    uint32_t sbeg, send;    /* the script part: kindScripts to the sounds */
    int ncalls, nbad;       /* bad: targets inside another command or outside the data */
    int ncmd[64], nexpr[64];
    int ntexts;
    int nrects, ndefs, nimages, nanims, nvabs, maxstate;
    uint32_t progrecs;
    int nkinds, nrectscripts, nscripts;   /* entries of the tables of script offsets */
    uint32_t bytes[K_COUNT];
    sbuf_t out;
} mapdata_t;

static uint32_t to_off(uint16_t v) { return (v >= 0xF000 ? v : v + 0x10000u) - 0xF000; } /* Fld_MapPtr */

static void mark(mapdata_t *m, uint32_t off, uint32_t n, int k)
{
    for (; n && off < m->text; off++, n--) {
        if (m->kind[off] == K_UNKNOWN) m->kind[off] = k;
    }
}

static void put_label(sbuf_t *s, uint32_t off) { sb_printf(s, "L_%05X", (BASE + off) & 0xFFFFF); }

/* ---- texts ---- */

/* Menu_RunTextCode's codes and how many digits each takes. */
typedef struct {
    const char *name;
    int digits;
} textcode_t;

static const textcode_t textcodes[0x20] = {
    [1] = { "str", 1 }, [2] = { "int", 1 }, [3] = { "uint", 1 }, [4] = { "hex", 1 }, [5] = { "char", 1 },
    [6] = { "item", 1 }, [7] = { "spell", 1 }, [8] = { "itemIcon", 1 }, [9] = { "icon", 1 },
    [10] = { "tool", 1 }, [11] = { "toolIcon", 1 }, [12] = { "clear", 0 }, [13] = { "line", 0 },
    [14] = { "small", 0 }, [15] = { "scroll", 0 }, [16] = { "button", 0 }, [17] = { "colour", 1 },
    [18] = { "sound", 3 }, [20] = { "small2", 0 }, [21] = { "speed", 2 }, [22] = { "wait", 2 },
    [23] = { "close", 0 }, [24] = { "shadowX", 0 }, [25] = { "shadowY", 0 }, [26] = { "ask", 1 },
    [27] = { "goOn", 0 },
};

static int is_lead(int c) { return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC); }

/* The length of the text at off with its end byte, as Fld_ScrSkipText walks it; 0 when it runs past end. */
static uint32_t text_len(const mapdata_t *m, uint32_t off, uint32_t end)
{
    uint32_t p = off;

    while (p < end && m->d[p] != 0 && m->d[p] < 0xFD) p += is_lead(m->d[p]) ? 2 : 1;
    return p < end ? p + 1 - off : 0;
}

/* Prints a text as "..."; a code as {name digits}. A byte with no meaning is \xHH, and so is an end
   byte other than 0 after the closing quote. */
static void put_text(const uint8_t *p, uint32_t n, sbuf_t *s)
{
    uint32_t i = 0;

    sb_printf(s, "\"");
    while (i < n - 1) {
        int c = p[i];
        const textcode_t *t = c < 0x20 ? &textcodes[c] : NULL;
        int j, v = 0;

        if (t && t->name) {
            for (j = 1; j <= t->digits && i + j < n - 1 && isdigit(p[i + j]); j++) v = v * 10 + p[i + j] - '0';
            if (j > t->digits) {
                if (t->digits) sb_printf(s, "{%s %d}", t->name, v);
                else sb_printf(s, "{%s}", t->name);
                i += 1 + t->digits;
                continue;
            }
        }
        if (is_lead(c)) {
            sb_printf(s, "\\x%02X\\x%02X", c, p[i + 1]);
            i += 2;
            continue;
        }
        if (c < 0x20 || c >= 0x7F) sb_printf(s, "\\x%02X", c);
        else if (c == '"' || c == '\\' || c == '{') sb_printf(s, "\\%c", c);
        else sb_printf(s, "%c", c);
        i++;
    }
    sb_printf(s, "\"");
    if (p[n - 1]) sb_printf(s, "\\x%02X", p[n - 1]);
}

/* A text that nothing in a script reads as one must look like one. */
static int plausible_text(const uint8_t *p, uint32_t n)
{
    uint32_t i, plain = 0;

    for (i = 0; i + 1 < n; i++) {
        int c = p[i];
        if (c >= 0x20 && c < 0x7F) plain++;
        else if (is_lead(c)) { i++; plain += 2; }
        else if (c >= 0x20 || !textcodes[c].name) return 0;
    }
    return p[n - 1] == 0 && plain >= 1 && plain * 2 >= n - 1;
}

/* Every loop over the data goes on through this: one that stays where it is stops the tool. */
static uint32_t advance(const mapdata_t *m, uint32_t from, uint32_t to)
{
    if (to <= from) die("cdstg%03d: no progress at 0x%08X", m->n, BASE + from);
    return to;
}

/* ---- decoding ---- */

typedef struct {
    mapdata_t *m;
    uint32_t p, end;
    sbuf_t *s;          /* the operands */
    sbuf_t *note;       /* the comment: names */
    int err;
    int refs;           /* keep the targets (first pass) */
    uint32_t to;        /* the last script offset read, 0 for none */
    uint32_t timer;     /* a script the timer starts */
    uint32_t addrs[16]; /* the address operands */
    int naddrs;
} dec_t;

static int d_u8(dec_t *c)
{
    if (c->p >= c->end) { c->err = 1; return 0; }
    return c->m->d[c->p++];
}
static int d_u16(dec_t *c) { int a = d_u8(c); return a | d_u8(c) << 8; }
static int d_s16(dec_t *c) { return (int16_t)d_u16(c); }

static void note(dec_t *c, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void note(dec_t *c, const char *fmt, ...)
{
    char tmp[160];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    if (c->note->n) sb_printf(c->note, "; ");
    sb_printf(c->note, "%s", tmp);
}

/* A constant where a thing with a name is meant: what kind of thing depends on the operator around it. */
static void note_const(dec_t *c, const char *what, int v)
{
    const char *n = NULL;

    if (!what) return;
    if (!strcmp(what, "var")) {
        n = var_name(v < 0 ? v + 20 : v);
        if (n) note(c, "var %d = %s", v, n);
        return;
    }
    if (!strcmp(what, "flag")) {
        n = flag_name(v);
        if (n) note(c, "%s", n);
        return;
    }
    if (!strcmp(what, "item")) n = item_name(v);
    else if (!strcmp(what, "spell")) n = table_str("spellNames", v, 72, 1);
    else if (!strcmp(what, "arm")) n = table_str("armNames", v, 8, 0);
    else if (!strcmp(what, "fastDraw")) n = table_str("fastDrawNames", v, 16, 0);
    else if (!strcmp(what, "tool")) n = table_str("toolNames", v, 12, 0);
    else if (!strcmp(what, "level") || !strcmp(what, "exp") || !strcmp(what, "states") || !strcmp(what, "party"))
        n = char_name(v);
    if (n) note(c, "%s", n);
}

/* One expression; set: the operator takes a new value (Fld_ScrEvalSet). what: the operator around it. */
static void d_expr(dec_t *c, int set, const char *what, int depth)
{
    const exprdef_t *e;
    int op, v;

    op = d_u8(c);
    if (c->err || depth > 24 || op >= nexprs || !(e = exprs[op])) { c->err = 1; return; }
    if (c->refs) c->m->nexpr[op]++;
    switch (e->kind) {
    case 2:
        sb_printf(c->s, "(");
        d_expr(c, 0, NULL, depth + 1);
        sb_printf(c->s, " %s ", e->text);
        d_expr(c, 0, NULL, depth + 1);
        sb_printf(c->s, ")");
        break;
    case 1:
        sb_printf(c->s, "%s", e->text);
        d_expr(c, 0, NULL, depth + 1);
        break;
    case 'c':
        v = d_s16(c);
        if (what && !strcmp(what, "flag") && v >= 0) sb_printf(c->s, "0x%X", v);
        else sb_printf(c->s, "%d", v);
        note_const(c, what, v);
        break;
    case 'a':
        v = to_off(d_u16(c));
        if (c->err || (uint32_t)v < DESC || (uint32_t)v >= c->m->text) { c->err = 1; return; }
        if (c->naddrs < 16) c->addrs[c->naddrs++] = v;
        sb_printf(c->s, "addr(");
        put_label(c->s, v);
        sb_printf(c->s, ")");
        break;
    case 'n':
        sb_printf(c->s, "%s", e->text);
        break;
    case 's':
        sb_printf(c->s, "%s", e->text);
        if (set) {
            sb_printf(c->s, " = ");
            d_expr(c, 0, NULL, depth + 1);
        }
        break;
    case 'i':
        sb_printf(c->s, "%s[", e->text);
        d_expr(c, 0, e->text, depth + 1);
        sb_printf(c->s, "]");
        if (set) {
            sb_printf(c->s, " = ");
            d_expr(c, 0, NULL, depth + 1);
        }
        break;
    case 'p':
    case 'h':
        /* set: the first value says what to do with the second: -2 takes it out, any other (-1) puts
           it in; the party only knows -1 and -2, and reads no second one after another value */
        if (set) {
            uint32_t p = c->p;
            int k = d_u8(c);
            const exprdef_t *f = !c->err && k < nexprs ? exprs[k] : NULL;

            v = d_s16(c);
            if (c->err) return;
            if (f && f->kind == 'c' && (v == -1 || v == -2)) {
                if (c->refs) c->m->nexpr[k]++;
                sb_printf(c->s, "%s.%s(", e->text, v == -1 ? "add" : "remove");
                d_expr(c, 0, e->text, depth + 1);
                sb_printf(c->s, ")");
                break;
            }
            if (e->kind == 'h' || !f || f->kind != 'c') { c->err = 1; return; }
            c->p = p;
        }
        sb_printf(c->s, "%s[", e->text);
        d_expr(c, 0, e->kind == 'h' ? e->text : NULL, depth + 1);
        sb_printf(c->s, "]");
        break;
    }
}

static void put_word(dec_t *c, const word_t *w, int v)
{
    for (; w->word; w++) {
        if (w->v == v) { sb_printf(c->s, "%s", w->word); return; }
    }
    sb_printf(c->s, "%d", v);
}

static const char *const dirs[8] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };

/* The moves (Fld_ActorMoves; leader: Fld_StepLeaderScript), up to the 0xFE (again) or 0xFF (end) that
   Fld_ScrSkipMoves looks for. A step is walk/face:frames; "-" does not walk, or keeps facing. */
static void d_moves(dec_t *c, int leader)
{
    uint32_t start = c->p;
    int first = 1;

    sb_printf(c->s, "[");
    for (;;) {
        int a = d_u8(c), b, lo = a & 15, hi = a >> 4;

        if (c->err) return;
        if (!first) sb_printf(c->s, " ");
        first = 0;
        if (a == 0xFE || a == 0xFF) {
            sb_printf(c->s, a == 0xFE ? "again]" : "end]");
            break;
        }
        if (leader && a == 0xFD) { sb_printf(c->s, "solid"); continue; }
        b = d_u8(c);
        if (b >= 0xFE) { c->err = 1; return; }
        if (leader && a == 0xF0) { sb_printf(c->s, "mode:%d", b); continue; }
        if (lo < 8) sb_printf(c->s, "%s", dirs[lo]);
        else if (lo == 8) sb_printf(c->s, "-");
        else sb_printf(c->s, "%d", lo);
        if (leader) {
            if (hi >= 8) sb_printf(c->s, "/%s", dirs[hi & 7]);
            else if (hi) sb_printf(c->s, "/%d", hi);
        } else if (hi == 15) {
            int flip = d_u8(c), id = d_u8(c), base = d_u8(c);
            if (flip >= 0xFE || id >= 0xFE || base >= 0xFE) { c->err = 1; return; }
            sb_printf(c->s, "/anim(%d,%d,%d)", flip, id, base);
        } else if (hi < 8) sb_printf(c->s, "/%s", dirs[hi]);
        else if (hi == 8) sb_printf(c->s, "/-");
        else sb_printf(c->s, "/%d", hi);
        sb_printf(c->s, ":%d", b);
    }
    mark(c->m, start, c->refs ? c->p - start : 0, K_MOVES);
}

static void d_operand(dec_t *c, const cmddef_t *def, char f, const int *v, int *val)
{
    const char *n;
    uint32_t start;
    int a, b;

    *val = 0;
    switch (f) {
    case 'b': *val = (int8_t)d_u8(c); sb_printf(c->s, "%d", *val); break;
    case 'B': *val = d_u8(c); sb_printf(c->s, "%d", *val); break;
    case 'w': *val = d_s16(c); sb_printf(c->s, "%d", *val); break;
    case 'x':
        *val = d_u16(c);
        if (*val < 0x8000 && strcmp(def->fn, "PlaceTextBox")) sb_printf(c->s, "%d", *val);
        else sb_printf(c->s, "0x%X", *val);
        break;
    case 't': *val = d_u16(c); *val |= d_u8(c) << 16; sb_printf(c->s, "0x%X", *val); break;
    case 'k': *val = (int8_t)d_u8(c); put_word(c, def->words, *val); break;
    case 'K': *val = d_s16(c); put_word(c, def->words, *val); break;
    case 'u': *val = d_u8(c); put_word(c, def->words, *val); break;
    case 'a':
        *val = d_s16(c);
        if (*val == 0) sb_printf(c->s, "leader");
        else if (*val == -1) sb_printf(c->s, "self");
        else if (*val < 0) sb_printf(c->s, "actor(var[%d])", *val);
        else sb_printf(c->s, "actor(%d)", *val);
        if (*val < -20) c->err = 1;
        break;
    case 'o':
    case 'O':
        a = d_u16(c);
        if (f == 'O' && a == 0) { sb_printf(c->s, "0"); break; }
        if (!strcmp(def->fn, "Call") && a == 0xFFFE) { sb_printf(c->s, "rect"); break; }
        start = to_off(a);
        if (c->err || start < DESC || start >= c->m->text) { c->err = 1; return; }
        if (f == 'O') c->timer = start;
        else c->to = start;
        put_label(c->s, start);
        break;
    case 'e': d_expr(c, 0, NULL, 0); break;
    case 'l': d_expr(c, 1, NULL, 0); break;
    case 'c':
        *val = d_u16(c);
        *val |= (uint32_t)d_u16(c) << 16;
        n = sym_at(&c->m->syms, *val);
        if (n) sb_printf(c->s, "%s", n);
        else sb_printf(c->s, "0x%08X", *val);
        if ((uint32_t)*val < BASE + c->m->text || (uint32_t)*val >= BASE + c->m->len) c->err = 1;
        break;
    case 's': {
        uint32_t len = text_len(c->m, c->p, c->end);
        if (!len) { c->err = 1; return; }
        put_text(c->m->d + c->p, len, c->s);
        if (c->refs) { mark(c->m, c->p, len, K_TEXT); c->m->ntexts++; }
        c->p += len;
        break;
    }
    case 'm': d_moves(c, v[0] == 0); break;
    case 'i':
        sb_printf(c->s, "[");
        for (b = 0; (a = d_u8(c)) != 0xFF && !c->err; b++) {
            sb_printf(c->s, "%s%d", b ? " " : "", a);
            if (!strcmp(def->fn, "OpenMenu") && (n = item_name(a))) note(c, "%s", n);
        }
        sb_printf(c->s, "]");
        break;
    case 'p':
        sb_printf(c->s, "[");
        for (b = 0; (a = d_u16(c)) != 0xFFFF && !c->err; b++) sb_printf(c->s, "%s%d<-%d", b ? " " : "", a, d_u16(c));
        sb_printf(c->s, "]");
        break;
    case 'r':
        sb_printf(c->s, "[");
        for (b = 0; (a = d_u16(c)) != 0xFFFF && !c->err; b++) {
            int i;
            sb_printf(c->s, "%s%d", b ? " " : "", a);
            for (i = 0; i < 8; i++) sb_printf(c->s, "%s%d", i == 4 ? " + " : i ? "," : ":", d_u16(c));
        }
        sb_printf(c->s, "]");
        break;
    }
}

/* The comments that need the whole command. */
static void cmd_notes(dec_t *c, const char *fn, const int *v)
{
    const char *n;

    if (!strcmp(fn, "GoTo") && v[0] < 0x80) {
        n = table_str("placeNames", v[0], NMAPS, 0);
        note(c, "map %d%s%s", v[0], n ? ": " : "", n ? n : "");
    } else if (!strcmp(fn, "MapProgram") && v[0] > 0) {
        uint32_t h = (uint32_t)(uintptr_t)map_get(&c->m->syms.byname, "mapHandlers");
        uint32_t off = h ? h - BASE + (v[0] - 1) * 8 : 0;
        if (h && off + 8 <= c->m->len && (n = sym_at(&c->m->syms, rd32(c->m->d + off)))) note(c, "%s", n);
    } else if (!strcmp(fn, "MapProgram") && v[0] < 0) {
        note(c, "ends effect %d", -v[0]);
    } else if ((!strcmp(fn, "Sound") || !strcmp(fn, "Music")) && (v[0] & 0x40000) && (v[0] & 0x40FFF) != 0x40FFF) {
        note(c, "the map's %d", v[0] & 0xFFF);
    }
}

/* The name of opcode op: its handler's; two opcodes with one handler are the second stage of a command that
   waits, or a flag. */
static const char *op_name(int op)
{
    static char buf[4][40];
    static int k;
    const cmddef_t *def = cmds[op];
    char *b = buf[k++ & 3];

    sprintf(b, "%s%s", def->fn,
            !strcmp(def->fn, "Tint") && op == 0x1D ? "_opaque"
            : op && cmds[op - 1] == def ? !strcmp(def->fn, "ShowActor") ? "_hide" : "_wait" : "");
    return b;
}

/* The second stage of a command that waits (Fld_ScrText and Fld_ScrCloseTextBox move to it themselves): it reads
   no operands. */
static int is_wait_stage(int op)
{
    return op && cmds[op - 1] == cmds[op] && (!strcmp(cmds[op]->fn, "Text") || !strcmp(cmds[op]->fn, "CloseTextBox"));
}

/* Decodes the command at off into c->s ("If (var[51] == 1) else L_4F8F4"); returns the offset after it, 0
   when it is no command. */
static uint32_t decode(dec_t *c, uint32_t off)
{
    const cmddef_t *def;
    const char *f;
    int v[16] = { 0 }, n = 0, op, tail;

    sb_clear(c->s);
    sb_clear(c->note);
    c->p = off;
    c->err = 0;
    c->to = c->timer = 0;
    c->naddrs = 0;
    op = d_u8(c);
    if (c->err || op >= ncmds) return 0;
    def = cmds[op];
    sb_printf(c->s, "%s", op_name(op));
    if (is_wait_stage(op)) return c->p;
    for (tail = 0; tail < 2; tail++) {
        for (f = tail ? cmd_tail(def->fn, v) : def->fmt; *f; f++) {
            if (n) sb_printf(c->s, strcmp(def->fn, "If") && strcmp(def->fn, "While") ? ", "
                                   : def->fn[0] == 'I' ? " else " : " until ");
            else sb_printf(c->s, " ");
            d_operand(c, def, *f, v, &v[n < 15 ? n : 15]);
            n++;
            if (c->err) return 0;
        }
    }
    cmd_notes(c, def->fn, v);
    if (c->refs) c->m->ncmd[op]++;
    return c->p;
}

/* Commands after which the script does not go on. */
static int ends_flow(int op)
{
    const char *n = cmds[op]->fn;

    return !strcmp(n, "Return") || !strcmp(n, "End") || !strcmp(n, "Jump") || !strcmp(n, "Break")
           || !strcmp(n, "Ending") || !strcmp(n, "Restart");
}

/* Follows the script from off. */
typedef struct {
    uint32_t *v;
    int n, cap;
} stack_t_;

static void push(stack_t_ *s, uint32_t x)
{
    if (s->n == s->cap) s->v = xrealloc(s->v, (s->cap = s->cap * 2 + 64) * sizeof *s->v);
    s->v[s->n++] = x;
}

static void follow(mapdata_t *m, stack_t_ *todo, dec_t *c)
{
    while (todo->n) {
        uint32_t p = todo->v[--todo->n], next, i;
        int k;

        m->label[p] |= 1;
        while (m->item[p] != I_CMD) {
            c->refs = 0;
            next = decode(c, p);
            for (i = p; next && i < next; i++) {
                if (m->item[i] || m->kind[i] != K_UNKNOWN) break;
            }
            if (!next || i < next) {    /* no command, or into the middle of something */
                fprintf(stderr, "mapdump: cdstg%03d: no command at 0x%08X\n", m->n, BASE + p);
                m->nbad++;
                break;
            }
            c->refs = 1;
            decode(c, p);
            mark(m, p, next - p, K_SCRIPT);
            m->item[p] = I_CMD;
            m->isize[p] = next - p;
            if (c->to) push(todo, c->to);
            if (c->timer) push(todo, c->timer);
            for (k = 0; k < c->naddrs; k++) m->label[c->addrs[k]] |= 2;
            if (ends_flow(m->d[p])) break;
            p = advance(m, p, next);
            if (p >= m->text) break;
        }
    }
}

/* Every address in the map data that the program's code or data forms: lui with the lo half of an
   addiu, ori, load or store on the same register, and the words of its .data. */
static void program_refs(mapdata_t *m)
{
    uint32_t hi[32] = { 0 }, off;
    uint32_t pc0 = rd32(m->d) - BASE;
    int i, call = 0;        /* 2: a jal, 1: its delay slot */

    for (off = m->text; off + 4 <= m->len; off += 4) {
        uint32_t w = rd32(m->d + off), op = w >> 26, rs = w >> 21 & 31, rt = w >> 16 & 31, rd = w >> 11 & 31;
        uint32_t a = 0;

        if (off >= pc0 + 0x10) {        /* behind the start-up code: .data */
            a = w;
        } else if (op == 0x0F) {
            hi[rt] = w << 16;
        } else {
            if (hi[rs]) {
                if (op == 13) a = hi[rs] | (w & 0xFFFF);
                else if (op == 9 || op >= 0x20) a = hi[rs] + (int16_t)w;
            }
            /* what the instruction writes holds no high half any more, except base + index */
            if (op == 0) hi[rd] = (w & 0x3F) == 0x21 ? hi[rs] ? hi[rs] : hi[rt] : 0;
            else if ((op >= 8 && op < 0x0F) || (op >= 0x20 && op < 0x28)) hi[rt] = 0;
            else if (op == 0x12 && rs < 4) hi[rt] = 0;
            hi[0] = 0;
            if (op == 3 || (op == 0 && (w & 0x3F) == 9)) call = 2;
        }
        if (call && --call == 0) {      /* a call keeps $s0-$s7, $gp, $sp and $fp */
            for (i = 1; i < 32; i++) {
                if (i < 16 || i == 24 || i == 25 || i == 31) hi[i] = 0;
            }
        }
        if (a >= BASE + DESC && a < BASE + m->text) m->label[a - BASE] |= 4;
    }
}

/* ---- the listing's tables ---- */

static void out(mapdata_t *m, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void out(mapdata_t *m, const char *fmt, ...)
{
    char tmp[1024];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    sb_printf(&m->out, "%s", tmp);
}

static uint32_t to_file(const mapdata_t *m, uint32_t a) { return a >= BASE + DESC && a < BASE + m->len ? a - BASE : 0; }

/* The next offset after off where a known table starts or a word points at itself: the end of the table
   at off. The tables are separated by such words (reports/mapdata.md). */
static int is_mark(const mapdata_t *m, uint32_t off) { return off + 4 <= m->text && rd32(m->d + off) == BASE + off; }

static uint32_t table_end(const mapdata_t *m, uint32_t off)
{
    uint32_t p = off, end = m->text;
    int i;

    for (i = 0; i < 18; i++) {
        if (m->desc[i] > off && m->desc[i] < end) end = m->desc[i];
    }
    for (p = (off + 3) & ~3u; p < end; p += 4) {
        if (is_mark(m, p)) return p;
    }
    return end;
}

static const char *const desc_names[18] = {
    "header", "rects", "areas", "tileAnims", "images", "actorDefs", "kindScripts", "rectScripts", "scripts",
    "soundBanks", "sounds", "encounterTables", "regions", "flightMask", "unk_48", "progRecs",
    "mapSoundOffsets", "mapSoundData"
};
enum {
    D_HEADER, D_RECTS, D_AREAS, D_TILEANIMS, D_IMAGES, D_ACTORDEFS, D_KINDSCRIPTS, D_RECTSCRIPTS, D_SCRIPTS,
    D_SOUNDBANKS, D_SOUNDS, D_ENCOUNTERS, D_REGIONS, D_FLIGHTMASK, D_UNK48, D_PROGRECS, D_SOUNDOFFS, D_SOUNDDATA
};

#define S16(p) ((int16_t)rd16(p))

static void section(mapdata_t *m, int i, const char *type)
{
    out(m, "\n; ===== %s: %s", desc_names[i], type);
    if (m->desc[i]) out(m, ", at 0x%08X =====\n", BASE + m->desc[i]);
    else out(m, ": none =====\n");
}

static void dump_header(mapdata_t *m)
{
    const uint8_t *d = m->d;
    uint32_t p = m->desc[D_HEADER];

    section(m, D_HEADER, "mapHeader_t");
    out(m, "worldMode 0x%02X  attrRows %d  hasProgram %d  windows %d  canEscape %d\n", d[p], d[p + 1], d[p + 2],
        d[p + 9], d[p + 0x10]);
    out(m, "party %d %d %d  charKinds %d %d %d  start %d,%d dir %d\n", (int8_t)d[p + 3], (int8_t)d[p + 4],
        (int8_t)d[p + 5], d[p + 6], d[p + 7], d[p + 8], rd16(d + p + 0xA), rd16(d + p + 0xC), rd16(d + p + 0xE));
    mark(m, p, 0x12, K_TABLE);
}

/* A place in tiles; x1, z1: with one of bits 12-15 set a size (Fld_FindRect). */
static void put_extent(mapdata_t *m, int v, const char *after)
{
    if (v & 0xF000) out(m, "+%d%s", v & 0xFFF, after);
    else out(m, "%d%s", v, after);
}

static void dump_places(mapdata_t *m)
{
    const uint8_t *d = m->d;
    uint32_t p, end;
    int i;

    section(m, D_RECTS, "mapRect_t (first corner .. one past the last, or +size)");
    p = m->desc[D_RECTS];
    end = table_end(m, p);
    for (i = 0; p && p + 0x1A <= end; i++, p += 0x1A) {
        out(m, "%2d  %d,%d .. ", i, S16(d + p), S16(d + p + 2));
        put_extent(m, rd16(d + p + 4), ",");
        put_extent(m, rd16(d + p + 6), "");
        out(m, "  setup 0x%04X  part %d,%d  parallax %d  unk_F %d  drift %d,%d  wrap %d,%d  bg 0x%04X"
            "  tint %d,%d,%d  encounters %d\n", rd16(d + p + 8), rd16(d + p + 0xA), rd16(d + p + 0xC),
            (int8_t)d[p + 0xE], d[p + 0xF], (int8_t)d[p + 0x10], (int8_t)d[p + 0x11], d[p + 0x12], d[p + 0x13],
            rd16(d + p + 0x14), d[p + 0x16], d[p + 0x17], d[p + 0x18], (int8_t)d[p + 0x19]);
        mark(m, p, 0x1A, K_TABLE);
    }
    m->nrects = i;

    section(m, D_AREAS, "mapArea_t (corners, both inside -> where it is placed)");
    p = m->desc[D_AREAS];
    end = p ? table_end(m, p) : 0;
    for (i = 0; p && p + 0xC <= end; i++, p += 0xC) {
        out(m, "%2d  %d,%d .. %d,%d -> %d,%d\n", i, S16(d + p), S16(d + p + 2), S16(d + p + 4), S16(d + p + 6),
            S16(d + p + 8), S16(d + p + 0xA));
        mark(m, p, 0xC, K_TABLE);
    }
}

static void put_rect(mapdata_t *m, uint32_t p)
{
    out(m, "%d,%d %dx%d", S16(m->d + p), S16(m->d + p + 2), S16(m->d + p + 4), S16(m->d + p + 6));
}

static void dump_images(mapdata_t *m)
{
    static const char *const states[3] = { "off", "loop", "once" };
    const uint8_t *d = m->d;
    uint32_t p, end;
    int i, j;

    section(m, D_TILEANIMS, "offsets of tileAnim_t (tile: tile x frames ..)");
    p = m->desc[D_TILEANIMS];
    for (i = 0; p && i < 64; i++, p += 2) {
        uint32_t r = rd16(d + p) - 0xF000;
        int count;

        mark(m, p, 2, K_TABLE);
        if (rd16(d + p) == 0xFFFF) break;
        if (r < DESC || r + 6 > m->text) { out(m, "%2d  bad offset\n", i); continue; }
        count = S16(d + r + 4);
        out(m, "%2d  %s %d:", i, rd16(d + r) < 3 ? states[rd16(d + r)] : "?", S16(d + r + 2));
        mark(m, r, 6, K_TABLE);
        for (j = 0; j < count && r + 10 + j * 4 <= m->text; j++) {
            out(m, " %dx%d", S16(d + r + 6 + j * 4), rd16(d + r + 8 + j * 4));
            mark(m, r + 6 + j * 4, 4, K_TABLE);
        }
        out(m, "\n");
    }

    section(m, D_IMAGES, "mapImages_t (VRAM places)");
    p = m->desc[D_IMAGES];
    end = table_end(m, p);
    out(m, "anims %d %d %d %d\n", d[p], d[p + 1], d[p + 2], d[p + 3]);
    mark(m, p, 4 + 18 * 16, K_TABLE);
    for (i = j = 0; i < 18; i++) {
        uint32_t r = p + 4 + i * 16;
        if (S16(d + r) < 0) continue;
        out(m, "%2d  resource %d: clut ", i, 206 + j++);
        put_rect(m, r);
        out(m, "  image ");
        put_rect(m, r + 8);
        out(m, "\n");
    }
    m->nimages = j;
    for (i = 0; i < 4 && p + 0x124 + i * 8 + 8 <= end; i++) {
        out(m, "anim %d (resource %d): colours ", i, 300 + i);
        put_rect(m, p + 0x124 + i * 8);
        out(m, "\n");
        mark(m, p + 0x124 + i * 8, 8, K_TABLE);
    }
}

/* A flag set of an actorDef_t (ACTF_*, fld_actor.h). */
static void put_actor_flags(mapdata_t *m, uint32_t f)
{
    static const char *const names[32] = {
        "PASSABLE", "PUSHABLE", "LIFTABLE", "ANY_SIDE", "HOLDS_STILL", "PROJECTED", "DIRS_8", "DIRS_2",
        "AREA_HIDES", "STOPS_AT_ACTORS", "NO_TURN", "PLACE", "VEHICLE", "WIDE_CULL", "CHEST", "RESETS",
        "ON_TOUCH", "LIFT_SCRIPT", "TOUCH_SCRIPT", "TOOL_SCRIPT", "BREAK_SCRIPT", "LAND_SCRIPT", "DASH_SCRIPT",
        "ITEM_SCRIPT", "SLIDES", "GRAPPLE", "GRAPPLE_SCRIPT", "HANPAN", "0x10000000", "SLIDING", "PUSHED", "LOOSE"
    };
    int i, n = 0;

    for (i = 0; i < 32; i++) {
        if (f >> i & 1) out(m, "%s%s", n++ ? "|" : "", names[i]);
    }
    if (!n) out(m, "0");
}

static void dump_actors(mapdata_t *m)
{
    const uint8_t *d = m->d;
    uint32_t p, end;
    int i;

    section(m, D_ACTORDEFS, "actorDef_t, by actor kind record");
    p = m->desc[D_ACTORDEFS];
    end = p ? table_end(m, p) : 0;
    if (end > m->desc[D_KINDSCRIPTS] && p < m->desc[D_KINDSCRIPTS]) end = m->desc[D_KINDSCRIPTS];
    for (i = 0; p && p + 0x12 <= end; i++, p += 0x12) {
        int item = S16(d + p + 0xC), kind = d[p + 0xA];
        const char *n = item >= 0 ? item_name(item) : NULL;

        out(m, "%3d  kind %d  anim %d/%d  state %d  speed %d  break %d  flags ", i, kind, S16(d + p + 4),
            S16(d + p + 6), d[p + 8], d[p + 9], d[p + 0xB]);
        put_actor_flags(m, rd32(d + p + 0xE));
        if (S16(d + p) >= 0) out(m, "  shown while flag 0x%X", S16(d + p));
        if (S16(d + p + 2) >= 0) out(m, "  hidden by flag 0x%X", S16(d + p + 2));
        if (item >= 0) out(m, "  item %d%s%s", item, n ? " " : "", n ? n : "");
        out(m, "\n");
        if (d[p + 8] > m->maxstate) m->maxstate = d[p + 8];
        if (S16(d + p + 4) >= 0 && S16(d + p + 4) / 100 + 1 > m->nanims) m->nanims = S16(d + p + 4) / 100 + 1;
        mark(m, p, 0x12, K_TABLE);
    }
    m->ndefs = i;
}

static void put_encounters(mapdata_t *m, uint32_t a, const char *what, int i)
{
    uint32_t p = to_file(m, a);

    out(m, "%s %2d: ", what, i);
    if (!p) { out(m, "none\n"); return; }
    out(m, "rate %d  backdrop %d  battles", m->d[p], m->d[p + 1]);
    mark(m, p, 2, K_TABLE);
    for (p += 2; p + 2 <= m->text; p += 2) {
        mark(m, p, 2, K_TABLE);
        if (S16(m->d + p) == -1) break;
        out(m, " %d", S16(m->d + p));
    }
    out(m, "\n");
}

/* How many encounterSet_t pointers there are from p: no count is stored, but the list ends before end and
   before the first set behind it that one of them points at. */
static int count_sets(mapdata_t *m, uint32_t p, uint32_t end)
{
    int n = 0;

    for (; p + 4 <= end; p += 4, n++) {
        uint32_t a = rd32(m->d + p), f = to_file(m, a);

        if (is_mark(m, p) || (a && !f)) break;
        if (f > p && f < end) end = f;
    }
    return n;
}

/* On a world map there are two lists, on foot and in a vehicle, with a list of regions for each; the first
   region that holds the leader counts, so the one that holds every tile ends a list. The lists go on
   behind it with copies of that one. */
static void dump_world_encounters(mapdata_t *m)
{
    const uint8_t *d = m->d;
    uint32_t sets = m->desc[D_ENCOUNTERS], regions = m->desc[D_REGIONS], set[2], reg[2];
    int i, j, n;

    for (i = 0; i < 2; i++) {
        set[i] = to_file(m, rd32(d + sets + i * 4));
        reg[i] = regions ? to_file(m, rd32(d + regions + i * 4)) : 0;
        mark(m, sets + i * 4, 4, K_TABLE);
        if (regions) mark(m, regions + i * 4, 4, K_TABLE);
    }
    for (i = 0; i < 2; i++) {
        uint32_t end = set[!i] > set[i] ? set[!i] : m->text;

        out(m, "%s\n", i ? "in a vehicle" : "on foot");
        if (!set[i] || !reg[i]) continue;
        n = count_sets(m, set[i], end);
        for (j = 0; j < n; j++) {
            const uint8_t *r = d + reg[i] + j * 4;

            if (is_mark(m, reg[i] + j * 4) || (reg[!i] > reg[i] && reg[i] + j * 4 >= reg[!i])) break;
            out(m, "  %d,%d .. %d,%d  ", r[0], r[1], r[2], r[3]);
            mark(m, reg[i] + j * 4, 4, K_TABLE);
            mark(m, set[i] + j * 4, 4, K_TABLE);
            put_encounters(m, rd32(d + set[i] + j * 4), "region", j);
        }
        for (; j < n; j++) {
            mark(m, set[i] + j * 4, 4, K_TABLE);
            put_encounters(m, rd32(d + set[i] + j * 4), "  no region", j);
        }
    }
}

static void dump_encounters(mapdata_t *m)
{
    const uint8_t *d = m->d;
    uint32_t p;
    int i, j, n, world = d[m->desc[D_HEADER]] != 0;

    section(m, D_ENCOUNTERS, world ? "encounterSet_t **[vehicle], by region" : "encounterSet_t *, by rectangle");
    p = m->desc[D_ENCOUNTERS];
    if (p && world) {
        dump_world_encounters(m);
    } else if (p) {
        n = count_sets(m, p, m->text);
        for (i = 0; i < n; i++, p += 4) {
            mark(m, p, 4, K_TABLE);
            put_encounters(m, rd32(d + p), i < m->nrects ? "rectangle" : "no rectangle", i);
        }
    }

    section(m, D_FLIGHTMASK, "u8, one per tile of the large view (26 x 22): 1 is drawn in flight");
    p = m->desc[D_FLIGHTMASK];
    if (p) {
        for (i = 0; i < 22; i++) {
            for (j = 0; j < 26; j++) out(m, "%c", d[p + i * 26 + j] ? '0' + d[p + i * 26 + j] % 10 : '.');
            out(m, "\n");
        }
        mark(m, p, 22 * 26, K_TABLE);
    }
}

/* Expands LZSS data as Sys_LzExpand does; returns its packed size (with the count), 0 when it does not fit.
   The first bytes go to head. */
static uint32_t lz_size(const uint8_t *p, uint32_t avail, uint32_t *count, uint8_t *head, int nhead)
{
    static uint8_t ring[0x1000];
    uint32_t in = 4, n = 0, size, flags = 0, r = 0xFEE;

    if (avail < 8) return 0;
    *count = size = rd32(p);
    if (size == 0 || size > 0x100000) return 0;
    memset(ring, 0, sizeof ring);
    while (n < size) {
        if (((flags >>= 1) & 0x100) == 0) {
            if (in >= avail) return 0;
            flags = p[in++] | 0xFF00;
        }
        if (flags & 1) {
            if (in >= avail) return 0;
            ring[r] = p[in++];
            if ((int)n < nhead) head[n] = ring[r];
            r = (r + 1) & 0xFFF;
            n++;
        } else {
            uint32_t from, len;
            if (in + 2 > avail) return 0;
            from = p[in] | (p[in + 1] & 0xF0) << 4;
            len = (p[in + 1] & 0x0F) + 3;
            in += 2;
            for (; len; len--) {
                uint8_t v = ring[from++ & 0xFFF];
                ring[r] = v;
                r = (r + 1) & 0xFFF;
                if ((int)n < nhead) head[n] = v;
                n++;
            }
        }
    }
    return in;
}

static void dump_sounds(mapdata_t *m)
{
    const uint8_t *d = m->d;
    uint32_t p, data;
    int i, n, vabs;

    section(m, D_SOUNDBANKS, "bits 0-1: the VABs in mapSoundData, bit 7: sequences as well");
    p = m->desc[D_SOUNDBANKS];
    if (!p && m->desc[D_UNK48] && !is_mark(m, m->desc[D_UNK48])) {
        p = m->desc[D_UNK48];
        out(m, "(through unk_48, which main does not read)\n");
    }
    if (p) {
        out(m, "0x%02X\n", d[p]);
        mark(m, p, 1, K_TABLE);
        mark(m, p + 1, 3, K_PAD);
    }
    if (m->desc[D_UNK48]) {
        out(m, "\n; unk_48: 0x%08X, %s\n", BASE + m->desc[D_UNK48],
            m->desc[D_UNK48] == m->desc[D_SOUNDBANKS] ? "the same as soundBanks"
            : is_mark(m, m->desc[D_UNK48]) ? "nothing there (a self-pointer word)" : "not soundBanks' value");
    }

    section(m, D_SOUNDS, "sndSfx_t, tones 0xFF ends");
    p = m->desc[D_SOUNDS];
    for (i = 0; p && p + 8 <= m->text; i++, p += 8) {
        if (d[p] == 0xFF) { mark(m, p, 4, K_TABLE); break; }
        out(m, "%3d  tones %d  prog %d  tone %d  note %d  fine %d  vol %d  frames %d  mask 0x%02X\n", i, d[p],
            (int8_t)d[p + 1], d[p + 2], d[p + 3], d[p + 4], d[p + 5], d[p + 6], d[p + 7]);
        mark(m, p, 8, K_TABLE);
    }

    section(m, D_SOUNDOFFS, "s32 offsets in mapSoundData, -1 ends");
    p = m->desc[D_SOUNDOFFS];
    data = m->desc[D_SOUNDDATA];
    /* the VABs' headers come first: as many as the offsets that lead to one */
    for (i = n = vabs = 0; p && p + 4 <= m->text; i++, p += 4) {
        uint32_t off = data + rd32(d + p), size = 0, count = 0;
        uint8_t head[4] = { 0 };

        mark(m, p, 4, K_TABLE);
        if (rd32(d + p) == 0xFFFFFFFF) break;
        if (rd32(d + p) >= m->text - data) { out(m, "%2d  0x%X: outside\n", i, rd32(d + p)); continue; }
        if (off + 0x20 <= m->text && !memcmp(d + off, "pBAV", 4)) {
            /* VabHdr, 128 programs of 16 bytes, ps * 16 tones of 32 bytes, 256 sizes */
            size = 0x20 + 128 * 16 + rd16(d + off + 0x12) * 16 * 32 + 512;
            vabs++;
            out(m, "%2d  0x%X: a VAB header, %d programs, %d tones, %d samples\n", i, rd32(d + p),
                rd16(d + off + 0x12), rd16(d + off + 0x14), rd16(d + off + 0x16));
        } else if ((size = lz_size(d + off, m->text - off, &count, head, 4)) != 0) {
            out(m, "%2d  0x%X: a packed sequence, %u bytes (%s)\n", i, rd32(d + p), count,
                !memcmp(head, "pQES", 4) ? "SEQ" : "not SEQ");
        } else {
            out(m, "%2d  0x%X: unknown\n", i, rd32(d + p));
        }
        if (off + size > m->text) size = m->text - off;
        mark(m, off, size, K_SOUND);
        mark(m, off + size, -(off + size) & 3, K_PAD);
        n++;
    }
    m->nvabs = vabs;
}

/* ---- the script part ---- */

/* A gap nothing leads to, p .. q: scripts and texts that no other script uses. They count only when they fill
   the gap exactly: texts, and runs of commands that each end in one after which a script stops, or in a command
   that is reached. fit[i] 1: a script or a text can start at i and the rest fits; 2: a script can go on at i. */
static void fit_gap(mapdata_t *m, dec_t *c, uint32_t p, uint32_t q)
{
    uint32_t n = q - p, i, *len = xcalloc(n * 2, sizeof *len);     /* [i * 2]: a command's size, [+ 1]: a text's */
    uint8_t *fit = xcalloc(n + 1, 1);
    int k, open;

    c->refs = 0;
    c->end = q;
    fit[n] = 1 | (q < m->send && m->item[q] == I_CMD ? 2 : 0);
    for (i = n; i-- > 0; ) {
        uint32_t next = decode(c, p + i), t = text_len(m, p + i, q);

        if (next && fit[next - p] & (ends_flow(m->d[p + i]) ? 1 : 2)) {
            fit[i] = 3;
            len[i * 2] = next - p - i;
        }
        if (t >= 2 && fit[i + t] & 1 && plausible_text(m->d + p + i, t)) {
            fit[i] |= 1;
            len[i * 2 + 1] = t;
        }
    }
    for (i = 0, open = 0; fit[0] & 1 && i < n; i = advance(m, p + i, p + i + m->isize[p + i]) - p) {
        if (len[i * 2]) {
            m->item[p + i] = I_DEAD_CMD;
            m->isize[p + i] = len[i * 2];
            decode(c, p + i);
            if (c->to) m->label[c->to] |= 1;
            if (c->timer) m->label[c->timer] |= 1;
            for (k = 0; k < c->naddrs; k++) m->label[c->addrs[k]] |= 1;
            open = !ends_flow(m->d[p + i]);
        } else {
            if (open) die("cdstg%03d: a text inside a script at 0x%08X", m->n, BASE + p + i);
            m->item[p + i] = I_DEAD_TEXT;
            m->isize[p + i] = len[i * 2 + 1];
        }
    }
    if (fit[0] & 1) mark(m, p, n, K_DEAD);
    c->end = m->text;
    free(len);
    free(fit);
}

/* Gives what is left of the script part a kind: texts and records something points at, then the gaps. */
static void classify(mapdata_t *m, dec_t *c)
{
    uint32_t p, q, r;

    for (p = m->sbeg; p < m->send; p++) {
        uint32_t n;
        if (!(m->label[p] & 6) || m->kind[p] != K_UNKNOWN) continue;
        for (q = p; q < m->send && m->kind[q] == K_UNKNOWN; q++) { }
        n = text_len(m, p, q);
        if (n && plausible_text(m->d + p, n)) {
            mark(m, p, n, K_TEXT);
            m->item[p] = I_TEXT;
            m->isize[p] = n;
            m->ntexts++;
        }
    }
    for (p = m->sbeg; p < m->send; p = advance(m, p, q)) {
        if (m->kind[p] != K_UNKNOWN) { q = p + 1; continue; }
        for (q = p + 1; q < m->send && m->kind[q] == K_UNKNOWN && !(m->label[q] & 6); q++) { }
        if (m->label[p] & 6) {      /* pointed at, and no text */
            mark(m, p, q - p, K_RECORD);
            m->item[p] = I_RECORD;
            m->isize[p] = q - p;
            continue;
        }
        if (q - p < 4 && q == m->send) {
            for (r = p; r < q && m->d[r] == 0; r++) { }
            if (r == q && (q & 3) == 0) { mark(m, p, q - p, K_PAD); continue; }
        }
        fit_gap(m, c, p, q);
    }
}

static void put_line(mapdata_t *m, uint32_t off, const char *text, const char *comment)
{
    sb_printf(&m->out, "  %05X  ", (BASE + off) & 0xFFFFF);
    sb_putn(&m->out, text, strlen(text));
    if (comment && *comment) {
        sb_printf(&m->out, "  ; ");
        sb_putn(&m->out, comment, strlen(comment));
    }
    sb_putn(&m->out, "\n", 1);
}

/* The label at p, and those inside the size bytes of the item there ("L_4F8F4 +3:"). */
static void put_labels(mapdata_t *m, uint32_t p, uint32_t size)
{
    uint32_t i;

    for (i = 0; i < size; i++) {
        if (!m->label[p + i]) continue;
        put_label(&m->out, p + i);
        if (i) sb_printf(&m->out, " +%u", i);
        sb_printf(&m->out, ":\n");
    }
}

static void put_offsets(mapdata_t *m, uint32_t p, uint32_t end, const char *name, const char *what)
{
    sbuf_t s = { 0 };
    int i;

    sb_printf(&m->out, "; %s: script offsets by %s\n", name, what);
    for (i = 0; p + 2 <= end; p += 2, i++) {
        char com[32];
        int v = rd16(m->d + p);

        put_labels(m, p, 2);
        sb_clear(&s);
        sb_printf(&s, ".offset ");
        if (v < 2) sb_printf(&s, "%d", v);
        else put_label(&s, to_off(v));
        sprintf(com, "%d", i);
        put_line(m, p, sb_str(&s), com);
    }
    free(s.p);
}

static void put_bytes(mapdata_t *m, uint32_t p, uint32_t n, const char *comment)
{
    while (n) {
        char t[8 + 16 * 3 + 8];
        uint32_t i, k = n < 16 ? n : 16;
        int len = sprintf(t, ".byte");

        for (i = 0; i < k; i++) len += sprintf(t + len, " %02X", m->d[p + i]);
        put_labels(m, p, k);
        put_line(m, p, t, comment);
        comment = NULL;
        p += k;
        n -= k;
    }
}

static void dump_scripts(mapdata_t *m, dec_t *c)
{
    uint32_t p, q;
    uint32_t kinds = m->desc[D_KINDSCRIPTS], rects = m->desc[D_RECTSCRIPTS], scripts = m->desc[D_SCRIPTS];
    sbuf_t s = { 0 };

    sb_printf(&m->out, "\n; ===== script data, 0x%08X .. 0x%08X =====\n", BASE + m->sbeg, BASE + m->send);
    for (p = DESC; p < m->text; p++) {
        if (m->label[p] && !(m->label[p] & ~3) && (p < m->sbeg || p >= m->send)) {
            put_label(&m->out, p);
            sb_printf(&m->out, " = 0x%08X\n", BASE + p);
        }
    }
    c->refs = 0;
    for (p = m->sbeg; p < m->send; p = advance(m, p, q)) {
        if (p == kinds && m->nkinds) { q = kinds + m->nkinds * 2; put_offsets(m, p, q, "kindScripts", "actor kind"); continue; }
        if (p == rects && m->nrectscripts) {
            q = rects + m->nrectscripts * 2;
            put_offsets(m, p, q, "rectScripts", "rectangle");
            if (m->nrectscripts != m->nrects) sb_printf(&m->out, "; but there are %d rectangles\n", m->nrects);
            continue;
        }
        if (p == scripts && m->nscripts) {     /* an empty table must not hold p in place */
            q = scripts + m->nscripts * 2;
            put_offsets(m, p, q, "scripts", "number: 0 the map is loaded, 1 an item, 2 the Guitar");
            continue;
        }
        switch (m->item[p]) {
        case I_CMD:
        case I_DEAD_CMD:
            q = p + m->isize[p];
            put_labels(m, p, q - p);
            decode(c, p);
            if (m->item[p] == I_DEAD_CMD && (p == m->sbeg || m->kind[p - 1] != K_DEAD)) {
                if (c->note->n) sb_printf(c->note, "; ");
                sb_printf(c->note, "not reached");
            }
            put_line(m, p, sb_str(c->s), sb_str(c->note));
            if (ends_flow(m->d[p])) sb_printf(&m->out, "\n");
            break;
        case I_TEXT:
        case I_DEAD_TEXT:
            q = p + m->isize[p];
            put_labels(m, p, q - p);
            sb_clear(&s);
            sb_printf(&s, ".text ");
            put_text(m->d + p, q - p, &s);
            put_line(m, p, sb_str(&s), m->item[p] == I_TEXT ? "" : "not reached");
            break;
        default:
            for (q = p + 1; q < m->send && !m->item[q] && m->kind[q] == m->kind[p]
                 && !(m->kind[p] == K_RECORD && m->label[q]); q++) { }
            if (m->kind[p] == K_PAD) {
                put_line(m, p, ".align", "");
                q = m->send;
            } else if (m->kind[p] == K_MARK) {
                put_line(m, p, ".self", "a self-pointer word");
                q = p + 4;
            } else {
                put_bytes(m, p, q - p, m->kind[p] == K_RECORD
                          ? m->label[p] & 4 ? "a record the program reads" : "a record a script points at" : "unknown");
            }
            break;
        }
    }
    sb_printf(&m->out, "; ===== end of script data =====\n");
    free(s.p);
}

/* ---- the round trip: the listing back to bytes ---- */

typedef struct {
    uint8_t *out;
    uint32_t pos, cap;      /* pos counts from the program's start, as the label values do */
    uint32_t *lab;          /* by label number - 0x4F000: its offset, 0 for none */
    uint32_t *fix;          /* pairs: where, which label */
    int nfix, capfix;
    const char *p;          /* the line */
    const syms_t *syms;
    int err;
} asm_t;

#define NLABELS 0x11000

static void a_byte(asm_t *a, int v)
{
    if (a->pos >= a->cap) { a->err = 1; return; }
    a->out[a->pos++] = v;
}
static void a_u16(asm_t *a, int v) { a_byte(a, v & 255); a_byte(a, v >> 8 & 255); }

static void a_ws(asm_t *a) { while (*a->p == ' ') a->p++; }

static int a_take(asm_t *a, const char *t)
{
    size_t n = strlen(t);

    a_ws(a);
    if (strncmp(a->p, t, n)) return 0;
    if (isalnum((unsigned char)t[n - 1]) && (isalnum((unsigned char)a->p[n]) || a->p[n] == '_')) return 0;
    a->p += n;
    return 1;
}

static void a_need(asm_t *a, const char *t) { if (!a_take(a, t)) a->err = 1; }

static long a_num(asm_t *a)
{
    char *e;
    long v;

    a_ws(a);
    v = strtol(a->p, &e, 0);
    if (e == a->p) a->err = 1;
    a->p = e;
    return v;
}

static int a_label(asm_t *a)
{
    char *e;
    long v;

    a_ws(a);
    if (strncmp(a->p, "L_", 2)) { a->err = 1; return 0; }
    v = strtol(a->p + 2, &e, 16);
    a->p = e;
    v -= BASE & 0xFFFFF;
    if (v < 0 || v >= NLABELS) { a->err = 1; return 0; }
    return v;
}

static void a_ref(asm_t *a)
{
    int l = a_label(a);

    if (a->nfix + 2 > a->capfix) a->fix = xrealloc(a->fix, (a->capfix = a->capfix * 2 + 64) * sizeof *a->fix);
    a->fix[a->nfix++] = a->pos;
    a->fix[a->nfix++] = l;
    a_u16(a, 0);
}

static int a_word(asm_t *a, const word_t *w)
{
    for (; w && w->word; w++) {
        if (a_take(a, w->word)) return w->v;
    }
    return a_num(a);
}

static int expr_op(const char *fn)
{
    int i;

    for (i = 0; i < nexprs; i++) {
        if (exprs[i] && !strcmp(exprs[i]->fn, fn)) return i;
    }
    die("no operator %s", fn);
    return 0;
}

static void a_expr(asm_t *a, int set)
{
    uint32_t at = a->pos;
    int i, best = -1;

    a_ws(a);
    if (a_take(a, "(")) {
        a_byte(a, 0);
        a_expr(a, 0);
        a_ws(a);
        for (i = 0; i < nexprs; i++) {      /* the longest operator that fits: "<=" before "<" */
            if (exprs[i] && exprs[i]->kind == 2 && !strncmp(a->p, exprs[i]->text, strlen(exprs[i]->text))
                && (best < 0 || strlen(exprs[i]->text) > strlen(exprs[best]->text))) best = i;
        }
        if (best < 0) { a->err = 1; return; }
        a->p += strlen(exprs[best]->text);
        a->out[at] = best;
        a_expr(a, 0);
        a_need(a, ")");
        return;
    }
    if (isdigit((unsigned char)*a->p) || *a->p == '-') {
        a_byte(a, expr_op("Const"));
        a_u16(a, a_num(a));
        return;
    }
    if (*a->p == '!') {
        a->p++;
        a_byte(a, expr_op("Not"));
        a_expr(a, 0);
        return;
    }
    for (i = 0; i < nexprs; i++) {
        const exprdef_t *e = exprs[i];

        if (!e || e->kind == 2 || e->kind == 1 || e->kind == 'c' || !a_take(a, e->text)) continue;
        a_byte(a, i);
        switch (e->kind) {
        case 'a':
            a_need(a, "(");
            a_ref(a);
            a_need(a, ")");
            break;
        case 's':
            if (set) { a_need(a, "="); a_expr(a, 0); }
            break;
        case 'i':
        case 'p':
        case 'h':
            if (set && e->kind != 'i' && *a->p == '.') {
                int add = a_take(a, ".add");
                if (!add) a_need(a, ".remove");
                a_byte(a, expr_op("Const"));
                a_u16(a, add ? -1 : -2);
                a_need(a, "(");
                a_expr(a, 0);
                a_need(a, ")");
                break;
            }
            a_need(a, "[");
            a_expr(a, 0);
            a_need(a, "]");
            if (set && e->kind == 'i') { a_need(a, "="); a_expr(a, 0); }
            break;
        }
        return;
    }
    a->err = 1;
}

static int hexval(int c) { return isdigit(c) ? c - '0' : toupper(c) - 'A' + 10; }

static void a_text(asm_t *a)
{
    int j, i;

    a_need(a, "\"");
    while (!a->err && *a->p != '"') {
        if (*a->p == 0) { a->err = 1; return; }
        if (a->p[0] == '\\' && a->p[1] == 'x') {
            a_byte(a, hexval(a->p[2]) << 4 | hexval(a->p[3]));
            a->p += 4;
        } else if (*a->p == '\\') {
            a_byte(a, a->p[1]);
            a->p += 2;
        } else if (*a->p == '{') {
            char name[16], num[16];
            int n = strcspn(a->p + 1, " }"), v = 0;

            if (n >= 16) { a->err = 1; return; }
            memcpy(name, a->p + 1, n);
            name[n] = 0;
            a->p += 1 + n;
            for (i = 0; i < 0x20 && (!textcodes[i].name || strcmp(textcodes[i].name, name)); i++) { }
            if (i == 0x20) { a->err = 1; return; }
            a_byte(a, i);
            if (textcodes[i].digits) {
                v = a_num(a);
                sprintf(num, "%0*d", textcodes[i].digits, v % 1000);
                for (j = 0; num[j]; j++) a_byte(a, num[j]);
            }
            a_need(a, "}");
        } else {
            a_byte(a, *a->p++);
        }
    }
    a->p++;
    if (a->p[0] == '\\' && a->p[1] == 'x') {
        a_byte(a, hexval(a->p[2]) << 4 | hexval(a->p[3]));
        a->p += 4;
    } else {
        a_byte(a, 0);
    }
}

static int a_dir(asm_t *a)
{
    static const int order[8] = { 1, 7, 3, 5, 0, 2, 4, 6 };     /* "NE" before "N" */
    int i;

    for (i = 0; i < 8; i++) {
        if (a_take(a, dirs[order[i]])) return order[i];
    }
    if (*a->p == '-') { a->p++; return 8; }
    return a_num(a);
}

static void a_moves(asm_t *a, int leader)
{
    a_need(a, "[");
    while (!a->err) {
        int lo, hi, i, anim[3], isanim = 0;

        if (a_take(a, "again")) { a_byte(a, 0xFE); break; }
        if (a_take(a, "end")) { a_byte(a, 0xFF); break; }
        if (leader && a_take(a, "solid")) { a_byte(a, 0xFD); continue; }
        if (leader && a_take(a, "mode:")) { a_byte(a, 0xF0); a_byte(a, a_num(a)); continue; }
        lo = a_dir(a);
        hi = leader ? 0 : 8;
        if (*a->p == '/') {
            a->p++;
            if (a_take(a, "anim(")) {
                for (i = 0; i < 3; i++) {
                    if (i) a_need(a, ",");
                    anim[i] = a_num(a);
                }
                a_need(a, ")");
                hi = 15;
                isanim = 1;
            } else if (leader && isalpha((unsigned char)*a->p)) hi = a_dir(a) | 8;
            else hi = a_dir(a);
        }
        a_need(a, ":");
        a_byte(a, lo | hi << 4);
        a_byte(a, a_num(a));
        for (i = 0; isanim && i < 3; i++) a_byte(a, anim[i]);
    }
    a_need(a, "]");
}

static void a_operand(asm_t *a, const cmddef_t *def, char f, const int *v, int *val)
{
    int i;

    *val = 0;
    switch (f) {
    case 'b': case 'B': a_byte(a, *val = a_num(a)); break;
    case 'w': case 'x': a_u16(a, *val = a_num(a)); break;
    case 't': *val = a_num(a); a_u16(a, *val); a_byte(a, *val >> 16); break;
    case 'k': case 'u': a_byte(a, *val = a_word(a, def->words)); break;
    case 'K': a_u16(a, *val = a_word(a, def->words)); break;
    case 'a':
        if (a_take(a, "leader")) *val = 0;
        else if (a_take(a, "self")) *val = -1;
        else {
            a_need(a, "actor");
            a_need(a, "(");
            if (a_take(a, "var")) { a_need(a, "["); *val = a_num(a); a_need(a, "]"); }
            else *val = a_num(a);
            a_need(a, ")");
        }
        a_u16(a, *val);
        break;
    case 'o':
        if (a_take(a, "rect")) a_u16(a, 0xFFFE);
        else a_ref(a);
        break;
    case 'O':
        a_ws(a);
        if (*a->p == '0') a_u16(a, a_num(a));
        else a_ref(a);
        break;
    case 'e': a_expr(a, 0); break;
    case 'l': a_expr(a, 1); break;
    case 'c': {
        char name[128];
        uint32_t x;
        a_ws(a);
        if (*a->p == '0') {
            char *e;
            x = strtoul(a->p, &e, 0);
            a->p = e;
        } else {
            for (i = 0; i < 127 && (isalnum((unsigned char)*a->p) || *a->p == '_'); i++) name[i] = *a->p++;
            name[i] = 0;
            x = (uint32_t)(uintptr_t)map_get(&a->syms->byname, name);
            if (!x) a->err = 1;
        }
        a_u16(a, x & 0xFFFF);
        a_u16(a, x >> 16);
        break;
    }
    case 's': a_text(a); break;
    case 'm': a_moves(a, v[0] == 0); break;
    case 'i':
        a_need(a, "[");
        while (!a->err && !a_take(a, "]")) a_byte(a, a_num(a));
        a_byte(a, 0xFF);
        break;
    case 'p':
        a_need(a, "[");
        while (!a->err && !a_take(a, "]")) { a_u16(a, a_num(a)); a_need(a, "<-"); a_u16(a, a_num(a)); }
        a_u16(a, 0xFFFF);
        break;
    case 'r':
        a_need(a, "[");
        while (!a->err && !a_take(a, "]")) {
            a_u16(a, a_num(a));
            for (i = 0; i < 8; i++) { a_need(a, i == 4 ? "+" : i ? "," : ":"); a_u16(a, a_num(a)); }
        }
        a_u16(a, 0xFFFF);
        break;
    }
}

/* One line of the script part. */
static void a_line(asm_t *a)
{
    char name[40];
    const cmddef_t *def;
    const char *f;
    int i, op, n = 0, tail, v[16] = { 0 };

    if (a->p[0] == 'L') {       /* L_x:   L_x +3:   L_x = 0x80... */
        int l = a_label(a);
        uint32_t at = a->pos;
        a_ws(a);
        if (*a->p == '=') { a->p++; at = strtoul(a->p, NULL, 0) - BASE; }
        else if (*a->p == '+') { a->p++; at += a_num(a); }
        a->lab[l] = at;
        return;
    }
    a_ws(a);
    strtol(a->p, (char **)&a->p, 16);       /* the address column, for the reader only */
    a_ws(a);
    if (a_take(a, ".offset")) {
        a_ws(a);
        if (*a->p == 'L') a_ref(a);
        else a_u16(a, a_num(a));
    } else if (a_take(a, ".text")) {
        a_text(a);
    } else if (a_take(a, ".align")) {
        while (!a->err && (a->pos & 3)) a_byte(a, 0);
    } else if (a_take(a, ".self")) {
        uint32_t v = BASE + a->pos;
        a_u16(a, v & 0xFFFF);
        a_u16(a, v >> 16);
    } else if (a_take(a, ".byte")) {
        for (a_ws(a); isxdigit((unsigned char)*a->p); a_ws(a)) {
            a_byte(a, hexval(a->p[0]) << 4 | hexval(a->p[1]));
            a->p += 2;
        }
    } else {
        for (i = 0; i < 39 && (isalnum((unsigned char)*a->p) || *a->p == '_'); i++) name[i] = *a->p++;
        name[i] = 0;
        for (op = 0; op < ncmds && strcmp(name, op_name(op)); op++) { }
        if (op == ncmds) { a->err = 1; return; }
        def = cmds[op];
        a_byte(a, op);
        for (tail = 0; tail < 2 && !is_wait_stage(op); tail++) {
            for (f = tail ? cmd_tail(def->fn, v) : def->fmt; *f && !a->err; f++, n++) {
                if (n) a_need(a, !strcmp(def->fn, "If") ? "else" : !strcmp(def->fn, "While") ? "until" : ",");
                a_operand(a, def, *f, v, &v[n < 15 ? n : 15]);
            }
        }
    }
    a_ws(a);
    if (*a->p && *a->p != ';') a->err = 1;
}

/* Assembles the script part of the listing and compares it; 1 when every byte is the same. */
static int round_trip(mapdata_t *m)
{
    asm_t a = { 0 };
    const char *p = strstr(sb_str(&m->out), "; ===== script data"), *e;
    char *line;
    int i, ok;

    a.cap = m->text + 0x100;
    a.out = xcalloc(a.cap, 1);
    a.lab = xcalloc(NLABELS, sizeof *a.lab);
    a.pos = m->sbeg;
    a.syms = &m->syms;
    for (; p && *p; p = *e ? e + 1 : e) {
        e = p + strcspn(p, "\n");
        if (!strncmp(p, "; ===== end of script data", 26)) break;
        if (*p == ';' || *p == '\n') continue;
        line = xstrndup(p, e - p);
        a.p = line;
        a_line(&a);
        if (a.err) {
            fprintf(stderr, "mapdump: cdstg%03d: cannot assemble: %.100s\n", m->n, line);
            free(line);
            break;
        }
        free(line);
    }
    for (i = 0; i < a.nfix && !a.err; i += 2) {
        uint32_t to = a.lab[a.fix[i + 1]];
        if (!to) {
            fprintf(stderr, "mapdump: cdstg%03d: no label L_%05X\n", m->n, (BASE + a.fix[i + 1]) & 0xFFFFF);
            a.err = 1;
        }
        to = (BASE + to) & 0xFFFF;
        a.out[a.fix[i]] = to;
        a.out[a.fix[i] + 1] = to >> 8;
    }
    ok = !a.err && a.pos == m->send && !memcmp(a.out + m->sbeg, m->d + m->sbeg, m->send - m->sbeg);
    if (!ok && !a.err) {
        for (i = m->sbeg; i < (int)m->send && a.out[i] == m->d[i]; i++) { }
        fprintf(stderr, "mapdump: cdstg%03d: the assembled scripts differ at 0x%08X\n", m->n, BASE + i);
    }
    free(a.out);
    free(a.lab);
    free(a.fix);
    return ok;
}

/* ---- the block after the program ---- */

/* The resource table at 0x15000 (Sys_GetResource): pointers, the first one ending the table's place. No
   count is stored; the entries in use are the six fixed ones, the images and the animations. */
static void dump_resources(mapdata_t *m, const uint8_t *arc, size_t len)
{
    static const char *const fixed[6] = {
        "200: the images' colour tables", "201: the map's cells, packed (Fld_ReloadMap)",
        "202: the tiles (fldTile_t)", "203: the tiles' attributes", "204", "205"
    };
    const uint8_t *r = arc + m->n * (size_t)ENTRY_SIZE + RES_OFF;
    const uint8_t *images = m->d + m->desc[D_IMAGES];
    int i, j, n;

    if (!arc || (m->n + 1) * (size_t)ENTRY_SIZE > len) return;
    n = 6 + m->nimages + (m->nanims > 0 ? m->nanims : 0);
    for (i = 0; i < 4; i++) {
        if (images[i] && 6 + m->nimages + images[i] + 1 > n) n = 6 + m->nimages + images[i] + 1;
    }
    out(m, "\n; ===== resources, block 0x%05X of the entry (0x%08X): not decoded here =====\n", RES_OFF, BASE + RES_OFF);
    for (i = 0; i < n && i < 64; i++) {
        uint32_t a = rd32(r + i * 4), b = 0, count = 0;

        if (a < BASE + RES_OFF || a >= BASE + SOUND_OFF) { out(m, "%2d  bad pointer 0x%08X\n", i, a); continue; }
        for (j = 0; j < n; j++) {
            uint32_t x = rd32(r + j * 4);
            if (x > a && (!b || x < b)) b = x;
        }
        out(m, "%2d  0x%08X", i, a);
        if (b) out(m, "  %u bytes", b - a);
        if (i < 6) out(m, "  %s", fixed[i]);
        else if (i < 6 + m->nimages) out(m, "  %d: image, packed", 200 + i);
        else {
            out(m, "  %d: animation %d", 400 + i - 6 - m->nimages, i - 6 - m->nimages);
            for (j = 0; j < 4; j++) {
                if (images[j] && images[j] == i - 6 - m->nimages) out(m, " (colour animation %d)", j);
            }
        }
        if (i == 1) {
            uint8_t head[4];
            uint32_t at = a - BASE - RES_OFF;
            if (lz_size(r + at, SOUND_OFF - RES_OFF - at, &count, head, 4))
                out(m, ": %d x %d", rd16(head), rd16(head + 2));
        } else if (i == 2) {
            out(m, ": %d tiles", rd16(r + a - BASE - RES_OFF));
        }
        out(m, "\n");
    }
}

/* ---- a map ---- */

static uint32_t text_start(int n)
{
    char *path = xasprintf("config/cdstg%03d.yaml", n), *t = (char *)read_file(path, NULL), *line, *save = NULL;
    uint32_t v = 0;

    if (!t) die("cannot read %s", path);
    for (line = strtok_r(t, "\n", &save); line && !v; line = strtok_r(NULL, "\n", &save)) {
        unsigned x;
        char type[16];
        if (sscanf(line, " - [0x%x, %15[a-z]", &x, type) == 2 && !strcmp(type, "c")) v = x;
        if (sscanf(line, " - { start: 0x%x, type: %15[a-z]", &x, type) == 2 && !strcmp(type, "c")) v = x;
    }
    if (!v) die("%s: no code subsegment", path);
    free(t);
    free(path);
    return v;
}

static int load_map(mapdata_t *m, int n)
{
    char *path = xasprintf("build/blobs/CDSTG_%03d.BIN", n);
    size_t len;
    int i;

    memset(m, 0, sizeof *m);
    m->n = n;
    m->d = read_file(path, &len);
    free(path);
    if (!m->d) return 0;
    m->len = len;
    m->text = text_start(n);
    path = xasprintf("config/symbols.cdstg%03d.txt", n);
    read_syms(path, &m->syms);
    free(path);
    for (i = 0; i < 18; i++) {
        uint32_t a = rd32(m->d + DESC + i * 4);
        m->desc[i] = a ? to_file(m, a) : 0;
        if (i == D_PROGRECS) { m->progrecs = a; m->desc[i] = 0; }     /* the program's own .data or .bss */
        else if (a && !m->desc[i]) die("cdstg%03d: descriptor word %d is 0x%08X", n, i, a);
    }
    m->kind = xcalloc(m->len + 16, 1);
    m->item = xcalloc(m->len + 16, 1);
    m->label = xcalloc(m->len + 16, 1);
    m->isize = xcalloc(m->len + 16, sizeof *m->isize);
    return 1;
}

/* The script offsets from p up to end, or up to the first script behind p that they or the tables before them
   lead to; returns how many. */
static int add_starts(mapdata_t *m, stack_t_ *todo, uint32_t p, uint32_t end)
{
    int i, n = 0;

    for (i = 0; i < todo->n; i++) {
        if (todo->v[i] >= p && todo->v[i] < end) end = todo->v[i];
    }
    if (is_mark(m, end - 4) && end - 4 >= p) end -= 4;
    for (; p + 2 <= end; p += 2, n++) {
        int v = rd16(m->d + p);

        mark(m, p, 2, K_TABLE);
        if (v < 2) continue;
        push(todo, to_off(v));
        if (to_off(v) >= p && to_off(v) < end) end = to_off(v);
    }
    return n;
}

static void dump_map(mapdata_t *m, const uint8_t *arc, size_t arclen)
{
    const char *place = table_str("placeNames", m->n, NMAPS, 0);
    stack_t_ todo = { 0 };
    sbuf_t s = { 0 }, nt = { 0 };
    dec_t c = { 0 };
    uint32_t p, end;
    int i;

    out(m, "; map %d%s%s: the map data of BIN\\CDSTG.BIN entry %d (make maps; format: reports/mapdata.md)\n",
        m->n, place ? ", " : "", place ? place : "", m->n);
    out(m, "; Game content: do not commit.\n");
    out(m, "\n; ===== descriptor, at 0x%08X =====\n", BASE + DESC);
    mark(m, DESC, 18 * 4, K_DESC);
    for (i = 0; i < 18; i++) {
        if (m->desc[i]) out(m, "%-16s 0x%08X%s\n", desc_names[i], BASE + m->desc[i],
                            is_mark(m, m->desc[i]) ? "  (empty)" : "");
        else if (i == D_PROGRECS && m->progrecs) out(m, "%-16s 0x%08X  (the program's)\n", desc_names[i], m->progrecs);
        else out(m, "%-16s none\n", desc_names[i]);
    }
    for (p = DESC + 18 * 4; p + 4 <= m->text; p += 4) {
        if (is_mark(m, p)) mark(m, p, 4, K_MARK);
    }
    for (i = 0; i < 18; i++) {      /* an empty table is a self-pointer word: no entries */
        if (m->desc[i] && i != D_UNK48 && is_mark(m, m->desc[i])) m->desc[i] = 0;
    }
    dump_header(m);
    dump_places(m);
    dump_images(m);
    dump_actors(m);
    dump_encounters(m);
    dump_sounds(m);

    /* the script part: from kindScripts to the first sound table */
    m->sbeg = m->desc[D_KINDSCRIPTS];
    m->send = m->text;
    for (i = 0; i < 18; i++) {
        if (i != D_KINDSCRIPTS && i != D_RECTSCRIPTS && i != D_SCRIPTS && m->desc[i] > m->sbeg && m->desc[i] < m->send)
            m->send = m->desc[i];
    }
    while (m->send > m->sbeg && is_mark(m, m->send - 4)) m->send -= 4;
    c.m = m;
    c.end = m->text;
    c.s = &s;
    c.note = &nt;
    c.refs = 1;
    /* the tables of starts, one behind the other; none has a count, and the last ends where the first script
       begins. rectScripts should have one entry per rectangle: in a few maps it does not. */
    m->nkinds = add_starts(m, &todo, m->sbeg, m->desc[D_RECTSCRIPTS]);
    m->nrectscripts = add_starts(m, &todo, m->desc[D_RECTSCRIPTS],
                                 m->desc[D_SCRIPTS] ? m->desc[D_SCRIPTS] : m->send);
    if (m->desc[D_SCRIPTS]) m->nscripts = add_starts(m, &todo, m->desc[D_SCRIPTS], m->send);
    program_refs(m);
    follow(m, &todo, &c);
    classify(m, &c);
    dump_scripts(m, &c);
    dump_resources(m, arc, arclen);
    /* after the last table: the constants of the program's own code (reports/overlays.md, section 6) */
    for (p = end = DESC; p < m->text; p++) {
        if (m->kind[p] != K_UNKNOWN) end = p + 1;
    }
    mark(m, end, m->text - end, K_CONST);
    for (p = DESC; p < m->text; p++) {      /* zeros up to the next word */
        if (m->kind[p] != K_UNKNOWN || (p & 3) == 0 || m->kind[p - 1] == K_UNKNOWN) continue;
        for (end = p; (end & 3) && m->kind[end] == K_UNKNOWN && m->d[end] == 0; end++) { }
        if ((end & 3) == 0) mark(m, p, end - p, K_PAD);
    }
    out(m, "\n; ===== coverage =====\n");
    for (i = 0; i < K_COUNT; i++) {
        uint32_t k = 0;
        for (p = DESC; p < m->text; p++) k += m->kind[p] == i;
        m->bytes[i] = k;
        if (k) out(m, "%-20s %6u bytes\n", kind_names[i], k);
    }
    for (p = DESC; p < m->text; p = advance(m, p, end)) {
        int k = m->kind[p];
        for (end = p + 1; end < m->text && m->kind[end] == k; end++) { }
        if (k == K_UNKNOWN || k == K_DEAD || k == K_CONST) {
            out(m, "0x%08X .. 0x%08X  %5u  %s\n", BASE + p, BASE + end, end - p, kind_names[k]);
        }
    }
    free(s.p);
    free(nt.p);
    free(todo.v);
}

int main(int argc, char **argv)
{
    const char *dir = "build/maps", *pats[32];
    int npat = 0, check = 0, i, j, nmaps = 0, same = 0, want[NMAPS] = { 0 }, any = 0;
    long total[K_COUNT] = { 0 }, all = 0, cmdn[64] = { 0 }, exprn[64] = { 0 }, texts = 0, bad = 0;
    size_t arclen = 0;
    uint8_t *arc;
    sbuf_t sum = { 0 };

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-c")) check = 1;
        else if (!strcmp(argv[i], "-o") && i + 1 < argc) dir = argv[++i];
        else if (!strcmp(argv[i], "-m") && i + 1 < argc && npat < 32) pats[npat++] = argv[++i];
        else {
            const char *s = !strncmp(argv[i], "cdstg", 5) ? argv[i] + 5 : argv[i];
            char *e;
            long n = strtol(s, &e, 10);
            if (*e || e == s || n < 0 || n >= NMAPS) die("no map %s (cdstg000 .. cdstg127)", argv[i]);
            want[n] = any = 1;
        }
    }
    read_syms("config/symbols.main.txt", &mainsyms);
    exe = read_file("extracted/WILDARMS.EXE", &exe_len);
    if (!exe) die("extracted/WILDARMS.EXE is missing (tools/extract)");
    load_tables();
    arc = read_file("extracted/CDSTG.BIN", &arclen);
    if (!check) mkdir(dir, 0777);
    sb_printf(&sum, "map  bytes  known    %%  not reached  unknown  round trip\n");
    for (i = 0; i < NMAPS; i++) {
        mapdata_t m;
        char *mod = xasprintf("cdstg%03d", i), *path;
        int sel = !any && !npat, ok;
        uint32_t size, open;

        for (j = 0; j < npat; j++) sel |= fnmatch(pats[j], mod, 0) == 0;
        free(mod);
        if (!(sel || want[i])) continue;
        if (!load_map(&m, i)) {
            if (want[i]) die("map %d has no program", i);
            continue;
        }
        dump_map(&m, arc, arclen);
        ok = round_trip(&m);
        nmaps++;
        same += ok;
        size = m.text - DESC;
        open = m.bytes[K_UNKNOWN] + m.bytes[K_DEAD];
        sb_printf(&sum, "%03d %6u %6u %5.1f %8u %8u  %s\n", i, size, size - open, 100.0 * (size - open) / size,
                  m.bytes[K_DEAD], m.bytes[K_UNKNOWN], ok ? "same" : "DIFFERS");
        for (j = 0; j < K_COUNT; j++) total[j] += m.bytes[j];
        for (j = 0; j < 64; j++) { cmdn[j] += m.ncmd[j]; exprn[j] += m.nexpr[j]; }
        all += size;
        texts += m.ntexts;
        bad += m.nbad;
        if (!check) {
            FILE *f;
            path = xasprintf("%s/map%03d.txt", dir, i);
            f = fopen(path, "w");
            if (!f) die("cannot write %s", path);
            fwrite(sb_str(&m.out), 1, m.out.n, f);
            fclose(f);
            free(path);
        }
        free(m.d);
        free(m.kind);
        free(m.item);
        free(m.label);
        free(m.isize);
        free(m.out.p);
    }
    sb_printf(&sum, "\ncoverage over %d maps (the program's data, 0x40 to its code)\n", nmaps);
    for (j = 0; j < K_COUNT; j++) sb_printf(&sum, "  %-20s %8ld bytes  %5.2f%%\n", kind_names[j], total[j], 100.0 * total[j] / (all ? all : 1));
    sb_printf(&sum, "  %-20s %8ld bytes\n", "all", all);
    sb_printf(&sum, "\ncommands (reached), by opcode\n");
    for (j = 0; j < ncmds; j++) sb_printf(&sum, "  %02X %-18s %6ld\n", j, op_name(j), cmdn[j]);
    sb_printf(&sum, "\noperators, by byte\n");
    for (j = 0; j < nexprs; j++) if (exprs[j]) sb_printf(&sum, "  %02X %-18s %6ld\n", j, exprs[j]->fn, exprn[j]);
    sb_printf(&sum, "\ntexts %ld, script offsets that lead to no command %ld\n", texts, bad);
    sb_printf(&sum, "round trip: %d of %d maps assemble to the same bytes\n", same, nmaps);
    if (!check && !any && !npat) {
        char *path = xasprintf("%s/summary.txt", dir);
        FILE *f = fopen(path, "w");
        if (!f) die("cannot write %s", path);
        fwrite(sb_str(&sum), 1, sum.n, f);
        fclose(f);
        free(path);
    }
    if (!check) printf("%d maps -> %s/\n", nmaps, dir);
    printf("%s", check ? sb_str(&sum) : strstr(sb_str(&sum), "\ncoverage") + 1);
    return same != nmaps;
}
