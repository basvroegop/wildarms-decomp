// C4.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/C4.h"
#include "cdef08/30AC.h"

#include <rand.h>

/*
================
func_8017C0C4

Starts effect 0x1F5 on unit: 5 entries of the given kind at the unit's place plus its offset
================
*/
s32 func_8017C0C4( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 time )
{
    btlEffectEntry_t entries[5];
    btlEffect_t *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 5; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = kind;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    n = Btl_StartUpperEffect( ctx, 0x1F5, 5, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = time;
        effect->entries[0].move.left
                = Btl_SizeKindRadius( Btl_GetUnitSizeKind( unit ) ) / 256 + 0x14;
    }
    return 0;
}

/*
================
func_8017C1F0

Starts effect 0x1F4 from unit on target six times: one entry of kind 0x5E at target's place
plus its offset, at height 0, its to.vz target's Btl_SizeKindRadius value / 256, D_800D2D30
pointed at that place; record i keeps both units and i (arg2), its timer i * 4
================
*/
s32 func_8017C1F0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 i;
    s32 id;
    s32 n;      // BUG: never set; retail stores whatever $s4 holds into arg

    entry.flags = 2;
    entry.gfxId = 0x5E;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    D_800D2D30 = &entry.move.from;
    entry.move.from.vy = 0;
    entry.move.to.vz = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    for ( i = 0; i < 6; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x1F4, 1, &entry );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].arg = n;
            btlEffectArgs[id].arg2 = i;
        }
    }
    return 0;
}

/*
================
func_8017C354

Command callback
================
*/
void func_8017C354( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 6 );
    Btl_StartBurst( ctx, target, 0x10, 1, 4, 0x50, 0x50 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017C3D0
================
*/
void func_8017C3D0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C0C4( ctx, target, 0x49, 0x49 );
}

/*
================
func_8017C3F8
================
*/
void func_8017C3F8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C0C4( ctx, target, 0x4B, 0x4B );
}

/*
================
func_8017C420

Command callback: Btl_StartPlainEffect kind 4, 0x3D at target's place plus its offset, raised by its
height
================
*/
s32 func_8017C420( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;

    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= Btl_GetUnitHeight( target );
    Btl_StartPlainEffect( ctx, 4, 0x3D, entry.move.from, 0x20 );
    return 0;
}

/*
================
func_8017C4D8

Starts effect 0x1F6 on target: 12 entries of kind 0x7F at its place plus its offset, raised by
its height, each after a random delay below 16
================
*/
s32 func_8017C4D8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[12];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x7F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy -= Btl_GetUnitHeight( target );
        entries[i].move.frames = rand() % 16;
    }
    id = Btl_StartUpperEffect( ctx, 0x1F6, 12, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->entries[0].move.left
                = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256 + 0x14;
        effect->timer = 0;
    }
    return 0;
}

/*
================
func_8017C634

Command callback: Btl_StartPlainEffect kind 0, 0x7F at target's place plus its offset, raised by its
height; sound 9
================
*/
s32 func_8017C634( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;

    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= Btl_GetUnitHeight( target );
    Btl_StartPlainEffect( ctx, 0, 0x7F, entry.move.from, 0x7D00 );
    Snd_Play( 9 );
    return 0;
}

/*
================
func_8017C6F4

Command handler: a closing frame of 16 line squares round the target's screen place. Step 0
shows the command (Btl_SupportSpellShot), sets the frame delays (D_8017F994: the first 0, the rest 1)
and plays sound 0x22. Steps 1-16 each, once its delay has run out, set up part k (4 lines,
kind 1): a square from (-150, -110)..(150, 110) about the screen centre towards the target's
screen place in 16 steps, its corners white and black in turn. Step 17 sets the delays again
(the first 8, the rest 0); steps 18-33 drop the parts one by one, and step 18 + k jumps to step
39 when Btl_IsMagicBlocked says the command is over. Steps 34-38 show the battle messages
msg..msg + 4 (0x10, or 0x16 for a target with stats flag 0x8000) with the target's name, level,
hp / maxHp, mp / maxMp and its Btl_LowestBit rank, each once btlMsgBox is idle; step
39 frees the parts, runs Btl_CastSpell and returns 1
================
*/
s32 func_8017C6F4( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlUnit_t            *target;
    btlObj_t             *obj;
    btlLine_t *lines;
    btlLineSet_t         *part;
    s32                  x[2];
    s32                  y[2];
    VECTOR               pos;
    s32                  group;
    s32                  slot;
    s32                  msg;
    s32                  done;
    s32                  i;

    group = unit->cmd->targetGroup;
    slot = unit->cmd->targetSlot;
    target = &ctx->groups.group[group].unit[slot];
    obj = &btlObjs[target->objId];
    pos.vx = obj->screen.xy.vx - 160;
    pos.vy = obj->screen.xy.vy - 120;
    pos.vz = 0;
    if ( target->def->flags & MONF_BOSS ) {
        msg = 0x16;
    } else {
        msg = 0x10;
    }
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SupportSpellShot( ctx, unit );
        D_8017F994[0] = 0;
        for ( i = 1; i < 16; i++ ) {
            D_8017F994[i] = 1;
        }
        Snd_Play( 0x22 );
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        i = unit->step - 1;
        if ( D_8017F994[i] ) {
            D_8017F994[i]--;
            break;
        }
        lines = Btl_NewLineSet( i, 4, 1, 0 )->lines;
        x[0] = pos.vx + ( -150 - pos.vx ) * ( 15 - i ) / 16 - 8;
        y[0] = pos.vy + ( -110 - pos.vy ) * ( 15 - i ) / 16 - 8;
        x[1] = pos.vx + ( 150 - pos.vx ) * ( 15 - i ) / 16 + 8;
        y[1] = pos.vy + ( 110 - pos.vy ) * ( 15 - i ) / 16 + 8;
        lines->p0.vx = x[0];
        lines->p0.vy = y[0];
        lines->p0.vz = 0;
        lines->p1.vx = x[1];
        lines->p1.vy = y[0];
        lines->p1.vz = 0;
        lines->color0.r = 0xFF;
        lines->color0.g = 0xFF;
        lines->color0.b = 0xFF;
        lines->color1.r = 0;
        lines->color1.g = 0;
        lines->color1.b = 0;
        lines++;
        lines->p0.vx = x[1];
        lines->p0.vy = y[0];
        lines->p0.vz = 0;
        lines->p1.vx = x[1];
        lines->p1.vy = y[1];
        lines->p1.vz = 0;
        lines->color0.r = 0;
        lines->color0.g = 0;
        lines->color0.b = 0;
        lines->color1.r = 0xFF;
        lines->color1.g = 0xFF;
        lines->color1.b = 0xFF;
        lines++;
        lines->p0.vx = x[1];
        lines->p0.vy = y[1];
        lines->p0.vz = 0;
        lines->p1.vx = x[0];
        lines->p1.vy = y[1];
        lines->p1.vz = 0;
        lines->color0.r = 0xFF;
        lines->color0.g = 0xFF;
        lines->color0.b = 0xFF;
        lines->color1.r = 0;
        lines->color1.g = 0;
        lines->color1.b = 0;
        lines++;
        lines->p0.vx = x[0];
        lines->p0.vy = y[1];
        lines->p0.vz = 0;
        lines->p1.vx = x[0];
        lines->p1.vy = y[0];
        lines->p1.vz = 0;
        lines->color0.r = 0;
        lines->color0.g = 0;
        lines->color0.b = 0;
        lines->color1.r = 0xFF;
        lines->color1.g = 0xFF;
        lines->color1.b = 0xFF;
        unit->step++;
        break;
    case 17:
        unit->step++;
        D_8017F994[0] = 8;
        for ( i = 1; i < 16; i++ ) {
            D_8017F994[i] = 0;
        }
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
        i = unit->step - 18;
        if ( D_8017F994[i] ) {
            D_8017F994[i]--;
            break;
        }
        part = &btlLineSets[i];
        part->used = 0;
        unit->step++;
        if ( Btl_IsMagicBlocked( ctx, unit ) ) {
            unit->step = 39;
        }
        break;
    case 34:
        Btl_ShowMessage( msg, group, slot, 0, 0, 1 );
        unit->step++;
        break;
    case 35:
        if ( btlMsgBox.state == 0 ) {
            Btl_ShowMessage( msg + 1, 0, 0, target->level, 0, 1 );
            unit->step++;
        }
        break;
    case 36:
        if ( btlMsgBox.state == 0 ) {
            Btl_ShowMessage( msg + 2, 0, 0, target->hp, target->maxHp, 1 );
            unit->step++;
        }
        break;
    case 37:
        if ( btlMsgBox.state == 0 ) {
            Btl_ShowMessage( msg + 3, 0, 0, target->mp, target->maxMp, 1 );
            unit->step++;
        }
        break;
    case 38:
        if ( btlMsgBox.state == 0 ) {
            Btl_ShowMessage( msg + 4, 0, 0, Btl_LowestBit( target->weakElements, 8 ) + 1, 0, 1 );
            unit->step++;
        }
        break;
    case 39:
        if ( btlMsgBox.state == 0 ) {
            Btl_FreeLineSets();
            done = 1;
            Btl_CastSpell( ctx );
        }
        break;
    }
    return done;
}

/*
================
func_8017CC60

Starts effect 0x1F7 from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x60, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017CC60( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x60;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, 0x1F7, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
func_8017CDA4

Starts effect 0x1F8 on target: one entry of kind 0x5F at its place plus its offset, for 16
frames; the record keeps target and its Btl_SizeKindRadius value
================
*/
s32 func_8017CDA4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x5F;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    entry.move.left = 0x10;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, 0x1F8, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
Btl_FxFreezeHit

The ice hit, of the spells "Freeze", "Hi-Freeze", "Ice Needle" and "Blizard" (7762C's
Btl_SpellCmdFreeze) and, in cdef03, of "Phazer Zapp" with ELEM_WATER (invented name, R7): sound
0x1D, a burst, a model burst and a flinch
================
*/
void Btl_FxFreezeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 3, 4, 0x6C, 0x6C );
    Btl_StartModelBurst( ctx, target, 6, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017CF28

Starts effect 0x1F9 on target: one entry of kind 0x60, 0x40 frames left
================
*/
s32 func_8017CF28( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x60;
    entry.move.left = 0x40;
    id = Btl_StartUpperEffect( ctx, 0x1F9, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017CF98

Starts effect 0x1FA on target: 16 entries of kind 0x48 at its place plus its offset; sound 5
================
*/
s32 func_8017CF98( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffectEntry_t *entry;
    s32 i;

    for ( i = 0; i < 16; i++ ) {
        entry = &entries[i];
        entry->flags = 4;
        entry->gfxId = 0x48;
        entry->move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entry->move.from, Btl_GetUnitOffset( target ) );
        entry->move.left = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256 + 0x14;
    }
    Btl_StartUpperEffect( ctx, 0x1FA, 16, entries );
    Snd_Play( 5 );
    return 0;
}

/*
================
func_8017D090

Starts effect 0x1FB from unit to target: one entry of kind 0x5C from the one's place to the
other's (each plus its offset); the record keeps target
================
*/
s32 func_8017D090( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x5C;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, 0x1FB, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017D18C

Command callback
================
*/
void func_8017D18C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x27 );
    Btl_StartRing( ctx, target, 0x58, 0x58 );
}

/*
================
func_8017D1D8

Command driver (the template of 7762C's Btl_RunAttackSpell for one group): step 0 starts
func_8017D090 on each live target of the command's group (or its one slot) and lists each
target Btl_TestBit finds with bit 23 in btlReflects (Btl_StartReflectEffect, once per unit). Step 1,
once btlEffectsLeft is down, runs func_8017D18C on the targets not listed. Step 2, once
btlEffectsLeft is down again, runs Btl_CastSpell, then Btl_TryReflect on a listed pair or, for a
target with bit 25, sets its model's scale from its scale and radius (half the height with
bit 32); returns 1 when done
================
*/
s32 func_8017D1D8( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlUnit_t           *target;
    btlObj_t            *view;
    s32                 ret;
    s32                 group;
    s32                 j;
    s32                 n;
    s32                 slot;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        Btl_AttackSpellShot( ctx, unit );
        if ( unit->cmd->targetSlot < 0 ) {
            group = unit->cmd->targetGroup;
            n = 0;
            for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                if ( !( unit->flags & 0x40 ) && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                    Btl_StartReflectEffect( ctx, unit, target );
                    btlReflects[n].caster = unit;
                    btlReflects[n].target = target;
                    target->flags |= 0x40;
                }
                if ( target->hp != 0 ) {
                    func_8017D090( ctx, unit, target );
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( !( unit->flags & 0x40 ) && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[0].caster = unit;
                btlReflects[0].target = target;
                target->flags |= 0x40;
            }
            func_8017D090( ctx, unit, target );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( unit->cmd->targetSlot < 0 ) {
                group = unit->cmd->targetGroup;
                n = 0;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                    if ( btlReflects[n].target == NULL ) {
                        func_8017D18C( ctx, unit, target );
                    }
                }
            } else {
                target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                if ( btlReflects[0].target == NULL ) {
                    func_8017D18C( ctx, unit, target );
                }
            }
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_CastSpell( ctx );
            if ( unit->cmd->targetSlot < 0 ) {
                group = unit->cmd->targetGroup;
                n = 0;
                // BUG: n never moves on (steps 0 and 1 count it with j), so every target asks
                // about the first listed pair (R36: with n++ retail's constant index is lost)
                for ( j = 0; j < ctx->groups.group[group].count; j++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                    if ( btlReflects[n].target != NULL ) {
                        Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                    } else if ( Btl_TestBit( target->stateBits, UST_PRISON ) ) {
                        // the full scale in 48ths, less one 48th per 10 of radius (retail
                        // truncates the step to s16 and the count to u16)
                        view = &btlObjs[target->objId];
                        view->view.scale.vx = view->view.scale.vy = view->view.scale.vz =
                            (s16)( target->scale / 48 ) *
                            ( ( 48 - (u16)( target->radius / 10 ) ) * 48 ) / 48;
                        if ( Btl_TestBit( target->stateBits, UST_BANISH ) ) {
                            view->view.scale.vy =
                                (s16)( target->scale / 48 ) *
                                ( ( 48 - (u16)( target->radius / 10 ) ) * 48 ) / 96;
                        }
                    }
                }
            } else {
                target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                if ( btlReflects[0].target != NULL ) {
                    Btl_TryReflect( ctx, btlReflects[0].caster, btlReflects[0].target );
                } else if ( Btl_TestBit( target->stateBits, UST_PRISON ) ) {
                    view = &btlObjs[target->objId];
                    view->view.scale.vx = view->view.scale.vy = view->view.scale.vz =
                        (s16)( target->scale / 48 ) *
                        ( ( 48 - (u16)( target->radius / 10 ) ) * 48 ) / 48;
                    if ( Btl_TestBit( target->stateBits, UST_BANISH ) ) {
                        view->view.scale.vy =
                            (s16)( target->scale / 48 ) *
                            ( ( 48 - (u16)( target->radius / 10 ) ) * 48 ) / 96;
                    }
                }
            }
            ret = 1;
        }
        break;
    }
    return ret;
}


/*
================
func_8017DA18

Effect handler. Step 1 waits out the record's timer, then moves on; each entry's model
turns on (Btl_SetModel, flag 0x1) at turn 0x400, 0x1000, 0x1000 and starts a random point
(-10..9 times 0xA00 in x and z) that arcs to the record target's place (plus its offset): the
arc's peak height (move.frames) is 0x12C00 above the target's height, and Btl_StartPlainEffect's
kind 0, 0x67 shows at the start. Step 2 moves each model along the arc (Btl_Bezier per axis, the
time move.left counting up by 0x10), spinning it by 0x3C a frame (the other way for a party target);
at 0x200 it plays sound 6, runs Btl_FlinchTargetBy and Btl_StartBurst's hit on the target and is
dropped. The record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017DA18( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        if ( rec->timer > 0 ) {
            rec->timer--;
            break;
        }
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->view.rot.vx = 0x400;
                model->view.rot.vy = 0x1000;
                model->view.rot.vz = 0x1000;
                move->from.vx = ( rand() % 20 - 10 ) * 0xA00;
                move->from.vz = ( rand() % 20 - 10 ) * 0xA00;
                move->from.vy = 0;
                move->pos = move->from;
                Btl_PlaceView( move, &model->view );
                move->to = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].target )->pos;
                Btl_AddPos( &move->to,
                               Btl_GetUnitOffset( btlEffectArgs[rec - btlEffects].target ) );
                move->frames = move->to.vy -
                              Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].target ) - 0x12C00;
                move->left = 0;
                Btl_StartPlainEffect( ctx, 0, 0x67, move->pos, 0x7D00 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->pos.vx = Btl_Bezier( move->from.vx / 256, move->from.vx / 256,
                                                 move->to.vx / 256, move->left ) << 8;
                move->pos.vy = Btl_Bezier( move->from.vy / 256, move->frames / 256,
                                                 move->to.vy / 256, move->left ) << 8;
                move->pos.vz = Btl_Bezier( move->from.vz / 256, move->from.vz / 256,
                                                 move->to.vz / 256, move->left ) << 8;
                Btl_PlaceView( move, &model->view );
                if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                    model->view.rot.vx += 0x3C;
                } else {
                    model->view.rot.vx -= 0x3C;
                }
                if ( move->left < 0x200 ) {
                    live++;
                } else {
                    Snd_Play( 6 );
                    Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                   btlEffectArgs[rec - btlEffects].unit );
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 1, 1,
                                   0x50, 0x50 );
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
                move->left += 0x10;
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017E008

Every eighth frame of the record's first entry, shows Btl_StartPlainEffect's kind 0, the record's
timer, at the entry's place
================
*/
void func_8017E008( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry )
{
    // (func_8017C634 builds Btl_StartPlainEffect's place in it; this function takes entry's instead)
    // R36: declared, unused; cdef08 func_8017C634 uses it at sp+0x20
    btlEffectEntry_t spot;

    if ( !( rec->entries[0].move.frames & 7 ) ) {
        Btl_StartPlainEffect( ctx, 0, rec->timer, entry->move.pos, 0x7D00 );
    }
}

/*
================
func_8017E06C

Effect handler; the first entry's move.frames counts the frames (func_8017E008). Step 1: the record
moves on and each entry shows its object (kind gfxId, 1) at the centre of a circle, a turn split
evenly between the entries from a random start (to.vy, Btl_CircleMoveXZ); the light D_8017F9D4
starts at 0x20. Step 2: each radius grows by 5 a frame up to the first entry's move.left; then the
record moves on. Step 3: the circle turns by 0x10 a frame while each entry sinks by 0x500 to
-0x12C00; the record ends when every entry is there, takes one from btlEffectsLeft, is freed and the
colours go back. Steps 1 and 3 point the camera at the first entry's place
================
*/
void func_8017E06C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    rec->entries[0].move.frames++;
    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        rec->step++;
        step = 0x1000 / rec->count;
        angle = rand() & 0xFFF;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = angle;
                entry->move.to.vz = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vz += 5;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
                func_8017E008( ctx, rec, entry );
                if ( move->to.vz < rec->entries[0].move.left ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0x10;
                move->pos.vy -= 0x500;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
                func_8017E008( ctx, rec, entry );
                if ( move->pos.vy > -0x12C00 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    }
}

/*
================
func_8017E45C

Effect handler; plays sound 9 every 24 frames. Step 1: the record moves on and each entry
shows its object (kind gfxId, 1) at the centre of a circle, angle i * 0x1000 / n (to.vy,
Btl_CircleMoveXZ). Step 2: each entry waits out its frames, then its radius grows by 10 a frame
up to the first entry's move.left, when it gets a random 16..30 frame wait; once every radius is
out the record moves on. Step 3: each entry waits again, then rises by 0xA00 a frame and goes
once its height is no longer below 0; the record ends when none is left, takes one from
btlEffectsLeft and is freed (Btl_FreeEffectObjs)
================
*/
void func_8017E45C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    if ( !( rec->timer % 24 ) ) {
        Snd_Play( 9 );
    }
    rec->timer++;
    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        rec->step++;
        // R36: dead here; the head of steps 2 and 3, where live counts (decision O). US and EU
        // (make eucheck) are exact with it, 55 and 17 words off without
        live = 0;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = angle;
                entry->move.to.vz = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( entry->move.frames != 0 ) {
                    entry->move.frames--;
                } else {
                    move->to.vz += 10;
                }
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, move->to.vy,
                                              move->to.vz ),
                               &obj->view );
                if ( move->to.vz < rec->entries[0].move.left ) {
                    live++;
                } else {
                    move->to.vz = rec->entries[0].move.left;
                    entry->move.ease = rand() % 8 * 2 + 16;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->ease != 0 ) {
                    move->ease--;
                } else {
                    move->pos.vy += 0xA00;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                }
                if ( move->pos.vy < 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

/*
================
func_8017E82C

Effect handler, as cdef01's Btl_EffectSkyBeam but the models face half a turn more when the record
target is a party unit, and when nothing is left func_8017CDA4 runs from the unit on the target
before the record ends
================
*/
void func_8017E82C( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= 0x1;
                    model->flags |= 0x4;
                    model->clutRow = 6;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                           entry->move.to.vz, entry->move.to.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                           entry->move.from.vz,
                                                           entry->move.to.vy,
                                                           entry->move.to.vz );
                    model->view.scale.vy = 0;
                    entry->move.frames = 16;
                    entry->move.left = 16;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    entry->move.frames = 16;
                    entry->move.left = 16;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    prev = move->pos;
                    Btl_StepMove( move );
                    next = move->pos;
                    move->pos = prev;
                    Btl_PlaceView( move, &model->view );
                    prev = move->to;
                    move->to = next;
                    dy = move->from.vy - move->pos.vy;
                    dxz = Btl_MoveLength( move );
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->view.scale.vy = ( dist << 12 ) / 100;
                    move->to = prev;
                    if ( move->left <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( !( move->left & 3 ) ) {
                        Btl_StartPlainEffect( ctx, 0, 0x69, move->pos, 0x7D00 );
                    }
                    if ( move->left > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            func_8017CDA4( ctx, btlEffectArgs[rec - btlEffects].unit,
                           btlEffectArgs[rec - btlEffects].target );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
        break;
    default:
        return;
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}

/*
================
func_8017EDDC

Effect handler. Step 1: each model entry, on its first frame (16 frames left), shows its model,
scales it by the record's btlEffectArgs word arg (in 1/60 steps, a quarter of it kept as the
entry's shrink step) and runs Btl_PlayAnim on the record unit's Btl_GetUnitObjId; it places the
model, and when the delay runs out moves the record on with 4 frames left. Step 2: each model
shrinks by its step until its frames run out, then is dropped; the record ends when no entry
is left, and takes one from btlEffectsLeft
================
*/
void func_8017EDDC( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     live;
    s32                     n;
    s32                     scale;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 0x10 ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= 0x1;
                    n = rec - btlEffects;
                    scale = ( btlEffectArgs[n].arg << 12 ) / 60;
                    entry->move.ease = scale / 4;
                    model->view.scale.vx = scale;
                    model->view.scale.vy = scale;
                    model->view.scale.vz = scale;
                    Btl_PlayAnim( ctx, Btl_GetUnitObjId( btlEffectArgs[n].unit ), -1, 1 );
                }
                Btl_PlaceView( &entry->move, &model->view );
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                } else {
                    rec->step++;
                    entry->move.left = 4;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_PlaceView( &entry->move, &model->view );
                // RULE-EXCEPTION: R30, scale is also the shrink step here: retail keeps both in
                // one register (a second local moves the index and scale of step 1)
                scale = entry->move.ease;
                model->view.scale.vx -= scale;
                model->view.scale.vy -= scale;
                model->view.scale.vz -= scale;
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}
