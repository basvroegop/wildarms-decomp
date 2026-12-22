// btl_monster.c -- the monsters' unit handlers (monsterHandlers) and the two dispatchers
// Starts at file offset 0x74684 of WILDARMS.EXE, formerly 74684.c; the file name is invented (R7).

#define BATTLE_MENU_RING_AS_FIELDS /* decision N: see btl_menu.h */
#define MONSTERS_BEATEN_AS_MEMBER    /* decision R: see btl_monster.h */
#define SCRIPT_BLOCK_AS_EXT       /* decision R: see game_state.h */
#include "common.h"
#include "main/main.h"

#include <rand.h>

// BUG: this unit was compiled against the loose field battleMenuRingSound (the sound field sound of
// the battle-menu record battleMenuRing), not the record (decision N in AGENTS.md): only a scalar
// of its own gives retail's store order in Btl_PartyAim and Btl_MonsterStartSkill (GCC's alias
// rule, a fixed scalar against a varying struct reference)
extern s16              battleMenuRingSound; // RULE-EXCEPTION: R2, decision N (see above)
// BUG: this unit was compiled against a larger scriptBlock that holds monstersBeaten at +0x194
// (decision R): Btl_MonsterBeaten increments it through a register holding its address, which GCC
// 2.7 does only for a member of an object that is not small data (loose: lw/sw on the symbol), and
// EU's code adds +0x194 to the address of scriptBlock
extern scriptBlockExt_t scriptBlock;     // RULE-EXCEPTION: R2, decision R

CVECTOR beatenLightColor = { 0x20, 0x00, 0x40, 0x00 };

s32 D_800D2AB0;                     /* .sbss: this unit reaches them through $gp */
u8 D_800D2AB8;

/* ===== The party's dispatcher (partyHandlers) ===== */

/*
================
Btl_RunPartyHandler

A party unit's step function (btl_main's Btl_InitParty sets it): runs handler idx of
partyHandlers (btl_party's Btl_Party*) for unit (invented name, R7)
================
*/
s32 Btl_RunPartyHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit )
{
    btlObj_t *obj;

    obj = &btlObjs[unit->objId];
    partyHandlers[idx]( ctx, unit, obj );
    return 0;
}

/* ===== The monsters' unit handlers: a command ===== */

/*
================
Btl_MonsterIdle

UNITH_IDLE for a monster (invented name, R7): the unit stays idle
================
*/
s32 Btl_MonsterIdle( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    unit->step = 0;
    unit->handler = UNITH_IDLE;
    return 0;
}

/*
================
Btl_MonsterAim

UNITH_AIM for a monster (invented name, R7). Step 0 faces the command's target and sets the move
up (Btl_SetMoveToTarget; for a plain attack, CMD_ENEMY_ATTACK, Btl_PickConfusedSpot too); a
skill or spell starts the camera (Btl_ShotOverMove). Then a plain attack shortens the move to the
target (Btl_GetMonsterMoveKind kind 0), moves in target's distance / 20 frames and goes to
UNITH_ATTACK; a skill (MONT_WALKS: once, state bit 45, the same approach) or a spell
goes to UNITH_SKILL once the camera stops (Btl_IsCameraMoving). Each Btl_GetTouchDist result goes
through one local, dist: retail divides it in $a2, which only global allocation (a local used in
more than one block) gives; US and EU (cdk) are exact with it
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterAim( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlMove_t           move;
    s32                 dist;

    if ( unit->step == 0 ) {
        unit->step++;
        Btl_SetMoveToTarget( ctx, unit, &move, unit->cmd->targetGroup, unit->cmd->targetSlot );
        if ( unit->cmd->kind == CMD_ENEMY_ATTACK ) {
            Btl_PickConfusedSpot( ctx, unit, &move );
        }
        // RULE-EXCEPTION: R25, undeclared (btl_turn.h): its result goes to a halfword anyway
        obj->view.rot.vy = Btl_AngleTo( unit->move.pos.vz, unit->move.pos.vx,
                                              move.pos.vz, move.pos.vx );
        unit->move.from = unit->move.pos;
        unit->move.to = move.pos;
        unit->move.to.vy = unit->move.pos.vy;
        switch ( unit->cmd->kind ) {
        case CMD_ENEMY_SKILL:
            if ( unit->cmd->action == 0x22 ) {
                obj->view.rot.vy = 0;
            }
            // fall through
        case CMD_ENEMY_SPELL:
            Btl_ShotOverMove( ctx, &unit->move, 7 );
            break;
        }
    } else {
        switch ( unit->cmd->kind ) {
        case CMD_ENEMY_ATTACK:
            if ( !Btl_GetMonsterMoveKind( unit ) ) {
                dist = Btl_GetTouchDist( ctx, GROUP_PARTY, unit->cmd->targetSlot, unit->radius );
                Btl_ShortenMove( &unit->move, dist );
            }
            move = unit->move;
            Btl_AddPos( &move.from, &unit->offset );
            dist = Btl_GetTouchDist( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot,
                                  unit->radius );
            Btl_ShotOverMove( ctx, &move, dist / 20 );
            unit->step = 0;
            unit->handler = UNITH_ATTACK;
            break;
        case CMD_ENEMY_SKILL:
            if ( ( unit->def->traits & MONT_WALKS ) && !Btl_TestBit( unit->stateBits, 45 )
                 && !Btl_GetMonsterMoveKind( unit ) ) {
                Btl_SetBit( unit, unit->stateBits, 45 );
                dist = Btl_GetTouchDist( ctx, GROUP_PARTY, unit->cmd->targetSlot, unit->radius );
                Btl_ShortenMove( &unit->move, dist );
            }
            // fall through
        case CMD_ENEMY_SPELL:
            if ( !Btl_IsCameraMoving( ctx ) ) {
                Btl_ClearBit( unit, unit->stateBits, 45 );
                unit->step = 0;
                unit->handler = UNITH_SKILL;
            }
            break;
        }
    }
}

/*
================
Btl_MonsterAttack

UNITH_ATTACK for a monster, the plain attack (invented name, R7): animation 1 and the sound of
its attack row (animFrames[0]), stepping at the row's frames (Btl_IsAnimAt) by the kind
Btl_GetMonsterMoveKind returns: kind 0 one hit (Btl_HitTargets) after a move, kinds 1 and 2 up
to four hits after a jump (Btl_CamLookAt), kind 3 up to four hits in place; the hits stop at a
frame 99 or 0xFF. Then UNITH_RETURN once the animation is done. Flag 0x2 plays the attack
without hits
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterAttack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    u8              *frames;
    VECTOR          pos;
    s32             hit;

    frames = unit->def->animFrames[0];
    switch ( Btl_GetMonsterMoveKind( unit ) ) {
    case 0:
        switch ( unit->step ) {
        case 0:
            if ( Btl_IsCameraMoving( ctx ) ) {
                break;
            }
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
            if ( unit->def->animFrames[0][6] >= 0x39 && unit->def->animFrames[0][6] < 0x44 ) {
                Snd_Play( unit->def->animFrames[0][6] );
            }
            Snd_Play( SND_XA | SND_HOLD );
            break;
        case 1:
            if ( !Btl_IsAnimAt( obj, frames[0] ) ) {
                break;
            }
            unit->step++;
            unit->move.left = unit->move.frames = ( frames[2] - frames[0] ) * 3 / 2;
            if ( !( unit->flags & 0x2 ) ) {
                Btl_CamFollowUnit( ctx, unit );
                Btl_CamEyeToward( ctx, &unit->move.to, 32 );
            }
            Snd_Play( 0x16 );
            break;
        case 2:
            Btl_StepMove( &unit->move );
            if ( !Btl_IsAnimAt( obj, frames[1] ) ) {
                break;
            }
            unit->step++;
            if ( unit->flags & 0x2 ) {
                break;
            }
            Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Snd_Play( 0x20 );
            Btl_ShakeForUnit( ctx, unit );
            break;
        case 3:
            if ( Btl_StepMove( &unit->move ) ) {
                break;
            }
            unit->step++;
            Btl_StopCamera( ctx, 2 );
            break;
        case 4:
            if ( obj->anim.flags & 0x1 ) {
                unit->handler = UNITH_RETURN;
                unit->step = 0;
                unit->flags &= ~0x2;
            }
            break;
        }
        break;
    case 1:
    case 2:
        switch ( unit->step ) {
        case 0:
            if ( Btl_IsCameraMoving( ctx ) ) {
                break;
            }
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
            if ( unit->def->animFrames[0][6] >= 0x39 && unit->def->animFrames[0][6] < 0x44 ) {
                Snd_Play( unit->def->animFrames[0][6] );
            }
            Snd_Play( SND_XA | SND_HOLD );
            break;
        case 1:
            if ( !Btl_IsAnimAt( obj, frames[0] ) ) {
                break;
            }
            unit->step++;
            unit->move.left = unit->move.frames = ( frames[1] - frames[0] ) * 3 / 2;
            if ( !( unit->flags & 0x2 ) ) {
                Btl_CamFollowUnit( ctx, unit );
                Btl_CamEyeToward( ctx, &unit->move.to, 32 );
            }
            break;
        case 2:
            Btl_StepMove( &unit->move );
            if ( Btl_GetMonsterMoveKind( unit ) == 1 ) {
                if ( unit->move.frames / 2 < unit->move.left ) {
                    break;
                }
            } else if ( unit->move.frames / 5 < unit->move.left ) {
                break;
            }
            unit->step++;
            pos = unit->move.to;
            pos.vy = -0x3200;
            Btl_CamLookAt( ctx, &pos, 32, 1 );
            break;
        case 3:
        case 4:
        case 5:
            if ( !Btl_IsAnimAt( obj, frames[unit->step - 1] ) ) {
                break;
            }
            unit->step++;
            hit = unit->step - 1;
            if ( unit->step == 6 || frames[hit] == 99 || frames[hit] == 0xFF ) {
                unit->step = 6;
            }
            if ( unit->flags & 0x2 ) {
                break;
            }
            if ( unit->step == 6 ) {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_FlinchTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Snd_Play( 0x20 );
            Btl_ShakeForUnit( ctx, unit );
            break;
        case 6:
            if ( obj->anim.flags & 0x1 ) {
                unit->handler = UNITH_RETURN;
                unit->step = 0;
                unit->flags &= ~0x2;
                Btl_StopCamera( ctx, 2 );
            }
            break;
        }
        break;
    case 3:
        switch ( unit->step ) {
        case 0:
            if ( Btl_IsCameraMoving( ctx ) ) {
                break;
            }
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
            if ( unit->def->animFrames[0][6] >= 0x39 && unit->def->animFrames[0][6] < 0x44 ) {
                Snd_Play( unit->def->animFrames[0][6] );
            }
            Snd_Play( SND_XA | SND_HOLD );
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            if ( !Btl_IsAnimAt( obj, frames[unit->step - 1] ) ) {
                break;
            }
            unit->step++;
            hit = unit->step - 1;
            if ( unit->step == 5 || frames[hit] == 0xFF ) {
                unit->step = 5;
            }
            if ( unit->flags & 0x2 ) {
                break;
            }
            Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Snd_Play( 0x20 );
            break;
        case 5:
            if ( obj->anim.flags & 0x1 ) {
                unit->handler = UNITH_RETURN;
                unit->step = 0;
                unit->flags &= ~0x2;
                Btl_StopCamera( ctx, 2 );
            }
            break;
        }
        break;
    }
}

/*
================
Btl_MonsterReturn

UNITH_RETURN for a monster (invented name, R7): the unit moves back to its home in 4 frames
(Btl_StepMove), then its view turned back (Gfx_ResetViewTurn) and UNITH_IDLE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterReturn( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, 0, 0 );
        Btl_SetMoveTo( &unit->move, &unit->home );
        unit->move.from = unit->move.pos;
        unit->move.frames = 4;
        unit->move.left = 4;
        unit->move.ease = 0;
    } else if ( !Btl_StepMove( &unit->move ) ) {
        Gfx_ResetViewTurn( &obj->view );
        unit->step = 0;
        unit->handler = UNITH_IDLE;
    }
}

/* ===== The monsters' unit handlers: a hit taken ===== */

/*
================
Btl_MonsterTakeHit

UNITH_TAKE_HIT for a monster, a hit taken (invented name, R7): btl_party's Btl_PartyTakeHit for
the monsters. Once per hit (flag 0x10) Btl_TryParry, told to parry under UST_HIDE. UST_PRISON
ends the unit at once (a flash, Btl_SetDown, Btl_StartModelBurst; UNITH_DOWN at step 11).
Otherwise an unparried hit may wake it from UST_SLEEP (25 in 100, Btl_WakeUp), then
Btl_RollCritical and Btl_CalcDamage: a negative hitAmount heals (UNITH_DAMAGE), else UNITH_REACT;
a "miss" (hitAmount below 0 on arrival) shows its number and goes to UNITH_DAMAGE. A parried
hit goes to UNITH_DODGE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterTakeHit( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( !( unit->flags & 0x10 ) ) {
        if ( Btl_TryParry( ctx, unit, unit->hitByGroup, unit->hitBySlot,
                            Btl_TestBit( unit->stateBits, UST_HIDE ) != 0 ) ) {
            unit->flags |= 0x20;
        } else {
            unit->flags &= ~0x20;
        }
        unit->flags |= 0x10;
    }
    if ( !( unit->flags & 0x8 ) ) {
        if ( Btl_TestBit( unit->stateBits, UST_PRISON ) ) {
            Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            Btl_SetDown( ctx, unit );
            unit->step = 11;
            unit->handler = UNITH_DOWN;
            unit->flags |= 0x1000;
            Btl_StartModelBurst( ctx, unit, 2, 2, 10 );
        } else if ( !( unit->flags & 0x20 ) ) {
            if ( Btl_TestBit( unit->stateBits, UST_SLEEP ) && Btl_Chance( 100, 25 ) ) {
                Btl_WakeUp( ctx, unit );
            }
            unit->flags &= ~0x1;
            if ( unit->hitAmount >= 0 ) {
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
                Btl_ShowNum( BTLNUM_MISS, ctx->group, ctx->slot );
                unit->hits = 0;
                unit->step = 0;
                unit->handler = UNITH_DAMAGE;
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

INCLUDE_ASM("asm/main/nonmatchings/btl_monster", Btl_MonsterReact);
#ifdef NON_MATCHING
// NON_MATCHING: 2 words: retail keeps the -1 for D_800D2AB0 in $a2, not $v0. The frame is
// retail's with the declared, unused move of decision B2 (Btl_MonsterAim uses it at sp+0x18, as
// Btl_PartyUseItem does, btl_party). Sweep (2026-12-01): permuter default and decl, 5 minutes each:
// nothing below the base
// Sweep 2 (2026-12-02): permuter control 5 minutes: nothing below the base. The -1 is a local
// pseudo of its block (cc1 -dl), which local-alloc gives $v0 when nothing else is live; retail's
// $a2 means the value lived where $v0..$a1 were taken, or had a copy preference for $a2 (obj's
// register, dead on that path)
// Lane 78: a cmd local for target->cmd is flat (2); reading kind into kind before the store:
// 141
// Lane 102: no template siblings (make twins -t). In cc1 -dl the -1 is reg 118, set and stored in
// one block (REG_EQUIV to D_800D2AB0), so local-alloc takes $v0; $a2 needs the value global or tied
/*
================
Btl_MonsterReact

UNITH_REACT for a monster, the hit's reaction (invented name, R7); target is the party member
that hit it (hitBySlot). Step 0: the hurt animation (flag 0x100, not for a Guardian) and, for a
plain attack or a Guardian, the sound of its row (a Guardian then ends at step 11). A skill
(CMD_SKILL) by Rudy reads his ARM's (func_8009D8B4), by Jack his Fast Draw's
(Btl_GetFastDrawHitChance) and D_800D2AB0 becomes 0x20 (Cecilia, or flag 0x880: nothing). Any other hit: Btl_StartHitBurst, the
attacker's elements (Btl_StartElementBurst) and, for a critical hit (flag 0x1), its effects;
then "A Critical Hit!!!" (BTL_MSG_CRITICAL), with the battle view MVS_MOTION only after steps
1-5 (Btl_ShotTurnsDone and Btl_StepShotTurns twice). Steps 10 and 11: UNITH_IDLE with flag 0x8, else
UNITH_DAMAGE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterReact( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // R36: declared, unused; Btl_MonsterAim uses it at sp+0x18
    btlMove_t           move;
    btlUnit_t           *target;
    s32                 kind;

    target = &ctx->party->unit[unit->hitBySlot];
    switch ( unit->step ) {
    case 0:
        unit->step = 10;
        if ( ( unit->flags & 0x100 ) && target->cmd->kind != CMD_GUARDIAN ) {
            Btl_PlayAnim( ctx, unit->objId, 2, 4 );
        }
        if ( target->cmd->kind == CMD_ATTACK || target->cmd->kind == CMD_GUARDIAN ) {
            if ( unit->def->animFrames[0][7] >= 0x3A && unit->def->animFrames[0][7] < 0x44 ) {
                Snd_Play( unit->def->animFrames[0][7] );
            }
            if ( target->cmd->kind == CMD_GUARDIAN ) {
                unit->step = 11;
                break;
            }
        }
        D_800D2AB0 = -1;
        if ( target->cmd->kind == CMD_SKILL ) {
            kind = target->slot;
            if ( unit->flags & 0x880 ) {
                kind = CHAR_CECILIA;
            }
            switch ( kind ) {
            case CHAR_RUDY:
                func_8009D8B4( target->cmd->action );
                D_800D2AB0 = 0x20;
                break;
            case CHAR_JACK:
                Btl_GetFastDrawHitChance( target->cmd->action );
                D_800D2AB0 = 0x20;
                break;
            case CHAR_CECILIA:
                break;
            }
        } else {
            Btl_StartHitBurst( ctx, unit );
            if ( target->attackElements != 0 ) {
                Btl_StartElementBurst( ctx, unit, target->attackElements );
            }
            if ( unit->flags & 0x1 ) {
                Btl_FlashCritical( ctx, &Btl_GetUnitMove( unit )->pos );
                Btl_StartCriticalBurst( ctx, unit );
                Btl_StartShotTurns( ctx, target, unit );
                if ( gameSettings.battleView == MVS_MOTION ) {
                    unit->step = 1;
                } else {
                    // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                    // (btl_unit.h)
                    Btl_ShowMessage( BTL_MSG_CRITICAL, 0, 0, 0, 0, 0 );
                }
            }
        }
        break;
    case 1:
    case 3:
        if ( Btl_ShotTurnsDone( ctx ) ) {
            btlFrameMode = BTLMODE_HOLD;
            btlHoldFrames = 12;
            Btl_StartCriticalBurst( ctx, unit );
            unit->step++;
        }
        break;
    case 2:
    case 4:
        unit->step++;
        Btl_StepShotTurns( ctx, target, unit );
        break;
    case 5:
        if ( Btl_ShotTurnsDone( ctx ) ) {
            Btl_StartCriticalBurst( ctx, unit );
            if ( btlMsgBox.state == 0 ) {
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                // (btl_unit.h)
                Btl_ShowMessage( BTL_MSG_CRITICAL, 0, 0, 0, 0, 0 );
            }
            unit->step = 10;
        }
        break;
    case 10:
        if ( !( obj->anim.flags & 0x1 ) ) {
            break;
        }
        // fall through
    case 11:
        if ( unit->flags & 0x8 ) {
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        } else {
            unit->step = 0;
            unit->handler = UNITH_DAMAGE;
        }
        break;
    }
}
#endif

/*
================
Btl_MonsterDamage

UNITH_DAMAGE for a monster (invented name, R7). Step 0: the damage's number (Btl_ShowNum kind 4)
unless it heals or the unit is down. Step 1 takes it off the HP (Btl_TakeDamage): at 0 the unit is
down (Btl_SetDown) and goes to UNITH_DOWN, to be beaten (a boss, MONF_BOSS: battleMenuRingSound 0x2A
and Btl_CueSkillSound); else back to its pose (asleep: still) and UNITH_COUNTER
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterDamage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        if ( unit->hitAmount >= 0 && !Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
            Btl_ShowNum( BTLNUM_DAMAGE, ctx->group, ctx->slot );
        }
    } else if ( Btl_TakeDamage( ctx, unit, ctx->group, ctx->slot ) ) {
        Btl_PlayAnim( ctx, unit->objId, -1, 1 );
        Btl_SetDown( ctx, unit );
        unit->step = 0;
        unit->handler = UNITH_DOWN;
        if ( unit->def->flags & MONF_BOSS ) {
            battleMenuRingSound = 0x2A;
            Btl_CueSkillSound();
        }
    } else {
        if ( Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
            Btl_PlayAnim( ctx, unit->objId, -1, 1 );
        } else {
            Btl_PlayAnim( ctx, unit->objId, 0, 0 );
        }
        unit->step = 0;
        unit->handler = UNITH_COUNTER;
    }
}

/*
================
Btl_MonsterCounter

UNITH_COUNTER for a monster (invented name, R7): with MONT_COUNTERS and Btl_TryCounter,
"Counterattack!" (BTL_MSG_COUNTER), then its counter command (counterCmd) becomes a plain
attack (Btl_SetMonsterAttack) at the unit that hit it, from UNITH_AIM (flag 0x4). Otherwise
UNITH_IDLE
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterCounter( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        if ( ( unit->def->traits & MONT_COUNTERS ) && Btl_TryCounter( ctx, unit ) ) {
            unit->step++;
            // RULE-EXCEPTION: R25, a seventh argument the callee does not read (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_COUNTER, 0, 0, 0, 0, 0, 0 );
        } else {
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
    } else {
        unit->cmd = &unit->counterCmd;
        Btl_SetMonsterAttack( unit );
        unit->cmd->targetGroup = unit->hitByGroup;
        unit->cmd->targetSlot = unit->hitBySlot;
        unit->step = 0;
        unit->handler = UNITH_AIM;
        unit->flags |= 0x4;
    }
}

/*
================
Btl_MonsterDodge

UNITH_DODGE for a monster, a parried hit (invented name, R7). With MONT_DODGES the unit
steps off in 4 frames and comes back with "miss" (hitAmount -1, Btl_ShowNum BTLNUM_MISS) when the
attacker reaches UNITH_RETURN; without it, "miss" at once. Then UNITH_COUNTER
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterDodge( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        if ( unit->def->traits & MONT_DODGES ) {
            unit->move.from = unit->move.pos;
            unit->move.to = unit->move.pos;
            unit->move.to.vy = 0;
            unit->move.to.vx -= 0x2800;
            unit->move.to.vz += 0x2800;
            Gfx_TurnView( &obj->view, 0, -0x200, 0 );
            unit->move.frames = 4;
            unit->move.left = 4;
        } else {
            unit->hitAmount = -1;
            Btl_ShowNum( BTLNUM_MISS, ctx->group, ctx->slot );
        }
    } else if ( unit->def->traits & MONT_DODGES ) {
        Btl_StepMove( &unit->move );
        if ( ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot].handler == UNITH_RETURN ) {
            unit->hitAmount = -1;
            Btl_ShowNum( BTLNUM_MISS, ctx->group, ctx->slot );
            unit->move.pos = unit->move.from;
            Gfx_TurnView( &obj->view, 0, 0x200, 0 );
            unit->handler = UNITH_COUNTER;
            unit->step = 0;
            unit->flags &= ~0x20;
        }
    } else if ( ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot].handler
                == UNITH_RETURN ) {
        unit->handler = UNITH_COUNTER;
        unit->step = 0;
        unit->flags &= ~0x20;
    }
}

/* ===== The monsters' unit handlers: beaten ===== */

/*
================
Btl_StepBeatenRays

Sets up the n lines from the rays of beatenRays around obj's screen position: grey to black
from the inner to the outer end, the outer end shrinking and the ray turning each frame. Returns
the rays still running (invented name, R7)
================
*/
s32 Btl_StepBeatenRays( btlLine_t *line, s32 n, btlObj_t *obj )
{
    btlRay_t        *ray;
    DVECTOR         centre;
    s32             len;
    s32             i;
    s32             live;

    centre.vx = obj->screen.xy.vx - 160;
    centre.vy = obj->screen.xy.vy - 120;
    live = 0;
    for ( i = 0; i < n; i++, line++ ) {
        ray = &beatenRays[i];
        if ( ray->delay != 0 ) {
            ray->delay--;
            live++;
            setVector( &line->p0, 0, 0, 0 );
            setVector( &line->p1, 0, 0, 0 );
            line->color0.r = 0;
            line->color0.g = 0;
            line->color0.b = 0;
            line->color1.r = 0;
            line->color1.g = 0;
            line->color1.b = 0;
        } else if ( ray->outer != 0 ) {
            len = ray->outer - ray->length;
            if ( len < 0 ) {
                len = 0;
            }
            line->p0.vx = centre.vx + rcos( ray->angle ) * len / 4096;
            line->p0.vy = centre.vy + rsin( ray->angle ) * len / 4096;
            line->p0.vz = 0;
            line->p1.vx = centre.vx + rcos( ray->angle ) * ray->outer / 4096;
            line->p1.vy = centre.vy + rsin( ray->angle ) * ray->outer / 4096;
            line->p1.vz = 0;
            line->color0.r = 0;
            line->color0.g = 0;
            line->color0.b = 0;
            line->color1.r = 0x60;
            line->color1.g = 0x60;
            line->color1.b = 0x60;
            ray->outer -= 24;
            if ( ray->outer < 0 ) {
                ray->outer = 0;
            }
            ray->angle = ( ray->angle + 16 ) % 4096;
            live++;
        }
    }
    return live;
}

/*
================
Btl_MonsterBeaten

UNITH_DOWN for a monster: beaten (invented name, R7). Step 0, once Btl_CountNums has no number left:
a boss (MONF_BOSS) in group 0 either ends every unit at once (ctx->flags 0x10; step 13) or dies in
rays (Btl_CamFixedOnUnit, music, steps 1-2: the 64 rays of Btl_StepBeatenRays, the field and lights
darkened, then a fade and its last animation, steps 8-9). Otherwise by the hit that beat it: a party
skill (CMD_SKILL) starts the slot's finishing effect (Btl_StartRudyFinish, Btl_StartJackFinish,
Btl_StartCeciliaFinish, also for a Guardian), waited for at step 10; a plain attack goes to step 11.
Step 11 shrinks the model away (Btl_SetObjLight; a boss fades out instead, step 14). The last step
books exp, gella and the drop (dropItem at dropChance in 100, at most 6) into ctx and removes the
unit (Btl_QueueRemoval). Each call counts D_800D2AB8 up; step 0 of a monster that is not such a boss
counts scriptBlock.monstersBeaten up
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterBeaten( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlLineSet_t            *part;
    btlLine_t               *lines;
    btlGroup_t              *group;
    // RULE-EXCEPTION: R30: the command's target unit, and in the case-0 loop each group member;
    // a member local of its own takes $v0 there where retail has $v1 (global allocation)
    btlUnit_t               *other;
    btlCmd_t                *cmd;
    s32                     g;
    s32                     slot;
    s32                     kind;
    s32                     i;
    s32                     j;

    D_800D2AB8++;
    switch ( unit->step ) {
    case 0:
        if ( Btl_CountNums( ctx ) ) {
            break;
        }
        if ( ( unit->def->flags & MONF_BOSS ) && ctx->group == 0 ) {
            if ( ctx->flags & 0x10 ) {
                for ( i = 0; i < ctx->groups.count; i++ ) {
                    g = ctx->groups.ids[i];
                    group = &ctx->groups.group[g];
                    for ( j = 0; j < group->count; j++ ) {
                        slot = group->ids[j];
                        other = &group->unit[slot];
                        other->step = 0;
                        other->handler = UNITH_IDLE;
                        Btl_QueueRemoval( g, slot );
                    }
                }
                unit->step = 13;
                unit->handler = UNITH_DOWN;
            } else {
                unit->step = 1;
                Btl_CamFixedOnUnit( ctx, unit );
                Snd_PlayMusic( 0x20000 );
                Snd_Play( SND_XA | SND_HOLD );
            }
            break;
        }
        other = &ctx->party->unit[unit->hitBySlot];
        if ( other->cmd->kind == CMD_SKILL ) {
            unit->step = 10;
            kind = other->slot;
            if ( unit->flags & 0x880 ) {
                kind = CHAR_CECILIA;
            }
            switch ( kind ) {
            case CHAR_RUDY:
                Btl_StartRudyFinish( ctx, unit );
                break;
            case CHAR_JACK:
                Btl_StartJackFinish( ctx, unit );
                break;
            case CHAR_CECILIA:
                Btl_StartCeciliaFinish( ctx, unit );
                break;
            }
        } else if ( other->cmd->kind == CMD_GUARDIAN ) {
            unit->step = 10;
            Btl_StartCeciliaFinish( ctx, unit );
        } else {
            unit->step = 11;
            obj->shadow &= ~0x1;
            obj->view.heading = 0;
            Snd_Play( 0x34 );
        }
        scriptBlock.monstersBeaten++;
        break;
    case 1:
        if ( Btl_IsCameraMoving( ctx ) ) {
            break;
        }
        unit->step++;
        part = Btl_NewLineSet( 0, 64, 9, 2 );
        lines = part->lines;
        for ( i = 0; i < 64; i++ ) {
            beatenRays[i].length = rand() % 50 + 100;
            beatenRays[i].outer = 200;
            beatenRays[i].angle = rand() % 4096;
            beatenRays[i].delay = i * 4 + rand() % 10;
        }
        Btl_StepBeatenRays( lines, 64, obj );
        Btl_SetFieldColor( ctx, -80, -80, -80, 150, 1 );
        Btl_SetLightColor( ctx, 0x4000, 0x4000, 0x4000, 150, 0, 2 );
        Btl_SetLightColor( ctx, 0x80, 0x80, 0x80, 150, 0, 4 );
        break;
    case 2:
        Btl_StepBeatenRays( btlLineSets[0].lines, 64, obj );
        for ( i = 0; i < 64; i++ ) {
            if ( beatenRays[i].outer == 0 ) {
                beatenRays[i].length = rand() % 50 + 100;
                beatenRays[i].outer = 200;
                beatenRays[i].angle = rand() % 4096;
                beatenRays[i].delay = 0;
            }
        }
        if ( ctx->fieldFlags & 0x2 ) {
            break;
        }
        unit->step = 8;
        Btl_FreeLineSets();
        Btl_ReturnFieldColor( ctx, 16 );
        Btl_ReturnLightColor( ctx, 16, 6 );
        Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0, 0, 0, 2, -16 );
        break;
    case 8:
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, unit->beatenAnim - 1, 4 );
        Snd_Play( 0x34 );
        break;
    case 9:
        if ( obj->anim.flags & 0x1 ) {
            unit->step = 11;
            obj->shadow &= ~0x1;
            obj->view.heading = 0;
            Snd_Play( 0x34 );
        }
        break;
    case 11:
        if ( unit->flags & 0x1000 ) {
            unit->step++;
            break;
        }
        if ( ( unit->def->flags & MONF_BOSS ) && ctx->group == 0 ) {
            Btl_StartFadeOut( ctx, unit, unit );
            unit->step = 14;
            break;
        }
        {
            MATRIX  shape = { { { 2, 0, 0 }, { 0, 1, 0 }, { 1, 1, 2 } }, { 0, 0, 0 } };
            CVECTOR pair;

            pair = beatenLightColor;
            for ( i = 0; i < 3; i++ ) {
                for ( j = 0; j < 3; j++ ) {
                    shape.m[i][j] *= obj->view.scale.vy;
                }
            }
            Btl_SetObjLight( obj, shape, pair );
        }
        obj->view.scale.vy -= 0x100;
        if ( obj->view.scale.vy > 0 ) {
            break;
        }
        obj->view.scale.vy = 0;
        obj->view.scale.vx -= 0x100;
        obj->view.scale.vz -= 0x100;
        if ( obj->view.scale.vz > 0 ) {
            break;
        }
        obj->view.scale.vz = 0;
        obj->view.scale.vx = 0;
        unit->step++;
        break;
    case 12:
        obj->flags = 0;
        // fall through
    case 13:
        other = &ctx->party->unit[unit->hitBySlot];
        cmd = other->cmd;
        if ( cmd->kind == CMD_SKILL && ( cmd->action == 0x3E || cmd->action == 0x5F )
             && unit->def->dropChance ) {
            unit->dropChance = 100;
        }
        Btl_QueueRemoval( ctx->group, ctx->slot );
        ctx->exp += unit->def->exp;
        ctx->gella += unit->def->gella;
        ctx->extraGella += unit->stolenGella;
        if ( ctx->flags & 0x10 ) {
            if ( !( ctx->flags & 0x20 ) ) {
                ctx->gella = 0;
            }
        }
        if ( Btl_Chance( 100, unit->dropChance ) && ctx->dropCount < 6 ) {
            ctx->drops[ctx->dropCount] = unit->dropItem;
            ctx->dropCount++;
        }
        unit->step = 0;
        unit->handler = UNITH_IDLE;
        break;
    case 10:
    case 14:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step = 12;
        }
        break;
    }
}

/* ===== The monsters' unit handlers: skills, running away, restless ===== */

/*
================
Btl_MonsterStartSkill

UNITH_SKILL for a monster: the skill's name (BTL_MSG_ENEMY_SKILL) and the menu record's sound
from its enemy-skill entry (invented name, R7). A spell (CMD_ENEMY_SPELL): animation 3,
Btl_LoadActionFiles kind 2, at the hit frame (Btl_IsMonsterAtHitFrame) Btl_StartAbsorbableCastRing
for an absorbable spell (spellDef_t.absorbable) or Btl_StartCastRing, then once the effects and the
animation are done Btl_PaySpell. A skill: the name at the target, Btl_LoadActionFiles kind 3 until
btlMsgBox clears. Both go to UNITH_RUN_SKILL
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterStartSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // R36: declared, unused; Btl_MonsterAim uses it at sp+0x18, the same slot among its locals
    btlMove_t    move;

    if ( unit->cmd->kind == CMD_ENEMY_SPELL ) {
        switch ( unit->step ) {
        case 0:
            unit->step++;
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
            // (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_ENEMY_SKILL, 0, 0, unit->cmd->action, 0, 0, 0 );
            Btl_PlayAnim( ctx, unit->objId, 3, 4 );
            battleMenuRingSound = (s8)Btl_GetEnemySkillDef( unit->cmd->action )->sound;
            Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_START );
            break;
        case 1:
            Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_POLL );
            if ( Btl_IsMonsterAtHitFrame( obj, unit ) ) {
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
                Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_FINISH );
                Btl_PaySpell( ctx, unit );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                Btl_LoadActionFiles( (s32)ctx, AFILES_SPELL, unit->cmd->action, AFMODE_POLL );
            }
            break;
        }
    } else {
        switch ( unit->step ) {
        case 0:
            unit->step++;
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
            // (btl_unit.h)
            Btl_ShowMessage( BTL_MSG_ENEMY_SKILL, unit->group, unit->cmd->targetSlot,
                           unit->cmd->action, 0, 0, 0 );
            battleMenuRingSound = (s8)Btl_GetEnemySkillDef( unit->cmd->action )->sound;
            Btl_LoadActionFiles( (s32)ctx, AFILES_ENEMY_SKILL, unit->cmd->action, AFMODE_START );
            break;
        case 1:
            if ( btlMsgBox.state == 0 ) {
                Btl_LoadActionFiles( (s32)ctx, AFILES_ENEMY_SKILL, unit->cmd->action,
                                     AFMODE_FINISH );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                Btl_LoadActionFiles( (s32)ctx, AFILES_ENEMY_SKILL, unit->cmd->action, AFMODE_POLL );
            }
            break;
        }
    }
}

/*
================
Btl_MonsterRunSkill

UNITH_RUN_SKILL for a monster: runs the skill's effect (Btl_RunEnemySkillCmd) (invented name, R7).
Done (1): the view and pose back, UNITH_IDLE; 2: UNITH_RETURN
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterRunSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // decision Q: 17 effect entries; EU (cdk) keeps the same 0x440 (make eucheck: source)
    btlEffectEntry_t        entries[17];           // R36: declared, unused
    s32                     done;

    done = Btl_RunEnemySkillCmd( ctx, unit, obj );
    if ( done ) {               // retail tests 0 before the switch (US and EU)
        switch ( done ) {
        case 1:
            Gfx_ResetViewTurn( &obj->view );
            Btl_PlayAnim( ctx, unit->objId, 0, 0 );
            unit->step = 0;
            unit->handler = UNITH_IDLE;
            break;
        case 2:
            unit->step = 0;
            unit->handler = UNITH_RETURN;
            break;
        }
    }
}

/*
================
Btl_MonsterRunAway

UNITH_RUN_AWAY for a monster, CMD_RUN_AWAY (invented name, R7): " runs away."
(BTL_MSG_RUNS_AWAY) with the camera home; once the message is gone UST_DOWN and sound 0x44; then
the model shrinks by a tenth a frame in x and z, turns and rises until both are below 0x80, and
the unit is removed (Btl_QueueRemoval)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterRunAway( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    switch ( unit->step ) {
    case 0:
        unit->step++;
        // RULE-EXCEPTION: R25, a seventh argument the callee does not read (btl_unit.h)
        Btl_ShowMessage( BTL_MSG_RUNS_AWAY, ctx->group, ctx->slot, 0, 0, 0, 0 );
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
        break;
    case 1:
        if ( btlMsgBox.state == 0 ) {
            unit->step++;
            Btl_SetBit( unit, unit->stateBits, UST_DOWN );
            Snd_Play( 0x44 );
        }
        break;
    case 2:
        obj->view.scale.vx = obj->view.scale.vx * 9 / 10;
        if ( obj->view.scale.vx < 0 ) {
            obj->view.scale.vx = 0;
        }
        obj->view.scale.vz = obj->view.scale.vz * 9 / 10;
        if ( obj->view.scale.vz < 0 ) {
            obj->view.scale.vz = 0;
        }
        obj->view.rot.vy += 0x180;
        unit->move.pos.vy -= 0x600;
        if ( obj->view.scale.vx < 0x80 && obj->view.scale.vz < 0x80 ) {
            obj->flags = 0;
            Btl_QueueRemoval( ctx->group, ctx->slot );
            unit->step = 0;
            unit->handler = UNITH_IDLE;
        }
        break;
    }
}

/*
================
Btl_MonsterRestless

UNITH_RESTLESS for a monster, CMD_RESTLESS (invented name, R7): its animation and " is
restless!" (BTL_MSG_RESTLESS) with the camera home; UNITH_IDLE once the message is gone
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterRestless( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, -1, 8 );
        // RULE-EXCEPTION: R25, a seventh argument the callee does not read (btl_unit.h)
        Btl_ShowMessage( BTL_MSG_RESTLESS, ctx->group, ctx->slot, 0, 0, 0, 0 );
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
    } else if ( btlMsgBox.state == 0 ) {
        unit->step = 0;
        unit->handler = UNITH_IDLE;
    }
}

/*
================
func_8008775C

Counts the step up once and does nothing else: in no table and without a caller (role open)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_8008775C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
    }
}

/* ===== The monsters' dispatcher (monsterHandlers) ===== */

/*
================
Btl_RunMonsterHandler

A monster unit's step function (btl_main's Btl_InitGroups sets it): runs handler idx of
monsterHandlers for unit (invented name, R7)
================
*/
s32 Btl_RunMonsterHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit )
{
    btlObj_t *obj;

    obj = &btlObjs[unit->objId];
    monsterHandlers[idx]( ctx, unit, obj );
    return 0;
}
