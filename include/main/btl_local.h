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

// record behind unit->unk_4 (used by 5BA18, 858BC, 8ACEC, 8B14C; names are open work, R7)
typedef struct {
    u8  unk_0[0x2];
    s16 unk_2;
    u8  unk_4[0x28];
    s16 unk_2C;                 /* 8B14C tests 0xC5 */
    u8  unk_2E;                 /* 1..5, selects the 8ACEC handler */
} UnkUnitDef_8009BA8C;

// record behind unit->unk_8 (used by 5BA18, 8ACEC)
typedef struct {
    u8  unk_0[0x50];
    s32 unk_50;
    u8  unk_54[0x4];
    u8  unk_58;
    u8  unk_59[0x2E];
    u8  unk_87;                 /* 7D52C tests 0x80 */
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
    s32                     unk_408;
} UnkEffect_800877E8;

// A battle unit: the 0x1D8-byte element that func_80071C48 and func_800729F8 return (used by
// 5BA18, 62670, 7D52C, 7EDCC, 827E4, 858BC, 8ACEC, 8B14C)
typedef struct {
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
    u8                      unk_104[0xC];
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
    u8                      unk_168[0x24];
    u8                      unk_18C;        /* 62670 passes unk_18C - 1 to func_8006DCA0 */
    u8                      unk_18D;        /* step of the unit's handler (712B4, 74684) */
    s16                     unk_18E;        /* frames in the step; 0 with each new step */
    u8                      unk_190[0x4];
    UnkMove_8006C250        unk_194;
    s16                     unk_1D0;
    s16                     unk_1D2;        /* 62670: limit of unk_20/24 of D_800D2C3C's record */
    u8                      unk_1D4[0x4];
} UnkUnit_80071C48;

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
    u8                  unk_40[0x10];
    s32                 unk_50;         /* entries used in unk_54 */
    s32                 unk_54[4];      /* indices into unk_64 */
    UnkGroup_80071C48   unk_64[5];      /* 7D52C reaches unk_64[4] directly */
    u8                  unk_25E4[0x4];
    UnkGroup_80071C48   *unk_25E8;      /* party; func_800729F8 indexes its unk_1C */
    u8                  unk_25EC[0x4];  /* bit array, tested with func_800705D0; extent open */
    u8                  unk_25F0[0x18];
    u16                 unk_2608;       /* counted up by func_8008FA74 */
    u8                  unk_260A[0x4A3E];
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

// The 0xA94-byte records D_800D2C3C points at, one per unit unk_1D0 id; the third argument of the
// D_800C9C74 handlers (used by 13CAC, 62670, 74684, 7D52C, 7EDCC)
typedef struct {
    s32 unk_0;                  /* 62670: < 0 counts up, 0 starts, then grows unk_1C..24 */
    u8  unk_4[0x18];
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    u8  unk_28[0xA1C];
    u8  unk_A44;
    u8  unk_A45[0x7];
    s16 unk_A4C;
    u8  unk_A4E;
    u8  unk_A4F;                /* func_800820D4 waits for 4 */
    u8  unk_A50[0x44];          /* 0xA94-byte records: D_800D2C3C points at an array of them */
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

// the shared battle objects (owners open)
extern UnkCtx_80071C48  *D_800D2DB8;        // the battle context (also read by 33EE8, 55710, 5BA18,
                                            // 6491C, 6C9EC, 7EDCC, 858BC, 8CCB8)
extern UnkObj_8008E14C  *D_800D2C3C;        // one record per unk_1D0 id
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
