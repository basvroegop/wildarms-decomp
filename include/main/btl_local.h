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
#include "main/game_state.h"     // unk8012CD38_t, the GTE view the battle objects carry too

typedef struct UnkUnit_80071C48 UnkUnit_80071C48;

// record behind unit->unk_4 (used by 5BA18, 858BC, 8ACEC, 8B14C; names are open work, R7)
typedef struct {
    u8  unk_0[0x2];
    s16 unk_2;
    u8  unk_4[0x20];
    s16 unk_24;                 /* negative: func_800829C4 takes its second table (712B4) */
    u8  unk_26[0x6];
    s16 unk_2C;                 /* 8B14C tests 0xC5 */
    u8  unk_2E;                 /* 1..5, selects the 8ACEC handler */
} UnkUnitDef_8009BA8C;

// record behind unit->unk_8 (used by 5BA18, 8ACEC)
typedef struct {
    u8  unk_0[0x2C];
    u8  unk_2C[6];              /* frames of the attack animation; 99 or 0xFF ends (74684) */
    u8  unk_32;                 /* 0x39..0x43: an id for func_800641E0 (74684) */
    u8  unk_33[0x1D];
    s32 unk_50;
    u8  unk_54[0x4];
    u8  unk_58;
    u8  unk_59[0x23];
    u16 unk_7C;                 /* added to ctx->unk_40 when the unit's command ends (74684) */
    u16 unk_7E;                 /* added to ctx->unk_3C */
    u8  unk_80[0x5];
    u8  unk_85;
    u8  unk_86;
    u8  unk_87;                 /* 7D52C tests 0x80 */
    u16 unk_88;                 /* flags; 74684 tests 0x8000 */
} UnkUnitStat_8009B90C;

// record behind unit->unk_128 (used by 6C9EC, 74684, 7D52C, 8ACEC, 8B14C)
typedef struct {
    u8  unk_0;
    u8  unk_1;                  /* index into D_8001BB48 and D_800C9C74 */
    u8  unk_2;
    u8  unk_3;
    s16 unk_4;                  /* group */
    s16 unk_6;                  /* slot, -1 = every party member */
} UnkCmd_8008EE10;

// four words (used by 55710, 6824C, 7D52C; vx, vy, vz, pad in the PsyQ VECTOR manner, but not
// proven to be VECTOR)
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
} UnkVec_8006C250;

// 0x3C-byte record stepped by func_8006C250 (used by 55710, 7D52C)
typedef struct {
    s32             unk_0;      /* frame count */
    s32             unk_4;      /* frames left */
    s32             unk_8;
    UnkVec_8006C250 unk_C;
    UnkVec_8006C250 unk_1C;
    UnkVec_8006C250 unk_2C;
} UnkMove_8006C250;

// one 0x40-byte entry of an effect record (func_80087A74)
typedef struct {
    u8                  unk_0;      /* flags: bit 0 in use */
    u8                  unk_1;
    u8                  unk_2;
    u8                  unk_3;
    UnkMove_8006C250    unk_4;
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

// A battle unit: the 0x1D8-byte element that func_80071C48 and func_800729F8 return (used by
// 5BA18, 62670, 7D52C, 7EDCC, 827E4, 858BC, 8ACEC, 8B14C)
struct UnkUnit_80071C48 {
    s16                     unk_0;          /* 7EDCC tests 2 */
    u8                      unk_2[0x2];
    UnkUnitDef_8009BA8C     *unk_4;
    UnkUnitStat_8009B90C    *unk_8;
    s32                     unk_C;
    s32                     unk_10;
    s32                     unk_14;
    s32                     unk_18;
    u8                      unk_1C;
    u8                      unk_1D[0x3F];   /* bit array, tested with func_800705D0; extent open */
    s16                     unk_5C[0x2A];   /* per bit of unk_1D (func_80073064); extent open */
    u8                      unk_B0[0x3E];
    s16                     unk_EE;         /* 62670 tests >= 4 for character 2 */
    u8                      unk_F0;
    u8                      unk_F1;
    u8                      unk_F2[0x3];
    u8                      unk_F5[0x4];    /* bit array, tested with func_800705D0; extent open */
    u8                      unk_F9;
    u8                      unk_FA;
    u8                      unk_FB;
    u8                      unk_FC[0x4];
    u32                     unk_100;        /* flags; 7D52C tests 0x2 */
    u16                     unk_104;        /* passed to func_8006FF60 (74684) */
    u8                      unk_106[0x5];
    u8                      unk_10B;        /* stored in ctx->unk_48 (74684) */
    u8                      unk_10C;        /* percent chance of that (func_8006C054) */
    u8                      unk_10D[0x3];
    UnkCmd_8008EE10         unk_110[2];     /* commands; unk_0 bit 0x10 selects [1] (62670) */
    u8                      unk_120[0x8];
    UnkCmd_8008EE10         *unk_128;       /* the current one of unk_110 */
    u16                     unk_12C;
    u16                     unk_12E;        /* a slot of the party group (func_80085138) */
    UnkEffect_800877E8      *unk_130[6];    /* the unit's effects; func_80090054 ends one */
    u8                      unk_148[0x8];
    s16                     unk_150;        /* 827E4 passes it to func_8007F1CC */
    s16                     unk_152;
    s32                     unk_154;        /* func_80070B78's result (func_80085138) */
    UnkVec_8006C250         unk_158;        /* func_8006CF34 starts unk_194 from it */
    UnkVec_8006C250         unk_168;        /* offsets func_800719E8 and func_8007197C add */
    UnkVec_8006C250         unk_178;
    u8                      unk_188[0x4];
    u8                      unk_18C;        /* 62670 passes unk_18C - 1 to func_8006DCA0 */
    u8                      unk_18D;        /* step of the unit's handler (712B4, 74684) */
    u16                     unk_18E;        /* the handler: func_80081074 (6C9EC) runs entry unk_18E of
                                               D_800C957C or D_800C95D4; lhu everywhere */
    u8                      unk_190[0x4];
    UnkMove_8006C250        unk_194;
    s16                     unk_1D0;
    s16                     unk_1D2;        /* 62670: limit of unk_20/24 of D_800D2C3C's record */
    s32                     unk_1D4;        /* added to ctx->unk_44 (74684) */
};

// A group of units: 0x780 bytes inside UnkCtx_80071C48 (used by 5BA18, 62670, 7EDCC, 8B14C)
typedef struct {
    u8                  unk_0[0x6];
    s16                 unk_6;          /* 62670 compares it with func_8006E84C's result */
    u8                  unk_8[0x2];
    s16                 unk_A;          /* entries used in unk_C */
    s32                 unk_C[4];       /* indices into unk_1C */
    UnkUnit_80071C48    unk_1C[4];
    u8                  unk_77C[0x4];
} UnkGroup_80071C48;

// The battle context, D_800D2DB8 (searched by func_80071C48; used by 5BA18, 62670, 7D52C, 7EDCC,
// 827E4, 858BC, 8ACEC, 8B14C)
typedef struct {
    u16                 unk_0;          /* step within the current state; 0 on entry */
    u16                 unk_2;          /* state (62670's handlers set it with unk_0 = 0) */
    u8                  unk_4[0x4];
    u16                 unk_8;          /* counted up to 99 by 62670 */
    u8                  unk_A[0x2];
    s32                 unk_C;          /* limit of unk_28 */
    u8                  unk_10[0x18];
    s32                 unk_28;
    s32                 unk_2C;         /* group, indexes unk_64 */
    s32                 unk_30;         /* unit, indexes the group's unk_1C */
    s32                 unk_34;
    u32                 unk_38;         /* flags; bits 0-1 a mode */
    s32                 unk_3C;
    s32                 unk_40;
    s32                 unk_44;
    u8                  unk_48[6];      /* unk_4F entries used */
    u8                  unk_4E;
    u8                  unk_4F;
    s32                 unk_50;         /* entries used in unk_54 */
    s32                 unk_54[4];      /* indices into unk_64 */
    UnkGroup_80071C48   unk_64[5];      /* 7D52C reaches unk_64[4] directly */
    u8                  unk_25E4[0x4];
    UnkGroup_80071C48   *unk_25E8;      /* party; func_800729F8 indexes its unk_1C */
    u8                  unk_25EC[0x4];  /* bit array, tested with func_800705D0; extent open */
    u8                  unk_25F0[0x18];
    u16                 unk_2608;       /* counted up by func_8008FA74 */
    u8                  unk_260A[0x475A];
    s32                 unk_6D64;       /* flags; bit 0x2 waited on by 712B4, 74684 */
    u8                  unk_6D68[0x2E0];
    s32                 unk_7048;
    u8                  unk_704C[0x28];
    s32                 unk_7074;       /* sign picks the direction of func_80079E64 */
    u8                  unk_7078[0x90];
    s16                 unk_7108;
    s16                 unk_710A;
    u8                  unk_710C[0x10];
    UnkEffect_800877E8  *unk_711C;      /* the effect records */
    u8                  unk_7120[0x408];
    s32                 unk_7528;       /* bits 8-11 tested by func_800754FC */
} UnkCtx_80071C48;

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

// what func_8006C95C sets up at unk_5C of a D_800D2C3C record: cursors into the data at unk_0
// (extent open)
typedef struct {
    u8      *unk_0;
    u8      unk_4[0x8];
    u8      *unk_C;                 /* cursor */
    u8      *unk_10;
    u8      *unk_14;
    u8      *unk_18;
    u8      unk_1C[0xC];
    s16     unk_28;                 /* count */
    u8      unk_2A[0x2];
} UnkTex_8006C95C;

// The 0xA94-byte records D_800D2C3C points at, one per unit unk_1D0 id; the third argument of the
// D_800C9C74 handlers (used by 13CAC, 62670, 74684, 7D52C, 7EDCC). It starts with the unit's
// view: func_8007553C (6491C) hands the record to the view functions as a view, func_800890F8
// (7762C) reads the translation at +0xC and the word after the view, and 62670 counts the view's
// unk_0 and grows its scale
typedef struct {
    unk8012CD38_t   unk_0;      /* 62670: unk_0 < 0 counts up, 0 starts, then grows the scale
                                   unk_1C; 74684 sets the facing unk_4.vy (func_8006C6A0) */
    u8  unk_4C[0x8];
    s16 unk_54;                 /* screen x (func_80086620 centres on it, - 160) */
    s16 unk_56;                 /* screen y (- 120) */
    u8  unk_58[0x4];
    UnkTex_8006C95C unk_5C;     /* set up by func_8006C95C (712B4) */
    u8  unk_88[0x9BC];
    u8  unk_A44;
    u8  unk_A45[0x7];
    s16 unk_A4C;
    u8  unk_A4E;
    u8  unk_A4F;                /* func_800820D4 waits for 4 */
    u8  unk_A50[0x4];
    u8  unk_A54;                /* bit 0x1 tested by the effect handlers (74684) */
    u8  unk_A55;                /* bit 0x1 cleared by 74684 */
    u8  unk_A56[0x3E];          /* 0xA94-byte records: D_800D2C3C points at an array of them */
} UnkObj_8008E14C;

// a list of byte pairs: func_8006F600 (5BA18) appends one, 62670 runs func_8006F638 on each and
// empties it. One object: both units reach the count as an in-struct reference
typedef struct {
    s32 unk_0;                      // entries used
    u8  unk_4[8];
    u8  unk_C[8];                   // parallel to unk_4; its extent is assumed
} UnkList_801179E8;

// 55710 sets up the panel unk_4 at the rect unk_1C (func_80068BF4). The battle state handlers
// clear unk_0; retail orders those stores as in-struct references
typedef struct {
    s16         unk_0;
    u8          unk_2[0x2];
    unkPanel_t  unk_4;
    RECT        unk_1C;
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
    unk8012CD38_t           unk_4;      /* func_8006CE70 resets it */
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
    unk8012CD38_t   unk_4;
    u8              unk_50[0x4];
    UnkTmd_800789BC unk_54;
    u8              unk_6C[0x4];
} UnkModel_800789BC;

// The 0x8C-byte records at D_800D2C60 (func_800A1778, func_800A17F0, func_800718F0)
typedef struct {
    s32             unk_0;              /* flags, 0 when free; 0x2, 0x4, 0x8 (func_800A17F0) */
    unk8012CD38_t   unk_4;
    u8              unk_50[0x14];
    u8              unk_64;
    u8              unk_65;
    u8              unk_66;
    u8              unk_67;
    s16             unk_68;
    s16             unk_6A;
    u8              unk_6C[0x4];
    s32             unk_70;
    s32             unk_74;
    u8              unk_78[0x14];
} UnkObj_800A17F0;

// the two by-value arguments of func_800890F8 (7762C; 74684 passes its data D_8001EC08,
// scaled, and D_800D287C). Placeholder types: the layout fits a MATRIX and a DVECTOR, but the
// values do not read as either
typedef struct {
    s16 unk_0[3][3];
    s16 unk_12;
    s32 unk_14[3];
} UnkShape_800890F8;

typedef struct {
    s16 unk_0;
    s16 unk_2;
} UnkPair_800890F8;

// the shared battle objects (owners open)
extern UnkCtx_80071C48  *D_800D2DB8;        // the battle context (also read by 33EE8, 55710, 5BA18,
                                            // 6491C, 6C9EC, 7EDCC, 858BC, 8CCB8)
extern UnkObj_8008E14C  *D_800D2C3C;        // one record per unk_1D0 id
extern UnkPart_80078DB0 *D_800D2C44;        // 16 parts (6491C, 55710, 6824C, 74684)
extern UnkModel_800789BC *D_800D2C54;       // (6491C, 55710, 8CCB8)
extern UnkPartData_80078DB0 *D_800D2CEC;    // (6491C, 6824C)
extern UnkObj_800A17F0  *D_800D2C60;        // (55710, 8CCB8)
extern UnkList_801179E8 D_801179E8;
extern UnkStruct_80114CD0 D_80114CD0;
extern s16              D_80104C88;         // tested by the 7D52C state machine (62670, 7D52C,
                                            // 7EDCC)

//
// the battle overlay (not split yet)
//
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

#endif /* MAIN_BTL_LOCAL_H */
