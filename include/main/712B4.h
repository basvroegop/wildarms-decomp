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

extern s32  D_800C9570[3];          // .data (still asm)
extern s8   D_800D2878;             // .sdata; copied to D_80134268.unk_1, then -1

// this unit's .sbss (tentative definitions in 712B4.c)
extern s32  *D_800D2AA4;            // the frame row func_800829C4 waits on
extern s32  D_800D2A9C;             // func_800641E0's id at its step 2
extern s32  D_800D2AA8;             // the frame func_80084DD4 last ran the command at

//
// 712B4.c
//
s32  func_80081ED4( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 id );
void func_80081F84( UnkVec_8006C250 *out, UnkVec_8006C250 *base, s16 angle, u8 kind, s32 turn,
                    s32 scale );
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
