// 712B4.h -- what 712B4.c defines

#ifndef MAIN_712B4_H
#define MAIN_712B4_H

#include "common.h"
#include "main/btl_local.h"

// the texture positions func_80084DD4 sets up the three records with (a type of its own)
typedef struct {
    u16 unk_0;                      /* x, by 64 a record */
    u16 unk_2;
    u16 unk_4;
    u16 unk_6;                      /* row, by 1 a record */
    u8  unk_8[4];                   /* each by D_800C9570[i] a record; not read */
} UnkTexPos_80084DD4;

extern UnkTexPos_80084DD4 D_800C9564;   // .data (still asm): the model of record 11 (func_80084A88);
                                        // unk_8[0], [1] its two kind-6 files, [3] its animation
extern s32  D_800C9570[3];          // .data (still asm)

// the 0x2000-byte table of file pointers of one func_8006760C kind (55710's D_800D2764 and
// D_800D2770 point at two of them); func_80084A88 copies one over the other
typedef struct {
    u_long  *unk_0[0x800];
} UnkFileTable_80084A88;

// read only by this unit's C so far (owners open)
extern UnkEntry_8001C8D8 *D_800D2DC4;   // .sbss common: the entry list func_80071740 (5BA18) uses
extern u8   D_800C9558[3][4];       // .data (still asm): the kind of func_8008225C's unit, by ctx's
                                    // unit and unk_F9 - 1 (as D_800D2AA0: below 0 no func_80071864)
extern s8   D_800D2878;             // .sdata; copied to gameSettings.unk_1, then -1

// this unit's .sbss (tentative definitions in 712B4.c)
extern s32  *D_800D2AA4;            // the frame row func_800829C4 waits on
extern s32  D_800D2A9C;             // func_800641E0's id at its step 2
extern s8   D_800D2AA0;             // the kind func_8008225C runs (D_800C9558)
extern s32  D_800D2AA8;             // the frame func_80084DD4 last ran the command at

//
// 712B4.c
//
s32  func_80081ED4( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 id );
// RULE-EXCEPTION: R25, no parameter list: the definition takes (VECTOR *out, VECTOR *base,
// s16 angle, u8 kind, s32 turn, s32 scale) and narrows angle and kind itself; 6824C's
// func_8007BA54 and func_8007C188 pass angle as a full int, which only an unprototyped call does
void func_80081F84();
void func_80082084( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800820D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_80083B1C( UnkCtx_80071C48 *ctx, UnkCmd_8008EE10 *cmd );
s32  func_80082140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_800829C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80082DE0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80082ED0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_800832AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80083580( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80084A00( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80084DD4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085138( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085238( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085288( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );

#endif /* MAIN_712B4_H */
