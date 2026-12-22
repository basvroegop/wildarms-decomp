// btl_auto.h -- what btl_auto.c defines: the Auto Battle's lists, helpers and turn

#ifndef MAIN_BTL_AUTO_H
#define MAIN_BTL_AUTO_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data, in order (invented names, R7)
extern u8   autoArmOrder[];         // Rudy's ARMs by kind (armNames id), in the order the Auto
                                    // Battle tries them; 0xFF ends (Btl_ListAutoArms)
extern u8   autoFastDrawOrder[][3]; // Jack's Fast Draws by kind (fastDrawNames), two orders
                                    // (Btl_ListAutoFastDraws picks one) and the target bits of the
                                    // row; 0xFF ends
extern u8   autoSpellOrder[][4];    // Cecilia's attack spells (spellNames id) by rows, four
                                    // orders (Btl_ListAutoSpells picks one); 0xFF ends
extern u8   D_800CA5E8[];           // spell ids (spellNames), 0xFF ends; no user found

//
// btl_auto.c (the function names are invented, R7)
//

s32  Btl_ListAutoArms( s32 mask );
s32  Btl_FindAutoArm( s32 id );
s32  Btl_ListAutoFastDraws( s32 mask );
s32  Btl_FindAutoFastDraw( s32 id );
s32  Btl_ListAutoSpells( s32 mask );
s32  Btl_FindAutoSpell( s32 id );
s32  Btl_GetRuneIndex( btlUnit_t *unit );
s32  Btl_FindAutoItem( s32 id );
s32  Btl_GetAutoForce( btlUnit_t *unit, s32 known, s32 level );
s32  Btl_AutoUseItem( btlCtx_t *ctx, s32 member, s32 which, s32 group, s32 id, s32 item );
s32  Btl_AutoHealBerry( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                        s32 plan, s32 ret );
s32  Btl_AutoHealBerryDefense( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                               s32 plan, s32 ret );
s32  Btl_AutoHealBerryReserve( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                               s32 plan, s32 ret );
s32  Btl_AutoHealBerryByPlan( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                              s32 plan, s32 ret );
s32  Btl_AutoLoveRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which, s32 plan,
                       s32 ret );
s32  Btl_AutoLifeRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which, s32 plan,
                       s32 ret );
s32  Btl_AutoHealRunes( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which, s32 plan,
                        s32 ret );
void func_800995D0( void );
s32  Btl_AutoTurn( btlCtx_t *ctx, btlUnit_t *unit );       // no return of its own (R36)
s32  Btl_PickAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );    // no return of its own (R36)

#endif /* MAIN_BTL_AUTO_H */
