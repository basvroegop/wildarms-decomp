// game_spell.h -- what game_spell.c defines: the spell handlers and casting

#ifndef MAIN_GAME_SPELL_H
#define MAIN_GAME_SPELL_H

#include "common.h"
#include "main/game_tables.h"
#include "main/btl_local.h"

// A spell handler (the table spellFns, by spell id: spellNames; invented names, R7): casts spell
// id on unit (NULL from the menus, Game_CastSpell); arg2, arg3 are mode and target, or the
// target's group and slot (Btl_CastSpell); 1 in battle
typedef s32 (*spellFn_t)( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );

extern spellFn_t        spellFns[];         // .data (still asm): by spell id, NULL for the
                                            // spells only enemies cast

//
// game_spell.c
//

/* ===== Spells: the handlers of the spell table and casting ===== */
spellDef_t *Game_GetSpellDef( s32 id );
s32  Game_IsSpellUsable( s32 id );
s32  Game_GetSpellTarget( s32 id );
s32  Game_CanCastSpell( s32 id );
s32  Game_PaySpell( spellDef_t *e );
s32  Btl_AddHp( btlUnit_t *unit, s32 n );
s32  Spell_Curse( btlUnit_t *unit, s32 id );
s32  Spell_Escape( btlUnit_t *unit, s32 id );
s32  Spell_Invisible( btlUnit_t *unit, s32 id );
s32  Spell_Shield( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Protect( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Suction( btlUnit_t *unit, s32 id );
s32  Spell_Hide( btlUnit_t *unit );
s32  Spell_Awaken( btlUnit_t *unit, s32 id );
s32  Spell_Field( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_DarkBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_LightBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Rage( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Reflect( btlUnit_t *unit, s32 id );
s32  Spell_AirScreen( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Quick( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_ArmDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_SlowDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Sleep( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Spell_Analyze( void );
void Btl_ClearBoosts( btlUnit_t *unit );            // clears a fixed set of the unit's state bits
s32  Spell_Dispell( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Spell_Prison( btlUnit_t *unit, s32 id );
s32  Spell_Flash( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Confusion( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Spell_Silence( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_LifeGuard( btlUnit_t *unit );
s32  Spell_Hyper( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_CounterUp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_AntiMagic( btlUnit_t *unit, s32 id );
s32  Spell_Bomb( btlUnit_t *unit );
s32  Spell_SoulGuard( btlUnit_t *unit, s32 id );
s32  Spell_LockState( btlUnit_t *unit, s32 id );
s32  Spell_DummyDoll( btlUnit_t *unit );
s32  Spell_Eraser( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_LifeDrain( btlUnit_t *unit, s32 id, s32 group );
s32  Spell_Banish( btlUnit_t *unit, s32 id );
s32  Spell_MpDrain( btlUnit_t *unit, s32 id, s32 group );
s32  Spell_Attack( btlUnit_t *unit );
s32  Spell_TryState( btlUnit_t *unit, s32 id, s32 mode );
s32  Spell_Poison( btlUnit_t *unit, s32 id );
s32  Spell_Nullify( btlUnit_t *unit, s32 id );
s32  Spell_SleepState( btlUnit_t *unit, s32 id );
s32  Spell_ConfusionState( btlUnit_t *unit, s32 id );
s32  Spell_Amnesia( btlUnit_t *unit, s32 id );
s32  Spell_Disease( btlUnit_t *unit, s32 id );
s32  Spell_SilenceState( btlUnit_t *unit, s32 id );
s32  Spell_BadOmen( btlUnit_t *unit, s32 id );
s32  Spell_Heavy( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
void Spell_DownState( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Game_CastSpell( void );          // Game_UseItem for the battle handlers
s32  Btl_IsMagicBlocked( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_CastSpell( btlCtx_t *ctx );            // the last handler's result (the callers drop it)
s32  Spell_AbsorbMp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );

#endif /* MAIN_GAME_SPELL_H */
