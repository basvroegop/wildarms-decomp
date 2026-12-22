// btl_turn.h -- what btl_turn.c defines: surprise, running, the turn order and the commands, HP,
// MP, states and abilities, hits and damage

#ifndef MAIN_BTL_TURN_H
#define MAIN_BTL_TURN_H

#include "common.h"
#include "main/btl_local.h"

//
// this unit's .data (still assembly)
//
extern s32 responseDiffs[6];            // Btl_RollSurprise (names invented, R7): the party's
                                        // lead in response, the first above it counts,
extern s32 responseRanks[7];            // what that adds to the rank,
extern s32 firstStrikeChances[5];       // and the percent chance of BTLF_FIRST per rank
extern s32 orderSpeedDiffs[10];         // speed differences: Btl_BuildOrder takes the first above
extern s32 orderSwapChances[11];        // percent chance of a swap, by that difference
extern u8  randomizerRows[5][16];       // per STAT_LUCK, 16 rows of randomizerSpells to draw
extern u8  randomizerCounts[4];         // entries used in each row of randomizerSpells
extern u8  randomizerSpells[4][20];     // the spell ids SPELL_RANDOMIZER draws (Btl_StartCmd)
extern s16 cmdBlockStates[3][7];        // state bits per kind of Btl_CanTakeCmd, -1 ends
extern s32 criticalChances[5];          // percent chance per luck (Btl_RollCritical)

//
// btl_turn.c
//
void Btl_RankPartyBySpeed( void );
s32  Btl_CountMonsters( void );
s32  Btl_GetMonstersSizeKind( btlCtx_t *ctx, s32 mean );
s32  Btl_TryRun( btlCtx_t *ctx );
void Btl_RollSurprise( btlCtx_t *ctx );
s32  Btl_BuildOrder( void );                             // implicit int: $v0 live at the exit
s32  Btl_NextInOrder( btlCtx_t *ctx );
void Btl_StartCmd( btlCtx_t *ctx, btlUnit_t *unit, s32 cmd ); // its handler, by kind (CMD_*)
s32  Btl_AutoCmd( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_SetMonsterAttack( btlUnit_t *unit ); // a plain attack (CMD_ENEMY_ATTACK)
void Btl_PickMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_RemoveUnit( btlCtx_t *ctx, s32 group, s32 slot );            // takes the unit out
s32  Btl_IsStanding( btlUnit_t *unit );
s32  Btl_CountStandingParty( btlCtx_t *ctx );
s32  Btl_IsStandingAt( btlCtx_t *ctx, s32 group, s32 slot );
s32  Btl_FindBadOmen( btlCtx_t *ctx );
void Btl_QueueRemoval( s32 group, s32 slot );           // appends to btlRemovals
void Btl_RetargetCmd( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_SetMoveToTarget( btlCtx_t *ctx, btlUnit_t *unit, btlMove_t *move,
                    s32 group, s32 slot );       // R36: falls off its end (implicit int)
s32  Btl_GetTouchDist( btlCtx_t *ctx, s32 group, s32 slot, s32 radius );
s32  Btl_RollFastDraw( s32 id );
s32  Btl_ClearBattleStates( btlCtx_t *ctx, s32 mode );
void Btl_LoadHp( btlUnit_t *unit );
void Btl_SaveHp( btlUnit_t *unit );
void Btl_LoadMp( btlUnit_t *unit );
void Btl_SaveMp( btlUnit_t *unit );
void Btl_ClearStates( btlUnit_t *unit, s32 arg1 );
void Btl_LoadAccessoryAbilities( btlUnit_t *unit );
void Btl_LoadMonsterAbilities( btlUnit_t *unit );
void Btl_ResetAbilities( btlUnit_t *unit, s32 arg1 );
s32  Btl_TestBit( u8 *bits, s32 bit );
void Btl_FlashCritical( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_CanTakeCmd( btlCtx_t *ctx, s32 group, s32 slot, s32 kind );
s32  Btl_SetBit( btlUnit_t *unit, u8 *bits, s32 bit );           // sets bit; implicit int
void Btl_ClearBit( btlUnit_t *unit, u8 *bits, s32 bit );           // clears bit in bits
s32  Btl_TryParry( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                   s32 sure );
s32  Btl_RollCritical( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot );
s32  Btl_CalcDamage( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_ShowMastered( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_GetTargetPos( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                    VECTOR *pos );     // R36: falls off its end (implicit int)

#endif /* MAIN_BTL_TURN_H */
