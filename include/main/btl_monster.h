// btl_monster.h -- what btl_monster.c defines: the monsters' unit handlers (monsterHandlers,
// UNITH_*) and the two dispatchers

#ifndef MAIN_BTL_MONSTER_H
#define MAIN_BTL_MONSTER_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data: the unit handler tables (invented names, R7), by btlUnit_t.handler (UNITH_*):
// Btl_RunPartyHandler runs partyHandlers (btl_party's handlers), Btl_RunMonsterHandler
// monsterHandlers (this unit's)
extern s32 (*partyHandlers[])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
extern s32 (*monsterHandlers[])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

// the 64 rays of a beaten monster (Btl_StepBeatenRays; this unit's .bss, still asm; invented name,
// R7)
extern btlRay_t beatenRays[64];
extern CVECTOR beatenLightColor;    // .sdata (defined in btl_monster.c)
extern s32  D_800D2AB0;             // .sbss (tentative definition in btl_monster.c): 0x20 when the
                                    // hit Btl_MonsterReact shows is an ARM's or a Fast Draw's, else
                                    // -1
extern u8   D_800D2AB8;             // .sbss (tentative definition in btl_monster.c); counted up by
                                    // Btl_MonsterBeaten each frame, not read

// read only by this unit's C so far (owners open)
extern s32  btlHoldFrames;          // .sbss common: the frames left of BTLMODE_HOLD
                                    // (Btl_MonsterReact: 12)
// monstersBeaten: btl_monster was compiled against a larger scriptBlock that holds it at +0x194
// (decision R in AGENTS.md, game_state.h's scriptBlockExt_t): btl_monster.c defines
// MONSTERS_BEATEN_AS_MEMBER
#ifndef MONSTERS_BEATEN_AS_MEMBER
extern s32  monstersBeaten;         // script variable 101: the monsters beaten in this battle
                                    // (Btl_MonsterBeaten counts, Btl_Reset clears; invented, R7)
#endif

//
// btl_monster.c
//
s32  Btl_RunPartyHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_MonsterIdle( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterAim( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterAttack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterReturn( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterTakeHit( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterReact( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterDamage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterCounter( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterDodge( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_StepBeatenRays( btlLine_t *line, s32 n, btlObj_t *obj );
s32  Btl_MonsterBeaten( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterStartSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterRunSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterRunAway( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_MonsterRestless( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  func_8008775C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunMonsterHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_BTL_MONSTER_H */
