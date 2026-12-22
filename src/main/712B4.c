// 712B4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define BATTLE_MENU_RING_AS_FIELDS /* decision N: see 7EDCC.h */
#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <memory.h>
#include <rand.h>

// BUG: this unit was compiled against the loose field battleMenuRingSound (the sound field unk_6 of
// the battle-menu record battleMenuRing), not the record (decision N in AGENTS.md): only a scalar
// of its own gives retail's store order in Btl_PartyAim and Btl_MonsterStartSkill (GCC's alias rule, a
// fixed scalar against a varying struct reference)
extern s16              battleMenuRingSound; // RULE-EXCEPTION: R2, decision N (see above)

s8  savedBattleView = -1;                  /* -1: none */

s32 *attackFrames;                    /* .sbss: this unit reaches them through $gp */
s32 attackSound;
s8  forceStartKind;
s32 guardianFrame;

/*
================
Btl_AbsorbsSpell

For an entry id with unk_D set: 1 when unit slot of group has bit 17 of unk_1D or bit 14 of
abilities set
================
*/
s32 Btl_AbsorbsSpell( btlCtx_t *ctx, s32 group, s32 slot, s32 id )
{
    btlUnit_t           *unit;
    s32                 ret;

    ret = 0;
    if ( spellDefs[id].absorbable ) {
        unit = &ctx->groups.group[group].unit[slot];
        if ( Btl_TestBit( unit->stateBits, UST_SUCTION ) || Btl_TestBit( unit->abilities, 14 ) ) {
            ret = 1;
        }
        return ret;
    }
    return 0;
}

/*
================
Btl_PosAround

out = base plus the offset of length func_80071B7C( kind ) / 256 * scale / 4096 in the direction
angle + turn, on the x/z plane
================
*/
// RULE-EXCEPTION: R25, a K&R definition of the declaration without a parameter list (712B4.h)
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

    len = func_80071B7C( kind ) / 256;
    dir = turn + angle;
    out->vx = -( rsin( dir ) * len / 4096 * scale );
    out->vz = -( rcos( dir ) * len / 4096 * scale );
    out->vx = base->vx + out->vx;
    out->vz = base->vz + out->vz;
}

/*
================
Btl_SetDown
================
*/
void Btl_SetDown( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearStates( unit, 6 );
    Btl_SetBit( unit, unit->stateBits, UST_DOWN );
    unit->flags |= 0x200;
}

/*
================
Btl_PartyIdle

Runs Btl_ResetPartyPose when obj->unk_A38.unk_17 is 4 and Btl_IsStandingAt agrees, and starts the next step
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

Step 0: Btl_RetargetCmd unless the command targets group -2 or 4 or Btl_IsStandingAt agrees. Step 1:
waits once more for a command of kind 3 with unk_100 0x440. Step 2: waits for btlEffectsLeft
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
        if ( ( unit->flags & 0x440 ) && unit->cmd->kind == 3 ) {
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

An attack or a counter. Step 0 turns the unit to its target (Btl_SetMoveToTarget into a move of its
own; for kind 1 with state bit 4, at 75 in 100 the target is picked again, flag 0x2) and sets
the move up. Step 1 takes the unit's kind forceStartKind from forceStartKinds (by ctx's unit and force)
and with one starts it: func_80071864, func_8007D660 effect 0x2A, func_8007D11C and by its size
the sound and Btl_PlayAnim. Step 2 waits for the animation, then runs the overlay's hit on
every target of the command (func_8017C000 for kind 1, else func_8017C0B4), func_80078E6C for
kind 2 or func_8017C170 for kind 3. Step 3 waits for that, step 4 ends the command by its kind
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyAim( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlMove_t    move;
    btlGroup_t          *group;
    btlUnit_t           *target;
    s32                 i;
    s32                 j;
    s32                 next;
    s32                 k;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( unit->cmd->kind == 4 ) {
            break;
        }
        Btl_SetMoveToTarget( ctx, unit, &move, unit->cmd->targetGroup, unit->cmd->targetSlot );
        if ( unit->cmd->kind == 1 && Btl_TestBit( unit->stateBits, UST_CONFUSION ) && Btl_Chance( 100, 75 ) ) {
            unit->flags |= 0x2;
            func_8007F4C0( ctx, unit, &move );
        }
        // RULE-EXCEPTION: R25, no declaration in scope (5BA18.h): the result is stored as an int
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
                    func_80071864( (s32)ctx, ctx->slot, unit->force - 1, 0 );
                }
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                func_8007D660( BTL_MSG_FORCE, 0, ctx->slot, unit->force - 1, 0, 0 );
                func_8007D11C( ctx, unit );
                switch ( abs( forceStartKind ) ) {
                case 1:
                case 4:
                    battleMenuRingSound = 0x3E;
                    func_8007C55C( ctx, unit );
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
            func_800808E0( unit, 3 );
        }
        unit->step = next;
        break;
    case 2:
        if ( forceStartKind > 0 ) {
            func_80071864( (s32)ctx, ctx->slot, unit->force - 1, 1 );
        }
        if ( D_80104C88.unk_0 == 0 && ( obj->anim.flags & 0x1 ) ) {
            unit->step++;
            if ( forceStartKind > 0 ) {
                func_80071864( (s32)ctx, ctx->slot, unit->force - 1, 2 );
            }
            func_8007C504( ctx, unit );
            Snd_Play( 0x180000 );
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
                                func_8017C0B4( ctx, unit, target );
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
                            func_8017C0B4( ctx, unit, target );
                        }
                    }
                } else {
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                    if ( forceStartKind == 1 ) {
                        func_8017C000( ctx, unit, target );
                    } else {
                        func_8017C0B4( ctx, unit, target );
                    }
                }
                break;
            case 2:
                func_80078E6C( unit, 0 );
                break;
            case 3:
                // BUG: target is never set on this path (retail passes whatever $s4 holds)
                func_8017C170( ctx, unit, target );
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
            if ( !func_80078E6C( unit, 1 ) ) {
                unit->step++;
            }
            break;
        }
        break;
    case 4:
        switch ( unit->cmd->kind ) {
        case 1:
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            Btl_ShortenMove( &unit->move, unit->unk_104 + target->unk_104 );
            if ( unit->flags & 0x2 ) {
                func_8007B744( ctx, unit, 0 );
            } else {
                func_8007D140( ctx, unit, target );
            }
            unit->step = 0;
            unit->handler = UNITH_ATTACK;
            break;
        case 3:
            unit->step = 0;
            unit->handler = UNITH_SKILL;
            break;
        case 4:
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

Runs the unit's attack: starts animation 1 (5 when unk_4->unk_24[0] is negative) and takes the
frame row of the slot from the matching table, then starts the move at the row's first frame,
hits the target at its second and ends with the move; then waits for bit 0x1 of unk_A38.unk_C
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyAttack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // invented names: per slot, the frames of obj->unk_A38.unk_14 to start, hit and end at, and
    // the id for Snd_Play (515FC, the sound unit)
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
                func_8007BD78( ctx, unit );
                func_8007BEAC( ctx, unit );
                func_8007BF20( ctx, unit );
                func_8007BFCC( ctx, unit );
                func_8007C06C( ctx, unit, target );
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
            func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Snd_Play( attackSound );
            func_8007C06C( ctx, unit, target );
        }
        if ( func_8007BD34( ctx, unit->move.left, unit->move.frames ) ) {
            func_8007BE14( ctx, unit, target );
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
            func_8007BD78( ctx, unit );
            func_8007BE14( ctx, unit, target );
            func_8007BEAC( ctx, unit );
            func_8007BF20( ctx, unit );
            func_8007BFCC( ctx, unit );
        }
        break;
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            unit->flags &= ~0x2;
            func_800808A8( unit, 2 );
            unit->step = 0;
            unit->handler = UNITH_RETURN;
        }
        break;
    }
}

/*
================
Btl_PartyReturn

func_80080800, then moves unit from unit->unk_158 in 4 frames (Btl_StepMove); then
Gfx_ResetViewTurn, Gfx_TurnView, Btl_ResetPartyPose and the next step
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyReturn( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        func_80080800( unit, obj );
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

/*
================
Btl_PartyTakeHit

Once per command (unk_100 bit 0x10): Btl_TryParry on the target, which sets or clears unk_100
bit 0x20. Then, unless bit 0x8 or 0x20 is set, Btl_RollCritical and Btl_CalcDamage: a negative
result is added to unk_C (at most unk_10)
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
                func_8007DDBC( 5, ctx->group, ctx->slot );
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

A unit's turn under state 0x28 (a handler of the unit table). Step 0: the unit's target is
ctx->groups.group[hitByGroup].unit[hitBySlot]; when the target's command is none (0xFF) and the unit
has state 0x28, the state's value unk_5C[0x28] drops by Btl_Vary of twice the target's stat
stats[STAT_ATTACK] (10 percent); at 0 the state goes and Btl_StartDummyDollEffect runs for the unit alone, else
against the target; then the unit's next handler is 0x15. Otherwise, with flag 0x100 or a none
command of the target with unk_6 set, an idle unit (unk_0 0) and state 0x2B, the model plays
(Btl_PlayAnim); with the target's command none the unit's effects follow (func_800A2D5C,
Btl_StartElementBurst with the target's attackElements, and with flag 0x1 func_800707F4 at its place and
func_800A2E04). Later steps wait for the animation (obj->unk_A38.unk_C bit 0x1): the next
handler is 0 with flag 0x8, else 7
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type, as Btl_PartyStartSkill)
s32 Btl_PartyReact( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // EU (cdk) keeps the same 0x40 (make eucheck: source); one move, as Btl_PartyStartSkill's.
    // R36: declared, unused
    btlMove_t    move;
    btlUnit_t           *target;

    if ( unit->step == 0 ) {
        unit->step++;
        target = &ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot];
        if ( target->cmd->kind == 0xFF && Btl_TestBit( unit->stateBits, UST_DUMMY_DOLL ) ) {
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
             || ( target->cmd->kind == 0xFF && target->cmd->targetSlot != 0
                  && unit->slot == CHAR_RUDY && Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) ) {
            Btl_PlayAnim( ctx, unit->objId, 2, 4 );
        }
        if ( target->cmd->kind == 0xFF ) {
            func_800A2D5C( ctx, unit );
            if ( target->attackElements ) {
                Btl_StartElementBurst( ctx, unit, target->attackElements );
            }
            if ( unit->flags & 0x1 ) {
                func_800707F4( ctx, &Btl_GetUnitMove( unit )->pos );
                func_800A2E04( ctx, unit );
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

Step 0: func_8007DDBC( 4 ) unless unk_154 < 0 or bit 9 of unk_1D is set, and func_800808A8( 5 )
unless the target unit's command has a slot, for unit 0 with bit 43. Then the next step, after 10 or 9
frames by func_80080F94
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyDamage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;

    if ( unit->step == 0 ) {
        unit->step++;
        if ( unit->hitAmount >= 0 && !Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
            func_8007DDBC( 4, ctx->group, ctx->slot );
        }
        group = &ctx->groups.group[unit->hitByGroup];
        if ( ( group->unit + unit->hitBySlot )->cmd->targetSlot == 0
             || unit->slot != CHAR_RUDY || !Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
            func_800808A8( unit, 5 );
        }
    } else {
        if ( func_80080F94( ctx, unit, ctx->group, ctx->slot ) ) {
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

First step: when the target's command is 0xFF and the unit has state bit 29, the bit goes and
the unit's counter command (unk_120) becomes kind 3, 0x50 at the target (flag 0x400); else with
func_80081634, func_8007D660 effect 0x28; else the unit steps back (Btl_ResetPartyPose,
Btl_SetMovePos) and the command ends. Next step the counter command becomes kind 1 at the target
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyCounter( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;

    if ( unit->step == 0 ) {
        group = &ctx->groups.group[unit->hitByGroup];
        if ( ( group->unit + unit->hitBySlot )->cmd->kind == 0xFF
             && Btl_TestBit( unit->stateBits, UST_BOMB ) ) {
            Btl_ClearBit( unit, unit->stateBits, UST_BOMB );
            unit->cmd = &unit->counterCmd;
            unit->cmd->kind = 3;
            unit->flags |= 0x400;
            unit->cmd->action = 0x50;
            unit->cmd->targetGroup = unit->hitByGroup;
            unit->cmd->targetSlot = unit->hitBySlot;
            unit->step = 0;
            unit->handler = UNITH_START;
        } else if ( func_80081634( ctx, unit ) ) {
            unit->step++;
            // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
            func_8007D660( BTL_MSG_COUNTER, 0, 0, 0, 0, 0, 0 );
        } else {
            Btl_ResetPartyPose( ctx, ctx->slot );
            Btl_SetMovePos( &unit->move, &unit->home );
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
    } else {
        unit->cmd = &unit->counterCmd;
        unit->cmd->kind = 1;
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

When the target's command has a slot and party unit 0 has bit 43: the unit steps back in 4
frames and hands party unit 0 step 20 at ctx's unit, coming back once that is done (or bit 44).
Otherwise as Btl_MonsterDodge (74684): off in 4 frames, back when the target reaches step 4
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
            if ( party->unit[0].handler == UNITH_IDLE || Btl_TestBit( party->unit[0].stateBits, 44 ) ) {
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
        func_800808A8( unit, 7 );
    } else {
        Btl_StepMove( &unit->move );
        if ( ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot].handler == UNITH_RETURN ) {
            unit->hitAmount = -1;
            func_8007DDBC( 6, ctx->group, ctx->slot );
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

Step 0, unless func_8007DAF4: with state bit 26 the bit and bit 9 go and the unit heals by three
times its stat stats[STAT_VITALITY] (func_8007DDBC kind 5), one step further; with bit 15 of abilities the
same, plus func_8007D660 effect 0x3D for the unit's entry unk_24[1], which is used up; else the
unit steps back (bit 43: Btl_ResetPartyPose, Btl_SetMovePos and bits 43, 44) and Btl_PlayAnim,
func_80079BF8 run. Steps 1 and 2 wait for the animation and D_80104C88, then end the command
(step 21 with bit 43)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    switch ( unit->step ) {
    case 0:
        if ( func_8007DAF4( ctx ) ) {
            break;
        }
        if ( Btl_TestBit( unit->stateBits, UST_LIFE_GUARD ) ) {
            Btl_ClearBit( unit, unit->stateBits, UST_LIFE_GUARD );
            Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
            unit->hitAmount = unit->stats[STAT_VITALITY] * 3;
            unit->hp = ( unit->maxHp < unit->hitAmount ) ? unit->maxHp : unit->hitAmount;
            Btl_SaveHp( unit );
            func_8007DDBC( 5, ctx->group, ctx->slot );
            unit->step++;
        } else if ( Btl_TestBit( unit->abilities, 15 ) ) {
            Btl_ClearBit( unit, unit->abilities, 15 );
            Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
            unit->hitAmount = unit->stats[STAT_VITALITY] * 3;
            unit->hp = ( unit->maxHp < unit->hitAmount ) ? unit->maxHp : unit->hitAmount;
            Btl_SaveHp( unit );
            func_8007DDBC( 5, ctx->group, ctx->slot );
            // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( BTL_MSG_TAKES_BLOW, 0, unit->chr->equip[EQUIP_ACCESSORY], 0, 0, 0 );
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
            func_80079BF8( ctx, unit, 0x40 );
        }
        unit->step++;
        break;
    case 1:
    case 2:
        if ( ( obj->anim.flags & 0x1 ) && D_80104C88.unk_0 == 0 ) {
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

/*
================
Btl_SetRandomAttack

Resolves the target of cmd: a negative group (or group 4) becomes one of ctx's groups and a
negative slot one of that group's units, both at random
================
*/
void Btl_SetRandomAttack( btlCtx_t *ctx, btlCmd_t *cmd )
{
    s32 group;
    s32 slot;
    s32 r;

    cmd->kind = 1;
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

A party member's own command, by the acting character (ctx->slot). Character 0: func_8007D660
effect 0x24, a move of 3 frames, then waits for D_80104C88. Character 1: an entry of its list
fastDraws of kind 0x10 or more may fail (Btl_RollFastDraw: kind kept, unk_3 set); else the effect at
its target, Btl_ClearCmds or Btl_SetRandomAttack by states 3 and 8, and Btl_StartCmd. Otherwise the
entry's sound and effect (kind 0xB: 0x20 when a unit of the group has state 3) and its kind bits
go; step 1 pays the cost from unk_8 (effect 0x42 when short, 0x43 with state 2) and moves to the
target. Character 2: the same with spellDefs (entry 0x36 with state 41), the hit at frame
frames[0] (func_800A2C08 or func_800A2BBC) and func_800817D4
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyStartSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // decision B2: Btl_MonsterAim (74684) uses it at sp+0x18, the same slot among its locals
    btlMove_t    move;       // R36: declared, unused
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
            battleMenuRingSound = (s8)Btl_GetArmDef( unit->cmd->action )->unk_9[1];
            func_80071740( (s32)ctx, 0, unit->cmd->action, 0 );
            func_8007B138( ctx, &unit->move, 3 );
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( BTL_MSG_SKILL, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
            D_80104C88.unk_24 = 20;
        } else if ( D_80104C88.unk_0 == 0 ) {
            func_80071740( (s32)ctx, 0, unit->cmd->action, 2 );
            unit->step = 0;
            unit->handler = UNITH_RUN_SKILL;
        } else {
            func_80071740( (s32)ctx, 0, unit->cmd->action, 1 );
        }
        break;
    case 1:
        switch ( unit->step ) {
        case 0:
            unit->step++;
            if ( gameState.fastDraws[unit->cmd->unk_2].id >= 0x10 ) {
                if ( !Btl_RollFastDraw( unit->cmd->action ) ) {
                    goto miss;
                }
                unit->cmd->unk_3 = 1;
            }
            battleMenuRingSound = (s8)Btl_GetFastDrawDef( unit->cmd->action & 0xF )->unk_9[1];
            func_80071740( (s32)ctx, 1, unit->cmd->action & 0xF, 0 );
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
                kind = gameState.fastDraws[unit->cmd->unk_2].id;
            }
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( BTL_MSG_SKILL, 0, ctx->slot, kind, 0, 0, 0 );
            D_80104C88.unk_24 = 20;
            gameState.fastDraws[unit->cmd->unk_2].id &= 0xF;
            unit->cmd->action &= 0xF;
            break;
        miss:
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( BTL_MSG_SKILL, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
            D_80104C88.unk_24 = 20;
            if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
                Btl_ClearCmds( 0, unit->group, unit->slot );
            } else {
                Btl_SetRandomAttack( ctx, unit->cmd );
            }
            Btl_StartCmd( ctx, unit, unit->cmd->kind );
            break;
        case 1:
            if ( D_80104C88.unk_0 == 0 ) {
                func_80071740( (s32)ctx, 1, unit->cmd->action, 2 );
                if ( gameState.chars[CHAR_JACK].mp - gameState.fastDraws[unit->cmd->unk_2].cost
                     < 0 ) {
                    msg = BTL_MSG_NO_MP;
                } else if ( Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
                    msg = BTL_MSG_SILENCED;
                } else {
                    cmd = unit->cmd;
                    if ( cmd->action == 0 || cmd->action == 5 ) {
                        target = &ctx->groups.group[cmd->targetGroup].unit[cmd->targetSlot];
                        dist = unit->unk_104 + target->unk_104;
                        Btl_ShortenMove( &unit->move, dist );
                        func_8007D184( ctx, unit, target );
                    } else {
                        dist = func_8006FF60( ctx, cmd->targetGroup, cmd->targetSlot, unit->unk_104 );
                        Btl_ShortenMove( &unit->move, dist );
                        func_8007B138( ctx, &unit->move, dist / 20 );
                    }
                    unit->step = 0;
                    unit->handler = UNITH_RUN_SKILL;
                    break;
                }
                unit->step++;
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                func_8007D660( msg, 0, 0, 0, 0, 0 );
                battleMenuRingSound = -1;
            } else {
                func_80071740( (s32)ctx, 1, unit->cmd->action, 1 );
            }
            break;
        case 2:
            if ( D_80104C88.unk_0 == 0 ) {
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
                battleMenuRingSound = (s8)Game_GetSpellDef( unit->cmd->action )->unk_8[4];
                func_80071740( (s32)ctx, 2, unit->cmd->action, 0 );
                func_80071740( (s32)ctx, 2, unit->cmd->action, 2 );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
                func_8007D660( BTL_MSG_SKILL, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
                Btl_PlayAnim( ctx, unit->objId, 9, 4 );
                func_8007D3D8( ctx, unit );
                battleMenuRingSound = (s8)Game_GetSpellDef( unit->cmd->action )->unk_8[4];
                func_80071740( (s32)ctx, 2, unit->cmd->action, 0 );
            }
            break;
        case 1:
            func_80071740( (s32)ctx, 2, unit->cmd->action, 1 );
            if ( obj->anim.frame == frames[0] ) {
                unit->step++;
                if ( spellDefs[unit->cmd->action].absorbable ) {
                    func_800A2C08( ctx, unit );
                } else {
                    func_800A2BBC( ctx, unit );
                }
            }
            break;
        case 2:
            if ( btlEffectsLeft <= 0 && ( obj->anim.flags & 0x1 ) ) {
                btlEffectsLeft = 0;
                if ( unit->force != FORCE_MYSTIC || unit->slot != CHAR_CECILIA ) {
                    id = Btl_TestBit( unit->stateBits, UST_RANDOMIZER ) ? SPELL_RANDOMIZER : unit->cmd->action;
                    cost = spellDefs[id].cost;
                    if ( gameState.chars[CHAR_CECILIA].mp - cost < 0 ) {
                        unit->step++;
                        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                        func_8007D660( BTL_MSG_NO_MP, 0, 0, 0, 0, 0 );
                        battleMenuRingSound = -1;
                        break;
                    }
                    if ( Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
                        unit->step++;
                        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                        func_8007D660( BTL_MSG_SILENCED, 0, 0, 0, 0, 0 );
                        battleMenuRingSound = -1;
                        break;
                    }
                }
                func_80071740( (s32)ctx, 2, unit->cmd->action, 2 );
                func_800817D4( ctx, unit );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                func_80071740( (s32)ctx, 2, unit->cmd->action, 1 );
            }
            break;
        case 3:
            if ( D_80104C88.unk_0 == 0 ) {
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

Runs unit's effect command: by the unit's group (ctx->slot; 2 when unit flag 0x40 or 0x400 is
set) Btl_RunArmCmd, Btl_RunFastDrawCmd or Btl_RunSpellCmd. A result of 2 from the first two goes to
handler 4. When it is done, the view is reset and the unit, unless flag 0x400 sends it to
handler 21, back to handler 0
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_RunSkillCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // decision Q: 17 effect entries; EU (cdk) keeps the same 0x440 (make eucheck: source)
    btlEffectEntry_t entries[17];           // R36: declared, unused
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
            func_800808A8( unit, 4 );
        }
        Btl_ResetPartyPose( ctx, unit->slot );
        unit->step = 0;
        unit->handler = UNITH_IDLE;
    }
}

/*
================
Btl_PartyUseItem

Step 0: the unit moves back to its place (unk_194), func_8007D11C, the menu record's sound
battleMenuRingSound (0x2F, or -1 for entries 0x15 and 0x21; for character 2 with force by bit 10
of the entry) and func_80071740 mode 0. Step 1: mode 1, Btl_PlayAnim, func_8007D660 effect 0x1B
(0x23 for that character) and Btl_StartSpiral. Step 2: mode 1 until D_80104C88, btlEffectsLeft and the
animation are done, then mode 2, Btl_IdlePartyUnit, func_8007D1B8 (not for that character's entries
without bit 10) and step 15
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyUseItem( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // step 0 is the end of Btl_MonsterAim's step 0 (a move set up in move), with the unit's own
    // place as the target
    // R36: declared, unused; Btl_MonsterAim (74684) uses it at sp+0x18
    btlMove_t    move;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        unit->move.to = unit->move.pos;
        unit->move.from = unit->move.to;
        func_8007D11C( ctx, unit );
        if ( unit->slot == CHAR_CECILIA && unit->force == FORCE_MYSTIC ) {
            battleMenuRingSound = ( itemDefs[unit->cmd->action].unk_1C.half >> 9 & 2 )
                                  ? 0x2F : -1;
        } else {
            battleMenuRingSound = ( unit->cmd->action == ITEM_GELLA_COIN
                                    || unit->cmd->action == ITEM_LUCKY_CARD )
                                  ? -1 : 0x2F;
        }
        func_80071740( (s32)ctx, 5, unit->cmd->action, 0 );
        break;
    case 1:
        func_80071740( (s32)ctx, 5, unit->cmd->action, 1 );
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, 8, 4 );
        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
        func_8007D660( ( unit->slot == CHAR_CECILIA && unit->force == FORCE_MYSTIC )
                       ? BTL_MSG_POWER_RELEASED : BTL_MSG_ITEM_USED,
                       4, unit->cmd->action, 0, 0, 0 );
        Btl_StartSpiral( ctx, unit, unit->cmd->action );
        break;
    case 2:
        if ( D_80104C88.unk_0 == 0 && btlEffectsLeft <= 0 && ( obj->anim.flags & 0x1 ) ) {
            btlEffectsLeft = 0;
            func_80071740( (s32)ctx, 5, unit->cmd->action, 2 );
            Btl_IdlePartyUnit( ctx, ctx->slot );
            if ( unit->slot != CHAR_CECILIA || unit->force != FORCE_MYSTIC
                 || ( itemDefs[unit->cmd->action].unk_1C.half >> 9 & 2 ) ) {
                func_8007D1B8( ctx, unit );
            }
            unit->step = 0;
            unit->handler = UNITH_RUN_ITEM;
        } else {
            func_80071740( (s32)ctx, 5, unit->cmd->action, 1 );
        }
        break;
    }
}

/*
================
Btl_PartyRunItem

Runs the command's handler (func_8008FCF8); once it is done, Btl_UseItem, func_800808A8 and
func_8007C504, then the next step unless the command is of kind 3
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyRunItem( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( func_8008FCF8( ctx, unit, obj ) ) {
        Btl_UseItem( ctx, unit );
        func_800808A8( unit, 3 );
        func_8007C504( ctx, unit );
        if ( unit->cmd->kind != 3 ) {
            Btl_ResetPartyPose( ctx, ctx->slot );
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
    }
}

/*
================
Btl_PartySummon

A summon (record 11): step 0 picks its place summonPlace (the entry id mod 21), Btl_CamSummon,
func_8007D660 effect 0x38 and func_800808E0. Step 1 waits for Btl_IsCameraMoving, then
Btl_SetPartyObjFlags, the entry's sound and a fade to its colour (Btl_SetFieldColor). Step 2 waits for the
screen (func_80069604), step 3 loads kind 4 (func_80069CE0) and copies the kind-6 file table
over the kind-1 one, step 4 loads the model of record 11 (guardianModel) and step 5 ends the
command with the camera on MVS_MOTION (gameSettings.battleView kept in savedBattleView)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartySummon( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlObj_t            *rec;
    guardianDef_t   *e;
    btlMesh_t           *tex;

    rec = &btlObjs[11];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        summonPlace = (u8)( unit->cmd->action % 21 );
        Btl_CamSummon( ctx );
        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
        func_8007D660( BTL_MSG_GUARDIAN, 0, 0, summonPlace, 0, 0 );
        func_800808E0( unit, 3 );
        break;
    case 1:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_SetPartyObjFlags( 0, ctx );
            e = Btl_GetGuardianDef( unit->cmd->action );
            battleMenuRingSound = e->unk_5;
            func_80069604( 6, 0 );
            Btl_SetFieldColor( ctx, e->unk_6, e->unk_7, e->unk_8, 16, 0 );
        }
        break;
    case 2:
        func_80069604( 6, 1 );
        if ( !( ctx->fieldFlags & 0x2 ) ) {
            unit->step++;
            func_80069604( 0x3C, 1 );
        }
        break;
    case 3:
        unit->step++;
        func_80069CE0( 4 );
        D_800D2DC4 = D_8001D930[summonPlace];
        memcpy( (u_long *)0x8017C000, (u_long *)0x801A3000, 0x2000 );
        break;
    case 4:
        unit->step++;
        tex = &rec->mesh;
        tex->data = (u8 *)func_8006760C( 6, guardianModel.files[0] );
        tex->unk_8 = tex->data + ( (UnkTexFile_80097728 *)tex->data )->unk_4;
        tex->verts = tex->data + ( (UnkTexFile_80097728 *)tex->data )->unk_8;
        Btl_SetMeshTexture( tex, guardianModel.tx, guardianModel.ty, guardianModel.cx, guardianModel.cy, 1 );
        rec->normals = func_8006760C( 6, guardianModel.files[1] );
        rec->anim.next = 0;
        rec->anim.loaded = 0xFF;
        rec->shadow &= ~0x1;
        rec->anim.unk_19 = guardianModel.files[3];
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

Runs the command through func_8008FDC0 each time record 11 moves to a new frame (or has bit 0x1
of unk_A38.unk_C); once done: Btl_SetObjFlags, the textures of records 0..2, a fade
(func_8002DC34) and Btl_SummonGuardian, then waits for D_80104C88
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_PartyGuardian( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlModelTex_t  pos = { 0x340, 0, 0, 0x1E8, { 0, 1, 2, 3 } };
    btlObj_t            *rec;
    s32                 done;
    s32                 i;
    s32                 add;

    rec = &btlObjs[11];
    if ( unit->step < 100 ) {
        if ( unit->step == 0 ) {
            guardianFrame = 0;
            done = func_8008FDC0( ctx, unit, rec );
        } else if ( rec->anim.frame == guardianFrame && !( rec->anim.flags & 0x1 ) ) {
            done = 0;
        } else {
            guardianFrame = rec->anim.frame;
            done = func_8008FDC0( ctx, unit, rec );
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
        func_80069604( 5, 0 );
        break;
    case 101:
        func_80069604( 5, 1 );
        if ( !( ctx->fieldFlags & 0x2 ) ) {
            unit->step++;
            func_80069604( 0x32, 1 );
        }
        break;
    case 102:
        unit->step++;
        for ( i = 0; i < 3; i++ ) {
            Btl_SetMeshTexture( &btlObjs[i].mesh, pos.tx, pos.ty, pos.cx, pos.cy, 0 );
            pos.cy++;
            pos.tx += 0x40;
            add = D_800C9570[i];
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
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 1, -8 );
        }
        break;
    case 104:
        if ( !func_8002DCCC() ) {
            unit->step++;
            switch ( unit->cmd->action ) {
            case 15:
            case 16:
            case 18:
            case 36:
            case 37:
                break;
            default:
                func_80080F04( ctx, -1, -1 );
                break;
            }
            Btl_SummonGuardian( ctx );
        }
        break;
    case 105:
        if ( D_80104C88.unk_0 == 0 ) {
            func_80071A54();
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
        break;
    }
}

/*
================
Btl_PartyProtect

Moves unit to the party unit hitBySlot in 2 frames, then takes over its hitByGroup, hitBySlot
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

Once the frame counter btlEffectsLeft has run out: Btl_ResetPartyPose, restarts unit->unk_194 from
unit->unk_158 and starts the next step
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
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085288( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
    }
}
