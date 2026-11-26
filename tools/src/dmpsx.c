/* dmpsx.c -- Sony's DMPSX step: turn the GTE placeholders of inline_c.h into real COP2 instructions.

   usage: dmpsx [-v] object.o...
   Rewrites each ELF32 little-endian MIPS relocatable in place (the Makefile runs it on every object built
   from C, right after as). -v lists every conversion. Exit status 2 on a malformed object or an undefined
   placeholder, in which case the object is left unchanged.

   The PsyQ headers inline_c.h / inline_o.h / inline_s.h do not emit GTE commands. A type 2 macro such as
   gte_rtps() emits "nop; nop; .word 0x0000007f", and the SN toolchain ran DMPSX.EXE over the object
   (ccpsx -c x.c; dmpsx x.obj) to swap each placeholder for the real command. This tool does the same, by the
   rules DMPSX.EXE 3.01 (psyq/bin/DMPSX.EXE in PSYQ_SDK.zip) follows, read from its code:

   - only the section named .text is scanned, one aligned word at a time;
   - a placeholder is a word with (w & 0xFC00003F) == 0x0000003F: opcode SPECIAL with function 0x3F. That
     encoding is no R3000 instruction (it is MIPS III dsra32, which as -march=r3000 rejects), so a word that
     already is a real instruction never qualifies;
   - its index is (w >> 6) & 0xFFF. Indexes 1..0x52 have a command in the table below; any other is the
     DMPSX error "Undefined macro";
   - bits 18..25 carry the arguments of gte_mvmva(sf,mx,v,cv,lm) (and of nSQR/nOP/nGPF/nGPL(sf) in
     inline_s.h): sf<<25, mx<<23, v<<21, cv<<19, lm<<18. DMPSX moves them, for every placeholder, to the
     command's own fields: sf<<19, mx<<17, v<<15, cv<<13, lm<<10, OR'ed into the table entry;
   - the two words before a placeholder must not be GTE instructions (opcode COP2, LWC2 or SWC2; the
     previous word counts as already converted). If one is, DMPSX warns "Too few DELAY SLOTS before the
     macro" and leaves the placeholder as it is; so does this tool. It does not demand nops: the _b macros
     ("Type 2 functions without nop") convert after any other instruction.

   One safeguard DMPSX does not have: a word with a relocation is data, not a placeholder, and is skipped.

   The table is the one DMPSX.EXE builds at startup (index, placeholder, command), checked three ways: every
   placeholder inline_c.h emits is in it under its macro name; the 11 conversions DMPSX made in the SDK sample
   (addons/graphics/DMPSX: TUTO0.BAK before, TUTO0.OBJ after) come out the same; and every GTE command in
   WILDARMS.EXE's libgte and game code that has a placeholder encodes as in the table. */
#include "common.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t ph;            /* placeholder word, arguments zero */
    uint32_t op;            /* COP2 command DMPSX writes */
    const char *name;       /* inline_c.h macro without gte_; "-" if no header names it */
} gtecmd_t;

/* Indexed by placeholder >> 6, from 1. MVMVA fields: sf, mx (0 rt, 1 ll, 2 lc), v (0..2 v0-v2, 3 ir),
   cv (0 tr, 1 bk, 2 fc, 3 none), lm. */
static const gtecmd_t cmds[] = {
    { 0x0000007F, 0x4A180001, "rtps" },
    { 0x000000BF, 0x4A280030, "rtpt" },
    { 0x000000FF, 0x4A480012, "rt" },        /* mvmva 1,rt,v0,tr,0: the same command as rtv0tr */
    { 0x0000013F, 0x4A486012, "rtv0" },      /* mvmva 1,rt,v0,none,0 */
    { 0x0000017F, 0x4A48E012, "rtv1" },
    { 0x000001BF, 0x4A496012, "rtv2" },
    { 0x000001FF, 0x4A49E012, "rtir" },
    { 0x0000023F, 0x4A41E012, "rtir_sf0" },  /* mvmva 0,rt,ir,none,0 */
    { 0x0000027F, 0x4A480012, "rtv0tr" },    /* mvmva 1,rt,v0,tr,0 */
    { 0x000002BF, 0x4A488012, "rtv1tr" },
    { 0x000002FF, 0x4A490012, "rtv2tr" },
    { 0x0000033F, 0x4A498012, "rtirtr" },
    { 0x0000037F, 0x4A482012, "rtv0bk" },    /* mvmva 1,rt,v0,bk,0 */
    { 0x000003BF, 0x4A48A012, "rtv1bk" },
    { 0x000003FF, 0x4A492012, "rtv2bk" },
    { 0x0000043F, 0x4A49A012, "rtirbk" },
    { 0x0000047F, 0x4A484012, "-" },         /* mvmva 1,rt,v0,fc,0 (the fc rows have no macro) */
    { 0x000004BF, 0x4A48C012, "-" },
    { 0x000004FF, 0x4A494012, "-" },
    { 0x0000053F, 0x4A49C012, "-" },
    { 0x0000057F, 0x4A4A6412, "ll" },        /* mvmva 1,ll,v0,none,1 */
    { 0x000005BF, 0x4A4A6012, "llv0" },      /* mvmva 1,ll,v0,none,0 */
    { 0x000005FF, 0x4A4AE012, "llv1" },
    { 0x0000063F, 0x4A4B6012, "llv2" },
    { 0x0000067F, 0x4A4BE012, "llir" },
    { 0x000006BF, 0x4A4A0012, "llv0tr" },
    { 0x000006FF, 0x4A4A8012, "llv1tr" },
    { 0x0000073F, 0x4A4B0012, "llv2tr" },
    { 0x0000077F, 0x4A4B8012, "llirtr" },
    { 0x000007BF, 0x4A4A2012, "llv0bk" },
    { 0x000007FF, 0x4A4AA012, "llv1bk" },
    { 0x0000083F, 0x4A4B2012, "llv2bk" },
    { 0x0000087F, 0x4A4BA012, "llirbk" },
    { 0x000008BF, 0x4A4A4012, "-" },         /* mvmva 1,ll,v0,fc,0 */
    { 0x000008FF, 0x4A4AC012, "-" },
    { 0x0000093F, 0x4A4B4012, "-" },
    { 0x0000097F, 0x4A4BC012, "-" },
    { 0x000009BF, 0x4A4DA412, "lc" },        /* mvmva 1,lc,ir,bk,1 */
    { 0x000009FF, 0x4A4C6012, "lcv0" },      /* mvmva 1,lc,v0,none,0 */
    { 0x00000A3F, 0x4A4CE012, "lcv1" },
    { 0x00000A7F, 0x4A4D6012, "lcv2" },
    { 0x00000ABF, 0x4A4DE012, "lcir" },
    { 0x00000AFF, 0x4A4C0012, "lcv0tr" },
    { 0x00000B3F, 0x4A4C8012, "lcv1tr" },
    { 0x00000B7F, 0x4A4D0012, "lcv2tr" },
    { 0x00000BBF, 0x4A4D8012, "lcirtr" },
    { 0x00000BFF, 0x4A4C2012, "lcv0bk" },
    { 0x00000C3F, 0x4A4CA012, "lcv1bk" },
    { 0x00000C7F, 0x4A4D2012, "lcv2bk" },
    { 0x00000CBF, 0x4A4DA012, "lcirbk" },
    { 0x00000CFF, 0x4A4C4012, "-" },         /* mvmva 1,lc,v0,fc,0 */
    { 0x00000D3F, 0x4A4CC012, "-" },
    { 0x00000D7F, 0x4A4D4012, "-" },
    { 0x00000DBF, 0x4A4DC012, "-" },
    { 0x00000DFF, 0x4A680029, "dpcl" },
    { 0x00000E3F, 0x4A780010, "dpcs" },
    { 0x00000E7F, 0x4AF8002A, "dpct" },
    { 0x00000EBF, 0x4A980011, "intpl" },
    { 0x00000EFF, 0x4AA80428, "sqr12" },
    { 0x00000F3F, 0x4AA00428, "sqr0" },
    { 0x00000F7F, 0x4AC8041E, "ncs" },
    { 0x00000FBF, 0x4AD80420, "nct" },
    { 0x00000FFF, 0x4AE80413, "ncds" },
    { 0x0000103F, 0x4AF80416, "ncdt" },
    { 0x0000107F, 0x4B08041B, "nccs" },
    { 0x000010BF, 0x4B18043F, "ncct" },
    { 0x000010FF, 0x4B280414, "cdp" },
    { 0x0000113F, 0x4B38041C, "cc" },
    { 0x0000117F, 0x4B400006, "nclip" },
    { 0x000011BF, 0x4B58002D, "avsz3" },
    { 0x000011FF, 0x4B68002E, "avsz4" },
    { 0x0000123F, 0x4B78000C, "op12" },
    { 0x0000127F, 0x4B70000C, "op0" },
    { 0x000012BF, 0x4B98003D, "gpf12" },
    { 0x000012FF, 0x4B90003D, "gpf0" },
    { 0x0000133F, 0x4BA8003E, "gpl12" },
    { 0x0000137F, 0x4BA0003E, "gpl0" },
    { 0x000013BF, 0x4A400012, "mvmva" },     /* gte_mvmva(sf,mx,v,cv,lm): all fields from the arguments */
    { 0x000013FF, 0x4AA00428, "sqr" },       /* inline_s.h nSQR(sf) */
    { 0x0000143F, 0x4B70000C, "op" },        /* nOP(sf) */
    { 0x0000147F, 0x4B90003D, "gpf" },       /* nGPF(sf) */
    { 0x000014BF, 0x4BA0003E, "gpl" },       /* nGPL(sf) */
};
#define NCMDS ((int)(sizeof(cmds) / sizeof(cmds[0])))

#define OP_COP2 0x12
#define OP_LWC2 0x32
#define OP_SWC2 0x3A

static int is_gte(uint32_t w)
{
    uint32_t op = w >> 26;
    return op == OP_COP2 || op == OP_LWC2 || op == OP_SWC2;
}

static uint32_t convert(uint32_t w, const gtecmd_t *c)
{
    return c->op | ((w >> 25) & 1) << 19 | ((w >> 23) & 3) << 17 | ((w >> 21) & 3) << 15 | ((w >> 19) & 3) << 13 |
           ((w >> 18) & 1) << 10;
}

static void wr32(uint8_t *p, uint32_t v)
{
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

/* Returns the number of placeholders converted. */
static int process(const char *path, int verbose)
{
    elf_t *e = elf_load(path);
    if (!e)
        die("%s: cannot open", path);
    if (e->len < 52 || rd16(e->data + 0x10) != 1 /* ET_REL */ || rd16(e->data + 0x12) != 8 /* EM_MIPS */)
        die("%s: not a MIPS relocatable object", path);
    int nconv = 0;
    for (int si = 0; si < e->nsec; si++) {
        const elfsec_t *s = &e->sec[si];
        if (strcmp(s->name, ".text") != 0 || s->type != 1 /* PROGBITS */)
            continue;
        if (s->size % 4)
            die("%s: .text size 0x%X is not a whole number of words", path, s->size);
        elfrel_t *rel;
        int nrel = elf_rels_for(e, si, &rel);
        uint8_t *relocated = xcalloc(s->size / 4 + 1, 1);
        for (int k = 0; k < nrel; k++)
            if (rel[k].off < s->size)
                relocated[rel[k].off / 4] = 1;
        uint8_t *text = e->data + s->off;
        uint32_t prev2 = 0, prev1 = 0;
        for (uint32_t off = 0; off < s->size; off += 4) {
            uint32_t w = rd32(text + off), out = w;
            if ((w & 0xFC00003F) == 0x0000003F && !relocated[off / 4]) {
                uint32_t idx = (w >> 6) & 0xFFF;
                if (idx < 1 || idx > (uint32_t)NCMDS)
                    die("%s: .text+0x%X: undefined GTE placeholder %08X", path, off, w);
                const gtecmd_t *c = &cmds[idx - 1];
                if (is_gte(prev2) || is_gte(prev1))
                    fprintf(stderr, "%s: .text+0x%X: warning: too few delay slots before gte_%s (%08X), "
                                    "left unconverted as DMPSX does\n", path, off, c->name, w);
                else {
                    out = convert(w, c);
                    wr32(text + off, out);
                    nconv++;
                    if (verbose)
                        printf("%s: .text+0x%04X  %08X -> %08X  gte_%s\n", path, off, w, out, c->name);
                }
            }
            prev2 = prev1;
            prev1 = out;
        }
        free(relocated);
        free(rel);
    }
    if (nconv) {
        FILE *f = fopen(path, "wb");
        if (!f || fwrite(e->data, 1, e->len, f) != e->len || fclose(f) != 0)
            die("%s: cannot write", path);
    }
    elf_free(e);
    return nconv;
}

int main(int argc, char **argv)
{
    int verbose = 0, i = 1;
    if (i < argc && !strcmp(argv[i], "-v")) {
        verbose = 1;
        i++;
    }
    if (i >= argc) {
        fprintf(stderr, "usage: dmpsx [-v] object.o...\n");
        return 2;
    }
    /* The table is indexed by placeholder >> 6; keep it honest. */
    for (int k = 0; k < NCMDS; k++)
        if (cmds[k].ph != ((uint32_t)(k + 1) << 6 | 0x3F))
            die("dmpsx: table entry %d out of order", k);
    for (; i < argc; i++)
        process(argv[i], verbose);
    return 0;
}
