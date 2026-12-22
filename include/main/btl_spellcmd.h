// btl_spellcmd.h -- what btl_spellcmd.c defines: the battle commands of the spells

#ifndef MAIN_BTL_SPELLCMD_H
#define MAIN_BTL_SPELLCMD_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the spells' battle commands by spell id (spellNames; the units'
// command action), run by Btl_RunSpellCmd; NULL: none ("Curse", "Escape", "Invisible",
// "Teleport", "Randomizer")
extern s32 (*spellCmds[110])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

// this unit's .sbss
extern u8   sleepCount;             // Btl_RunStateSpell: the party's units UST_SLEEP hit
extern u8   wasBanished[8];         // Btl_RunStateSpell: each target's UST_BANISH before the
                                    // spell (guess: 8, $gp reaches [0])

// read only by this unit's C so far (owner open). The targets a spell bounces off
// (UST_REFLECT), per target of the command (Btl_RunAttackSpell, Btl_RunStateSpell, ...)
typedef struct {
    btlUnit_t           *caster;    /* the spell's caster */
    btlUnit_t           *target;    /* a target under UST_REFLECT: the spell bounces back to the
                                       caster (Btl_TryReflect) */
} btlReflect_t;

extern btlReflect_t btlReflects[20];     // cleared by Btl_ClearReflects, set by the drivers

//
// btl_spellcmd.c
//
void Btl_ClearReflects( void );
s32  Btl_RunAttackSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                         btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                         btlSlotFn_t slotFn );
void Btl_StartAwaken( btlCtx_t *ctx );
void Btl_WakeParty( btlCtx_t *ctx );
s32  Btl_RunStateSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                        btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                        btlActFn_t act2, s32 flags );
s32  Btl_RunDrainSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                        btlUnitFn_t start, btlActFn_t act, btlSlotFn_t slotFn );
s32  Btl_RunSupportSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                          btlUnitFn_t start, btlActFn_t act, s32 all );
s32  Btl_SpellCmdShield( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdProtect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSuction( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdHide( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdHeal( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdAwaken( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdField( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdBlow( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdRage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdReflect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdAirScreen( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdQuick( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdBreak( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdArmDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSlowDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSleep( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdAnalyze( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdDispell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdPrison( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdFlash( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdBlast( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdFlame( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdConfusion( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdValkyrie( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSpark( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSilence( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdVortex( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdLifeGuard( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdHyper( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdHiRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdHiHeal( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdRestore( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdCounterUp( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdAntiMagic( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdBomb( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  func_8008DD28( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSoulGuard( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdLockState( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdDummyDoll( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSaint( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdLifeDrain( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdBanish( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdRainbow( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdDarkness( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdMpDrain( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdLuckyShot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdGrandBomb( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdGrandSol( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdBladeGale( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdGenocide( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdBoltBreak( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdTheEnd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdColdTask( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdSuperHero( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_SpellCmdAilment( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunSpellCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_IsAnimAt( btlObj_t *obj, s32 frame );

#endif /* MAIN_BTL_SPELLCMD_H */
