// 74684.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define BATTLE_MENU_RING_AS_FIELDS /* decision N: see 7EDCC.h */
#define D_8010E14C_AS_MEMBER    /* decision R: see 74684.h */
#define D_8010DFB8_AS_EXT       /* decision R: see game_state.h */
#include "common.h"
#include "main/main.h"

#include <rand.h>

// BUG: this unit was compiled against the loose field battleMenuRingSound (the sound field unk_6 of
// the battle-menu record battleMenuRing), not the record (decision N in AGENTS.md): only a scalar
// of its own gives retail's store order in Btl_PartyAim and Btl_MonsterStartSkill (GCC's alias rule, a
// fixed scalar against a varying struct reference)
extern s16              battleMenuRingSound; // RULE-EXCEPTION: R2, decision N (see above)
// BUG: this unit was compiled against a larger D_8010DFB8 that holds D_8010E14C at +0x194
// (decision R): Btl_MonsterBeaten increments it through a register holding its address, which GCC 2.7
// does only for a member of an object that is not small data (loose: lw/sw on the symbol), and
// EU's code adds +0x194 to the address of D_8010DFB8
extern unk8010DFB8Ext_t D_8010DFB8;     // RULE-EXCEPTION: R2, decision R

CVECTOR D_800D287C = { 0x20, 0x00, 0x40, 0x00 };

s32 D_800D2AB0;                     /* .sbss: this unit reaches them through $gp */
u8 D_800D2AB8;

/*
================
Btl_RunPartyHandler

Runs 712B4's handler idx for unit
================
*/
s32 Btl_RunPartyHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit )
{
    btlObj_t *obj;

    obj = &btlObjs[unit->objId];
    partyHandlers[idx]( ctx, unit, obj );
    return 0;
}

/*
================
Btl_MonsterIdle

Starts the next step at once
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

Step 0: faces and starts the move to the command's target (Btl_SetMoveToTarget; func_8007F4C0 for
kind 0xFF). Then by kind: 0xFF moves on by the target's distance / 20 and starts step 3; 0xFD
and 0xFE wait for Btl_IsCameraMoving and start step 11. Each func_8006FF60 result goes through one
local, dist: retail divides it in $a2, which only global allocation (a local used in more than
one block) gives; US and EU (cdk) are exact with it
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterAim( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlMove_t    move;
    s32                 dist;

    if ( unit->step == 0 ) {
        unit->step++;
        Btl_SetMoveToTarget( ctx, unit, &move, unit->cmd->targetGroup, unit->cmd->targetSlot );
        if ( unit->cmd->kind == CMD_ENEMY_ATTACK ) {
            func_8007F4C0( ctx, unit, &move );
        }
        // RULE-EXCEPTION: R25, undeclared (5BA18.h): its result goes to a halfword anyway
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
            func_8007B138( ctx, &unit->move, 7 );
            break;
        }
    } else {
        switch ( unit->cmd->kind ) {
        case CMD_ENEMY_ATTACK:
            if ( !func_800819B4( unit ) ) {
                dist = func_8006FF60( ctx, GROUP_PARTY, unit->cmd->targetSlot, unit->unk_104 );
                Btl_ShortenMove( &unit->move, dist );
            }
            move = unit->move;
            Btl_AddPos( &move.from, &unit->offset );
            dist = func_8006FF60( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot, unit->unk_104 );
            func_8007B138( ctx, &move, dist / 20 );
            unit->step = 0;
            unit->handler = UNITH_ATTACK;
            break;
        case CMD_ENEMY_SKILL:
            if ( ( unit->def->unk_87 & 0x80 ) && !Btl_TestBit( unit->stateBits, 45 )
                 && !func_800819B4( unit ) ) {
                Btl_SetBit( unit, unit->stateBits, 45 );
                dist = func_8006FF60( ctx, GROUP_PARTY, unit->cmd->targetSlot, unit->unk_104 );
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

Runs the unit's attack animation by the kind func_800819B4 returns, stepping at the frames of
unk_8->unk_2C (Btl_IsAnimAt): kind 0 one hit, kinds 1 and 2 up to four hits after a jump
(Btl_CamLookAt), kind 3 up to four hits in place; then waits for bit 0x1 of unk_A38.unk_C
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterAttack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    u8              *frames;
    VECTOR pos;
    s32             hit;

    frames = unit->def->unk_2C[0];
    switch ( func_800819B4( unit ) ) {
    case 0:
        switch ( unit->step ) {
        case 0:
            if ( Btl_IsCameraMoving( ctx ) ) {
                break;
            }
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
            if ( unit->def->unk_2C[0][6] >= 0x39 && unit->def->unk_2C[0][6] < 0x44 ) {
                Snd_Play( unit->def->unk_2C[0][6] );
            }
            Snd_Play( 0x180000 );
            break;
        case 1:
            if ( !Btl_IsAnimAt( obj, frames[0] ) ) {
                break;
            }
            unit->step++;
            unit->move.left = unit->move.frames = ( frames[2] - frames[0] ) * 3 / 2;
            if ( !( unit->flags & 0x2 ) ) {
                Btl_CamFollowUnit( ctx, unit );
                func_80079AA8( ctx, &unit->move.to, 32 );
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
            func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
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
            if ( unit->def->unk_2C[0][6] >= 0x39 && unit->def->unk_2C[0][6] < 0x44 ) {
                Snd_Play( unit->def->unk_2C[0][6] );
            }
            Snd_Play( 0x180000 );
            break;
        case 1:
            if ( !Btl_IsAnimAt( obj, frames[0] ) ) {
                break;
            }
            unit->step++;
            unit->move.left = unit->move.frames = ( frames[1] - frames[0] ) * 3 / 2;
            if ( !( unit->flags & 0x2 ) ) {
                Btl_CamFollowUnit( ctx, unit );
                func_80079AA8( ctx, &unit->move.to, 32 );
            }
            break;
        case 2:
            Btl_StepMove( &unit->move );
            if ( func_800819B4( unit ) == 1 ) {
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
                func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                func_80080F44( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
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
            if ( unit->def->unk_2C[0][6] >= 0x39 && unit->def->unk_2C[0][6] < 0x44 ) {
                Snd_Play( unit->def->unk_2C[0][6] );
            }
            Snd_Play( 0x180000 );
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
            func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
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

Moves unit from unit->unk_158 in 4 frames (Btl_StepMove), then Gfx_ResetViewTurn and the next step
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

/*
================
Btl_MonsterTakeHit

712B4's Btl_PartyTakeHit for this unit's handlers: bit 25 of unk_1D ends the command at once
(func_8002DC34, Btl_SetDown, Btl_StartModelBurst), bit 8 may run func_8008086C, and a negative
hitAmount skips Btl_RollCritical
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
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            Btl_SetDown( ctx, unit );
            unit->step = 11;
            unit->handler = UNITH_DOWN;
            unit->flags |= 0x1000;
            Btl_StartModelBurst( ctx, unit, 2, 2, 10 );
        } else if ( !( unit->flags & 0x20 ) ) {
            if ( Btl_TestBit( unit->stateBits, UST_SLEEP ) && Btl_Chance( 100, 25 ) ) {
                func_8008086C( ctx, unit );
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
                    func_8007DDBC( 5, ctx->group, ctx->slot );
                    unit->step = 0;
                    unit->handler = UNITH_DAMAGE;
                } else {
                    unit->step = 0;
                    unit->handler = UNITH_REACT;
                }
            } else {
                func_8007DDBC( 6, ctx->group, ctx->slot );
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

INCLUDE_ASM("asm/main/nonmatchings/74684", Btl_MonsterReact);
#ifdef NON_MATCHING
// NON_MATCHING: 2 words: retail keeps the -1 for D_800D2AB0 in $a2, not $v0. The frame is
// retail's with the declared, unused move of decision B2 (Btl_MonsterAim uses it at sp+0x18, as
// Btl_PartyUseItem does, 712B4). Sweep (2026-12-01): permuter default and decl, 5 minutes each:
// nothing below the base
// Sweep 2 (2026-12-02): permuter control 5 minutes: nothing below the base. The -1 is a local
// pseudo of its block (cc1 -dl), which local-alloc gives $v0 when nothing else is live; retail's
// $a2 means the value lived where $v0..$a1 were taken, or had a copy preference for $a2 (obj's
// register, dead on that path)
// Lane 78: a cmd local for target->unk_128 is flat (2); reading unk_0 into kind before the store: 141
// Lane 102: no template siblings (make twins -t). In cc1 -dl the -1 is reg 118, set and stored in
// one block (REG_EQUIV to D_800D2AB0), so local-alloc takes $v0; $a2 needs the value global or tied
/*
================
Btl_MonsterReact

The party member's answer to unit (target: the party slot hitBySlot). Step 0: Btl_PlayAnim for
flag 0x100 (not for command 5), the sound of the unit's first frame list for commands 1 and 5
(command 5 then waits at step 11); for command 3 D_800D2AB0 is 0x20 after func_8009D8B4 or
func_8009E090 (by the target's kind, 2 with flag 0x880), else -1 and the effects func_800A2D5C,
Btl_StartElementBurst and, with flag 0x1, func_800707F4, func_800A2E04 and func_8007D2EC (then step 1, or
func_8007D660 effect 0x1D with the side view on). Steps 1-5 run func_8007C624 twice; steps 10
and 11 end the command (step 7 unless flag 0x8)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterReact( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // R36: declared, unused; Btl_MonsterAim uses it at sp+0x18
    btlMove_t    move;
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
            if ( unit->def->unk_2C[0][7] >= 0x3A && unit->def->unk_2C[0][7] < 0x44 ) {
                Snd_Play( unit->def->unk_2C[0][7] );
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
                func_8009E090( target->cmd->action );
                D_800D2AB0 = 0x20;
                break;
            case CHAR_CECILIA:
                break;
            }
        } else {
            func_800A2D5C( ctx, unit );
            if ( target->attackElements != 0 ) {
                Btl_StartElementBurst( ctx, unit, target->attackElements );
            }
            if ( unit->flags & 0x1 ) {
                func_800707F4( ctx, &Btl_GetUnitMove( unit )->pos );
                func_800A2E04( ctx, unit );
                func_8007D2EC( ctx, target, unit );
                if ( gameSettings.battleView == MVS_MOTION ) {
                    unit->step = 1;
                } else {
                    // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                    func_8007D660( BTL_MSG_CRITICAL, 0, 0, 0, 0, 0 );
                }
            }
        }
        break;
    case 1:
    case 3:
        if ( func_8007D3AC( ctx ) ) {
            D_800D2D78 = 1;
            D_800D2E50 = 12;
            func_800A2E04( ctx, unit );
            unit->step++;
        }
        break;
    case 2:
    case 4:
        unit->step++;
        func_8007C624( ctx, target, unit );
        break;
    case 5:
        if ( func_8007D3AC( ctx ) ) {
            func_800A2E04( ctx, unit );
            if ( D_80104C88.unk_0 == 0 ) {
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                func_8007D660( BTL_MSG_CRITICAL, 0, 0, 0, 0, 0 );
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

First step: unless hitAmount is negative or state bit 9 is set, func_8007DDBC sprite kind 4 for the
target. Next step: once func_80080F94 is done, Btl_PlayAnim and Btl_SetDown, then step 10 (for
flag 0x8000 of unk_88 the menu record's sound 0x2A and func_80090540); otherwise Btl_PlayAnim
(-1, 1 with state bit 8) and step 9
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterDamage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        if ( unit->hitAmount >= 0 && !Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
            func_8007DDBC( 4, ctx->group, ctx->slot );
        }
    } else if ( func_80080F94( ctx, unit, ctx->group, ctx->slot ) ) {
        Btl_PlayAnim( ctx, unit->objId, -1, 1 );
        Btl_SetDown( ctx, unit );
        unit->step = 0;
        unit->handler = UNITH_DOWN;
        if ( unit->def->unk_88 & 0x8000 ) {
            battleMenuRingSound = 0x2A;
            func_80090540();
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

First step: with flag 0x2 of unk_87 in the unit's stats and func_80081634, func_8007D660 effect
0x28, else the command ends; next step the unit's counter command (unk_120, Btl_SetMonsterAttack)
targets its hitByGroup/hitBySlot and becomes kind 2
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterCounter( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        if ( ( unit->def->unk_87 & 0x2 ) && func_80081634( ctx, unit ) ) {
            unit->step++;
            // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
            func_8007D660( BTL_MSG_COUNTER, 0, 0, 0, 0, 0, 0 );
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

Without bit 0x1 of unk_87: hitAmount -1 and func_8007DDBC( 6 ), then waits for the target unit's
step 4. With it, the unit first moves off in 4 frames, back once the target reaches step 4
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterDodge( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        if ( unit->def->unk_87 & 0x1 ) {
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
            func_8007DDBC( 6, ctx->group, ctx->slot );
        }
    } else if ( unit->def->unk_87 & 0x1 ) {
        Btl_StepMove( &unit->move );
        if ( ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot].handler == UNITH_RETURN ) {
            unit->hitAmount = -1;
            func_8007DDBC( 6, ctx->group, ctx->slot );
            unit->move.pos = unit->move.from;
            Gfx_TurnView( &obj->view, 0, 0x200, 0 );
            unit->handler = UNITH_COUNTER;
            unit->step = 0;
            unit->flags &= ~0x20;
        }
    } else if ( ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot].handler == UNITH_RETURN ) {
        unit->handler = UNITH_COUNTER;
        unit->step = 0;
        unit->flags &= ~0x20;
    }
}

/*
================
Btl_StepBeatenRays

Sets up the n lines from the rays of beatenRays around obj's screen position: grey to black
from the inner to the outer end, the outer end shrinking and the ray turning each frame. Returns
the rays still running
================
*/
s32 Btl_StepBeatenRays( btlLine_t *line, s32 n, btlObj_t *obj )
{
    btlRay_t *ray;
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

Handler of a unit's special command (the rays of Btl_StepBeatenRays, Btl_SetFieldColor/Btl_SetLightColor,
then the fade): on its own it starts the rays and ends with Btl_SetObjLight shrinking obj; with
unk_88 bit 0x8000 for group 0 it ends every unit's step instead (ctx->flags bit 0x10) or runs
func_80079824. The last step books the unit's results into ctx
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
        if ( func_8007DAF4( ctx ) ) {
            break;
        }
        if ( ( unit->def->unk_88 & 0x8000 ) && ctx->group == 0 ) {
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
                func_80079824( ctx, unit );
                Snd_PlayMusic( 0x20000 );
                Snd_Play( 0x180000 );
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
                func_800A287C( ctx, unit );
                break;
            case CHAR_JACK:
                func_800A28E0( ctx, unit );
                break;
            case CHAR_CECILIA:
                func_800A2968( ctx, unit );
                break;
            }
        } else if ( other->cmd->kind == CMD_GUARDIAN ) {
            unit->step = 10;
            func_800A2968( ctx, unit );
        } else {
            unit->step = 11;
            obj->shadow &= ~0x1;
            obj->view.heading = 0;
            Snd_Play( 0x34 );
        }
        D_8010DFB8.unk_194++;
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
        func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 2, -16 );
        break;
    case 8:
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, unit->unk_18C - 1, 4 );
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
        if ( ( unit->def->unk_88 & 0x8000 ) && ctx->group == 0 ) {
            Btl_StartFadeOut( ctx, unit, unit );
            unit->step = 14;
            break;
        }
        {
            MATRIX  shape = { { { 2, 0, 0 }, { 0, 1, 0 }, { 1, 1, 2 } }, { 0, 0, 0 } };
            CVECTOR pair;

            pair = D_800D287C;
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
             && unit->def->unk_85 ) {
            unit->unk_10C = 100;
        }
        Btl_QueueRemoval( ctx->group, ctx->slot );
        ctx->exp += unit->def->exp;
        ctx->gella += unit->def->gella;
        ctx->extraGella += unit->unk_1D4;
        if ( ctx->flags & 0x10 ) {
            if ( !( ctx->flags & 0x20 ) ) {
                ctx->gella = 0;
            }
        }
        if ( Btl_Chance( 100, unit->unk_10C ) && ctx->dropCount < 6 ) {
            ctx->drops[ctx->dropCount] = unit->unk_10B;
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

/*
================
Btl_MonsterStartSkill

Command 0xFE (an item): step 0 func_8007D660 effect 0x27, Btl_PlayAnim, the entry's sound and
func_80071740 mode 0 (kind 2); step 1 waits for the hit frame (func_8008E14C) and starts
func_800A2C08 or func_800A2BBC by the spellDefs entry; step 2 waits for btlEffectsLeft and the
animation, then func_800817D4 and step 12. Other commands: the same effect at the target, kind 3,
waiting for D_80104C88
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
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( BTL_MSG_ENEMY_SKILL, 0, 0, unit->cmd->action, 0, 0, 0 );
            Btl_PlayAnim( ctx, unit->objId, 3, 4 );
            battleMenuRingSound = (s8)Btl_GetEnemySkillDef( unit->cmd->action )->unk_6[2];
            func_80071740( (s32)ctx, 2, unit->cmd->action, 0 );
            break;
        case 1:
            func_80071740( (s32)ctx, 2, unit->cmd->action, 1 );
            if ( func_8008E14C( obj, unit ) ) {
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
                func_80071740( (s32)ctx, 2, unit->cmd->action, 2 );
                func_800817D4( ctx, unit );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                func_80071740( (s32)ctx, 2, unit->cmd->action, 1 );
            }
            break;
        }
    } else {
        switch ( unit->step ) {
        case 0:
            unit->step++;
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( BTL_MSG_ENEMY_SKILL, unit->group, unit->cmd->targetSlot, unit->cmd->action, 0, 0, 0 );
            battleMenuRingSound = (s8)Btl_GetEnemySkillDef( unit->cmd->action )->unk_6[2];
            func_80071740( (s32)ctx, 3, unit->cmd->action, 0 );
            break;
        case 1:
            if ( D_80104C88.unk_0 == 0 ) {
                func_80071740( (s32)ctx, 3, unit->cmd->action, 2 );
                unit->step = 0;
                unit->handler = UNITH_RUN_SKILL;
            } else {
                func_80071740( (s32)ctx, 3, unit->cmd->action, 1 );
            }
            break;
        }
    }
}

/*
================
Btl_MonsterRunSkill

Runs unit's effect command (func_8008EEBC): when it is done (1), the view is reset and the unit
goes back to handler 0; a result of 2 goes to handler 4
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterRunSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    // decision Q: 17 effect entries; EU (cdk) keeps the same 0x440 (make eucheck: source)
    btlEffectEntry_t entries[17];           // R36: declared, unused
    s32                     done;

    done = func_8008EEBC( ctx, unit, obj );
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

Step 0: func_8007D660 effect 2 for the acting unit, both handlers of ctx->cam to 1; 1: once
D_80104C88 clears, state bit 9 and sound 0x44; 2: the model shrinks by a tenth a frame in x and
z, turns and rises until both are below 0x80, then Btl_QueueRemoval ends it
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterRunAway( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    switch ( unit->step ) {
    case 0:
        unit->step++;
        // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
        func_8007D660( BTL_MSG_RUNS_AWAY, ctx->group, ctx->slot, 0, 0, 0, 0 );
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
        break;
    case 1:
        if ( D_80104C88.unk_0 == 0 ) {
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

First step: Btl_PlayAnim and func_8007D660 effect 0x29 for the acting unit, both handlers of
ctx->cam to 1; then waits for D_80104C88 to clear
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 Btl_MonsterRestless( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, -1, 8 );
        // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
        func_8007D660( BTL_MSG_RESTLESS, ctx->group, ctx->slot, 0, 0, 0, 0 );
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
    } else if ( D_80104C88.unk_0 == 0 ) {
        unit->step = 0;
        unit->handler = UNITH_IDLE;
    }
}

/*
================
func_8008775C
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_8008775C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        unit->step++;
    }
}

/*
================
Btl_RunMonsterHandler

Runs this unit's handler idx for unit
================
*/
s32 Btl_RunMonsterHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit )
{
    btlObj_t *obj;

    obj = &btlObjs[unit->objId];
    monsterHandlers[idx]( ctx, unit, obj );
    return 0;
}
