// 33EE8.h -- what 33EE8.c defines: the character, entry and list helpers (signatures from the
// call sites)

#ifndef MAIN_33EE8_H
#define MAIN_33EE8_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/281D4.h"
#include "main/btl_local.h"

extern RECT             D_800C85A4[];       // .data: the text box panel rects (41554)
extern s32              D_800D2620;         // .sdata
extern s32              D_800D2630;         // .sdata: returned by func_8004CF6C, -1 for none
extern s32              D_800D2634;         // .sdata
extern s32              D_800D2638;         // .sdata
extern s32              D_800D263C;         // .sdata: set by func_8003B11C (281D4)
extern u8               *D_800D2C80;        // .sbss commons defined here: parts of the map data
extern u8               *D_800D2C74;        // (func_8004BBE4); func_80025208's -9 and -16

//
// 33EE8.c
//
s32  func_80044BF4( unkActorBody_t *body, s32 mask, s32 *dx, s32 *dz );   // 1 + the actor hit
s32  func_800457C8( unkActorBody_t *body );     // 1 + the actor at body's place, or 0
void func_800458BC( s32 slot );
void func_800458D0( s32 slot );
void func_80045954( unkWindow_t *win, s32 slot );
void func_80045B58( unkWindow_t *win );        // the callee does not read win
void func_80045BC0( unkWindow_t *win, s32 id, s32 arg2 );
void func_80045D3C( void );
void func_80045DC8( void );
void func_80045E74( void );
s32  func_80045F84( s32 arg0 );
s32  func_80045FEC( unkCharacter_t *ch );       // text colour flags for ch
s32  func_8004600C( s32 value, s32 max );       // text colour of value out of max: 6 at 0, 5 at
                                                // max, 2 at or below a tenth, else D_800D2558
s32  func_80046058( s32 id );       // slot of id in D_80133DD8.unk_174, or a free one
s32  func_800460CC( s32 arg0 );
s32  func_800461DC( UnkStruct_800A8950 *rec, s32 i, s32 id );
void func_800465D8( s32 id, s32 level );
void func_80046EE0( unkCharacter_t *ch, s32 arg1, s32 id );
s32  func_80047048( s32 id );
s32  func_80047090( s32 id );
void func_80047874( s32 arg0, s32 arg1, s32 arg2 );
s32  func_80047D58( void );
void func_80047E08( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );     // the callee does not
                                                                        // read ctx
s32  func_80047F00( s32 id );
s32  func_80047F48( s32 id );
s32  func_80047F74( s32 id );
s32  func_8004A3B4( void );
s32  func_8004A45C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8004A4E4( UnkCtx_80071C48 *ctx );
void func_8004A9F8( void );
void func_8004BF6C( void );
void func_8004CC68( s32 n );
void func_8004CDD0( s32 n );
s32  func_8004CF6C( void );
void func_800500F4( u8 arg0, s32 arg1, UnkActor_8003ADE8 *actor );
void func_80050354( s32 i );
s32  func_80050E4C( s32 arg0 );

#endif /* MAIN_33EE8_H */
