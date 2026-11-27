// 6C9EC.h -- what 6C9EC.c defines (signatures from the call sites)

#ifndef MAIN_6C9EC_H
#define MAIN_6C9EC_H

#include "common.h"
#include "main/menu_window.h"
#include "main/btl_local.h"

// this unit's .data (still asm)
extern u8   D_800C9468[4];          // state bits 11..14 (func_8007F42C)
extern VECTOR D_800C946C[8];            // the targets func_8007F4C0 picks from
extern s16  D_800C9510[];           // state bits, -1 ends (func_800804C4)
extern s16  D_800C952C[];           // state bits, -1 ends (func_80080554)
extern s16  D_800C9530[10];         // chances in 0x200, by counter (func_80080720)

// this unit's .sdata
extern char D_800D2868[];           // "MISS!" (func_8007DB28, still asm)
extern s32  D_800D2870;             // set by func_800808A8 for func_800808E0
extern u8   D_800D2874;             // 1-based unit of group 4, 0 for none

// .sbss this unit reaches through $gp (defined here): what func_80080BD4 copies to a unit's
// unk_12C, unk_12E (func_80080F64 sets them)
extern s32  D_800D2A90;
extern s32  D_800D2A94;

//
// 6C9EC.c
//
void func_8007D660( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
s32  func_8007DAF4( UnkCtx_80071C48 *ctx );
void func_8007DDBC( s32 kind, s32 group, s32 slot );
void func_8007E064( s32 kind );
void func_8007E088( u_long *ot, unkPanel_t *panel, s32 id );
void func_8007E160( u8 *arg0, u8 *arg1, UnkCtx_80071C48 *ctx );
s32  func_8007E220( s32 id, s32 member );
s32  func_8007E2B0( s32 id, s32 member );
s32  func_8007E340( s32 index, s32 id, s32 member );
s32  func_8007E554( s32 id );
s32  func_8007E640( s32 slot );
void func_8007E934( void );
void func_8007E964( s32 arg0 );
void func_8007E9F0( s32 arg0 );
void func_8007EA84( unkWindow_t *win, s32 slot, s32 which );
void func_8007EB3C( unkWindow_t *win, s32 slot, s32 which );
void func_8007EBF4( unkWindow_t *win, s32 slot, s32 id, s32 target, s32 kind );
void func_8007EC70( unkWindow_t *win, s32 slot, s32 id, s32 which );
void func_8007ECD4( unkWindow_t *win, s32 slot, s32 id, s32 target, s32 arg4, s32 kind );
void func_8007EF14( UnkCtx_80071C48 *ctx, s32 id );
void func_8007EFB0( s32 arg0, s32 i );
void func_8007F12C( unkWindow_t *win, s32 slot, s32 arg2 );
void func_8007F1CC( s32 slot, s32 arg1 );
s32  func_8007F378( unkWindow_t *win, s32 slot, s32 dir );
u8   func_8007F42C( UnkUnit_80071C48 *unit, u8 flags );
void func_8007F4C0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkMove_8006C250 *move );
void func_8007F588( UnkUnit_80071C48 *unit );
void func_8007F5E0( UnkUnit_80071C48 *unit, s32 mode );
void func_8007FA2C( s32 flag );     // updates every unit of the party and the groups with flag
void func_8007FBAC( void );
s32  func_8007FEF0( UnkUnit_80071C48 *unit, s32 arg1 );   // 0 or 1 by arg1 and the unit's state
                                                         // bits (unk_1D) and unk_F5 bits
void func_80080018( UnkUnit_80071C48 *unit );
s32  func_80080168( UnkUnit_80071C48 *unit );
s32  func_80080284( UnkUnit_80071C48 *unit, s32 mode );
s32  func_80080364( UnkUnit_80071C48 *unit );
void func_8008046C( s16 *value, s16 percent, s32 max );   // a battle unit's stats (func_8007F710)
void func_800804C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80080554( UnkState_80080554 *state );
void func_800805CC( UnkUnit_80071C48 *unit, s32 bit );
void func_80080720( UnkState_80080554 *state, s32 bit );
void func_800807C4( void );
void func_80080800( UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8008086C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800808A8( UnkUnit_80071C48 *unit, s32 arg1 );
void func_800808E0( UnkUnit_80071C48 *unit, s32 arg1 );
void func_80080B90( void );        // party slots' D_80133DD8.unk_414 from D_800D2CAC, D_800D2CAD
void func_80080D0C( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 kind );
void func_80080EC4( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080EE4( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F04( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F24( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F44( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F64( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s16 *pos );   // kind 12, with
                                                    // pos[1], pos[0] as the unit's unk_12C/12E
s32  func_80080F94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot );
s32  func_80081074( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_800817D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800818B8( UnkUnit_80071C48 *unit );
u8   *func_800818DC( UnkUnit_80071C48 *unit );
s32  func_800819B4( UnkUnit_80071C48 *unit );
s32  func_80081A90( UnkUnit_80071C48 *unit );
s32  func_80081BA0( UnkUnit_80071C48 *unit );
void func_80081C1C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_80081D3C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 flag );
void func_80081E2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

#endif /* MAIN_6C9EC_H */
