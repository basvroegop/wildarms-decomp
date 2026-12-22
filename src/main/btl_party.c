// btl_party.c -- the party's unit handlers (partyHandlers) and their dispatcher: commands, hits,
// skills, items, Guardians
// Starts at file offset 0x712B4 of WILDARMS.EXE, formerly 712B4.c. Lane 137 added the dispatcher at
// its end, until then the start of btl_monster.c (a reading choice), see reports/units.md, section
// 11. The file name is invented (R7).

#define BATTLE_MENU_RING_AS_FIELDS /* decision N: see btl_menu.h */
#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <memory.h>
#include <rand.h>

// BUG: this unit was compiled against the loose field battleMenuRingSound (the sound field sound of
// the battle-menu record battleMenuRing), not the record (decision N in AGENTS.md): only a scalar
// of its own gives retail's store order in Btl_PartyAim and Btl_MonsterStartSkill (GCC's alias
// rule, a fixed scalar against a varying struct reference)
extern s16              battleMenuRingSound; // RULE-EXCEPTION: R2, decision N (see above)

s8  savedBattleView = -1;                  /* -1: none */

s32 *attackFrames;                    /* .sbss: this unit reaches them through $gp */
s32 attackSound;
s8  forceStartKind;
s32 guardianFrame;

/* ===== Helpers: absorbed spells, a place around a unit, down ===== */

/*
================
Btl_AbsorbsSpell

1 when spell id is absorbable (spellDef_t.absorbable) and the unit of group and slot has
UST_SUCTION or ABIL_ABSORB_MAGIC: game_spell's Btl_CastSpell then turns the spell into MP for it
(Spell_AbsorbMp) (invented name, R7)
================
*/
s32 Btl_AbsorbsSpell( btlCtx_t *ctx, s32 group, s32 slot, s32 id )
{
    btlUnit_t           *unit;
    s32                 ret;

    ret = 0;
    if ( spellDefs[id].absorbable ) {
        unit = &ctx->groups.group[group].unit[slot];
        if ( Btl_TestBit( unit->stateBits, UST_SUCTION )
             || Btl_TestBit( unit->abilities, ABIL_ABSORB_MAGIC ) ) {
            ret = 1;
        }
        return ret;
    }
    return 0;
}

/*
================
Btl_PosAround

out = base plus a step on the x/z plane in the direction angle + turn, of length
Btl_SizeKindShotDist( kind ) / 256 * scale / 4096 (by the unit's size kind): btl_shot puts the
camera's eye around a unit with it (invented name, R7)
================
*/
// RULE-EXCEPTION: R25, a K&R definition of the declaration without a parameter list (btl_party.h)
void Btl_PosAround( out, base, angle, kind, turn, scale )
    VECTOR *out;
    VECTOR *base;
    s16 angle;
    u8 kind;
    s32 turn;
    s32 scale;
{
    s32 len;
    s32 dir;

    len = Btl_SizeKindShotDist( kind ) / 256;
    dir = turn + angle;
    out->vx = -( rsin( dir ) * len / 4096 * scale );
    out->vz = -( rcos( dir ) * len / 4096 * scale );
    out->vx = base->vx + out->vx;
    out->vz = base->vz + out->vz;
}

/*
================
Btl_SetDown

The unit is down: its states cleared (Btl_ClearStates mode 6), UST_DOWN set and flag 0x200
(invented name, R7)
================
*/
void Btl_SetDown( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearStates( unit, 6 );
    Btl_SetBit( unit, unit->stateBits, UST_DOWN );
    unit->flags |= 0x200;
}

/* ===== The party's unit handlers (partyHandlers, UNITH_*): a command ===== */

/*
================
Btl_PartyIdle

UNITH_IDLE (invented name, R7): Btl_ResetPartyPose when the model's next animation is 4 and the
unit still stands (Btl_IsStandingAt); the unit stays idle
================
*/
s32 Btl_PartyIdle( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( obj->anim.next == 4 && Btl_IsStandingAt( ctx, ctx->group, ctx->slot ) ) {
        Btl_ResetPartyPose( ctx, ctx->slot );
    }
    unit->step = 0;
    unit->handler = UNITH_IDLE;
    return 0;
}

/*
================
Btl_PartyStart

UNITH_START, where Btl_StartCmd starts an attack or a skill (invented name, R7). Step 0:
Btl_RetargetCmd when the target no longer stands (not for group -2 or GROUP_PARTY). Step 1: a
skill command with flag 0x40 or 0x400 waits for btlEffectsLeft (step 2) and goes on to
UNITH_RUN_SKILL; the others to UNITH_AIM
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyStart( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( unit->cmd->targetGroup != -2 && unit->cmd->targetGroup != GROUP_PARTY
             && !Btl_IsStandingAt( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot ) ) {
            Btl_RetargetCmd( ctx, unit );
        }
        break;
    case 1:
        if ( ( unit->flags & 0x440 ) && unit->cmd->kind == CMD_SKILL ) {
            unit->step++;
        } else {
            unit->step = 0;
            unit->handler = UNITH_AIM;
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step = 0;
            unit->handler = UNITH_RUN_SKILL;
        }
        break;
    }
}

/*
================
Btl_PartyAim

UNITH_AIM (invented name, R7). Step 0 turns the unit to its target (Btl_SetMoveToTarget into a
move of its own; a plain attack under UST_CONFUSION, at 75 in 100, goes to another target:
flag 0x2, Btl_PickConfusedSpot) and sets its move up; not for CMD_ITEM. Step 1, with a Force command
paid for (forceCost), plays its start sequence forceStartKind (forceStartKinds, by party slot
and Force): BTL_MSG_FORCE, Btl_PickUnitShot, the sound and the animation; else step 4. Step 2 waits
for the animation, then runs the sequence on the command's targets: the battle overlay's
(cdef04) func_8017C000 ("ARM Lock On"; Btl_FxLockOn there, but the address is another function in
other overlays) or Btl_FxFuryShot ("Fury Shot") on each, Btl_ForceRings for Jack's, Btl_FxMystic
for "Mystic". Step 3 waits for that; step 4 hands on by the command: UNITH_ATTACK,
UNITH_SKILL or UNITH_USE_ITEM
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyAim( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlMove_t           move;
    btlGroup_t          *group;
    btlUnit_t           *target;
    s32                 i;
    s32                 j;
    s32                 next;
    s32                 k;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( unit->cmd->kind == CMD_ITEM ) {
            break;
        }
        Btl_SetMoveToTarget( ctx, unit, &move, unit->cmd->targetGroup, unit->cmd->targetSlot );
        if ( unit->cmd->kind == CMD_ATTACK && Btl_TestBit( unit->stateBits, UST_CONFUSION )
             && Btl_Chance( 100, 75 ) ) {
            unit->flags |= 0x2;
            Btl_PickConfusedSpot( ctx, unit, &move );
        }
        // RULE-EXCEPTION: R25, no declaration in scope (btl_model.h): the result is stored as an int
        obj->view.rot.vy = Btl_AngleTo( unit->move.pos.vz, unit->move.pos.vx,
                                             move.pos.vz, move.pos.vx );
        unit->move.from = unit->move.pos;
        unit->move.to = move.pos;
        unit->move.to.vy = 0;
        break;
    case 1:
        next = 4;
        if ( !( unit->flags & 0x4 ) && unit->force != 0 && unit->forceCost != 0 ) {
            forceStartKind = forceStartKinds[ctx->slot][unit->force - 1];
            if ( forceStartKind != 0 ) {
                battleMenuRingSound = -1;
                if ( forceStartKind > 0 ) {
                    Btl_LoadForceFiles( (s32)ctx, ctx->slot, unit->force - 1, AFMODE_START );
                }
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                // (btl_unit.h)
                Btl_ShowMessage( BTL_MSG_FORCE, 0, ctx->slot, unit->force - 1, 0, 0 );
                Btl_PickUnitShot( ctx, unit );
                switch ( abs( forceStartKind ) ) {
                case 1:
                case 4:
                    battleMenuRingSound = 0x3E;
                    Btl_CamToCmdTarget( ctx, unit );
                    Btl_PlayAnim( ctx, unit->objId, 0, 4 );
                    break;
                case 2:
                    battleMenuRingSound = 0x47;
                    Btl_PlayAnim( ctx, unit->objId, 3, 4 );
                    break;
                case 3:
                    Btl_PlayAnim( ctx, unit->objId, 3, 4 );
                    break;
                }
                next = 2;
            }
            Btl_UpdateGauge( unit, GAUGE_PAY );
        }
        unit->step = next;
        break;
    case 2:
        if ( forceStartKind > 0 ) {
            Btl_LoadForceFiles( (s32)ctx, ctx->slot, unit->force - 1, AFMODE_POLL );
        }
        if ( btlMsgBox.state == 0 && ( obj->anim.flags & 0x1 ) ) {
            unit->step++;
            if ( forceStartKind > 0 ) {
                Btl_LoadForceFiles( (s32)ctx, ctx->slot, unit->force - 1, AFMODE_FINISH );
            }
            Btl_ShotCircleHighNext( ctx, unit );
            Snd_Play( SND_XA | SND_HOLD );
            switch ( abs( forceStartKind ) ) {
            case 1:
            case 4:
                if ( unit->cmd->targetGroup == -1 ) {
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            target = &ctx->groups.group[k].unit[group->ids[j]];
                            if ( forceStartKind == 1 ) {
                                func_8017C000( ctx, unit, target );
                            } else {
                                Btl_FxFuryShot( ctx, unit, target );
                            }
                        }
                    }
                } else if ( unit->cmd->targetSlot == -1 ) {
                    k = unit->cmd->targetGroup;
                    group = &ctx->groups.group[k];
                    for ( j = 0; j < group->count; j++ ) {
                        target = &ctx->groups.group[k].unit[group->ids[j]];
                        if ( forceStartKind == 1 ) {
                            func_8017C000( ctx, unit, target );
                        } else {
                            Btl_FxFuryShot( ctx, unit, target );
                        }
                    }
                } else {
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                    if ( forceStartKind == 1 ) {
                        func_8017C000( ctx, unit, target );
                    } else {
                        Btl_FxFuryShot( ctx, unit, target );
                    }
                }
                break;
            case 2:
                Btl_ForceRings( unit, 0 );
                break;
            case 3:
                // BUG: target is never set on this path (retail passes whatever $s4 holds)
                Btl_FxMystic( ctx, unit, target );
                break;
            }
        }
        break;
    case 3:
        switch ( abs( forceStartKind ) ) {
        case 1:
        case 3:
        case 4:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                unit->step++;
            }
            break;
        case 2:
            if ( !Btl_ForceRings( unit, 1 ) ) {
                unit->step++;
            }
            break;
        }
        break;
    case 4:
        switch ( unit->cmd->kind ) {
        case CMD_ATTACK:
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            Btl_ShortenMove( &unit->move, unit->radius + target->radius );
            if ( unit->flags & 0x2 ) {
                Btl_ShotCircle( ctx, unit, 0 );
            } else {
                Btl_PickAttackShot( ctx, unit, target );
            }
            unit->step = 0;
            unit->handler = UNITH_ATTACK;
            break;
        case CMD_SKILL:
            unit->step = 0;
            unit->handler = UNITH_SKILL;
            break;
        case CMD_ITEM:
            unit->step = 0;
            unit->handler = UNITH_USE_ITEM;
            break;
        }
        break;
    }
}

/*
================
Btl_PartyAttack

UNITH_ATTACK, the plain attack (invented name, R7): animation 1 (5 and the second rows without
a weapon, EQUIP_WEAPON) and the frame row of the party slot (attackFrames) and its sound
(attackSound). The move starts at the row's first frame, the hit (Btl_HitTargets) comes at its
second, the move ends at its third; then UNITH_RETURN once the animation is done
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyAttack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // invented names: per slot, the frames of obj->anim.frame to start, hit and end at, and
    // the id for Snd_Play (menu_tools, the sound unit)
    s32                 frames[3][3] = { { 6, 16, 18 }, { 6, 16, 18 }, { 6, 16, 18 } };
    s32                 framesAlt[3][3] = { { 5, 14, 18 }, { 5, 14, 18 }, { 5, 14, 18 } };
    s32                 sounds[3] = { 30, 31, 32 };
    s32                 slot;
    btlUnit_t           *target;

    slot = ctx->slot;
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    switch ( unit->step ) {
    case 0:
        if ( Btl_IsCameraMoving( ctx ) ) {
            break;
        }
        unit->step++;
        if ( unit->chr->equip[EQUIP_WEAPON] < 0 ) {
            Btl_PlayAnim( ctx, unit->objId, 5, 4 );
            // BUG: keeps a pointer into this frame; the next calls rebuild the tables at the
            // same place, so the row still reads right
            attackFrames = framesAlt[slot];
            attackSound = 32;
        } else {
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
            attackFrames = frames[slot];
            attackSound = sounds[slot];
        }
        break;
    case 1:
        if ( obj->anim.frame == attackFrames[0] ) {
            unit->step++;
            unit->move.left = unit->move.frames = ( attackFrames[2] - attackFrames[0] ) * 3 / 2;
            if ( !( unit->flags & 0x2 ) ) {
                Btl_ShotOverMoveNext( ctx, unit );
                Btl_ShotAboveUnitNext( ctx, unit );
                Btl_ShotSpiralNext( ctx, unit );
                Btl_ShotCircleNext( ctx, unit );
                Btl_ShotUnitAndTargetNext( ctx, unit, target );
            }
            Snd_Play( 0x16 );
        }
        break;
    case 2:
        Btl_StepMove( &unit->move );
        if ( obj->anim.frame == attackFrames[1] ) {
            unit->step++;
            if ( unit->flags & 0x2 ) {
                break;
            }
            Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Snd_Play( attackSound );
            Btl_ShotUnitAndTargetNext( ctx, unit, target );
        }
        if ( Btl_ShotTurnDue( ctx, unit->move.left, unit->move.frames ) ) {
            Btl_ShotBesideUnitNext( ctx, unit, target );
        }
        break;
    case 3:
        if ( Btl_StepMove( &unit->move ) ) {
            break;
        }
        unit->step++;
        if ( unit->flags & 0x2 ) {
            Btl_StopCamera( ctx, 3 );
        } else {
            Btl_ShotOverMoveNext( ctx, unit );
            Btl_ShotBesideUnitNext( ctx, unit, target );
            Btl_ShotAboveUnitNext( ctx, unit );
            Btl_ShotSpiralNext( ctx, unit );
            Btl_ShotCircleNext( ctx, unit );
        }
        break;
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            unit->flags &= ~0x2;
            Btl_GainForce( unit, 2 );
            unit->step = 0;
            unit->handler = UNITH_RETURN;
        }
        break;
    }
}

/*
================
Btl_PartyReturn

UNITH_RETURN (invented name, R7): Btl_EndHide, then the unit moves back to its home in 4
frames (Btl_StepMove); then its view turned back, Btl_ResetPartyPose and UNITH_IDLE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyReturn( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        Btl_EndHide( unit, obj );
        Btl_PlayAnim( ctx, unit->objId, 0, 4 );
        Btl_SetMoveTo( &unit->move, &unit->home );
        unit->move.from = unit->move.pos;
        unit->move.frames = 4;
        unit->move.left = 4;
        unit->move.ease = 0;
    } else if ( !Btl_StepMove( &unit->move ) ) {
        Gfx_ResetViewTurn( &obj->view );
        Gfx_TurnView( &obj->view, 0, 0x800, 0 );
        Btl_ResetPartyPose( ctx, ctx->slot );
        unit->step = 0;
        unit->handler = UNITH_IDLE;
    }
}

/* ===== The party's unit handlers: a hit taken ===== */

/*
================
Btl_PartyTakeHit

UNITH_TAKE_HIT, a hit taken (invented name, R7). Once per hit (flag 0x10) Btl_TryParry, which
sets or clears flag 0x20; it is told to parry for Jack under FORCE_SONIC_VISION, for the others
while Rudy has UST_PROTECTOR, and under UST_HIDE. Without flag 0x8, an unparried hit:
Btl_RollCritical and Btl_CalcDamage; a negative hitAmount heals (its number, UNITH_DAMAGE),
else UNITH_REACT. A parried hit goes to UNITH_DODGE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyTakeHit( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 flag;

    if ( !( unit->flags & 0x10 ) ) {
        if ( ( ctx->slot == CHAR_JACK && unit->force == FORCE_SONIC_VISION )
             || ( ctx->slot != CHAR_RUDY
                  && Btl_TestBit( ctx->party->unit[CHAR_RUDY].stateBits, UST_PROTECTOR ) )
             || Btl_TestBit( unit->stateBits, UST_HIDE ) ) {
            flag = 1;
        } else {
            flag = 0;
        }
        if ( Btl_TryParry( ctx, unit, unit->hitByGroup, unit->hitBySlot, flag ) ) {
            unit->flags |= 0x20;
        } else {
            unit->flags &= ~0x20;
        }
        unit->flags |= 0x10;
    }
    if ( !( unit->flags & 0x8 ) ) {
        if ( !( unit->flags & 0x20 ) ) {
            unit->flags &= ~0x1;
            Btl_RollCritical( ctx, unit, unit->hitByGroup, unit->hitBySlot );
            unit->hitAmount = Btl_CalcDamage( ctx, unit );
            if ( unit->hitAmount < 0 ) {
                unit->hp -= unit->hitAmount;
                if ( unit->hp > unit->maxHp ) {
                    unit->hp = unit->maxHp;
                }
                Btl_SaveHp( unit );
                Btl_ShowNum( BTLNUM_HEAL, ctx->group, ctx->slot );
                unit->step = 0;
                unit->handler = UNITH_DAMAGE;
            } else {
                unit->step = 0;
                unit->handler = UNITH_REACT;
            }
        } else {
            unit->handler = UNITH_DODGE;
            unit->hits = 0;
            unit->step = 0;
            unit->flags &= ~0x10;
        }
    } else if ( unit->flags & 0x20 ) {
        unit->handler = UNITH_DODGE;
        unit->hits = 0;
        unit->step = 0;
        unit->flags &= ~0x10;
    } else {
        unit->step = 0;
        unit->handler = UNITH_REACT;
    }
}

/*
================
Btl_PartyReact

UNITH_REACT, the hit's reaction (invented name, R7). Step 0: against a monster's plain attack
(CMD_ENEMY_ATTACK) a unit with UST_DUMMY_DOLL takes Btl_Vary of twice the attacker's
STAT_ATTACK off the doll's value instead; the doll takes the blow (Btl_StartDummyDollEffect; at
0 the state goes) and the unit goes to UNITH_GO_HOME. Otherwise the hurt animation (flag 0x100,
or Rudy under UST_PROTECTOR taking a blow meant for another) and, against a plain attack, its
effects (Btl_StartHitBurst, Btl_StartElementBurst; a critical hit, flag 0x1: Btl_FlashCritical and
Btl_StartCriticalBurst). Once the animation is done: UNITH_IDLE with flag 0x8, else UNITH_DAMAGE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type, as
// Btl_PartyStartSkill)
s32 Btl_PartyReact( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // EU (cdk) keeps the same 0x40 (make eucheck: source); one move, as Btl_PartyStartSkill's.
    // R36: declared, unused
    btlMove_t           move;
    btlUnit_t           *target;

    if ( unit->step == 0 ) {
        unit->step++;
        target = &ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot];
        if ( target->cmd->kind == CMD_ENEMY_ATTACK
             && Btl_TestBit( unit->stateBits, UST_DUMMY_DOLL ) ) {
            unit->stateValues[UST_DUMMY_DOLL] -= Btl_Vary( target->stats[STAT_ATTACK] * 2, 10, 0 );
            if ( unit->stateValues[UST_DUMMY_DOLL] > 0 ) {
                Btl_StartDummyDollEffect( ctx, target, unit );
            } else {
                Btl_ClearBit( unit, unit->stateBits, UST_DUMMY_DOLL );
                Btl_StartDummyDollEffect( ctx, NULL, unit );
            }
            unit->step = 0;
            unit->handler = UNITH_GO_HOME;
            return;
        }
        if ( ( unit->flags & 0x100 )
             || ( target->cmd->kind == CMD_ENEMY_ATTACK && target->cmd->targetSlot != 0
                  && unit->slot == CHAR_RUDY && Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) ) {
            Btl_PlayAnim( ctx, unit->objId, 2, 4 );
        }
        if ( target->cmd->kind == CMD_ENEMY_ATTACK ) {
            Btl_StartHitBurst( ctx, unit );
            if ( target->attackElements ) {
                Btl_StartElementBurst( ctx, unit, target->attackElements );
            }
            if ( unit->flags & 0x1 ) {
                Btl_FlashCritical( ctx, &Btl_GetUnitMove( unit )->pos );
                Btl_StartCriticalBurst( ctx, unit );
            }
        }
    } else if ( obj->anim.flags & 0x1 ) {
        if ( unit->flags & 0x8 ) {
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        } else {
            unit->step = 0;
            unit->handler = UNITH_DAMAGE;
        }
    }
}

/*
================
Btl_PartyDamage

UNITH_DAMAGE (invented name, R7). Step 0: the damage's number (Btl_ShowNum BTLNUM_DAMAGE) unless it
heals or the unit is down, and Btl_GainForce kind 5 (not for Rudy taking a blow under
UST_PROTECTOR). Step 1 takes it off the HP (Btl_TakeDamage): at 0 UNITH_DOWN, else UNITH_COUNTER
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyDamage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;

    if ( unit->step == 0 ) {
        unit->step++;
        if ( unit->hitAmount >= 0 && !Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
            Btl_ShowNum( BTLNUM_DAMAGE, ctx->group, ctx->slot );
        }
        group = &ctx->groups.group[unit->hitByGroup];
        if ( ( group->unit + unit->hitBySlot )->cmd->targetSlot == 0
             || unit->slot != CHAR_RUDY || !Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
            Btl_GainForce( unit, 5 );
        }
    } else {
        if ( Btl_TakeDamage( ctx, unit, ctx->group, ctx->slot ) ) {
            unit->step = 0;
            unit->handler = UNITH_DOWN;
        } else {
            unit->step = 0;
            unit->handler = UNITH_COUNTER;
        }
    }
}

/*
================
Btl_PartyCounter

UNITH_COUNTER (invented name, R7). After a monster's plain attack UST_BOMB goes off: it is
cleared and the counter command (counterCmd) becomes CMD_SKILL 0x50 at the attacker (flag
0x400), from UNITH_START. Else, when Btl_TryCounter allows, "Counterattack!" (BTL_MSG_COUNTER),
then a plain attack at the attacker from UNITH_AIM (flag 0x4). Else the unit goes back to its
place and UNITH_IDLE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyCounter( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;

    if ( unit->step == 0 ) {
        group = &ctx->groups.group[unit->hitByGroup];
        if ( ( group->unit + unit->hitBySlot )->cmd->kind == CMD_ENEMY_ATTACK
             && Btl_TestBit( unit->stateBits, UST_BOMB ) ) {
            Btl_ClearBit( unit, unit->stateBits, UST_BOMB );
            unit->cmd = &unit->counterCmd;
            unit->cmd->kind = CMD_SKILL;
            unit->flags |= 0x400;
            unit->cmd->action = 0x50;
            unit->cmd->targetGroup = unit->hitByGroup;
            unit->cmd->targetSlot = unit->hitBySlot;
            unit->step = 0;
            unit->handler = UNITH_START;
        } else if ( Btl_TryCounter( ctx, unit ) ) {
            unit->step++;
            // RULE-EXCEPTION: R25, a seventh argument the callee does not read (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_COUNTER, 0, 0, 0, 0, 0, 0 );
        } else {
            Btl_ResetPartyPose( ctx, ctx->slot );
            Btl_SetMovePos( &unit->move, &unit->home );
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
    } else {
        unit->cmd = &unit->counterCmd;
        unit->cmd->kind = CMD_ATTACK;
        unit->cmd->targetGroup = unit->hitByGroup;
        unit->cmd->targetSlot = unit->hitBySlot;
        unit->step = 0;
        unit->handler = UNITH_AIM;
        unit->flags |= 0x4;
    }
}

/*
================
Btl_PartyDodge

UNITH_DODGE, a parried hit (invented name, R7). When the attacker aimed at another member than
Rudy and Rudy has UST_PROTECTOR: the unit steps back in 4 frames and hands Rudy UNITH_PROTECT for
the hit; it comes back when Rudy is idle again (or has state 44). Otherwise as btl_monster's
Btl_MonsterDodge: off in 4 frames, back with "miss" (hitAmount -1, Btl_ShowNum BTLNUM_MISS) when
the attacker reaches UNITH_RETURN, then UNITH_COUNTER
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyDodge( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlGroup_t *party;

    group = &ctx->groups.group[unit->hitByGroup];
    party = ctx->party;
    if ( ( group->unit + unit->hitBySlot )->cmd->targetSlot != 0
         && Btl_TestBit( party->unit[0].stateBits, UST_PROTECTOR ) ) {
        if ( unit->step == 0 ) {
            unit->step++;
            unit->move.from = unit->move.pos;
            unit->move.to = unit->move.pos;
            unit->move.to.vy = 0;
            unit->move.to.vz -= 0x5000;
            party->unit[0].step = 0;
            party->unit[0].handler = UNITH_PROTECT;
            party->unit[0].hitBySlot = ctx->slot;
            party->unit[0].hitByGroup = ctx->group;
            unit->move.frames = 4;
            unit->move.left = 4;
        } else {
            Btl_StepMove( &unit->move );
            if ( party->unit[0].handler == UNITH_IDLE
                 || Btl_TestBit( party->unit[0].stateBits, 44 ) ) {
                unit->move.pos = unit->move.from;
                unit->step = 0;
                unit->handler = UNITH_IDLE;
                unit->flags &= ~0x20;
            }
        }
    } else if ( unit->step == 0 ) {
        unit->step++;
        unit->move.from = unit->move.pos;
        unit->move.to = unit->move.pos;
        unit->move.to.vy = 0;
        unit->move.to.vx -= 0x2800;
        unit->move.to.vz -= 0x2800;
        Gfx_TurnView( &obj->view, 0, 0x200, 0 );
        unit->move.frames = 4;
        unit->move.left = 4;
        Btl_GainForce( unit, 7 );
    } else {
        Btl_StepMove( &unit->move );
        if ( ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot].handler == UNITH_RETURN ) {
            unit->hitAmount = -1;
            Btl_ShowNum( BTLNUM_MISS, ctx->group, ctx->slot );
            unit->move.pos = unit->move.from;
            Gfx_TurnView( &obj->view, 0, -0x200, 0 );
            unit->handler = UNITH_COUNTER;
            unit->step = 0;
            unit->flags &= ~0x20;
        }
    }
}

/*
================
Btl_PartyDown

UNITH_DOWN, HP 0 (invented name, R7). Step 0, once Btl_CountNums has no number left: "Life
Guard" (UST_LIFE_GUARD) or an accessory with ABIL_SACRIFICE ("<item> takes the blow!", the
accessory used up) brings the unit back with three times its STAT_VITALITY; else it falls
(Btl_SetDown; Rudy under UST_PROTECTOR first back at his place, keeping UST_PROTECTOR and state
44), animation 4 and Btl_CamCloseIn. Steps 1 and 2 wait for the animation and btlMsgBox, then
UNITH_IDLE (UNITH_GO_HOME under UST_PROTECTOR)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    switch ( unit->step ) {
    case 0:
        if ( Btl_CountNums( ctx ) ) {
            break;
        }
        if ( Btl_TestBit( unit->stateBits, UST_LIFE_GUARD ) ) {
            Btl_ClearBit( unit, unit->stateBits, UST_LIFE_GUARD );
            Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
            unit->hitAmount = unit->stats[STAT_VITALITY] * 3;
            unit->hp = ( unit->maxHp < unit->hitAmount ) ? unit->maxHp : unit->hitAmount;
            Btl_SaveHp( unit );
            Btl_ShowNum( BTLNUM_HEAL, ctx->group, ctx->slot );
            unit->step++;
        } else if ( Btl_TestBit( unit->abilities, ABIL_SACRIFICE ) ) {
            Btl_ClearBit( unit, unit->abilities, ABIL_SACRIFICE );
            Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
            unit->hitAmount = unit->stats[STAT_VITALITY] * 3;
            unit->hp = ( unit->maxHp < unit->hitAmount ) ? unit->maxHp : unit->hitAmount;
            Btl_SaveHp( unit );
            Btl_ShowNum( BTLNUM_HEAL, ctx->group, ctx->slot );
            // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_TAKES_BLOW, 0, unit->chr->equip[EQUIP_ACCESSORY], 0, 0, 0 );
            unit->chr->equip[EQUIP_ACCESSORY] = -1;
            unit->step++;
        } else {
            if ( Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
                Btl_ResetPartyPose( ctx, ctx->slot );
                Btl_SetMovePos( &unit->move, &unit->home );
                Btl_SetDown( ctx, unit );
                Btl_SetBit( unit, unit->stateBits, UST_PROTECTOR );
                Btl_SetBit( unit, unit->stateBits, 44 );
            } else {
                Btl_SetDown( ctx, unit );
            }
            Btl_PlayAnim( ctx, unit->objId, 4, 4 );
            Btl_CamCloseIn( ctx, unit, 0x40 );
        }
        unit->step++;
        break;
    case 1:
    case 2:
        if ( ( obj->anim.flags & 0x1 ) && btlMsgBox.state == 0 ) {
            if ( unit->step == 1 ) {
                Btl_SetDown( ctx, unit );
            }
            if ( Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
                unit->step = 0;
                unit->handler = UNITH_GO_HOME;
            } else {
                unit->step = 0;
                unit->handler = UNITH_IDLE;
            }
        }
        break;
    }
}

/* ===== The party's unit handlers: skills and items ===== */

/*
================
Btl_SetRandomAttack

Makes cmd a plain attack (CMD_ATTACK) on a unit at random: a negative group (or GROUP_PARTY) becomes
one of ctx's groups, a negative slot one of that group's units. For UST_CONFUSION (game_spell,
btl_uppereffect) and a Fast Draw that failed (invented name, R7)
================
*/
void Btl_SetRandomAttack( btlCtx_t *ctx, btlCmd_t *cmd )
{
    s32 group;
    s32 slot;
    s32 r;

    cmd->kind = CMD_ATTACK;
    cmd->action = 0;
    if ( cmd->targetGroup < 0 || cmd->targetGroup == GROUP_PARTY ) {
        r = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
        group = ctx->groups.ids[r];
    } else {
        group = cmd->targetGroup;
    }
    if ( cmd->targetSlot < 0 ) {
        r = ctx->groups.group[group].count != 0 ? rand() % ctx->groups.group[group].count : 0;
        slot = ctx->groups.group[group].ids[r];
    } else {
        slot = cmd->targetSlot;
    }
    cmd->targetGroup = group;
    cmd->targetSlot = slot;
}

/*
================
Btl_PartyStartSkill

UNITH_SKILL, a skill's start, by party slot (ctx->slot; invented name, R7). Rudy: the ARM's name
(BTL_MSG_SKILL), its sound, a move of 3 frames, then UNITH_RUN_SKILL once btlMsgBox is done.
Jack: a Fast Draw of his list with an id of 0x10 or more must first come off (Btl_RollFastDraw;
if not, its name and, unless UST_NULLIFY or UST_SLEEP clears the commands, a random attack,
Btl_SetRandomAttack, through Btl_StartCmd); then its name (kind 0xB: 0x20 when a unit of the
group has UST_NULLIFY) and the id's high bits go. Step 1: "Not enough MP!" (BTL_MSG_NO_MP)
against Jack's MP, "Silenced!" under UST_SILENCE (step 2 ends the command); else the move to
the target and UNITH_RUN_SKILL. Cecilia: under FORCE_MYSTIC straight on; else the spell's name,
animation 9 and the cast at frame frames[0] (Btl_StartAbsorbableCastRing for an absorbable spell,
else Btl_StartCastRing), then the cost (SPELL_RANDOMIZER's under UST_RANDOMIZER) against her MP and
UST_SILENCE as Jack's, Btl_PaySpell and UNITH_RUN_SKILL
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyStartSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // decision B2: Btl_MonsterAim (btl_monster) uses it at sp+0x18, the same slot among its locals
    btlMove_t           move;       // R36: declared, unused
    s32                 frames[3] = { 3, 0x1C, 0x19 };
    btlCmd_t            *cmd;
    btlUnit_t           *target;
    s32                 kind;
    s32                 group;
    s32                 k;
    s32                 i;
    s32                 msg;
    s32                 id;
    s32                 dist;
    s32                 cost;

    switch ( ctx->slot ) {
    case 0:
        if ( unit->step == 0 ) {
            unit->step++;
            battleMenuRingSound = (s8)Btl_GetArmDef( unit->cmd->action )->sound;
            Btl_LoadActionFiles( (s32)ctx, AFILES_ARM, unit->cmd->action, AFMODE_START );
            Btl_ShotOverMove( ctx, &unit->move, 3 );
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
            // (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_SKILL, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
            btlMsgBox.timer = 20;
        } else if ( btlMsgBox.state == 0 ) {
            Btl_LoadActionFiles( (s32)ctx, AFILES_ARM, unit->cmd->action, AFMODE_FINISH );
            unit->step = 0;
            unit->handler = UNITH_RUN_SKILL;
        } else {
            Btl_LoadActionFiles( (s32)ctx, AFILES_ARM, unit->cmd->action, AFMODE_POLL );
        }
        break;
    case 1:
        switch ( unit->step ) {
        case 0:
            unit->step++;
            if ( gameState.fastDraws[unit->cmd->entry].id >= 0x10 ) {
                if ( !Btl_RollFastDraw( unit->cmd->action ) ) {
                    goto miss;
                }
                unit->cmd->arg = 1;
            }
            battleMenuRingSound = (s8)Btl_GetFastDrawDef( unit->cmd->action & 0xF )->sound;
            Btl_LoadActionFiles( (s32)ctx, AFILES_FAST_DRAW, unit->cmd->action & 0xF,
                                 AFMODE_START );
            if ( unit->cmd->action == 0xB ) {
                kind = 0xB;
                group = unit->cmd->targetGroup;
                for ( i = 0; i < ctx->groups.group[group].count; i++ ) {
                    k = ctx->groups.group[group].ids[i];
                    target = &ctx->groups.group[group].unit[k];
                    if ( Btl_TestBit( target->stateBits, UST_NULLIFY ) ) {
                        kind = 0x20;
                        break;
                    }
                }
            } else {
                kind = gameState.fastDraws[unit->cmd->entry].id;
            }
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
            // (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_SKILL, 0, ctx->slot, kind, 0, 0, 0 );
            btlMsgBox.timer = 20;
            gameState.fastDraws[unit->cmd->entry].id &= 0xF;
            unit->cmd->action &= 0xF;
            break;
        miss:
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
            // (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_SKILL, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
            btlMsgBox.timer = 20;
            if ( Btl_TestBit( unit->stateBits, UST_NULLIFY )
                 || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
                Btl_ClearCmds( 0, unit->group, unit->slot );
            } else {
                Btl_SetRandomAttack( ctx, unit->cmd );
            }
            Btl_StartCmd( ctx, unit, unit->cmd->kind );
            break;
        case 1:
            if ( btlMsgBox.state == 0 ) {
                Btl_LoadActionFiles( (s32)ctx, AFILES_FAST_DRAW, unit->cmd->action, AFMODE_FINISH );
                if ( gameState.chars[CHAR_JACK].mp - gameState.fastDraws[unit->cmd->entry].cost
                     < 0 ) {
                    msg = BTL_MSG_NO_MP;
                } else if ( Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
                    msg = BTL_MSG_SILENCED;
                } else {
                    cmd = unit->cmd;
                    if ( cmd->action == 0 || cmd->action == 5 ) {
                        target = &ctx->groups.group[cmd->targetGroup].unit[cmd->targetSlot];
                        dist = unit->radius + target->radius;
                        Btl_ShortenMove( &unit->move, dist );
                        Btl_PickFastDrawShot( ctx, unit, target );
                    } else {
                        dist = Btl_GetTouchDist( ctx, cmd->targetGroup, cmd->targetSlot,
                                              unit->radius );
                        Btl_ShortenMove( &unit->move, dist );
                        Btl_ShotOverMove( ctx, &unit->move, dist / 20 );
                    }
                    unit->step = 0;
                    unit->handler = UNITH_RUN_SKILL;
                    break;
                }
                unit->step++;
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                // (btl_unit.h)
                Btl_ShowMessage( msg, 0, 0, 0, 0, 0 );
                battleMenuRingSound = -1;
            } else {
                Btl_LoadActionFiles( (s32)ctx, AFILES_FAST_DRAW, unit->cmd->action, AFMODE_POLL );
            }
            break;
        case 2:
            if ( btlMsgBox.state == 0 ) {
                unit->step = 0;
                unit->handler = UNITH_IDLE;
            }
            break;
        }
        break;
    case 2:
        switch ( unit->step ) {
        case 0:
            unit->step++;
            if ( unit->force == FORCE_MYSTIC ) {
                battleMenuRingSound = (s8)Game_GetSpellDef( unit->cmd->action )->sound;
                Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_START );
                Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_FINISH );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
                Btl_ShowMessage( BTL_MSG_SKILL, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
                Btl_PlayAnim( ctx, unit->objId, 9, 4 );
                Btl_PickMagicShot( ctx, unit );
                battleMenuRingSound = (s8)Game_GetSpellDef( unit->cmd->action )->sound;
                Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_START );
            }
            break;
        case 1:
            Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_POLL );
            if ( obj->anim.frame == frames[0] ) {
                unit->step++;
                if ( spellDefs[unit->cmd->action].absorbable ) {
                    Btl_StartAbsorbableCastRing( ctx, unit );
                } else {
                    Btl_StartCastRing( ctx, unit );
                }
            }
            break;
        case 2:
            if ( btlEffectsLeft <= 0 && ( obj->anim.flags & 0x1 ) ) {
                btlEffectsLeft = 0;
                if ( unit->force != FORCE_MYSTIC || unit->slot != CHAR_CECILIA ) {
                    id = Btl_TestBit( unit->stateBits, UST_RANDOMIZER ) ? SPELL_RANDOMIZER
                                                                         : unit->cmd->action;
                    cost = spellDefs[id].cost;
                    if ( gameState.chars[CHAR_CECILIA].mp - cost < 0 ) {
                        unit->step++;
                        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                        Btl_ShowMessage( BTL_MSG_NO_MP, 0, 0, 0, 0, 0 );
                        battleMenuRingSound = -1;
                        break;
                    }
                    if ( Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
                        unit->step++;
                        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                        Btl_ShowMessage( BTL_MSG_SILENCED, 0, 0, 0, 0, 0 );
                        battleMenuRingSound = -1;
                        break;
                    }
                }
                Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_FINISH );
                Btl_PaySpell( ctx, unit );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_POLL );
            }
            break;
        case 3:
            if ( btlMsgBox.state == 0 ) {
                Btl_ResetPartyPose( ctx, unit->slot );
                unit->step = 0;
                unit->handler = UNITH_IDLE;
            }
            break;
        }
        break;
    }
}

/*
================
Btl_RunSkillCmd

UNITH_RUN_SKILL: by party slot (ctx->slot; Cecilia's for flag 0x40 or 0x400) Btl_RunArmCmd,
Btl_RunFastDrawCmd or Btl_RunSpellCmd; a result of 2 from the first two goes to UNITH_RETURN.
Once it is done, the view turns back and the unit goes to UNITH_IDLE (UNITH_GO_HOME with flag
0x400, UST_BOMB's counter)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_RunSkillCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // decision Q: 17 effect entries; EU (cdk) keeps the same 0x440 (make eucheck: source)
    btlEffectEntry_t        entries[17];           // R36: declared, unused
    s32                     group;
    s32                     done;

    group = ctx->slot;
    if ( unit->flags & 0x440 ) {
        group = 2;
    }
    switch ( group ) {
    case 0:
        done = Btl_RunArmCmd( ctx, unit, obj );
        if ( done == 2 ) {
            unit->step = 0;
            unit->handler = UNITH_RETURN;
            return;
        }
        break;
    case 1:
        done = Btl_RunFastDrawCmd( ctx, unit, obj );
        if ( done == 2 ) {
            unit->step = 0;
            unit->handler = UNITH_RETURN;
            return;
        }
        break;
    case 2:
        done = Btl_RunSpellCmd( ctx, unit, obj );
        break;
    }
    if ( done ) {
        Gfx_ResetViewTurn( &obj->view );
        Gfx_TurnView( &obj->view, 0, 0x800, 0 );
        Btl_PlayAnim( ctx, unit->objId, 0, 0 );
        if ( unit->flags & 0x40 ) {
            unit->flags &= ~0x40;
        } else if ( unit->flags & 0x400 ) {
            unit->handler = UNITH_GO_HOME;
            unit->step = 0;
            unit->flags &= ~0x400;
            return;
        } else {
            Btl_GainForce( unit, 4 );
        }
        Btl_ResetPartyPose( ctx, unit->slot );
        unit->step = 0;
        unit->handler = UNITH_IDLE;
    }
}

/*
================
Btl_PartyUseItem

UNITH_USE_ITEM (invented name, R7). Step 0: the unit stays where it is, Btl_PickUnitShot, the
item's sound battleMenuRingSound (0x2F; none for ITEM_GELLA_COIN and ITEM_LUCKY_CARD; under
Cecilia's FORCE_MYSTIC by bit 10 of the item's mysticUse) and Btl_LoadActionFiles mode 0. Step 1:
animation 8, "<item> used!" (BTL_MSG_ITEM_USED; "power released!" under FORCE_MYSTIC) and
Btl_StartSpiral. Step 2, once btlMsgBox, btlEffectsLeft and the animation are done:
Btl_IdlePartyUnit, Btl_ShotCmdTarget (not for a Mystic item without bit 10) and UNITH_RUN_ITEM
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyUseItem( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // step 0 is the end of Btl_MonsterAim's step 0 (a move set up in move), with the unit's own
    // place as the target
    // R36: declared, unused; Btl_MonsterAim (btl_monster) uses it at sp+0x18
    btlMove_t    move;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        unit->move.to = unit->move.pos;
        unit->move.from = unit->move.to;
        Btl_PickUnitShot( ctx, unit );
        if ( unit->slot == CHAR_CECILIA && unit->force == FORCE_MYSTIC ) {
            battleMenuRingSound = ( itemDefs[unit->cmd->action].mysticUse.half >> 9 & 2 )
                                  ? 0x2F : -1;
        } else {
            battleMenuRingSound = ( unit->cmd->action == ITEM_GELLA_COIN
                                    || unit->cmd->action == ITEM_LUCKY_CARD )
                                  ? -1 : 0x2F;
        }
        Btl_LoadActionFiles( (s32)ctx, AFILES_ITEM, unit->cmd->action, AFMODE_START );
        break;
    case 1:
        Btl_LoadActionFiles( (s32)ctx, AFILES_ITEM, unit->cmd->action, AFMODE_POLL );
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, 8, 4 );
        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (btl_unit.h)
        Btl_ShowMessage( ( unit->slot == CHAR_CECILIA && unit->force == FORCE_MYSTIC )
                       ? BTL_MSG_POWER_RELEASED : BTL_MSG_ITEM_USED,
                       4, unit->cmd->action, 0, 0, 0 );
        Btl_StartSpiral( ctx, unit, unit->cmd->action );
        break;
    case 2:
        if ( btlMsgBox.state == 0 && btlEffectsLeft <= 0 && ( obj->anim.flags & 0x1 ) ) {
            btlEffectsLeft = 0;
            Btl_LoadActionFiles( (s32)ctx, AFILES_ITEM, unit->cmd->action, AFMODE_FINISH );
            Btl_IdlePartyUnit( ctx, ctx->slot );
            if ( unit->slot != CHAR_CECILIA || unit->force != FORCE_MYSTIC
                 || ( itemDefs[unit->cmd->action].mysticUse.half >> 9 & 2 ) ) {
                Btl_ShotCmdTarget( ctx, unit );
            }
            unit->step = 0;
            unit->handler = UNITH_RUN_ITEM;
        } else {
            Btl_LoadActionFiles( (s32)ctx, AFILES_ITEM, unit->cmd->action, AFMODE_POLL );
        }
        break;
    }
}

/*
================
Btl_PartyRunItem

UNITH_RUN_ITEM (invented name, R7): runs the item's handler (btl_itemcmd's Btl_RunItemCmd); once it
is done Btl_UseItem, Btl_GainForce and Btl_ShotCircleHighNext, then UNITH_IDLE unless the command is
CMD_SKILL
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyRunItem( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( Btl_RunItemCmd( ctx, unit, obj ) ) {
        Btl_UseItem( ctx, unit );
        Btl_GainForce( unit, 3 );
        Btl_ShotCircleHighNext( ctx, unit );
        if ( unit->cmd->kind != CMD_SKILL ) {
            Btl_ResetPartyPose( ctx, ctx->slot );
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
    }
}

/* ===== The party's unit handlers: the Guardians ===== */

/*
================
Btl_PartySummon

UNITH_SUMMON, where Btl_StartCmd starts CMD_GUARDIAN (invented name, R7). Step 0: summonPlace
(the Guardian id mod RUNE_COUNT), Btl_CamSummon, the Guardian's name (BTL_MSG_GUARDIAN) and
Btl_UpdateGauge. Step 1, once the camera stops: Btl_SetPartyObjFlags, the Guardian's sound and a
fade to its colour (Btl_SetFieldColor). Step 2 waits for the screen (Btl_LoadFile), step 3
loads kind 4 (Btl_LoadImages) and copies the kind-6 file table over the kind-1 one, step 4 loads
the Guardian's model into btlObjs[11] (guardianModel), and step 5 goes to UNITH_GUARDIAN with
the camera on MVS_MOTION (the setting kept in savedBattleView)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartySummon( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlObj_t            *rec;
    guardianDef_t       *e;
    btlMesh_t           *tex;

    rec = &btlObjs[11];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        summonPlace = (u8)( unit->cmd->action % 21 );
        Btl_CamSummon( ctx );
        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (btl_unit.h)
        Btl_ShowMessage( BTL_MSG_GUARDIAN, 0, 0, summonPlace, 0, 0 );
        Btl_UpdateGauge( unit, GAUGE_PAY );
        break;
    case 1:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_SetPartyObjFlags( 0, ctx );
            e = Btl_GetGuardianDef( unit->cmd->action );
            battleMenuRingSound = e->sound;
            Btl_LoadFile( 6, 0 );
            Btl_SetFieldColor( ctx, e->fieldR, e->fieldG, e->fieldB, 16, 0 );
        }
        break;
    case 2:
        Btl_LoadFile( 6, 1 );
        if ( !( ctx->fieldFlags & 0x2 ) ) {
            unit->step++;
            Btl_LoadFile( 0x3C, 1 );
        }
        break;
    case 3:
        unit->step++;
        Btl_LoadImages( 4 );
        actionFiles = summonFiles[summonPlace];
        memcpy( (u_long *)0x8017C000, (u_long *)0x801A3000, 0x2000 );
        break;
    case 4:
        unit->step++;
        tex = &rec->mesh;
        tex->data = (u8 *)Btl_GetFile( 6, guardianModel.files[0] );
        tex->recs = tex->data + ( (btlMeshHeader_t *)tex->data )->recOffset;
        tex->verts = tex->data + ( (btlMeshHeader_t *)tex->data )->vertOffset;
        Btl_SetMeshTexture( tex, guardianModel.tx, guardianModel.ty, guardianModel.cx,
                            guardianModel.cy, 1 );
        rec->normals = Btl_GetFile( 6, guardianModel.files[1] );
        rec->anim.next = 0;
        rec->anim.loaded = 0xFF;
        rec->shadow &= ~0x1;
        rec->anim.firstFile = guardianModel.files[3];
        rec->anim.flags = 0;
        Btl_AnimateObj( 11, ctx );
        Btl_ResetView( &rec->view );
        rec->anchor.vx = 0;
        rec->anchor.vy = 0;
        rec->anchor.vz = 0;
        Gfx_TurnView( &rec->view, 0, 0x800, 0 );
        break;
    case 5:
        unit->handler = UNITH_GUARDIAN;
        unit->step = 0;
        savedBattleView = gameSettings.battleView;
        gameSettings.battleView = MVS_MOTION;
        break;
    }
}

/*
================
Btl_PartyGuardian

UNITH_GUARDIAN, the Guardian's attack (invented name, R7): runs the command through
Btl_RunGuardianCmd (the battle overlay's handler) each time btlObjs[11] reaches a new frame (or ends
its animation). Once it is done: Btl_SetObjFlags, the colour back, the party's textures again
(records 0..2), the camera home and savedBattleView back, a white fade (Gfx_SetFade) and
Btl_SummonGuardian (after Btl_HitTargets, except for Guardians 15, 16, 18, 36 and 37), then
UNITH_IDLE once btlMsgBox is done
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyGuardian( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlModelTex_t       pos = { 0x340, 0, 0, 0x1E8, { 0, 1, 2, 3 } };
    btlObj_t            *rec;
    s32                 done;
    s32                 i;
    s32                 add;

    rec = &btlObjs[11];
    if ( unit->step < 100 ) {
        if ( unit->step == 0 ) {
            guardianFrame = 0;
            done = Btl_RunGuardianCmd( ctx, unit, rec );
        } else if ( rec->anim.frame == guardianFrame && !( rec->anim.flags & 0x1 ) ) {
            done = 0;
        } else {
            guardianFrame = rec->anim.frame;
            done = Btl_RunGuardianCmd( ctx, unit, rec );
        }
        if ( done ) {
            unit->step = 100;
        }
    }
    switch ( unit->step ) {
    case 100:
        unit->step++;
        Btl_SetObjFlags( 0, 11, ctx );
        Btl_ReturnFieldColor( ctx, 8 );
        Btl_LoadFile( 5, 0 );
        break;
    case 101:
        Btl_LoadFile( 5, 1 );
        if ( !( ctx->fieldFlags & 0x2 ) ) {
            unit->step++;
            Btl_LoadFile( 0x32, 1 );
        }
        break;
    case 102:
        unit->step++;
        for ( i = 0; i < 3; i++ ) {
            Btl_SetMeshTexture( &btlObjs[i].mesh, pos.tx, pos.ty, pos.cx, pos.cy, 0 );
            pos.cy++;
            pos.tx += 0x40;
            add = partyFileSteps[i];
            pos.files[0] += add;
            pos.files[1] += add;
            pos.files[2] += add;
            pos.files[3] += add;
        }
        Btl_SetPartyObjFlags( 1, ctx );
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
        gameSettings.battleView = savedBattleView;
        savedBattleView = -1;
        break;
    case 103:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0, 0, 0, 1, -8 );
        }
        break;
    case 104:
        if ( !Gfx_IsFading() ) {
            unit->step++;
            switch ( unit->cmd->action ) {
            case 15:
            case 16:
            case 18:
            case 36:
            case 37:
                break;
            default:
                Btl_HitTargets( ctx, -1, -1 );
                break;
            }
            Btl_SummonGuardian( ctx );
        }
        break;
    case 105:
        if ( btlMsgBox.state == 0 ) {
            Btl_LoadDefaultEffects();
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
        break;
    }
}

/* ===== The party's unit handlers: Protector and the way back ===== */

/*
================
Btl_PartyProtect

UNITH_PROTECT (invented name, R7): Rudy under UST_PROTECTOR moves in 2 frames to the member
hitBySlot, takes over its attacker and the hit (Btl_CalcDamage) and goes on to UNITH_REACT
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyProtect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlUnit_t *target;

    target = &ctx->party->unit[unit->hitBySlot];
    if ( unit->step == 0 ) {
        unit->step++;
        unit->move.from = unit->move.pos;
        unit->move.to = target->move.from;
        unit->move.to.vy = 0;
        unit->move.frames = 2;
        unit->move.left = 2;
    } else if ( !Btl_StepMove( &unit->move ) ) {
        unit->hitByGroup = target->hitByGroup;
        unit->hitBySlot = target->hitBySlot;
        unit->hits = 1;
        unit->hitAmount = Btl_CalcDamage( ctx, unit );
        unit->step = 0;
        unit->handler = UNITH_REACT;
    }
}

/*
================
Btl_PartyGoHome

UNITH_GO_HOME (invented name, R7): once btlEffectsLeft has run out, Btl_ResetPartyPose, the unit
back at its home (Btl_SetMovePos) and UNITH_IDLE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyGoHome( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( btlEffectsLeft <= 0 ) {
        Btl_ResetPartyPose( ctx, ctx->slot );
        Btl_SetMovePos( &unit->move, &unit->home );
        unit->step = 0;
        unit->handler = UNITH_IDLE;
    }
}

/*
================
func_80085288

Counts its step to 1 and never hands on; in no table and without a caller (as btl_monster's
func_8008775C)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085288( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
    }
}

/* ===== The party's dispatcher (partyHandlers) ===== */

/*
================
Btl_RunPartyHandler

A party unit's step function (btl_main's Btl_InitParty sets it): runs handler idx of
partyHandlers for unit (invented name, R7)
================
*/
s32 Btl_RunPartyHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit )
{
    btlObj_t *obj;

    obj = &btlObjs[unit->objId];
    partyHandlers[idx]( ctx, unit, obj );
    return 0;
}
