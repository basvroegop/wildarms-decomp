// btl_spellcmd.h -- what btl_spellcmd.c defines: the battle effects, the light and colour moves,
// and the battle commands of the ARMs, the Fast Draws and the spells

#ifndef MAIN_BTL_SPELLCMD_H
#define MAIN_BTL_SPELLCMD_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the spells' battle commands by spell id (spellNames; the units'
// command action), run by Btl_RunSpellCmd; NULL: none ("Curse", "Escape", "Invisible",
// "Teleport", "Randomizer")
extern s32 (*spellCmds[110])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

// this unit's .data (still asm): the effect handlers by kind (Btl_RunEffects; kinds 6 and 7 none)
extern void (*btlEffectFns[8])( btlCtx_t *ctx, btlEffect_t *rec );

// the battle commands of the ARMs and the Fast Draws (Btl_RunArmCmd, Btl_RunFastDrawCmd): a
// driver, its flags and three callbacks, which the drivers call on a target with a fourth
// argument (0, or 4)
typedef void (*btlSkillActFn_t)( btlCtx_t *ctx, btlUnit_t *unit,
                                 btlUnit_t *target, s32 arg3 );
typedef s32 (*btlSkillCmdFn_t)( btlCtx_t *ctx, btlUnit_t *unit,
                                btlObj_t *obj, s32 flags, btlSkillActFn_t act,
                                btlSkillActFn_t act2, btlSkillActFn_t act3 );

typedef struct {
    btlSkillCmdFn_t     run;        /* the driver: Btl_ArmShot, Btl_FastDrawTrickster, ... */
    s32                 flags;      /* the driver's flags, e.g. 0x800, 0x2000 */
    btlSkillActFn_t     act;
    btlSkillActFn_t     act2;
    btlSkillActFn_t     act3;
} btlSkillCmd_t;

// this unit's .data (still asm)
extern s32            wildBunchFrames[4];  // the record's frames for the steps of Btl_ArmWildBunch
extern btlSkillCmd_t  armCmds[8];         // by ARM id (armNames): Rudy's ARM commands
extern btlSkillCmd_t  fastDrawCmds[16];   // by Fast Draw kind (fastDrawNames): Jack's
extern s32            tricksterFrames[3][6]; // of Btl_FastDrawTrickster's steps (-1: none)

// this unit's .sdata
extern CVECTOR objLightColor;           // of Btl_SetObjAbsorbLight, Btl_SetObjPlainLight
extern s32  armHoldFrames;          // frames the ARM's animation is still held, -1 to the end
                                    // (Btl_ArmShot, Btl_ArmRocket)
extern s32  aimPitch;                   // Btl_AimAtTarget: the pitch to the target, 0..7
extern s32  bazookaFrames[2];
extern s32  sonicBusterFrames[2];

// this unit's .sbss
extern s16  meteorDiveFrame;
extern s16  meteorDiveLen;
extern s32  D_800D2CC4;             // cleared by Btl_FastDrawTrickster
extern u8   sleepCount;             // Btl_RunStateSpell: the party's units UST_SLEEP hit
extern u8   wasBanished[8];         // Btl_RunStateSpell: each target's UST_BANISH before the
                                    // spell (guess: 8, $gp reaches [0])

// this unit's .bss (still asm)
extern s32  tricksterSlots[8];      // the target slots Btl_FastDrawTrickster hits, -1 for none
// the command's own target while a Fast Draw goes through a group: "Blast Charge" is weaker on the
// others (Btl_UseFastDraw, btl_uppereffect). .sbss commons this unit reaches through $gp (invented,
// R7)
extern s16  mainTargetGroup;
extern s16  mainTargetSlot;

// a CLUT entry: a 15-bit colour, and a CLUT row with its VRAM rect (Btl_UpdateObjTints)
typedef union {
    u16 raw;
    struct {
        u16 r : 5;
        u16 g : 5;
        u16 b : 5;
        u16 stp : 1;
    } c;
} clutColour_t;

typedef struct {
    RECT                rect;
    clutColour_t        clut[256];
} clutRow_t;

// Where an ARM's muzzle is, from its bearer (Btl_AimAtTarget; invented names, R7)
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 radius;                     /* the arm's length: the muzzle turns on it by the pitch */
} armMuzzle_t;

// this unit's .data (still asm). By how the ARM is held: 0 animation 9, 1 animation 10 (flag 0x800
// of Btl_ArmShot and Btl_ArmRocket)
extern VECTOR           muzzlePos;          // Btl_AimAtTarget's result, from the unit's place: the
                                            // shots of cdef00 and cdef01 start there
extern armMuzzle_t      armMuzzles[2];
extern u8               armFireFrames[2][8]; // by aimPitch: the frame the ARM fires at

// read only by this unit's C so far (owners open). The targets a spell bounces off
// (UST_REFLECT), per target of the command (Btl_RunAttackSpell, Btl_RunStateSpell, ...)
typedef struct {
    btlUnit_t           *caster;    /* the spell's caster */
    btlUnit_t           *target;    /* a target under UST_REFLECT: the spell bounces back to the
                                       caster (Btl_TryReflect) */
} btlReflect_t;

extern s32  psychoCrackFrames[3];   // of Btl_FastDrawPsychoCrack's attack (.data, asm)
extern s32  meteorDiveFrames[3];    // of Btl_FastDrawMeteorDive's attack (.data, asm)
extern btlReflect_t btlReflects[20];     // cleared by Btl_ClearReflects, set by the drivers
extern s32  armHits[4];             // hits per unit of a group (Btl_ArmRocket), for Btl_FireArm

//
// btl_spellcmd.c
//
s32  Btl_StartEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries );
void Btl_MoveEffectEntries( btlCtx_t *ctx, btlEffect_t *rec, s32 flag ); // ctx unused
void Btl_EffectMove( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectMoveFromUnit( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectSpin( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectTrail( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_Sway( s32 n );
void Btl_EffectRise( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectCircle( btlCtx_t *ctx, btlEffect_t *rec );                 // ctx unused
s32  Btl_EmitEffects( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *src,
                      s32 n );
s32  Btl_RunEffects( btlCtx_t *ctx );            // falls off its end
s32  Btl_StartUnitEffect( btlCtx_t *ctx, btlUnit_t *unit );                  // falls off its end
void Btl_SetFieldColor( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative );
void Btl_ReturnFieldColor( btlCtx_t *ctx, s32 frames );
void Btl_StepFieldColor( btlCtx_t *ctx );
void Btl_SetLightColor( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative,
                        s32 kind );
void Btl_ReturnLightColor( btlCtx_t *ctx, s32 frames, s32 kinds );
void Btl_StepLightColor( btlCtx_t *ctx );
void Btl_SetObjTint( btlCtx_t *ctx, s32 id, s32 mode, s32 n );          // ctx unused
void Btl_UpdateObjTints( btlCtx_t *ctx );          // guess: ctx unused; Btl_Draw passes it
void Btl_ResetObjColors( btlObj_t *obj );
void Btl_SetObjLight( btlObj_t *obj, MATRIX colours, CVECTOR colour );
void Btl_SetObjAbsorbLight( btlObj_t *obj );
void Btl_SetObjPlainLight( btlObj_t *obj );
void Btl_ClearObjLight( btlObj_t *obj );
void Btl_AimAtTarget( btlCtx_t *ctx, btlUnit_t *unit, s32 kind );
s32  Btl_ArmShot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                  btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmRocket( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                    btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmTwinOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                      btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmBazooka( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                     btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmWildBunch( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                       btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  func_8008A668( s32 arg0, s32 arg1, s32 arg2, s32 arg3 );
s32  Btl_RunArmCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_FastDrawPsychoCrack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                              btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawMeteorDive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                             btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawHealBlade( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                            btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawSonicBuster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                              btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawTrickster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                            btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_RunFastDrawCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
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
