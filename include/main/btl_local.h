// btl_local.h -- the battle subsystem: context, groups, units, commands and the shared battle
// objects
//
// Owner: the battle units together (5BA18, 62670, 6491C, 6824C, 6C9EC, 712B4, 74684, 7762C,
// 7D52C, 7EDCC, 827E4, 858BC, 8ACEC, 8B14C, 8CCB8). The battle context D_800D2DB8 and the other
// objects here are commons whose defining unit is open, so the shared-headers lane keeps this
// header; each battle unit's own prototypes and data are in its unit header.

#ifndef MAIN_BTL_LOCAL_H
#define MAIN_BTL_LOCAL_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"     // view_t, the GTE view the battle objects carry too

typedef struct UnkUnit_80071C48 UnkUnit_80071C48;
typedef struct UnkCtx_80071C48 UnkCtx_80071C48;

// record behind unit->unk_8 (used by 5BA18, 8ACEC): a group record of the battle file, which all
// units of the group share (func_8006839C, 55710)
typedef struct {
    u8  unk_0;                  /* units in the group (func_8006839C) */
    u8  unk_1[0x3];
    u16 unk_4;                  /* the group's unk_8 */
    u16 unk_6;                  /* times 10: the unit's unk_104 */
    u8  unk_8[8];               /* per command slot (the command's unk_2): func_800818B8 (6C9EC) */
    u8  unk_10;                 /* the unit's unk_108 */
    u8  unk_11;                 /* times 10: the unit's unk_106 */
    u16 unk_12;                 /* the unit's unk_1D2 */
    s32 unk_14;                 /* unk_14..unk_1C: the unit's unk_168, */
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;                 /* unk_20..unk_28: its unk_178 (func_8006839C) */
    s32 unk_24;
    s32 unk_28;
    u8  unk_2C[4][8];           /* four frame lists of the attack animation, one per command
                                   kind (func_800818DC, 6C9EC); 99 or 0xFF ends a list (74684).
                                   unk_2C[0][6] is an id 0x39..0x43 for func_800641E0 (74684) */
    s32 unk_4C;                 /* the unit's unk_C when it has no unk_4 (func_800700E4) */
    s32 unk_50;
    s16 unk_54;
    s16 unk_56;
    u8  unk_58;
    u8  unk_59[0x5];
    u16 unk_5E;                 /* unk_5E..unk_68: six stats func_8007F588 (6C9EC) copies to */
    u16 unk_60;                 /* a unit's unk_CC[4], [2], [5], [3], [7] and [6] */
    u16 unk_62;
    u16 unk_64;
    u16 unk_66;
    u16 unk_68;
    u8  unk_6A[2];              /* copied to D_800DD450 (func_80097AC8, 858BC) */
    u8  unk_6C[8];              /* func_8006F3B4 takes the last slot i with unk_74[i] set and
                                   unk_6C[i] 0xFF (or i 7) as the command's unk_2 */
    u8  unk_74[8];
    u16 unk_7C;                 /* added to ctx->unk_40 when the unit's command ends (74684) */
    u16 unk_7E;                 /* added to ctx->unk_3C */
    u8  unk_80[0x5];
    u8  unk_85;
    u8  unk_86;
    u8  unk_87;                 /* 7D52C tests 0x80 */
    u16 unk_88;                 /* flags; 74684 tests 0x8000 */
    u8  unk_8A;
    u8  unk_8B;                 /* four 2-bit fields, one per command kind (func_800819B4, 6C9EC) */
} UnkUnitStat_8009B90C;

// record behind unit->unk_128 (used by 6C9EC, 74684, 7D52C, 8ACEC, 8B14C). Word-aligned: 5BA18's
// func_8006EB1C copies whole records with lw/sw (a 2-aligned record gives lwl/lwr); no member
// is read as a word, so the alignment is stated rather than modelled by a guessed member
typedef struct {
    u8  unk_0;
    u8  unk_1;                  /* index into D_8001BB48 and D_800C9C74 */
    u8  unk_2;
    u8  unk_3;
    s16 unk_4;                  /* group */
    s16 unk_6;                  /* slot, -1 = every party member */
} __attribute__(( aligned( 4 ) )) UnkCmd_8008EE10;

// A move (0x3C bytes; invented names, R7): a point going from `from` to `to` in `frames` frames,
// in 24.8 fixed point (Btl_SetMovePos and Btl_SetMoveTo shift a VECTOR up by 8, Btl_PlaceView
// divides by 256). Btl_StepMove sets pos = to + ( from - to ) * left / frames, so pos starts at
// from; Btl_EaseMove instead shrinks the distance by ease / 256 a frame. The circling handlers
// (6824C, 8CCB8's Btl_CircleMoveXZ) use `to` as a radius and an angle around `from`, and ease as
// the turn per frame. The three positions are PsyQ VECTORs: 6824C's func_80078E6C copies one
// whole into a view's VECTOR translation
typedef struct {
    s32             frames;     /* the move's length in frames */
    s32             left;       /* frames left, counted down to 0 */
    s32             ease;       /* 0: linear (Btl_StepMove); else the factor / 256 of
                                   Btl_EaseMove */
    VECTOR          from;
    VECTOR          to;
    VECTOR          pos;        /* where the point is now */
} btlMove_t;

// one 0x40-byte entry of an effect record (func_80087A74)
typedef struct {
    u8                  unk_0;      /* flags: bit 0 in use */
    u8                  unk_1;
    u8                  unk_2;
    u8                  unk_3;
    btlMove_t    unk_4;
} UnkEffectEntry_80087A74;

// The 0x40C-byte effect records UnkCtx_80071C48.unk_711C points at (used by 712B4, 74684, 7762C,
// 7EDCC, 8CCB8): 7762C's func_800885C8 runs handler unk_2 of D_800C9614 on each record in use
typedef struct {
    s16                     unk_0;      /* step */
    s16                     unk_2;      /* kind: the D_800C9614 handler, below 100 */
    s16                     unk_4;      /* entries used in unk_8 */
    s16                     unk_6;      /* timer: 7762C sets 60, 7EDCC 0x7D00, func_80090054 1 */
    UnkEffectEntry_80087A74 unk_8[16];
    UnkUnit_80071C48        *unk_408;   /* the unit the effect belongs to */
} UnkEffect_800877E8;

// one ray of a burst (used by 74684's func_80086620 and cdef07's func_8017CD74)
typedef struct {
    s16 unk_0;                  /* inner end; the ray is drawn from unk_0 to unk_2 */
    s16 unk_2;                  /* outer end, shrinks by 24 a frame */
    s16 unk_4;                  /* angle, turns by 16 a frame */
    s16 unk_6;                  /* frames before the ray starts */
} UnkRay_80086620;

// A battle unit: the 0x1D8-byte element that func_80071C48 and func_800729F8 return (used by
// 5BA18, 62670, 7D52C, 7EDCC, 827E4, 858BC, 8ACEC, 8B14C)
struct UnkUnit_80071C48 {
    s16                     unk_0;          /* 7EDCC tests 2 */
    s16                     unk_2;
    gameChar_t                  *unk_4;         /* a party unit's character, NULL for others */
    UnkUnitStat_8009B90C    *unk_8;
    s32                     unk_C;
    s32                     unk_10;
    s32                     unk_14;
    s32                     unk_18;
    u8                      unk_1C;
    u8                      unk_1D[7];      /* state bits, tested with func_800705D0; the
                                               first byte is kept in unk_4->unk_1 */
    s8                      unk_24[0x38];   /* a counter per state bit (func_800701DC) */
    s16                     unk_5C[0x38];   /* a value per state bit (func_80073064) */
    s16                     unk_CC[9];      /* nine stats: func_8007F5E0 (6C9EC) fills them
                                               from D_801064C0 or the unk_8 record
                                               (func_8007F588) */
    s16                     unk_DE[9];      /* the stats in use: func_8007F5E0 copies unk_CC
                                               here in a loop of nine. [2] times the
                                               D_8001CC84 percentage (8CCB8); [3] func_8006E1AC
                                               orders the party by it; [4] doubled, less a
                                               target's [5] (8CCB8); [6] taken from
                                               func_8009F398's damage; [8] 62670 tests >= 4
                                               for character 2 */
    u8                      unk_F0;
    u8                      unk_F1;
    u8                      unk_F2;
    u8                      unk_F3;         /* tested with a mask by func_80072488 */
    u8                      unk_F4;
    u8                      unk_F5[0x4];    /* bit array, tested with func_800705D0; extent open */
    u8                      unk_F9;
    u8                      unk_FA;
    u8                      unk_FB;
    s16                     unk_FC;         /* gauge 0..100; unk_FA is its level, one per 25
                                               (func_800808E0, 6C9EC) */
    u8                      unk_FE[2];
    u32                     unk_100;        /* flags; 7D52C tests 0x2 */
    u16                     unk_104;        /* passed to func_8006FF60 (74684) */
    u16                     unk_106;
    u8                      unk_108;
    u8                      unk_109[0x2];
    u8                      unk_10B;        /* stored in ctx->unk_48 (74684) */
    u8                      unk_10C;        /* percent chance of that (func_8006C054) */
    u8                      unk_10D;        /* cleared by func_8006DE08 */
    u8                      unk_10E[0x2];
    UnkCmd_8008EE10         unk_110[2];     /* commands; unk_0 bit 0x10 selects [1] (62670) */
    UnkCmd_8008EE10         unk_120;        /* a counter command func_80081C1C (6C9EC) sets up */
    UnkCmd_8008EE10         *unk_128;       /* the current one of unk_110 */
    u16                     unk_12C;
    u16                     unk_12E;        /* a slot of the party group (func_80085138) */
    UnkEffect_800877E8      *unk_130[8];    /* the unit's effects; func_80090054 ends one,
                                               func_800681C8 (55710) clears all eight */
    s16                     unk_150;        /* 827E4 passes it to func_8007F1CC */
    s16                     unk_152;
    s32                     unk_154;        /* func_80070B78's result (func_80085138) */
    VECTOR                  unk_158;        /* Btl_SetMovePos starts unk_194 from it */
    VECTOR                  unk_168;        /* offsets func_800719E8 and func_8007197C add */
    VECTOR                  unk_178;
    s32                     unk_188;        /* from the battle file slot (func_8006839C);
                                               func_800681C8 clears it with memset */
    u8                      unk_18C;        /* 62670 passes unk_18C - 1 to func_8006DCA0 */
    u8                      unk_18D;        /* step of the unit's handler (712B4, 74684) */
    u16                     unk_18E;        /* the handler: func_80081074 (6C9EC) runs entry unk_18E of
                                               D_800C957C or D_800C95D4; lhu everywhere */
    s32                     (*unk_190)( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
                                            /* the step handler: func_800681C8 (55710) sets
                                               74684's func_800852A4 */
    btlMove_t        unk_194;
    s16                     unk_1D0;
    s16                     unk_1D2;        /* 62670: limit of unk_20/24 of D_800D2C3C's record */
    s32                     unk_1D4;        /* added to ctx->unk_44 (74684) */
};

// The battle's state record at UnkCtx_80071C48.unk_25EC, the context's counterpart of a unit's
// unk_1D/unk_24/unk_5C (placeholder names, R7). One object: 6C9EC's func_800807C4 passes its
// address to func_80080554, which hands it with a bit number to func_80080720; that one reaches
// the counter at +2 and the value at +0x12 from it, and 33EE8's func_800487F0 keeps it in a
// register to reach value 1
typedef struct {
    u8  unk_0[2];               /* the state bits: tested with func_800705D0, set with
                                   func_80070600 (8CCB8, 33EE8) */
    s8  unk_2[16];              /* a counter per state bit (8CCB8 sets [1] to -10) */
    u16 unk_12[16];             /* a value per state bit: [1] flags (8CCB8 sets 0x20, 6C9EC
                                   reads its low byte), [5] counted up by func_8008FA74
                                   (7EDCC) and raised to 3 by 33EE8 */
} UnkState_80080554;

// A group of units: 0x780 bytes inside UnkCtx_80071C48 (used by 5BA18, 62670, 7EDCC, 8B14C)
typedef struct {
    s32                 unk_0;          /* kind: func_800681C8 (55710) sets 4 for the party */
    u8                  unk_4[0x2];
    s16                 unk_6;          /* 62670 compares it with func_8006E84C's result */
    u16                 unk_8;          /* the group's name in D_8001A434 (loaded with lhu:
                                           func_8007D660, func_80092E0C) */
    s16                 unk_A;          /* entries used in unk_C */
    s32                 unk_C[4];       /* indices into unk_1C */
    UnkUnit_80071C48    unk_1C[4];
    s32                 unk_77C;        /* func_800681C8 clears the party's */
} UnkGroup_80071C48;

// The groups of a battle: 0x2598 bytes at UnkCtx_80071C48.unk_50, one object: func_8006839C
// (55710) fills all of it through one pointer to ctx + 0x50, and func_8006EB1C (5BA18) walks it
// through one; both reach the count, the list and the groups from that base. Built like a group:
// a count, a list of indices and the entries they index
typedef struct {
    s32                 unk_0;          /* entries used in unk_4 */
    s32                 unk_4[4];       /* indices into unk_14 */
    UnkGroup_80071C48   unk_14[5];      /* 7D52C reaches unk_14[4] directly */
    s32                 unk_2594;       /* cleared by func_8006839C (55710) */
} UnkGroups_80071C48;

// the model data at unk_0 of UnkTex_8006C95C: groups of blocks, each block a header and its
// records; a record holds one primitive twice (double-buffered) and 12 more bytes
typedef struct {
    u16     unk_0;                  /* records after the header */
    u16     unk_2;                  /* bits 0-3: the record kind, 0x8, 0xA or 0xE */
} UnkTexHdr_8006C95C;

// the last three words of a record: byte offsets of its vertices (func_800971C8, 858BC)
typedef struct {
    POLY_FT3    unk_0[2];           /* kind 0x8 */
    u_long      unk_40[3];          /* not written by 858BC's func_8009706C */
} UnkTexFT3_8006C95C;

typedef struct {
    POLY_GT3    unk_0[2];           /* kind 0xA */
    u_long      unk_50[3];
} UnkTexGT3_8006C95C;

typedef struct {
    POLY_F3     unk_0[2];           /* kind 0xC (858BC's func_80096FA4) */
    u_long      unk_28[3];
} UnkTexF3_8006C95C;

typedef struct {
    POLY_G3     unk_0[2];           /* kind 0xE */
    u_long      unk_38[3];
} UnkTexG3_8006C95C;

// what func_8006C95C sets up at unk_5C of a D_800D2C3C record: cursors into the model data at
// unk_0 (func_8006C95C sets the textures of the kinds 0x8 and 0xA, 7762C's func_80088EF4 the
// colours of 0xA and 0xE)
typedef struct {
    u8                  *unk_0;
    u8                  *unk_4;     /* unk_0 + its word 2 (func_80067B5C, 55710) */
    u8                  *unk_8;     /* unk_0 + its word 1 */
    u_long              *unk_C;     /* cursor: a group count, then per group a block count and
                                       the blocks' offsets from unk_0 */
    UnkTexHdr_8006C95C  *unk_10;    /* the current block */
    UnkTexFT3_8006C95C  *unk_14;    /* its records, by kind */
    UnkTexGT3_8006C95C  *unk_18;
    UnkTexG3_8006C95C   *unk_1C;
    u8                  unk_20[0x4];
    u8                  *unk_24;    /* the shadow vertices func_8006751C (55710) reads */
    u16                 unk_28;     /* blocks left in the group */
    u8                  unk_2A;     /* groups */
    u8                  unk_2B;
} UnkTex_8006C95C;

// one texture rectangle of a UnkNum_8007DDBC: u, v, w, h (placeholder names, R7)
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
} UnkNumRect_8007DDBC;

// The 11 records of 0x5C bytes at UnkCtx_80071C48.unk_7120: a number or word drawn as up to
// five sprites (6C9EC's func_8007DDBC takes a free one, func_8007DB28 sets the digits; 55710's
// func_8006B530 draws them with func_8006AAB4, func_8006A63C clears them). Placeholder names, R7
typedef struct {
    s32                 unk_0;      /* 0 free; 1 set by func_8007DDBC */
    s32                 unk_4;      /* kind 0..6 (func_8007DDBC's jump table) */
    UnkNumRect_8007DDBC unk_8[5];   /* per sprite: its texture rectangle */
    s16                 unk_30[5];  /* per sprite: x */
    s16                 unk_3A[5];  /* per sprite: y */
    s16                 unk_44[5];  /* per sprite (func_8007DB28; func_8006B530 steps it) */
    u16                 unk_4E;     /* counted down by 0x10 (func_8006B530) */
    s32                 unk_50;     /* sprites used in unk_8 (func_8007DB28: 5 at most) */
    s32                 unk_54;     /* frames left */
    s32                 unk_58;     /* the D_800D2C3C record it belongs to */
} UnkNum_8007DDBC;

// The block at UnkCtx_80071C48.unk_6EE4 (0x140 bytes): one move, run by handler unk_138
// of D_800C935C (6824C's func_8007AFBC), and the colour moves of 7762C
typedef struct {
    u32                 unk_0;      /* flags: 0x1 the move runs, 0x2 unk_C0 runs, 0x4 unk_FC
                                       runs (7762C) */
    VECTOR              unk_4;      /* where the move starts from (Btl_SetMoveTo,
                                       func_80067F00) */
    btlMove_t    unk_14;
    SVECTOR             unk_50;
    MATRIX              unk_58;     /* the light matrix (func_80075704, 6491C) */
    MATRIX              unk_78;     /* a colour matrix: column 2 is set by func_80088870 */
    MATRIX              unk_98;     /* what func_800889E8 returns unk_78's column 2 to */
    CVECTOR             unk_B8;     /* colour set by func_80088870 */
    CVECTOR             unk_BC;     /* what func_800889E8 returns unk_B8 to */
    btlMove_t    unk_C0;     /* moves unk_78's column 2 */
    btlMove_t    unk_FC;     /* moves unk_B8 */
    s16                 unk_138;    /* the handler; 0 stops */
    s16                 unk_13A;    /* unk_138 when the handler last ran */
    s32                 unk_13C;
} UnkObj_8007AFBC;


// The camera block at UnkCtx_80071C48.unk_7024 (0xF8 bytes): two moves, each run by a handler,
// 0 of D_800C9324 and 1 of D_800C9340 (6824C's func_8007A728, func_8007ACB0)
typedef struct {
    u32                 unk_0;      /* flags: 0x1 move 0 runs, 0x2 move 1, 0x4 the shake of
                                       func_8007B000 (set by func_800718C8) */
    VECTOR              unk_4[2];   /* where move i starts from (Btl_SetMoveTo, func_80067E44) */
    btlMove_t    unk_24[2];  /* the sign of [0].unk_2C.unk_0 picks the direction of
                                       func_80079E64 (62670) */
    SVECTOR             unk_9C;
    MATRIX              unk_A4;     /* the camera's rotation (func_800776F0, 6491C); copied
                                       whole into a D_8012DBA8 record (func_80077D08) */
    MATRIX              unk_C4;     /* unk_A4 times the turn of the ctx's unk_7550
                                       (func_800776F0) */
    s16                 unk_E4[2];  /* the handler of move i; 0 stops */
    s16                 unk_E8[2];  /* unk_E4 when the handler last ran: it starts on a change */
    UnkUnit_80071C48    *unk_EC[2]; /* the unit move i follows (handlers 5, 6) */
    s16                 unk_F4;     /* frames of the shake */
    s16                 unk_F6;     /* its size */
} UnkCam_8007A728;


// The battle context, D_800D2DB8 (searched by func_80071C48; used by 5BA18, 62670, 7D52C, 7EDCC,
// 827E4, 858BC, 8ACEC, 8B14C). func_800678EC (55710) clears all 0x7578 bytes. The blocks at
// unk_6EE4 and unk_7024 are objects of their own: func_80068F20 (55710) passes them by address to
// 6824C's func_8007AFBC and func_8007A728/func_8007ACB0
struct UnkCtx_80071C48 {
    u16                 unk_0;          /* step within the current state; 0 on entry */
    u16                 unk_2;          /* state (62670's handlers set it with unk_0 = 0) */
    s32                 (*unk_4)( s32 state, UnkCtx_80071C48 *ctx );   /* runs state unk_2
                                           (func_80068F20, 55710): func_8007553C's signature */
    u16                 unk_8;          /* counted up to 99 by 62670 */
    s16                 unk_A;
    s32                 unk_C;          /* limit of unk_28 */
    u16                 unk_10[12];     /* indexed by unk_28: bits 8-15 to unk_2C, 0-7 to unk_30
                                           (func_8006F0C4) */
    s32                 unk_28;
    s32                 unk_2C;         /* group, indexes unk_50.unk_14 */
    s32                 unk_30;         /* unit, indexes the group's unk_1C */
    s32                 unk_34;
    u32                 unk_38;         /* flags; bits 0-1 a mode */
    s32                 unk_3C;
    s32                 unk_40;
    s32                 unk_44;
    u8                  unk_48[6];      /* unk_4F entries used */
    u8                  unk_4E;
    u8                  unk_4F;
    UnkGroups_80071C48  unk_50;
    UnkGroup_80071C48   *unk_25E8;      /* party; func_800729F8 indexes its unk_1C */
    UnkState_80080554   unk_25EC;       /* the battle's state bits, counters and values;
                                           func_80070088 clears them */
    u8                  unk_261E[0x2];
    MATRIX              unk_2620[12][32];   /* per model id, its parts' matrices (func_80075704,
                                               6491C); guess: 12 rows, one per model id as in
                                               unk_5A20 */
    MATRIX              unk_5620[32];   /* a part's matrix in the world, while a model is drawn
                                           (func_80076908) */
    s16                 unk_5A20[12][32];   /* per model id, its parts' unk_3 (bit 0: hidden) */
    u8                  *unk_5D20[3];   /* per party model (id 0..2), its animation buffer */
    u16                 unk_5D2C;       /* quads used in unk_5D30: func_800761D4 (6491C) adds them
                                           below 256, func_800784E4 clears it */
    u8                  unk_5D2E[0x2];
    s16                 unk_5D30[256][4][2];    /* quads: four corners, x and y each
                                                   (func_800761D4 copies eight halfwords;
                                                   func_80076714 projects them with z 0);
                                                   guess: [4][2] */
    VECTOR              unk_6D30;       /* VectorNormal output (func_80077D08); func_80076B88
                                           divides vx << 12 by vy */
    MATRIX              unk_6D40;       /* func_80076B88: MulMatrix0 output, then SetRotMatrix */
    SVECTOR             *unk_6D60;      /* 1200 vertices at D_800F7F28 + 0x1800 (func_800678EC,
                                           55710); pad is a flag, func_80068708 clears it */
    s32                 unk_6D64;       /* flags; bit 0x2: unk_6DEC runs (7762C), waited on by
                                           712B4, 74684 */
    view_t              unk_6D68;       /* a view, reset by func_80067B5C (55710) */
    UnkTex_8006C95C     unk_6DB4;       /* set up by func_8006CBB8 (func_80067B5C) */
    CVECTOR             unk_6DE0;       /* colour func_800887AC returns unk_6DE4 to */
    CVECTOR             unk_6DE4;       /* current colour, moved by unk_6DEC (7762C) */
    CVECTOR             unk_6DE8;
    btlMove_t    unk_6DEC;       /* from unk_C to unk_1C, current in unk_2C (7762C) */
    u8                  unk_6E28[0x4];
    view_t              unk_6E2C;       /* a view, reset by func_800677E8 (55710) */
    u32                 unk_6E78;       /* flags; func_80067714 sets 0x3 */
    view_t              *unk_6E7C;      /* &unk_6E2C */
    s16                 unk_6E80;       /* the two halfwords of file 0x3F (func_800677E8) */
    s16                 unk_6E82;
    u8                  unk_6E84[0x10];
    u16                 unk_6E94;       /* the first halfword of file 0x3E (func_800677E8) */
    u8                  unk_6E96;       /* the colour func_80067714 gives its POLY_FT4s */
    u8                  unk_6E97;
    u_long              *unk_6E98;      /* into a file of func_8006760C (func_800677E8) */
    u_long              *unk_6E9C;      /* into another */
    u8                  unk_6EA0[0x10];
    fldLayerGrid_t      *unk_6EB0;      /* layerGrids (func_800677E8 sets its unk_0) */
    u8                  unk_6EB4[0x4];
    s16                 unk_6EB8;
    s16                 unk_6EBA;
    u8                  unk_6EBC[0x28];
    UnkObj_8007AFBC     unk_6EE4;       /* run by func_8007AFBC (6824C); 7762C moves its colour */
    UnkCam_8007A728     unk_7024;       /* the camera (func_8007A728, func_8007ACB0) */
    UnkEffect_800877E8  *unk_711C;      /* the effect records */
    UnkNum_8007DDBC     unk_7120[11];
    s32                 unk_7514;       /* func_800678BC (55710) */
    s32                 unk_7518;
    s32                 unk_751C;
    s32                 unk_7520;
    s32                 unk_7524;
    s32                 unk_7528;       /* bits 8-11 tested by func_800754FC */
    s32                 unk_752C;
    u8                  unk_7530[0x4];
    CVECTOR             unk_7534;       /* the three from D_800D2748.. (func_800678EC, 55710) */
    CVECTOR             unk_7538;
    CVECTOR             unk_753C;
    VECTOR              unk_7540;       /* copied whole from D_800C8B7C (55710) and into a
                                           move's unk_2C (func_8006F900) */
    SVECTOR             unk_7550;       /* a turn, copied whole from D_800D2754 (55710; lwl/lwr:
                                           SVECTOR's halfword alignment); func_800776F0 */
    MATRIX              unk_7558;       /* from D_800C8B8C */
};

// the callbacks of the command drivers (7D52C's func_8008E25C, 7762C's func_8008D10C,
// func_8008BC8C, func_8008C438 and func_8008CC7C): start runs once when the command starts, act
// and actAll on a target, slotFn on the target's group and slot
typedef void (*UnkUnitFn_8008D10C)( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
// RULE-EXCEPTION: R25, act returns int: the callbacks with C bodies (8CCB8's func_800A3170,
// func_800A32A4, func_800A33B0) are int functions that return no value (retail keeps $v0 live
// at their exits: implicit int); the drivers ignore the result
typedef s32 (*UnkActFn_8008E25C)( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
                                  UnkUnit_80071C48 *target );
typedef void (*UnkSlotFn_8008E25C)( UnkCtx_80071C48 *ctx, s32 group, s32 slot );

/*
================
Btl_SetState

The battle state handlers (listed by D_800C8FD0, run by func_8007553C) leave their state
through this (invented name, R7); 5BA18's handlers likely do the same
================
*/
static inline void Btl_SetState( UnkCtx_80071C48 *ctx, s32 state )
{
    ctx->unk_0 = 0;
    ctx->unk_2 = state;
}

// one 0x4C-byte part of a battle model, in UnkObj_8008E14C.unk_B8 (placeholder names, R7)
typedef struct {
    u8      unk_0;
    u8      unk_1;              /* the parent part, 0 for none (func_8007610C) */
    u8      unk_2;              /* to do: 1 set, 2 added to (func_80075F38); cleared once its
                                   matrix is composed with the parent's */
    u8      unk_3;
    VECTOR  unk_4;              /* rotation */
    SVECTOR unk_14;             /* scale, 4096 = 1 */
    VECTOR  unk_1C;             /* translation */
    MATRIX  unk_2C;
} UnkPart_8007610C;

// the animation of a battle model at UnkObj_8008E14C.unk_A38 (func_80075704 runs it; placeholder
// names, R7). One object: func_80075704 keeps its address in a register and hands it to
// func_80075D00
typedef struct {
    u8      *unk_0;             /* the animation file (func_8006760C) */
    u8      *unk_4;             /* unk_0 + 2 */
    u8      *unk_8;             /* the command cursor, from unk_0 + 6 */
    u8      unk_C;              /* flags: 0x1 done (74684 and 7D52C wait for it), 0x8; a restart
                                   keeps 0x4 and 0x8 */
    u8      unk_D[0x3];
    u8      *unk_10;            /* unk_0 + 8 */
    s16     unk_14;             /* the frame (62670, 712B4, 7D52C, 7762C) */
    u8      unk_16;
    u8      unk_17;             /* the animation to load (5BA18); func_800820D4 waits for 4 */
    u8      unk_18;             /* the one loaded; 0xFF none (5BA18), func_80075704 loads unk_17
                                   when they differ */
    u8      unk_19;
} UnkAnim_80075704;

// a screen position two ways (placeholder type name, R7): RotTransPers stores both halves at
// once into the word (func_80077D08, 6491C); 74684's func_80086620 reads x and y
typedef union {
    DVECTOR xy;
    long    sxy;
} UnkSxy_8008E14C;

// The 0xA94-byte records D_800D2C3C points at, one per unit unk_1D0 id; the third argument of the
// D_800C9C74 handlers (used by 13CAC, 62670, 74684, 7D52C, 7EDCC). It starts with the unit's
// view: func_8007553C (6491C) hands the record to the view functions as a view, func_800890F8
// (7762C) reads the translation at +0xC and the word after the view, and 62670 counts the view's
// unk_0 and grows its scale
typedef struct {
    view_t          unk_0;      /* 62670: unk_0 < 0 counts up, 0 starts, then grows the scale
                                   unk_1C; 74684 sets the facing unk_4.vy (func_8006C6A0) */
    SVECTOR unk_4C;             /* added to the translation by func_800890F8 (7762C); the
                                   point func_80077D08 (6491C) projects with RotTransPers */
    UnkSxy_8008E14C unk_54;     /* its screen position */
    s16 unk_58;                 /* RotTransPers's result (func_80077D08); 0 off screen */
    u8  unk_5A[0x2];
    UnkTex_8006C95C unk_5C;     /* set up by func_8006C95C (712B4) */
    u_long  *unk_88;            /* a second kind-6 file of the model (func_80084A88) */
    UnkTex_8006C95C unk_8C;     /* a second set of cursors: 6491C's func_80076B88 walks it */
    UnkPart_8007610C unk_B8[32];   /* the parts of its model (func_80075F38, func_8007610C) */
    UnkAnim_80075704 unk_A38;   /* its animation (func_80075704, func_80075D00) */
    u8  unk_A54;                /* flags: 0x1 tested by the effect handlers (74684); 0x8 set by
                                   func_80088EF4, 0x10 by func_800890F8, 0x20 by func_80088B88 */
    u8  unk_A55;                /* bit 0x1 cleared by 74684 */
    u32 unk_A56_0 : 4;          /* mode of func_80088B88 (a bitfield in the word at unk_A54) */
    u32 unk_A56_4 : 4;          /* its CLUT row (func_80088C70) */
    u8  unk_A57;                /* step of the mode (func_80088C70) */
    VECTOR  unk_A58;            /* the translation plus unk_4C (func_800890F8, 7762C) */
    SVECTOR unk_A68;            /* copied whole to ctx->unk_6EE4.unk_50, then each of vx, vy,
                                   vz turned by 0x80 (func_80077D08, 6491C) */
    MATRIX  unk_A70;            /* a colour matrix and a colour (func_800890F8, 7762C) */
    CVECTOR unk_A90;            /* 0xA94-byte records: D_800D2C3C points at an array of them */
} UnkObj_8008E14C;

// a list of byte pairs: func_8006F600 (5BA18) appends one, 62670 runs func_8006F638 on each and
// empties it. One object: both units reach the count as an in-struct reference
typedef struct {
    s32 unk_0;                      // entries used
    u8  unk_4[8];
    u8  unk_C[8];                   // parallel to unk_4; its extent is assumed
} UnkList_801179E8;

// 55710 sets up the panel unk_4 at the rect unk_1C (func_80068BF4). The battle state handlers
// clear unk_0; retail orders those stores as in-struct references. Two objects have this type,
// D_80114CD0 and D_80104C88 (55710's func_8006A590..func_8006A718 reach both at the same
// offsets); 0x2C bytes, the size that puts D_80114CD0's end at D_80114CFC
typedef struct {
    s16         unk_0;
    u8          unk_2;
    u8          unk_3;
    menuPanel_t  unk_4;
    RECT        unk_1C;
    s32         unk_24;
    s32         unk_28;
} UnkStruct_80114CD0;

// one of the 24-byte records of the pool D_800D2CEC, a coloured line in 3D; a part takes
// unk_52 of them from unk_50
typedef struct {
    CVECTOR unk_0;              /* colour at unk_4 */
    SVECTOR unk_4;
    CVECTOR unk_C;              /* colour at unk_10 */
    SVECTOR unk_10;
} UnkPartData_80078DB0;

// One of the 16 parts at D_800D2C44: func_80078DB0 sets one up, func_80078B18 draws them
typedef struct {
    u8                      unk_0;      /* in use */
    u8                      unk_1;      /* flags 0x1, 0x2, 0x4 (func_80078B18) */
    s16                     unk_2;
    view_t                  unk_4;      /* func_8006CE70 resets it */
    s16                     unk_50;     /* first record of D_800D2CEC */
    s16                     unk_52;     /* records */
    UnkPartData_80078DB0    *unk_54;    /* &D_800D2CEC[unk_50] */
} UnkPart_80078DB0;

// the model of a D_800D2C54 record, as func_800789BC opens it (TMD-like: an object table after
// a 12-byte header, offsets from the table)
typedef struct {
    u_long  *unk_0;                     /* func_8006760C's result */
    u_long  unk_4;                      /* address of the object table, after 3 words */
    u_long  *unk_8;                     /* its first object */
    u_long  unk_C;                      /* unk_4 + the object's word 0 */
    u_long  unk_10;                     /* unk_4 + word 2 */
    u_long  unk_14;                     /* unk_4 + word 4 */
} UnkTmd_800789BC;

// The 0x70-byte records at D_800D2C54 (func_80078A7C, func_800A1778)
typedef struct {
    u8              unk_0;
    u8              unk_1;              /* flags; bit 0 set by the effect handlers */
    u8              unk_2;
    u8              unk_3;              /* the model id of unk_54 */
    view_t          unk_4;
    long            unk_50;             /* screen position: RotTransPers's sxy
                                           (func_800787E0, 6491C) */
    UnkTmd_800789BC unk_54;
    u8              unk_6C[0x4];
} UnkModel_800789BC;

// The 0x3C-byte model at +0x50 of a D_800D2C60 record: func_800761D4 and func_80076714 (6491C)
// take its address, and func_800761D4 reaches +0x3B through it. Its file has the four sections
// of an actor's animation (game_state.h, as 13CAC's Fld_InitAnim opens them)
typedef struct {
    u_long              *unk_0;         /* a file of func_8006760C (func_80067D60, 55710) */
    fldAnimEntry_t *unk_4;         /* section 0, 16 bytes past the file's header plus the */
    fldAnimFrame_t      *unk_8;         /* byte offset in its word 0 (unk_4) .. word 3 */
    fldAnimPart_t       *unk_C;         /* (unk_10) */
    fldAnimCell_t       *unk_10;
    u8                  unk_14;         /* loops left; at 1 it stops (unk_15, unk_16 cleared) */
    u8                  unk_15;
    u8                  unk_16;         /* drawn when set */
    u8                  unk_17;
    s16                 unk_18;         /* the entry of unk_4 to play */
    s16                 unk_1A;         /* the entry set up (func_800761D4 sets it up again when
                                           unk_18 differs) */
    u16                 unk_1C;         /* records stepped in the entry */
    u16                 unk_1E;         /* ctx->unk_5D2C after its quads (func_800784E4) */
    VECTOR              unk_20;         /* the scale for ScaleMatrix (func_800784E4); vx and vy
                                           0x1000 from func_800718F0 and func_800A1C6C, set by
                                           func_80067D60 and the effect overlays */
    u16                 unk_30;         /* frames left in the entry (its unk_0) */
    u16                 unk_32;         /* the record of unk_8 playing */
    u16                 unk_34;         /* frames left in the record; 0x8000: held */
    u16                 unk_36;         /* the record's part of unk_C; 0xFFFF: none */
    u16                 unk_38;         /* the part's cells */
    u16                 unk_3A;         /* the next cell of unk_10 */
} UnkMdl_800761D4;

// The 0x8C-byte records at D_800D2C60 (func_800A1778, func_800A17F0, func_800718F0)
typedef struct {
    s32             unk_0;              /* flags, 0 when free; 0x2, 0x4, 0x8 (func_800A17F0) */
    view_t          unk_4;
    UnkMdl_800761D4 unk_50;
} UnkObj_800A17F0;

// per D_800D2C3C record, the matrices it was last drawn with (func_80077D08, 6491C; 55710's
// func_8006AC30 sets them again)
typedef struct {
    MATRIX  unk_0;              /* the camera's, ctx->unk_7024.unk_A4 */
    MATRIX  unk_20;             /* the camera's times the record's */
} UnkView_8012DBA8;

// the shared battle objects (owners open)
extern UnkCtx_80071C48  *D_800D2DB8;        // the battle context (also read by 33EE8, 55710, 5BA18,
                                            // 6491C, 6C9EC, 7EDCC, 858BC, 8CCB8)
extern UnkObj_8008E14C  *D_800D2C3C;        // one record per unk_1D0 id
extern UnkPart_80078DB0 *D_800D2C44;        // 16 parts (6491C, 55710, 6824C, 74684)
extern UnkModel_800789BC *D_800D2C54;       // (6491C, 55710, 8CCB8)
extern UnkPartData_80078DB0 *D_800D2CEC;    // (6491C, 6824C)
// the battle's primitive pools, one per buffer: set up by func_800678EC and func_80068708 (55710)
extern POLY_FT4         *D_800D2D68[2];     // 50 sprites (55710's func_8006B530)
extern POLY_FT3         *D_800D2D70[2];     // 512 (6491C's func_800787E0)
extern POLY_F3          *D_800D2DD8[2];     // 512 (func_800787E0)
extern LINE_G2          *D_800D2DE8[2];     // 256 (6491C's func_80078B18)
extern UnkView_8012DBA8 D_8012DBA8[12];    // .bss (6491C, 55710)
extern UnkObj_800A17F0  *D_800D2C60;        // (55710, 8CCB8)
extern UnkList_801179E8 D_801179E8;
extern UnkStruct_80114CD0 D_80114CD0;
extern UnkEffect_800877E8 *D_800D2CDC;     // the effect records (55710, 7762C, 8CCB8)
extern s16              D_8012D7C0[32];     // effect record indices, -1 ends (55710, 7762C, 8CCB8)
extern u32              D_800D2CD0;         // buttons; set by func_80068F20 (55710, $gp), read by
                                            // func_8006E06C (5BA18)
extern UnkStruct_80114CD0 D_80104C88;      // unk_0 tested by the 7D52C state machine (62670,
                                            // 712B4, 7762C, 7D52C, 7EDCC)
extern s32              D_800D301C;         // .sbss common: cleared when a battle starts
                                            // (func_80068C64, 55710, through $gp); 7EDCC, 546B4
extern VECTOR           *D_800D2D30;        // .sbss common no main code reaches: the battle
                                            // overlays point it at a place (cdef08, cdef09)

// Main's view of the overlay functions it calls at fixed addresses in 0x8017C000 (and of
// func_801B583C in UT0.OVR). Each CDEF/CDGD overlay holds its own functions there, and two
// overlays can hold different functions at one address, so the overlay units (which define
// BTL_OVERLAY, include/<module>/<unit>.h) declare their functions in their own headers instead.
#ifndef BTL_OVERLAY
//
// the battle overlay (not split yet)
//
s32  func_801B583C( void );         // reads the controllers in battle; 0 lets func_800258F4
                                    // (13CAC) read them
void func_8017C290( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C474( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C494( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2 );
void func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, u8 arg2 );
void func_8017C654( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C65C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );


// the hits func_8008225C (712B4) runs on a target
void func_8017C0B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C170( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

// command callbacks (UnkActFn_8008E25C) that 7762C's handlers pass to its drivers, and that
// 7D52C's D_800C9A64 lists
void func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C024( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C054( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C07C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C1F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C208( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C23C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C258( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C2D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C34C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C354( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C3BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C3D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C3F8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C414( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C420( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C4AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C4D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C5F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C634( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C6E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C764( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C7EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C848( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C854( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C874( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C878( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C8E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C988( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C9A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CA80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CBF4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC1C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC50( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC60( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CD74( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CDA4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CE40( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CE90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CF28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CF80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CF98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CFE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D0C0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D2B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D368( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D398( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D3E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D408( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D468( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D4FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D214( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CDE4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC44( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017CFC8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017D040( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

// cdef01's effect functions that func_8008A320 (7762C) calls; retail passes no target to CE20
// and CFD0 (cdef01 defines them as command callbacks whose target they never read)
void func_8017CE20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017CEB0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CFD0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

// command handlers that 7762C's D_800C98AC handlers hand on to
s32  func_8017C6F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8017CBCC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8017CFD4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8017D1D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
#endif /* BTL_OVERLAY */

//
// the battle overlays (BIN\CDEF.BIN, BIN\CDGD.BIN at 0x8017C000; reports/overlays.md): types
// several of their units use. Each overlay's own objects and prototypes are in its unit header
// (include/<module>/<unit>.h).
//

// the 0x24-byte spawn record of the effect overlays: the setup functions fill it, and the spawner
// (func_8017C070 in cdef00) starts unk_5 effect records of unk_4 entries each from it
typedef struct {
    s32     unk_0;          /* flags: 0x01000000 the positions are unk_1C/unk_20, not units */
    u8      unk_4;          /* entries per record */
    u8      unk_5;          /* records */
    u8      unk_6;          /* the entries' unk_0 */
    u8      unk_7;          /* the entries' unk_1 */
    u8      unk_8;
    u8      unk_9;
    u8      unk_A;
    u8      unk_B;
    s32     unk_C;
    s32     unk_10;
    s16     unk_14;
    s16     unk_16;
    s32     unk_18;         /* the effect kind for func_800A1C6C (8CCB8) */
    VECTOR  *unk_1C;        /* from, when unk_0 & 0x01000000 */
    VECTOR  *unk_20;        /* to, when unk_0 & 0x01000000 */
} UnkSpawn_8017C070;

#endif /* MAIN_BTL_LOCAL_H */
