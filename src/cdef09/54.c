// 54.c -- BIN\CDEF.BIN entry 9, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef09/54.h"

#include <rand.h>

/*
================
func_8017C054

Starts effect 0x455 with no entries
================
*/
s32 func_8017C054( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;

    Btl_StartUpperEffect( ctx, 0x455, 0, &entry );
    return 0;
}

/*
================
func_8017C07C

Command callback: sound 5, then effect 0x456 from unit to target: one entry of kind 0x4E at
target's place plus its offset, raised by its height; the effect's timer 0x30
================
*/
s32 func_8017C07C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    Snd_Play( 5 );
    entry.flags = 4;
    entry.gfxId = 0x4E;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= Btl_GetUnitHeight( target );
    entry.move.left = 0;
    id = Btl_StartUpperEffect( ctx, 0x456, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x30;
        effect->entries[0].move.to.vz = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017C1BC

Command callback
================
*/
void func_8017C1BC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x20 );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0x7E, 0x3C );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017C23C

Starts effect 0x44C from unit to target: one entry of kind 0x4F from unit's place plus its
offset to target's place on the ground
================
*/
s32 func_8017C23C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x4F;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    id = Btl_StartUpperEffect( ctx, 0x44C, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017C334

Starts effect 0x44D on target after time frames: one entry of kind 0x66 that falls from above
it (0x64 over its height) to a random point within its Btl_SizeKindRadius reach around its place
plus its offset, on the ground; the record keeps target and arg6 in its arg. kind0 and
kind1 are not read: the entry is always 4, 0x66, which is what the callers pass
================
*/
s32 func_8017C334( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   s32 kind0, s32 kind1, s32 time, s32 arg6 )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 reach;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x66;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= 0x6400 + Btl_GetUnitHeight( target );
    reach = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    entry.move.from.vx += ( rand() % ( reach * 2 ) - reach ) << 8;
    entry.move.from.vz += ( rand() % ( reach * 2 ) - reach ) << 8;
    entry.move.to = entry.move.from;
    entry.move.from.vy = 0;
    id = Btl_StartUpperEffect( ctx, 0x44D, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = time;
        btlEffectArgs[id].arg = arg6;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017C528

Starts effect 0x44E from unit to target twice: eight entries of kind 0x68 from unit's place
to target's (each plus its offset), D_800D2D30 pointed at the last one's end; each record
keeps both units, unit's height + 0x1400 (arg) and a random phase (arg2), the second's
half a turn on; timers 100 and 2
================
*/
s32 func_8017C528( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;
    s32 phase;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x68;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        D_800D2D30 = &entries[i].move.to;
    }
    phase = rand() & 0xFFF;
    for ( i = 0; i < 2; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x44E, 8, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = ( i != 0 ) ? i * 2 : 100;
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].arg = Btl_GetUnitHeight( unit ) + 0x1400;
            btlEffectArgs[id].arg2 = phase;
        }
        phase += 0x800;
    }
    return 0;
}

/*
================
func_8017C6E8

Command callback
================
*/
void func_8017C6E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 4, 4, 0x51, 0x51 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017C764

Starts effect 0x44F from unit to target: one entry of kind 0x18 from the one's place to the
other's (each plus its offset); the effect's timer 0x80; sound 0x22
================
*/
s32 func_8017C764( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x18;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, 0x44F, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x80;
    }
    Snd_Play( 0x22 );
    return 0;
}

/*
================
func_8017C878

Command callback
================
*/
void func_8017C878( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x22 );
    Btl_StartRing( ctx, target, 0x18, 0x18 );
}

/*
================
func_8017C8C4

Starts effect 0x450 for part n (0..7) of a series: one entry of kind kinds[n] from unit's place
to target's (each plus its offset), with a random move.ease (-900..899) and frame count
(-550..-351); the record keeps both units, valC[n] (arg) and val10[n] (arg2) and waits n * 12
frames. The first part points D_800D2D30 at its end (a stack local: BUG, dangling once this returns)
================
*/
s32 func_8017C8C4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 n )
{
    btlEffectEntry_t entry;
    // per n: the entry's kind, and the record's arg and arg2
    s16                     kinds[8] = { 0x5C, 0x4A, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77 };
    s16                     valC[8]  = { 0x2D, 0x2A, 0x24, 0x27, 0x30, 0x33, 0x36, 0x39 };
    s16                     val10[8] = { 0x70, 0x79, 0x78, 0x6F, 0x7A, 0x7B, 0x7C, 0x7D };
    btlEffect_t             *effect;
    s32                     id;

    entry.flags = 4;
    entry.gfxId = kinds[n];
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    entry.move.ease = rand() % 1800 - 900;
    entry.move.frames = rand() % 200 - 550;
    id = Btl_StartUpperEffect( ctx, 0x450, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = n * 12;
        btlEffectArgs[id].arg = valC[n];
        btlEffectArgs[id].arg2 = val10[n];
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    if ( n == 0 ) {
        D_800D2D30 = &entry.move.to;
    }
    return 0;
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CBCC);
#ifdef NON_MATCHING
/*
================
func_8017CBCC

Command driver: step 0 lists the live party slots (when unit has no character), then picks 8
targets, each a random unit of a random group (or a random listed party slot), noted in
D_80180B3C / D_80180B5C; each target Btl_TestBit finds with bit 23 is listed in btlReflects
(Btl_StartReflectEffect, once per unit), and func_8017C8C4 starts part i on it. Step 1, once
btlEffectsLeft is down, runs Btl_TryReflect on the listed ones and Btl_SpellHitTargetsStill on
the other live ones, then Btl_CastSpell; returns 1 when done NON_MATCHING: lane 103 draft, US
125 words (LCS), EU (cdk) 76 (was 157 / 116). From both compilers: group is set to 4 in the
party arm and stored from its register; the slot-list loop and step 1 compute target first
(target's register); EU has no party pointer (US's spilled ctx + 0x1E64 is 2.7.2's hoisted
invariant). Open: both load unit->flags at the end of each arm and test it at the join (the
tail written in both arms does not cross-jump: 14 calls); the registers (EU: unit $s5, ctx $s4,
count $fp, i $s3; US spills ret, count and the hoisted pointer)
================
*/
s32 func_8017CBCC( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32                 slots[4];
    s32                 ret;
    s32                 count;
    btlUnit_t           *target;
    s32                 i;
    s32                 group;
    s32                 slot;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        Btl_AttackSpellShot( ctx, unit );
        if ( unit->chr == NULL ) {
            count = 0;
            for ( i = 0; i < ctx->groups.group[GROUP_PARTY].count; i++ ) {
                slots[count] = ctx->groups.group[GROUP_PARTY].ids[i];
                target = &ctx->groups.group[GROUP_PARTY].unit[slots[count]];
                if ( target->hp != 0 ) {
                    count++;
                }
            }
        }
        for ( i = 0; i < 8; i++ ) {
            if ( unit->chr != NULL ) {
                group = ctx->groups.ids[rand() % ctx->groups.count];
                D_80180B3C[i] = group;
                slot = ctx->groups.group[group].ids[rand() % ctx->groups.group[group].count];
                D_80180B5C[i] = slot;
                target = &ctx->groups.group[group].unit[slot];
            } else {
                group = 4;
                D_80180B3C[i] = group;
                slot = slots[rand() % count];
                D_80180B5C[i] = slot;
                target = &ctx->groups.group[GROUP_PARTY].unit[slot];
            }
            if ( !( unit->flags & 0x40 ) && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[i].caster = unit;
                btlReflects[i].target = target;
                target->flags |= 0x40;
            }
            func_8017C8C4( ctx, unit, target, i );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            for ( i = 0; i < 8; i++ ) {
                group = D_80180B3C[i];
                slot = D_80180B5C[i];
                target = &ctx->groups.group[group].unit[slot];
                if ( btlReflects[i].target != NULL ) {
                    Btl_TryReflect( ctx, btlReflects[i].caster, btlReflects[i].target );
                } else if ( target->hp != 0 ) {
                    Btl_SpellHitTargetsStill( ctx, group, slot );
                }
            }
            Btl_CastSpell( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CFE8);
#ifdef NON_MATCHING
/*
================
func_8017CFE8

Starts effect 0x451 from unit to target: two entries of kind 0x5D from above unit (at height
0x258) to as far past target, at the same height; the record keeps both units
NON_MATCHING: scheduling wall in the loop tail. Retail loads the destination's vz only after
it stores the new vx (as if the two could alias), and fills the loop branch's delay slot with
the next iteration's first move; this build hoists the load. Tried: index form, x + (x - c)
Lane 12: from / to pointer locals (other base registers for the alias test), the indexed
entries[i] form, and to.vy copied from from.vy: no change or worse; the order is sched1's
priority, not a memory dependence
Lane 67: the vy store between vx and vz, vz before vx, every mix of x + (x - c), -c + x and
x -= c - x: 11..15 words (EU the same); x * 2 - c gives retail's word count but an sll. The
permuter's best (55) loads from.vx and from.vz into temporaries first: retail reads both from
values before to.vz
================
*/
s32 func_8017CFE8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    btlEffectEntry_t *entry;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        entry = &entries[i];
        entry->flags = 2;
        entry->gfxId = 0x5D;
        entry->move.from = Btl_GetUnitMove( unit )->pos;
        entry->move.from.vy = -0x25800;
        entry->move.to = Btl_GetUnitMove( target )->pos;
        entry->move.to.vy = -0x25800;
        entry->move.to.vx += entry->move.to.vx - entry->move.from.vx;
        entry->move.to.vz += entry->move.to.vz - entry->move.from.vz;
    }
    id = Btl_StartUpperEffect( ctx, 0x451, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}
#endif

/*
================
func_8017D140

Starts effect 0x452 on target: two entries of kind 0x23 at its place plus its offset, 0x80
frames left, the first raised by target's height (its move.frames that height / 128), the
second lowered by it (and starting after as many frames)
================
*/
s32 func_8017D140( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x23;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.to.vz = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        entries[i].move.left = 0x80;
        if ( i == 0 ) {
            entries[i].move.from.vy -= Btl_GetUnitHeight( target );
            entries[i].move.frames = entries[i].move.from.vy / 128;
        } else {
            entries[i].move.from.vy += Btl_GetUnitHeight( target );
            entries[i].move.frames = entries[0].move.frames;
        }
    }
    id = Btl_StartUpperEffect( ctx, 0x452, 2, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
    }
    return 0;
}

/*
================
func_8017D2B0

Starts effect 0x453 on target: one entry of kind 0x51 at its place plus its offset, for 32
frames; the record keeps target's Btl_SizeKindRadius value. Sound 5
================
*/
s32 func_8017D2B0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x51;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.left = 0x20;
    id = Btl_StartUpperEffect( ctx, 0x453, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    }
    Snd_Play( 5 );
    return 0;
}

/*
================
func_8017D398

Starts effect 0x454 from unit to target: one entry of kind 0x47 from the one's place to the
other's, both on the ground
================
*/
s32 func_8017D398( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x47;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.from.vy = 0;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    id = Btl_StartUpperEffect( ctx, 0x454, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017D468

Command callback
================
*/
void func_8017D468( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartModelBurst( ctx, target, 7, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017D4D8

Effect handler (models that drop onto the target). Step 1: the record moves on; each entry's model
turns on (Btl_SetModel, flags 0x1 and 0x4, clutRow 6) at its start, aimed along its move
(Btl_AngleTo, half a turn more for a party target; pitched by Btl_NegAngleTo) and stretched to its
length (with the unit's height, Btl_GetUnitHeight) at width 0x800; its frames are 16. Step 2: each
model's end moves to a random point within the target's Btl_SizeKindRadius reach around the
target's place, on the ground; the model aims and stretches again, sound 1 plays, every eighth
frame Btl_StartPlainEffect's kind 0, 0x3D shows at the end, and it goes when its frames run out.
When none is left: sound 0x1D, Btl_FlinchTargetBy on the target, four func_8017C334 drops (at 0,
0x1B, 9 and 0x12 frames) and the record ends, taking one from btlEffectsLeft
================
*/
void func_8017D4D8( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     reach;
    s32                     ofs;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->flags |= 0x4;
                model->clutRow = 6;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->view.rot.vy = Btl_AngleTo( move->from.vz, move->from.vx,
                                                       move->to.vz, move->to.vx );
                model->view.rot.vx = Btl_NegAngleTo( move->from.vy, move->from.vz,
                                                       move->to.vy, move->to.vz );
                if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                    model->view.rot.vy += 0x800;
                }
                dy = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit ) / 256;
                dxz = Btl_MoveLength( move );
                dist = SquareRoot0( dy * dy + dxz * dxz );
                model->view.scale.vx = 0x800;
                model->view.scale.vy = ( dist << 12 ) / 100;
                move->left = 16;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].target )->pos;
                move->to.vy = 0;
                reach = Btl_SizeKindRadius( Btl_GetUnitSizeKind(
                            btlEffectArgs[rec - btlEffects].target ) ) / 256;
                ofs = rand() % ( reach / 5 ) * 10 - reach;
                move->to.vx += ofs << 8;
                ofs = rand() % ( reach / 5 ) * 10 - reach;
                move->to.vz += ofs << 8;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->view.rot.vy = Btl_AngleTo( move->from.vz, move->from.vx,
                                                       move->to.vz, move->to.vx );
                model->view.rot.vx = Btl_NegAngleTo( move->from.vy, move->from.vz,
                                                       move->to.vy, move->to.vz );
                if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                    model->view.rot.vy += 0x800;
                }
                dy = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit ) / 256;
                dxz = Btl_MoveLength( move );
                dist = SquareRoot0( dy * dy + dxz * dxz );
                model->view.scale.vy = ( dist << 12 ) / 100;
                Snd_Play( 1 );
                if ( !( move->left & 7 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x3D, move->to, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    move->left--;
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            Snd_Play( 0x1D );
            Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                btlEffectArgs[rec - btlEffects].unit );
            func_8017C334( ctx, btlEffectArgs[rec - btlEffects].unit, btlEffectArgs[rec - btlEffects].target,
                           4, 0x66, 0, 1 );
            func_8017C334( ctx, btlEffectArgs[rec - btlEffects].unit, btlEffectArgs[rec - btlEffects].target,
                           4, 0x66, 0x1B, 2 );
            func_8017C334( ctx, btlEffectArgs[rec - btlEffects].unit, btlEffectArgs[rec - btlEffects].target,
                           4, 0x66, 9, 3 );
            func_8017C334( ctx, btlEffectArgs[rec - btlEffects].unit, btlEffectArgs[rec - btlEffects].target,
                           4, 0x66, 0x12, 3 );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017DD28

Effect handler. Step 1 counts the record's timer down; for kind 1 (the effect's arg) it tints the
scene (Btl_SetFieldColor: 0x40 grey over 16 frames) and lights the target's object
(Btl_SetObjLight) with the colour matrix colours and the colour 0x40 grey, for kind 3 it fades the
screen (Gfx_SetFade) to blue; then the record moves on and each entry's object (one without a
model) shows (kind gfxId, 1) at its start for 16 frames. Step 2 steps each object along its move
and shows Btl_StartPlainEffect's kind 0, 0x66 at its place every fourth frame until its frames run
out. When none is left the record ends, takes one from btlEffectsLeft and is freed; for kind 2 the
scene and the target's light go back (Btl_ReturnFieldColor, Btl_ClearObjLight)
================
*/
void func_8017DD28( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x28,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    MATRIX                  colours = { { { 0x800, 0x400, 0x200 },
                                          { 0x4000, 0x2000, 0x1000 },
                                          { 0x800, 0x400, 0x200 } },
                                        { 0, 0, 0 } };
    CVECTOR                 colour = { 0x40, 0x40, 0x40, 0 };
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        if ( rec->timer > 0 ) {
            rec->timer--;
            break;
        }
        if ( btlEffectArgs[rec - btlEffects].arg == 1 ) {
            Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
            Btl_SetObjLight( Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].target ), colours,
                           colour );
        }
        if ( btlEffectArgs[rec - btlEffects].arg == 3 ) {
            Gfx_SetFade( 0, 0, 0xFF, 0, 0, 0xFA, 1, -1 );
        }
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( move, &obj->view );
                move->frames = 16;
                move->left = 16;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( !( move->left & 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x66, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            if ( btlEffectArgs[rec - btlEffects].arg == 2 ) {
                Btl_ReturnFieldColor( ctx, 0x20 );
                Btl_ClearObjLight( Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].target ) );
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017E194);
#ifdef NON_MATCHING
/*
================
func_8017E194

Effect handler (objects that circle the unit, gather on the target and spin in). The record's
timer at 100 also colours the scene (0x2000 grey, then D_80180B7C, grey 0x20) and makes
the camera follow the first entry (timer then counts on from 100). Step 1 waits out the timer;
then each entry's object (one without a model) shows (kind gfxId, 1) on a circle around the unit
(Btl_CircleMoveXY, the turn split evenly between the entries from the effect's arg2, radius the
unit's height / 256 + 0x32) and starts from there over 16 frames, angle 0xE0. Step 2 steps each
object (Btl_EaseMove); one that arrives sets out to the target's place (plus its offset) over
48 frames, its frames 0x30 + 4 * i, at its share of the turn; when all have arrived the record
moves on. Step 3 spins each object around the target by 0x100 a frame at a radius that shrinks
with its last 48 frames (from the effect's arg / 256), holding its centre; at the end
Btl_StartBurst's hit and Btl_FlinchTargetBy run on the target. When none is left the record ends,
takes one from btlEffectsLeft, is freed, and (if the scene was coloured) the colours and camera
return over 32 frames
NON_MATCHING: only step 1's head differs (2 words). Retail increments move.frames before it loads
move.left for the step and loads move.left again for the loop test; this build loads it once (CSE)
and increments after the division. A struct store between the division and the loop test
gives the reload (GCC 2.7's CSE drops struct-field loads on a struct store; case 2 reuses its
load), but then the scheduler keeps the increment after the division; all 24 orders of the
head's four statements tried. Lane 12: step 3 walks entry->move.ease as retail once its
fields are read through entry->move with move (set before the timer test) for Btl_StepMove
and after the place call, which takes &entry->move; the empty last delay slot is the implicit
int (s32, R36)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017E194( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  centre;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     step;
    s32                     r;

    switch ( rec->step ) {
    case 1:
        live = 0;
        if ( rec->timer == 100 ) {
            live = 1;
            rec->timer = 0;
        }
        if ( rec->timer > 0 ) {
            rec->timer--;
        } else {
            angle = btlEffectArgs[rec - btlEffects].arg2;
            rec->step++;
            entry = rec->entries;
            step = 0x1000 / rec->count;
            for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
                if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    entry->move.ease = angle;
                    move = &entry->move;
                    move->frames = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit ) / 256
                                   + 0x32;
                    Btl_PlaceView( move, &obj->view );
                    Btl_CircleMoveXY( move, move->ease, move->frames );
                    move->to = move->pos;
                    move->frames = 16;
                    move->left = 16;
                    move->ease = 0xE0;
                }
            }
        }
        if ( live ) {
            rec->timer = 100;
            D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
            Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
            Btl_SetLightColor( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
            Btl_StopLight( ctx );
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    case 2:
        step = 0x1000 / rec->count;
        entry = rec->entries;
        angle = btlEffectArgs[rec - btlEffects].arg2;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_EaseMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( move->left > 0 ) {
                    live++;
                } else {
                    move->to = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].target )->pos;
                    Btl_AddPos( &move->to,
                                Btl_GetUnitOffset( btlEffectArgs[rec - btlEffects].target ) );
                    move->left = i * 4 + 0x30;
                    move->ease = angle;
                    move->frames = 0x30;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        if ( rec->timer >= 100 ) {
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    case 3:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( entry->move.left ) {
                    if ( entry->move.left <= 0x30 ) {
                        Btl_StepMove( move );
                        centre = entry->move.from;
                        entry->move.from = entry->move.pos;
                        entry->move.ease += 0x100;
                        r = btlEffectArgs[rec - btlEffects].arg * entry->move.left / entry->move.frames / 256;
                    } else {
                        entry->move.left--;
                        centre = entry->move.from;
                        r = btlEffectArgs[rec - btlEffects].arg / 256;
                    }
                    Btl_PlaceView( Btl_CircleMoveXY( &entry->move, entry->move.ease, r ), &obj->view );
                    move->from = centre;
                    if ( move->left > 0 ) {
                        live++;
                    } else {
                        Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 1, 2, 0x50, 0x50 );
                        Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                       btlEffectArgs[rec - btlEffects].unit );
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            if ( rec->timer >= 100 ) {
                Btl_ReturnLightColor( ctx, 0x20, 6 );
                Btl_ReturnLight( ctx, 0x20 );
            }
        } else if ( rec->timer >= 100 ) {
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    }
    if ( rec->timer >= 100 ) {
        rec->timer++;
    }
}
#endif

/*
================
func_8017E9F0

Effect handler (spiralling objects). Step 1: the record moves on; each entry's object (one without
a model) shows (kind gfxId, 1); its move keeps 1/128 of the way from its start (from) to its end
(to) as the step (left, frames and ease for x, y and z) and is placed by Btl_CircleMoveXY at one
random angle (below 0xFFF) for all, radius 0; the scene is coloured (0x2000 grey, then D_80180B7C,
grey 0x20). Step 2: while the record's timer runs down, each object's centre moves by the step, its
angle turns by 0xC0 and its radius grows by one every other frame, and it shows
Btl_StartPlainEffect's kind 4, 0x18 at its place. When the timer is out the record ends, takes one
from btlEffectsLeft, is freed and the colours and camera return over 32 frames. While it runs the
camera looks at the first entry
================
*/
void func_8017E9F0( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        angle = rand() % 0xFFF;
        rec->step++;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->left = ( move->to.vx - move->from.vx ) / 128;
                move->frames = ( move->to.vy - move->from.vy ) / 128;
                move->ease = ( move->to.vz - move->from.vz ) / 128;
                move->to.vx = angle;
                move->to.vy = 0;
                Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vx, 0 ),
                               &obj->view );
            }
        }
        D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->from.vx += move->left;
                move->from.vy += move->frames;
                move->from.vz += move->ease;
                move->to.vx += 0xC0;
                if ( rec->timer & 0x1 ) {
                    move->to.vy++;
                }
                Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vx, move->to.vy ),
                               &obj->view );
                Btl_StartPlainEffect( ctx, 4, 0x18, move->pos, 0x20 );
                if ( rec->timer > 0 ) {
                    rec->timer--;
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
        break;
    default:
        return;
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}

/*
================
func_8017EDA8

Effect handler for objects thrown along an arc. Step 1 waits out the record's timer, then
moves on; each entry's object (one without a model) shows (kind gfxId, 1) at its start with
scale 0x2000 and the time move.left at 0. Step 2 moves each object along the arc from move.from to
move.to (Btl_Bezier per axis; the peak is the move's ease in x, frames in y and -0x226 in z),
the time counting up by 0x10 to 0x200, and shows Btl_StartPlainEffect's kind 0, the effect's arg,
at its place every 48. When no object is still flying, sound 0x1D, Btl_StartBurst's hit and
Btl_FlinchTargetBy on the target, and the record ends, takes one from btlEffectsLeft and is freed
================
*/
void func_8017EDA8( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->pos = move->from;
                Btl_PlaceView( move, &obj->view );
                move->left = 0;
                obj->anim.scale.vx = 0x2000;
                obj->anim.scale.vy = 0x2000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->pos.vx = Btl_Bezier( move->from.vx / 256, move->ease,
                                                 move->to.vx / 256, move->left ) << 8;
                move->pos.vy = Btl_Bezier( move->from.vy / 256, move->frames,
                                                 move->to.vy / 256, move->left ) << 8;
                move->pos.vz = Btl_Bezier( move->from.vz / 256, -0x226,
                                                 move->to.vz / 256, move->left ) << 8;
                Btl_PlaceView( move, &obj->view );
                if ( move->left % 48 == 0 ) {
                    Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos, 0x7D00 );
                }
                if ( move->left < 0x200 ) {
                    live++;
                }
                move->left += 0x10;
            }
        }
        if ( !live ) {
            Snd_Play( 0x1D );
            Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 1, 2,
                           btlEffectArgs[rec - btlEffects].arg2, btlEffectArgs[rec - btlEffects].arg2 );
            Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                btlEffectArgs[rec - btlEffects].unit );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

/*
================
func_8017F1B8

Effect handler, as cdef05 Btl_EffectBolt: step 1 shows each entry's model (Btl_SetModel, flag
0x1), placed, at height scale 0x2000, as a 64-frame move. Step 2 steps and places each model;
entry 0 shows Btl_StartPlainEffect's kind 0, 0x67 (and four frames later 0x5A) at its place on the
ground every eight frames and picks a random y angle, each later entry turning a quarter more;
at 32 frames left entry 0 plays sound 0x1C and hits the record's target (Btl_StartBurst,
Btl_FlinchTargetBy). A model whose frames run out is dropped; the record ends when no entry is left,
and takes one from btlEffectsLeft
================
*/
void func_8017F1B8( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;  // BUG: set by entry 0 only; unset if entry 0 is not shown

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
                entry->move.frames = 0x40;
                entry->move.left = 0x40;
                model->view.scale.vy = 0x2000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &model->view );
                if ( i == 0 ) {
                    if ( !( entry->move.left & 7 ) ) {
                        entry->move.pos.vy = 0;
                        Btl_StartPlainEffect( ctx, 0, 0x67, entry->move.pos, 0x7D00 );
                    }
                    if ( ( entry->move.left & 7 ) == 4 ) {
                        entry->move.pos.vy = 0;
                        Btl_StartPlainEffect( ctx, 0, 0x5A, entry->move.pos, 0x7D00 );
                    }
                    angle = rand() & 0xFFF;
                } else {
                    angle += 0x400;
                }
                model->view.rot.vy = angle;
                if ( entry->move.left > 0 ) {
                    if ( entry->move.left == 0x20 && i == 0 ) {
                        Snd_Play( 0x1C );
                        Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 2,
                                       0x6D, 0x6D );
                        Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                       btlEffectArgs[rec - btlEffects].unit );
                    }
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

/*
================
func_8017F53C

Effect handler. Step 1: the record moves on and each entry shows its object (kind gfxId, 1) on a
circle around its place, at angle i * ( 0x1000 / n + 0x800 ) and its radius (to.vz,
Btl_CircleMoveXZ). Step 2: the first entry turns by 0x80 a frame and rises by its move.frames, the
others turn back and sink; every other frame each shows Btl_StartPlainEffect's kind 0, 0x23 at its
place; the record ends when every entry's frames are out, takes one from btlEffectsLeft and is freed
(Btl_FreeEffectObjs)
================
*/
void func_8017F53C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step, angle += 0x800 ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->to.vy = angle;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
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
                if ( i == 0 ) {
                    entry->move.pos.vy -= entry->move.frames;
                    entry->move.to.vy += 0x80;
                } else {
                    entry->move.pos.vy += entry->move.frames;
                    entry->move.to.vy -= 0x80;
                }
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, move->to.vy, move->to.vz ),
                               &obj->view );
                if ( move->left & 1 ) {
                    Btl_StartPlainEffect( ctx, 0, 0x23, entry->move.pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    move->left--;
                    live++;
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
func_8017F7CC

Effect handler. Step 1: each model entry, on its first frame (32 frames left), shows its model
black, scaled by the record's btlEffectArgs word arg (in 1/60 steps; a quarter of it in height,
a 32nd kept as the entry's shrink step); it places the model and brightens it by 4 a frame,
and when the delay runs out moves the record on with 8 frames left. Step 2: each model
shrinks by its step until its frames run out, then is dropped; the record ends when no entry
is left, and takes one from btlEffectsLeft
================
*/
void func_8017F7CC( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     scale;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left == 0x20 ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= 0x1;
                    scale = ( btlEffectArgs[rec - btlEffects].arg << 12 ) / 60;
                    move->ease = scale / 32;
                    model->view.scale.vx = scale;
                    model->view.scale.vy = scale / 4;
                    model->view.scale.vz = scale;
                    model->color[0] = 0;
                    model->color[1] = 0;
                    model->color[2] = 0;
                }
                Btl_PlaceView( &entry->move, &model->view );
                if ( move->left > 0 ) {
                    move->left--;
                    model->flags |= 0x8;
                    model->color[0] += 4;
                    model->color[1] += 4;
                    model->color[2] += 4;
                } else {
                    rec->step++;
                    move->left = 8;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R30, scale is also the shrink step here: retail keeps both in
                // one register (as cdef08 Btl_EffectFreezeModel)
                scale = move->ease;
                model->view.scale.vx -= scale;
                model->view.scale.vz -= scale;
                if ( move->left > 0 ) {
                    move->left--;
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

/*
================
func_8017FAEC

Effect handler. Step 1: the record moves on; each entry's model shows (Btl_SetModel, flags 0x1,
0x4, model 2) at its place with no scale and colour 0x40, its move 0x40 frames long; the light
D_80180B7C starts at 0x20 and the camera looks at the first entry's end, raised to 0x3200.
Step 2: each model spins by 0x400 and grows by 0x10 a frame along its move, its end jittering
up to 5 units on x and z; on even frames Btl_StartPlainEffect's kind 0, 0x47 shows there, and a move
that runs out starts again from its end; when none is left the record moves on. Step 3: each
model spins, grows by 0x60 up to 0x1000 and its end jitters up to 15 units around the start; on
even frames kind 0, 0x67 shows there; its frames count down and restart at 0x20; when none is
left the record moves on. Step 4: the same, while the colour fades by 2 a frame and each entry
goes when its frames run out; when none is left the record ends, takes one from btlEffectsLeft and
sets the colours and view back. Steps 3 and 4 keep the camera on the first entry's start
================
*/
void func_8017FAEC( btlCtx_t *ctx, btlEffect_t *rec )
{
    // BUG: its end is set on the even frames of steps 2 and 3 (retail stores to sp+0x54 and
    // jitters sp+0x50/0x58 uninitialised) and never read; the spawn it was set up for is not
    // there (Btl_StartPlainEffect gets the entry's end)
    btlEffectEntry_t burst;
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->flags |= 0x4;
                model->clutRow = 2;
                Btl_PlaceView( &entry->move, &model->view );
                entry->move.left = entry->move.frames = 0x40;
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->color[0] = 0x40;
                model->color[1] = 0x40;
                model->color[2] = 0x40;
            }
        }
        D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        rec->entries[0].move.pos.vy = 0x3200;
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                model->view.rot.vy += 0x400;
                model->view.scale.vx += 0x10;
                model->view.scale.vy += 0x10;
                model->view.scale.vz += 0x10;
                Btl_StepMove( move );
                pos = move->pos;
                move->pos.vx += ( rand() % 10 - 5 ) << 8;
                move->pos.vz += ( rand() % 10 - 5 ) << 8;
                Btl_PlaceView( move, &model->view );
                model->flags |= 0x8;
                if ( !( move->left & 0x1 ) ) {
                    burst.move.pos.vy = 0;
                    Btl_StartPlainEffect( ctx, 0, 0x47, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    move->left = 0x40;
                    move->from = move->pos;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        pos.vy = 0;
        Btl_PlaceLight( ctx, pos );
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x400;
                if ( model->view.scale.vx < 0x1000 ) {
                    model->view.scale.vx += 0x60;
                    model->view.scale.vy += 0x60;
                    model->view.scale.vz += 0x60;
                }
                entry->move.pos.vx = entry->move.from.vx + ( ( rand() % 30 - 15 ) << 8 );
                entry->move.pos.vz = entry->move.from.vz + ( ( rand() % 30 - 15 ) << 8 );
                Btl_PlaceView( &entry->move, &model->view );
                model->flags |= 0x8;
                if ( !( entry->move.left & 0x1 ) ) {
                    burst.move.pos.vy = 0;
                    burst.move.pos.vx += ( rand() % 6 - 3 ) * 10 << 8;
                    burst.move.pos.vz += ( rand() % 6 - 3 ) * 10 << 8;
                    Btl_StartPlainEffect( ctx, 0, 0x67, entry->move.pos, 0x7D00 );
                }
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    live++;
                } else {
                    entry->move.left = 0x20;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        rec->entries[0].move.from.vy = 0;
        Btl_PlaceLight( ctx, rec->entries[0].move.from );
        break;
    case 4:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x400;
                entry->move.pos.vx = entry->move.from.vx + ( ( rand() % 30 - 15 ) << 8 );
                entry->move.pos.vz = entry->move.from.vz + ( ( rand() % 30 - 15 ) << 8 );
                Btl_PlaceView( &entry->move, &model->view );
                model->flags |= 0x8;
                model->color[0] -= 2;
                model->color[1] -= 2;
                model->color[2] -= 2;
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
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
        } else {
            rec->entries[0].move.from.vy = 0;
            Btl_PlaceLight( ctx, rec->entries[0].move.from );
        }
        break;
    }
}

/*
================
func_801803AC

Lays out a part's 128 lines as a ring: each line from radius D_80180BB0[0] (grey 0x60) out to
radius D_80180BB0[1] (black), at angle i * 0x20, in the plane z = 0
================
*/
void func_801803AC( btlLine_t *line )
{
    s32 i;
    s32 angle;

    angle = 0;
    i = 0;
    while ( i < 128 ) {
        line->p0.vx = rcos( angle ) * D_80180BB0[0] / 4096;
        line->p0.vy = rsin( angle ) * D_80180BB0[0] / 4096;
        line->p0.vz = 0;
        line->p1.vx = rcos( angle ) * D_80180BB0[1] / 4096;
        line->p1.vy = rsin( angle ) * D_80180BB0[1] / 4096;
        line->p1.vz = 0;
        line->color0.r = 0x60;
        line->color0.g = 0x60;
        line->color0.b = 0x60;
        line->color1.r = 0;
        line->color1.g = 0;
        line->color1.b = 0;
        i++;
        angle += 0x20;
        line++;
    }
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_801804EC);
#ifdef NON_MATCHING
/*
================
func_801804EC

Effect handler. Step 1: sets up the ring of 128 lines (part 0x80, kind 9) at radius 0, fades
the colour by -0x50, darkens the scene and turns the view from the camera target to D_80180B80
over 0x80 frames. Step 2 widens the outer radius by 16 a frame and step 3 the inner one by 8,
each to 200; then the part is dropped. Step 4 restores the colours and view, frees the parts
and takes one from btlEffectsLeft
NON_MATCHING: steps 2 and 3, 56 words (lane 10: a radius pointer and a return in each
step give retail's per-step exits, a1 for the radius and a2 for the step's copy). Left: retail
loads btlLineSets into $v1 and keeps the radius pointer in $a3 (step 2) / $a2 (step 3), this
build $v0 and $v1, so its two call tails cross-jump into one. Earlier: the line hoisted or not,
both branch orders, a radius value local
Lane 12: steps 2 and 3 as one static inline helper that reports a full radius: worse (2.7
does not fold the inlined flag, 9 words more)
Lane 67: the radii read directly (no pointer) and line declared per case: EU 26 -> 5 words,
US residue 29 -> 20 (only step 2 left). Retail gives step 2's line $a0 before the copy of
rec->step ($a2); here the copy wins. The permuter's 30 and 60 both wrap the else arm or its
call in do { } while ( 0 ) (loop depth weights line's references): fake
================
*/
s32 func_801804EC( btlCtx_t *ctx, btlEffect_t *rec )
{
    switch ( rec->step ) {
    case 1: {
        btlLine_t *line;

        rec->step++;
        line = Btl_NewLineSet( 0, 0x80, 9, 1 )->lines;
        D_80180BB0[0] = 0;
        D_80180BB0[1] = 0;
        func_801803AC( line );
        Btl_SetFieldColor( ctx, -0x50, -0x50, -0x50, 0, 1 );
        setVector( &D_80180B80, 0, -0x1400, 0x3C00 );
        Btl_SetLightColor( ctx, 0x4000, 0x4000, 0x4000, 0, 0, 2 );
        Btl_SetLightColor( ctx, 0x40, 0x40, 0x40, 0, 0, 4 );
        Btl_OrbitLight( ctx, 0x80, ctx->cam.moves[CAM_AT].pos, D_80180B80 );
        break;
    }
    case 2: {
        btlLine_t *line = btlLineSets->lines;

        if ( D_80180BB0[1] >= 200 ) {
            rec->step++;
        } else {
            D_80180BB0[1] += 16;
            func_801803AC( line );
            return 0;
        }
        break;
    }
    case 3: {
        btlLine_t *line = btlLineSets->lines;

        if ( D_80180BB0[0] >= 200 ) {
            btlLineSets->used = 0;
            rec->step++;
        } else {
            D_80180BB0[0] += 8;
            func_801803AC( line );
            return 0;
        }
        break;
    }
    case 4:
        Btl_ReturnFieldColor( ctx, 8 );
        Btl_ReturnLightColor( ctx, 0x20, 6 );
        Btl_ReturnLight( ctx, 0x20 );
        Btl_FreeLineSets();
        rec->step = 0;
        btlEffectsLeft--;
        break;
    }
    return 0;
}
#endif

/*
================
func_8018074C

Effect handler (the template of cdef08 Btl_EffectDispell). Step 1: the record moves on; each entry's
object (one without a model) shows (kind gfxId, 1) on a circle around its place at the radius of
the first entry's to.vz, the turn split evenly between the entries from 0x400 (0xC00 for an
enemy target), which also sets the effect's end angle arg one turn on; the scene is coloured
(0x2000 grey, then D_80180B7C, grey 0x20). Later steps: once each object's model is drawn, it
turns on by 0x100 a frame and shows Btl_StartPlainEffect's kind 0, the record's timer, until it
reaches the end angle. When none is left the record ends, takes one from btlEffectsLeft, is freed
and the colours and camera return over 32 frames. While it runs the camera looks at the first entry
================
*/
void func_8018074C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     step;

    if ( rec->step == 1 ) {
        entry = rec->entries;
        rec->step++;
        step = 0x1000 / rec->count;
        angle = 0x400;
        if ( !btlEffectArgs[rec - btlEffects].target->chr ) {
            angle = 0xC00;
        }
        btlEffectArgs[rec - btlEffects].arg = angle + 0x1000;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = angle;
                entry->move.to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
        Btl_StopLight( ctx );
    } else {
        rand();
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->objId];
                if ( obj->anim.shown ) {
                    entry->move.to.vy += 0x100;
                    if ( entry->move.to.vy < btlEffectArgs[rec - btlEffects].arg ) {
                        Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                      entry->move.to.vz ),
                                       &obj->view );
                        live++;
                        Btl_StartPlainEffect( ctx, 0, rec->timer, entry->move.pos, 0x7D00 );
                    }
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
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}
