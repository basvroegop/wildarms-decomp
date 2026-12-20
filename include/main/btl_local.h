// btl_local.h -- the battle subsystem: context, groups, units, commands and the shared battle
// objects
//
// Owner: the battle units together (5BA18, 62670, 6491C, 6824C, 6C9EC, 712B4, 74684, 7762C,
// 7D52C, 7EDCC, 827E4, 858BC, 8ACEC, 8B14C, 8CCB8). The battle context btlCtx and the other
// objects here are commons whose defining unit is open, so the shared-headers lane keeps this
// header; each battle unit's own prototypes and data are in its unit header.

#ifndef MAIN_BTL_LOCAL_H
#define MAIN_BTL_LOCAL_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"     // view_t, the GTE view the battle objects carry too

typedef struct btlUnit_t btlUnit_t;
typedef struct btlCtx_t btlCtx_t;

// record behind unit->unk_8 (used by 5BA18, 8ACEC): a group record of the battle file, which all
// units of the group share (Btl_InitGroups, 55710)
typedef struct {
    u8  count;                  /* units in the group (Btl_InitGroups) */
    u8  unk_1[0x3];
    u16 name;                   /* the group's unk_8 */
    u16 unk_6;                  /* times 10: the unit's unk_104 */
    u8  unk_8[8];               /* per command slot (the command's unk_2): func_800818B8 (6C9EC) */
    u8  unk_10;                 /* the unit's unk_108 */
    u8  unk_11;                 /* times 10: the unit's unk_106 */
    u16 unk_12;                 /* the unit's unk_1D2 */
    s32 unk_14;                 /* unk_14..unk_1C: the unit's unk_168, */
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;                 /* unk_20..unk_28: its unk_178 (Btl_InitGroups) */
    s32 unk_24;
    s32 unk_28;
    u8  unk_2C[4][8];           /* four frame lists of the attack animation, one per command
                                   kind (func_800818DC, 6C9EC); 99 or 0xFF ends a list (74684).
                                   unk_2C[0][6] is an id 0x39..0x43 for func_800641E0 (74684) */
    s32 hp;                     /* the unit's unk_C when it has no unk_4 (func_800700E4) */
    s32 maxHp;
    s16 mp;
    s16 maxMp;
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
    u16 gella;                  /* added to ctx->unk_40 when the unit's command ends (74684) */
    u16 exp;                    /* added to ctx->unk_3C */
    u8  unk_80[0x5];
    u8  unk_85;
    u8  unk_86;
    u8  unk_87;                 /* 7D52C tests 0x80 */
    u16 unk_88;                 /* flags; 74684 tests 0x8000 */
    u8  unk_8A;
    u8  unk_8B;                 /* four 2-bit fields, one per command kind (func_800819B4, 6C9EC) */
} btlMonster_t;

// record behind unit->unk_128 (used by 6C9EC, 74684, 7D52C, 8ACEC, 8B14C). Word-aligned: 5BA18's
// func_8006EB1C copies whole records with lw/sw (a 2-aligned record gives lwl/lwr); no member
// is read as a word, so the alignment is stated rather than modelled by a guessed member
typedef struct {
    u8  kind;
    u8  action;                 /* index into D_8001BB48 and D_800C9C74 */
    u8  unk_2;
    u8  unk_3;
    s16 targetGroup;            /* group */
    s16 targetSlot;             /* slot, -1 = every party member */
} __attribute__(( aligned( 4 ) )) btlCmd_t;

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
    u8                  flags;      /* flags: bit 0 in use */
    u8                  unk_1;
    u8                  unk_2;
    u8                  unk_3;
    btlMove_t    move;
} btlEffectEntry_t;

// The 0x40C-byte effect records btlCtx_t.unk_711C points at (used by 712B4, 74684, 7762C,
// 7EDCC, 8CCB8): 7762C's func_800885C8 runs handler unk_2 of D_800C9614 on each record in use
typedef struct {
    s16                     step;       /* step */
    s16                     kind;       /* kind: the D_800C9614 handler, below 100 */
    s16                     count;      /* entries used in unk_8 */
    s16                     timer;      /* timer: 7762C sets 60, 7EDCC 0x7D00, func_80090054 1 */
    btlEffectEntry_t entries[16];
    btlUnit_t               *unit;      /* the unit the effect belongs to */
} btlEffect_t;

// one ray of a burst (used by 74684's func_80086620 and cdef07's func_8017CD74)
typedef struct {
    s16 unk_0;                  /* inner end; the ray is drawn from unk_0 to unk_2 */
    s16 unk_2;                  /* outer end, shrinks by 24 a frame */
    s16 unk_4;                  /* angle, turns by 16 a frame */
    s16 unk_6;                  /* frames before the ray starts */
} UnkRay_80086620;

// A battle unit: the 0x1D8-byte element that func_80071C48 and func_800729F8 return (used by
// 5BA18, 62670, 7D52C, 7EDCC, 827E4, 858BC, 8ACEC, 8B14C)
struct btlUnit_t {
    s16                     slot;           /* 7EDCC tests 2 */
    s16                     group;
    gameChar_t                  *chr;           /* a party unit's character, NULL for others */
    btlMonster_t            *def;
    s32                     hp;
    s32                     maxHp;
    s32                     mp;
    s32                     maxMp;
    u8                      unk_1C;
    u8                      stateBits[7];   /* state bits, tested with func_800705D0; the
                                               first byte is kept in unk_4->unk_1 */
    s8                      stateTimers[0x38]; /* a counter per state bit (func_800701DC) */
    s16                     stateValues[0x38]; /* a value per state bit (func_80073064) */
    s16                     baseStats[9];   /* nine stats: func_8007F5E0 (6C9EC) fills them
                                               from D_801064C0 or the unk_8 record
                                               (func_8007F588) */
    s16                     stats[9];       /* the stats in use: func_8007F5E0 copies unk_CC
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
    s16                     gauge;          /* gauge 0..100; unk_FA is its level, one per 25
                                               (func_800808E0, 6C9EC) */
    u8                      unk_FE[2];
    u32                     flags;          /* flags; 7D52C tests 0x2 */
    u16                     unk_104;        /* passed to func_8006FF60 (74684) */
    u16                     unk_106;
    u8                      unk_108;
    u8                      unk_109[0x2];
    u8                      unk_10B;        /* stored in ctx->unk_48 (74684) */
    u8                      unk_10C;        /* percent chance of that (Btl_Chance) */
    u8                      unk_10D;        /* cleared by func_8006DE08 */
    u8                      unk_10E[0x2];
    btlCmd_t                cmds[2];        /* commands; unk_0 bit 0x10 selects [1] (62670) */
    btlCmd_t                counterCmd;     /* a counter command func_80081C1C (6C9EC) sets up */
    btlCmd_t                *cmd;           /* the current one of unk_110 */
    u16                     unk_12C;
    u16                     unk_12E;        /* a slot of the party group (func_80085138) */
    btlEffect_t             *effects[8];    /* the unit's effects; func_80090054 ends one,
                                               Btl_InitParty (55710) clears all eight */
    s16                     unk_150;        /* 827E4 passes it to func_8007F1CC */
    s16                     unk_152;
    s32                     unk_154;        /* func_80070B78's result (func_80085138) */
    VECTOR                  home;           /* Btl_SetMovePos starts unk_194 from it */
    VECTOR                  offset;         /* offsets func_800719E8 and func_8007197C add */
    VECTOR                  unk_178;
    s32                     unk_188;        /* from the battle file slot (Btl_InitGroups);
                                               Btl_InitParty clears it with memset */
    u8                      unk_18C;        /* 62670 passes unk_18C - 1 to func_8006DCA0 */
    u8                      step;           /* step of the unit's handler (712B4, 74684) */
    u16                     handler;        /* the handler: func_80081074 (6C9EC) runs entry unk_18E of
                                               D_800C957C or D_800C95D4; lhu everywhere */
    s32                     (*stepFn)(  s32 idx, btlCtx_t *ctx, btlUnit_t *unit );
                                            /* the step handler: Btl_InitParty (55710) sets
                                               74684's func_800852A4 */
    btlMove_t        move;
    s16                     objId;
    s16                     unk_1D2;        /* 62670: limit of unk_20/24 of btlObjs's record */
    s32                     unk_1D4;        /* added to ctx->unk_44 (74684) */
};

// The battle's state record at btlCtx_t.unk_25EC, the context's counterpart of a unit's
// unk_1D/unk_24/unk_5C (placeholder names, R7). One object: 6C9EC's func_800807C4 passes its
// address to func_80080554, which hands it with a bit number to func_80080720; that one reaches
// the counter at +2 and the value at +0x12 from it, and 33EE8's func_800487F0 keeps it in a
// register to reach value 1
typedef struct {
    u8  bits[2];                /* the state bits: tested with func_800705D0, set with
                                   func_80070600 (8CCB8, 33EE8) */
    s8  timers[16];             /* a counter per state bit (8CCB8 sets [1] to -10) */
    u16 values[16];             /* a value per state bit: [1] flags (8CCB8 sets 0x20, 6C9EC
                                   reads its low byte), [5] counted up by func_8008FA74
                                   (7EDCC) and raised to 3 by 33EE8 */
} btlStates_t;

// A group of units: 0x780 bytes inside btlCtx_t (used by 5BA18, 62670, 7EDCC, 8B14C)
typedef struct {
    s32                 index;          /* kind: Btl_InitParty (55710) sets 4 for the party */
    u8                  unk_4[0x2];
    s16                 unk_6;          /* 62670 compares it with func_8006E84C's result */
    u16                 name;           /* the group's name in D_8001A434 (loaded with lhu:
                                           func_8007D660, func_80092E0C) */
    s16                 count;          /* entries used in unk_C */
    s32                 ids[4];         /* indices into unk_1C */
    btlUnit_t           unit[4];
    s32                 unk_77C;        /* Btl_InitParty clears the party's */
} btlGroup_t;

// The groups of a battle: 0x2598 bytes at btlCtx_t.unk_50, one object: Btl_InitGroups
// (55710) fills all of it through one pointer to ctx + 0x50, and func_8006EB1C (5BA18) walks it
// through one; both reach the count, the list and the groups from that base. Built like a group:
// a count, a list of indices and the entries they index
typedef struct {
    s32                 count;          /* entries used in unk_4 */
    s32                 ids[4];         /* indices into unk_14 */
    btlGroup_t          group[5];       /* 7D52C reaches unk_14[4] directly */
    s32                 unk_2594;       /* cleared by Btl_InitGroups (55710) */
} btlGroups_t;

// the model data at unk_0 of btlMesh_t: groups of blocks, each block a header and its
// records; a record holds one primitive twice (double-buffered) and 12 more bytes
typedef struct {
    u16     unk_0;                  /* records after the header */
    u16     unk_2;                  /* bits 0-3: the record kind, 0x8, 0xA or 0xE */
} btlMeshBlock_t;

// the last three words of a record: byte offsets of its vertices (func_800971C8, 858BC)
typedef struct {
    POLY_FT3    unk_0[2];           /* kind 0x8 */
    u_long      unk_40[3];          /* not written by 858BC's func_8009706C */
} btlMeshFT3_t;

typedef struct {
    POLY_GT3    unk_0[2];           /* kind 0xA */
    u_long      unk_50[3];
} btlMeshGT3_t;

typedef struct {
    POLY_F3     unk_0[2];           /* kind 0xC (858BC's func_80096FA4) */
    u_long      unk_28[3];
} btlMeshF3_t;

typedef struct {
    POLY_G3     unk_0[2];           /* kind 0xE */
    u_long      unk_38[3];
} btlMeshG3_t;

// what func_8006C95C sets up at unk_5C of a btlObjs record: cursors into the model data at
// unk_0 (func_8006C95C sets the textures of the kinds 0x8 and 0xA, 7762C's func_80088EF4 the
// colours of 0xA and 0xE)
typedef struct {
    u8                  *data;
    u8                  *verts;     /* unk_0 + its word 2 (Btl_InitField, 55710) */
    u8                  *unk_8;     /* unk_0 + its word 1 */
    u_long              *cursor;    /* cursor: a group count, then per group a block count and
                                       the blocks' offsets from unk_0 */
    btlMeshBlock_t      *block;     /* the current block */
    btlMeshFT3_t        *ft3;       /* its records, by kind */
    btlMeshGT3_t        *gt3;
    btlMeshG3_t         *g3;
    u8                  unk_20[0x4];
    u8                  *unk_24;    /* the shadow vertices func_8006751C (55710) reads */
    u16                 blocksLeft; /* blocks left in the group */
    u8                  groups;     /* groups */
    u8                  flags;
} btlMesh_t;

// one texture rectangle of a UnkNum_8007DDBC: u, v, w, h (placeholder names, R7)
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
} UnkNumRect_8007DDBC;

// The 11 records of 0x5C bytes at btlCtx_t.unk_7120: a number or word drawn as up to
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
    s32                 unk_58;     /* the btlObjs record it belongs to */
} UnkNum_8007DDBC;

// The block at btlCtx_t.unk_6EE4 (0x140 bytes): one move, run by handler unk_138
// of lightHandlers (6824C's Btl_RunLight), and the colour moves of 7762C
typedef struct {
    u32                 flags;      /* flags: 0x1 the move runs, 0x2 unk_C0 runs, 0x4 unk_FC
                                       runs (7762C) */
    VECTOR              home;       /* where the move starts from (Btl_SetMoveTo,
                                       Btl_InitLight) */
    btlMove_t    move;
    SVECTOR             angles;
    MATRIX              matrix;     /* the light matrix (Btl_AnimateObj, 6491C) */
    MATRIX              color;      /* a colour matrix: column 2 is set by func_80088870 */
    MATRIX              colorHome;  /* what func_800889E8 returns unk_78's column 2 to */
    CVECTOR             back;       /* colour set by func_80088870 */
    CVECTOR             backHome;   /* what func_800889E8 returns unk_B8 to */
    btlMove_t    colorMove;  /* moves unk_78's column 2 */
    btlMove_t    backMove;   /* moves unk_B8 */
    s16                 handler;    /* the handler; 0 stops */
    s16                 lastHandler; /* unk_138 when the handler last ran */
    s32                 unk_13C;
} btlLight_t;


// The camera block at btlCtx_t.unk_7024 (0xF8 bytes): two moves, each run by a handler,
// 0 of camEyeHandlers and 1 of camAtHandlers (6824C's Btl_RunCamEye, Btl_RunCamAt)
typedef struct {
    u32                 flags;      /* flags: 0x1 move 0 runs, 0x2 move 1, 0x4 the shake of
                                       Btl_ShakeCamera (set by func_800718C8) */
    VECTOR              home[2];    /* where move i starts from (Btl_SetMoveTo, Btl_ResetCamera) */
    btlMove_t    moves[2];   /* the sign of [0].unk_2C.unk_0 picks the direction of
                                       Btl_CamOrbit (62670) */
    SVECTOR             angles;
    MATRIX              matrix;     /* the camera's rotation (Btl_DrawLines, 6491C); copied
                                       whole into a btlObjViews record (Btl_DrawObjs) */
    MATRIX              turnMatrix; /* unk_A4 times the turn of the ctx's unk_7550
                                       (Btl_DrawLines) */
    s16                 handler[2]; /* the handler of move i; 0 stops */
    s16                 lastHandler[2]; /* unk_E4 when the handler last ran: it starts on a change */
    btlUnit_t           *follow[2]; /* the unit move i follows (handlers 5, 6) */
    s16                 shakeFrames; /* frames of the shake */
    s16                 shakeSize;  /* its size */
} btlCam_t;


// The battle context, btlCtx (searched by func_80071C48; used by 5BA18, 62670, 7D52C, 7EDCC,
// 827E4, 858BC, 8ACEC, 8B14C). Btl_InitCtx (55710) clears all 0x7578 bytes. The blocks at
// unk_6EE4 and unk_7024 are objects of their own: Btl_Frame (55710) passes them by address to
// 6824C's Btl_RunLight and Btl_RunCamEye/Btl_RunCamAt
struct btlCtx_t {
    u16                 step;           /* step within the current state; 0 on entry */
    u16                 state;          /* state (62670's handlers set it with unk_0 = 0) */
    s32                 (*stateFn)( s32 state, btlCtx_t *ctx );        /* runs state unk_2
                                           (Btl_Frame, 55710): Btl_RunState's signature */
    u16                 rounds;         /* counted up to 99 by 62670 */
    s16                 unk_A;
    s32                 orderLen;       /* limit of unk_28 */
    u16                 order[12];      /* indexed by unk_28: bits 8-15 to unk_2C, 0-7 to unk_30
                                           (func_8006F0C4) */
    s32                 orderPos;
    s32                 group;          /* group, indexes unk_50.unk_14 */
    s32                 slot;           /* unit, indexes the group's unk_1C */
    s32                 cmdSlot;
    u32                 flags;          /* flags; bits 0-1 a mode */
    s32                 exp;
    s32                 gella;
    s32                 extraGella;
    u8                  drops[6];       /* unk_4F entries used */
    u8                  unk_4E;
    u8                  dropCount;
    btlGroups_t         groups;
    btlGroup_t          *party;         /* party; func_800729F8 indexes its unk_1C */
    btlStates_t         states;         /* the battle's state bits, counters and values;
                                           func_80070088 clears them */
    u8                  unk_261E[0x2];
    MATRIX              partMatrices[12][32]; /* per model id, its parts' matrices (Btl_AnimateObj,
                                               6491C); guess: 12 rows, one per model id as in
                                               unk_5A20 */
    MATRIX              drawMatrices[32]; /* a part's matrix in the world, while a model is drawn
                                           (Btl_DrawMesh) */
    s16                 partFlags[12][32];  /* per model id, its parts' unk_3 (bit 0: hidden) */
    u8                  *animBufs[3];   /* per party model (id 0..2), its animation buffer */
    u16                 quadCount;      /* quads used in unk_5D30: Btl_StepQuadAnim (6491C) adds them
                                           below 256, Btl_DrawAnimObjs clears it */
    u8                  unk_5D2E[0x2];
    s16                 quads[256][4][2];       /* quads: four corners, x and y each
                                                   (Btl_StepQuadAnim copies eight halfwords;
                                                   Btl_DrawQuadAnim projects them with z 0);
                                                   guess: [4][2] */
    VECTOR              lightDir;       /* VectorNormal output (Btl_DrawObjs); Btl_DrawShadow
                                           divides vx << 12 by vy */
    MATRIX              shadowCamMatrix; /* Btl_DrawShadow: MulMatrix0 output, then SetRotMatrix */
    SVECTOR             *shadowVerts;   /* 1200 vertices at D_800F7F28 + 0x1800 (Btl_InitCtx,
                                           55710); pad is a flag, Btl_ResetRecords clears it */
    s32                 fieldFlags;     /* flags; bit 0x2: unk_6DEC runs (7762C), waited on by
                                           712B4, 74684 */
    view_t              fieldView;      /* a view, reset by Btl_InitField (55710) */
    btlMesh_t           fieldTex;       /* set up by func_8006CBB8 (Btl_InitField) */
    CVECTOR             fieldColorHome; /* colour func_800887AC returns unk_6DE4 to */
    CVECTOR             fieldColor;     /* current colour, moved by unk_6DEC (7762C) */
    CVECTOR             backdropColor;
    btlMove_t    fieldColorMove; /* from unk_C to unk_1C, current in unk_2C (7762C) */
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
    btlLight_t          light;          /* run by Btl_RunLight (6824C); 7762C moves its colour */
    btlCam_t            cam;            /* the camera (Btl_RunCamEye, Btl_RunCamAt) */
    btlEffect_t         *effects;       /* the effect records */
    UnkNum_8007DDBC     nums[11];
    s32                 offsetX;        /* Btl_ResetScreen (55710) */
    s32                 offsetY;
    s32                 projDist;
    s32                 clockStep;
    s32                 clock;
    s32                 buttons;        /* bits 8-11 tested by func_800754FC */
    s32                 pressed;
    u8                  unk_7530[0x4];
    CVECTOR             unk_7534;       /* the three from D_800D2748.. (Btl_InitCtx, 55710) */
    CVECTOR             unk_7538;
    CVECTOR             unk_753C;
    VECTOR              centre;         /* copied whole from D_800C8B7C (55710) and into a
                                           move's unk_2C (func_8006F900) */
    SVECTOR             turn;           /* a turn, copied whole from D_800D2754 (55710; lwl/lwr:
                                           SVECTOR's halfword alignment); Btl_DrawLines */
    MATRIX              shadowMatrix;   /* from D_800C8B8C */
};

// the callbacks of the command drivers (7D52C's func_8008E25C, 7762C's func_8008D10C,
// func_8008BC8C, func_8008C438 and func_8008CC7C): start runs once when the command starts, act
// and actAll on a target, slotFn on the target's group and slot
typedef void (*btlUnitFn_t)( btlCtx_t *ctx, btlUnit_t *unit );
// RULE-EXCEPTION: R25, act returns int: the callbacks with C bodies (8CCB8's func_800A3170,
// func_800A32A4, func_800A33B0) are int functions that return no value (retail keeps $v0 live
// at their exits: implicit int); the drivers ignore the result
typedef s32 (*btlActFn_t)( btlCtx_t *ctx, btlUnit_t *unit,
                                  btlUnit_t *target );
typedef void (*btlSlotFn_t)( btlCtx_t *ctx, s32 group, s32 slot );

/*
================
Btl_SetState

The battle state handlers (listed by btlStateHandlers, run by Btl_RunState) leave their state
through this (invented name, R7); 5BA18's handlers likely do the same
================
*/
static inline void Btl_SetState( btlCtx_t *ctx, s32 state )
{
    ctx->step = 0;
    ctx->state = state;
}

// one 0x4C-byte part of a battle model, in btlObj_t.unk_B8 (placeholder names, R7)
typedef struct {
    u8      id;
    u8      parent;             /* the parent part, 0 for none (Btl_ComposePart) */
    u8      dirty;              /* to do: 1 set, 2 added to (func_80075F38); cleared once its
                                   matrix is composed with the parent's */
    u8      flags;
    VECTOR  rot;                /* rotation */
    SVECTOR scale;              /* scale, 4096 = 1 */
    VECTOR  trans;              /* translation */
    MATRIX  matrix;
} btlObjPart_t;

// the animation of a battle model at btlObj_t.unk_A38 (Btl_AnimateObj runs it; placeholder
// names, R7). One object: Btl_AnimateObj keeps its address in a register and hands it to
// func_80075D00
typedef struct {
    u8      *file;              /* the animation file (func_8006760C) */
    u8      *unk_4;             /* unk_0 + 2 */
    u8      *cursor;            /* the command cursor, from unk_0 + 6 */
    u8      flags;              /* flags: 0x1 done (74684 and 7D52C wait for it), 0x8; a restart
                                   keeps 0x4 and 0x8 */
    u8      unk_D[0x3];
    u8      *unk_10;            /* unk_0 + 8 */
    s16     frame;              /* the frame (62670, 712B4, 7D52C, 7762C) */
    u8      partCount;
    u8      next;               /* the animation to load (5BA18); func_800820D4 waits for 4 */
    u8      loaded;             /* the one loaded; 0xFF none (5BA18), Btl_AnimateObj loads unk_17
                                   when they differ */
    u8      unk_19;
} btlObjAnim_t;

// a screen position two ways (placeholder type name, R7): RotTransPers stores both halves at
// once into the word (Btl_DrawObjs, 6491C); 74684's func_80086620 reads x and y
typedef union {
    DVECTOR xy;
    long    sxy;
} btlSxy_t;

// The 0xA94-byte records btlObjs points at, one per unit unk_1D0 id; the third argument of the
// D_800C9C74 handlers (used by 13CAC, 62670, 74684, 7D52C, 7EDCC). It starts with the unit's
// view: Btl_RunState (6491C) hands the record to the view functions as a view, func_800890F8
// (7762C) reads the translation at +0xC and the word after the view, and 62670 counts the view's
// unk_0 and grows its scale
typedef struct {
    view_t          view;       /* 62670: unk_0 < 0 counts up, 0 starts, then grows the scale
                                   unk_1C; 74684 sets the facing unk_4.vy (func_8006C6A0) */
    SVECTOR anchor;             /* added to the translation by func_800890F8 (7762C); the
                                   point Btl_DrawObjs (6491C) projects with RotTransPers */
    btlSxy_t screen;            /* its screen position */
    s16 depth;                  /* RotTransPers's result (Btl_DrawObjs); 0 off screen */
    u8  unk_5A[0x2];
    btlMesh_t mesh;             /* set up by func_8006C95C (712B4) */
    u_long  *normals;           /* a second kind-6 file of the model (func_80084A88) */
    btlMesh_t shadowMesh; /* a second set of cursors: 6491C's Btl_DrawShadow walks it */
    btlObjPart_t parts[32];        /* the parts of its model (func_80075F38, Btl_ComposePart) */
    btlObjAnim_t anim;          /* its animation (Btl_AnimateObj, func_80075D00) */
    u8  flags;                  /* flags: 0x1 tested by the effect handlers (74684); 0x8 set by
                                   func_80088EF4, 0x10 by func_800890F8, 0x20 by func_80088B88 */
    u8  shadow;                 /* bit 0x1 cleared by 74684 */
    u32 colorMode : 4;          /* mode of func_80088B88 (a bitfield in the word at unk_A54) */
    u32 clutRow :   4;          /* its CLUT row (func_80088C70) */
    u8  colorStep;              /* step of the mode (func_80088C70) */
    VECTOR  lightPos;           /* the translation plus unk_4C (func_800890F8, 7762C) */
    SVECTOR lightAngles;        /* copied whole to ctx->unk_6EE4.unk_50, then each of vx, vy,
                                   vz turned by 0x80 (Btl_DrawObjs, 6491C) */
    MATRIX  colorMatrix;        /* a colour matrix and a colour (func_800890F8, 7762C) */
    CVECTOR backColor;          /* 0xA94-byte records: btlObjs points at an array of them */
} btlObj_t;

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

// one of the 24-byte records of the pool btlLines, a coloured line in 3D; a part takes
// unk_52 of them from unk_50
typedef struct {
    CVECTOR color0;             /* colour at unk_4 */
    SVECTOR p0;
    CVECTOR color1;             /* colour at unk_10 */
    SVECTOR p1;
} btlLine_t;

// One of the 16 parts at btlLineSets: Btl_NewLineSet sets one up, Btl_DrawLineSets draws them
typedef struct {
    u8                      used;       /* in use */
    u8                      flags;      /* flags 0x1, 0x2, 0x4 (Btl_DrawLineSets) */
    s16                     mode;
    view_t                  view;       /* func_8006CE70 resets it */
    s16                     first;      /* first record of btlLines */
    s16                     count;      /* records */
    btlLine_t               *lines;     /* &btlLines[unk_50] */
} btlLineSet_t;

// the model of a btlModels record, as Btl_OpenModel opens it (TMD-like: an object table after
// a 12-byte header, offsets from the table)
typedef struct {
    u_long  *file;                      /* func_8006760C's result */
    u_long  top;                        /* address of the object table, after 3 words */
    u_long  *obj;                       /* its first object */
    u_long  vertTop;                    /* unk_4 + the object's word 0 */
    u_long  normalTop;                  /* unk_4 + word 2 */
    u_long  primTop;                    /* unk_4 + word 4 */
} btlTmd_t;

// The 0x70-byte records at btlModels (Btl_SetModel, func_800A1778)
typedef struct {
    u8              used;
    u8              flags;              /* flags; bit 0 set by the effect handlers */
    u8              unk_2;
    u8              modelId;            /* the model id of unk_54 */
    view_t          view;
    long            screen;             /* screen position: RotTransPers's sxy
                                           (Btl_DrawModels, 6491C) */
    btlTmd_t tmd;
    u8              unk_6C[0x4];
} btlModel_t;

// The 0x3C-byte model at +0x50 of a btlAnimObjs record: Btl_StepQuadAnim and Btl_DrawQuadAnim (6491C)
// take its address, and Btl_StepQuadAnim reaches +0x3B through it. Its file has the four sections
// of an actor's animation (game_state.h, as 13CAC's Fld_InitAnim opens them)
typedef struct {
    u_long              *file;          /* a file of func_8006760C (func_80067D60, 55710) */
    fldAnimEntry_t *entries;       /* section 0, 16 bytes past the file's header plus the */
    fldAnimFrame_t      *frames;        /* byte offset in its word 0 (unk_4) .. word 3 */
    fldAnimPart_t       *parts;         /* (unk_10) */
    fldAnimCell_t       *cells;
    u8                  loops;          /* loops left; at 1 it stops (unk_15, unk_16 cleared) */
    u8                  unk_15;
    u8                  shown;          /* drawn when set */
    u8                  unk_17;
    s16                 entry;          /* the entry of unk_4 to play */
    s16                 entrySet;       /* the entry set up (Btl_StepQuadAnim sets it up again when
                                           unk_18 differs) */
    u16                 unk_1C;         /* records stepped in the entry */
    u16                 quadEnd;        /* ctx->unk_5D2C after its quads (Btl_DrawAnimObjs) */
    VECTOR              scale;          /* the scale for ScaleMatrix (Btl_DrawAnimObjs); vx and vy
                                           0x1000 from func_800718F0 and func_800A1C6C, set by
                                           func_80067D60 and the effect overlays */
    u16                 entryLeft;      /* frames left in the entry (its unk_0) */
    u16                 frame;          /* the record of unk_8 playing */
    u16                 frameLeft;      /* frames left in the record; 0x8000: held */
    u16                 part;           /* the record's part of unk_C; 0xFFFF: none */
    u16                 partCells;      /* the part's cells */
    u16                 cell;           /* the next cell of unk_10 */
} btlQuadAnim_t;

// The 0x8C-byte records at btlAnimObjs (func_800A1778, func_800A17F0, func_800718F0)
typedef struct {
    s32             flags;              /* flags, 0 when free; 0x2, 0x4, 0x8 (func_800A17F0) */
    view_t          view;
    btlQuadAnim_t anim;
} btlAnimObj_t;

// per btlObjs record, the matrices it was last drawn with (Btl_DrawObjs, 6491C; 55710's
// func_8006AC30 sets them again)
typedef struct {
    MATRIX  cam;                /* the camera's, ctx->unk_7024.unk_A4 */
    MATRIX  matrix;             /* the camera's times the record's */
} btlObjView_t;

// the shared battle objects (owners open)
extern btlCtx_t         *btlCtx;            // the battle context (also read by 33EE8, 55710, 5BA18,
                                            // 6491C, 6C9EC, 7EDCC, 858BC, 8CCB8)
extern btlObj_t         *btlObjs;           // one record per unk_1D0 id
extern btlLineSet_t *btlLineSets;           // 16 parts (6491C, 55710, 6824C, 74684)
extern btlModel_t *btlModels;               // (6491C, 55710, 8CCB8)
extern btlLine_t *btlLines;                 // (6491C, 6824C)
// the battle's primitive pools, one per buffer: set up by Btl_InitCtx and Btl_ResetRecords (55710)
extern POLY_FT4         *btlNumPrims[2];    // 50 sprites (55710's func_8006B530)
extern POLY_FT3         *btlModelFT3s[2];   // 512 (6491C's Btl_DrawModels)
extern POLY_F3          *btlModelF3s[2];    // 512 (Btl_DrawModels)
extern LINE_G2          *btlLinePrims[2];   // 256 (6491C's Btl_DrawLineSets)
extern btlObjView_t btlObjViews[12];       // .bss (6491C, 55710)
extern btlAnimObj_t     *btlAnimObjs;       // (55710, 8CCB8)
extern UnkList_801179E8 D_801179E8;
extern UnkStruct_80114CD0 D_80114CD0;
extern btlEffect_t *btlEffects;            // the effect records (55710, 7762C, 8CCB8)
extern s16              btlEffectList[32];  // effect record indices, -1 ends (55710, 7762C, 8CCB8)
extern u32              btlButtons;         // buttons; set by Btl_Frame (55710, $gp), read by
                                            // func_8006E06C (5BA18)
extern UnkStruct_80114CD0 D_80104C88;      // unk_0 tested by the 7D52C state machine (62670,
                                            // 712B4, 7762C, 7D52C, 7EDCC)
extern s32              D_800D301C;         // .sbss common: cleared when a battle starts
                                            // (Btl_Start, 55710, through $gp); 7EDCC, 546B4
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
void func_8017C290( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C2B4( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C2D8( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C2FC( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C474( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C494( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C5FC( btlCtx_t *ctx, btlUnit_t *target, s32 arg2 );
void func_8017C628( btlCtx_t *ctx, btlUnit_t *target, u8 arg2 );
void func_8017C654( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C65C( btlCtx_t *ctx, btlUnit_t *target );


// the hits func_8008225C (712B4) runs on a target
void func_8017C0B4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C170( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

// command callbacks (btlActFn_t) that 7762C's handlers pass to its drivers, and that
// 7D52C's D_800C9A64 lists
void func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C024( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C054( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C07C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C168( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C1F0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C208( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C23C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C258( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C2D0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C34C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C354( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C3BC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C3D0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C3F8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C414( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C420( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C4AC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C4D8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C528( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C5F0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C634( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C6E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C764( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C7EC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C848( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C854( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C874( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C878( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C8E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C988( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C9A8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CA80( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CBF4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CC1C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CC30( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CC50( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CC60( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CC98( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CD74( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CDA4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CE40( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CE90( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CF28( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CF80( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CF98( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CFE8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D0C0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D140( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D2B0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D368( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D398( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D3E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D408( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D468( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D4FC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D214( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CDE4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CC44( btlCtx_t *ctx, btlUnit_t *target );
void func_8017CFC8( btlCtx_t *ctx, btlUnit_t *unit );
void func_8017D040( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

// cdef01's effect functions that func_8008A320 (7762C) calls; retail passes no target to CE20
// and CFD0 (cdef01 defines them as command callbacks whose target they never read)
void func_8017CE20( btlCtx_t *ctx, btlUnit_t *unit );
void func_8017CEB0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CFD0( btlCtx_t *ctx, btlUnit_t *unit );

// command handlers that 7762C's D_800C98AC handlers hand on to
s32  func_8017C6F4( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  func_8017CBCC( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  func_8017CFD4( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  func_8017D1D8( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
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
