// 0.c -- BIN\CDEF.BIN entry 10, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef10/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0x258 on target: 8 entries of kind 0x4F at its place on the ground, n frames long
================
*/
s32 func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 n )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
        entries[i].move.left = 8;
    }
    id = Btl_StartUpperEffect( ctx, 0x258, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = n;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
func_8017C120

Starts effect 0x259 on target: 16 entries of the given kind that rise from random points within
radius of it, each after a random delay
================
*/
s32 func_8017C120( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 kind,
                   s32 radius )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 angle;
    s32 dist;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = kind;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        entries[i].move.from = entries[i].move.to;
        angle = rand() & 0xFFF;
        dist = rand() % radius;
        entries[i].move.from.vx += rcos( angle ) * dist / 4096 << 8;
        entries[i].move.from.vz += rsin( angle ) * dist / 4096 << 8;
        entries[i].move.to.vx = entries[i].move.from.vx;
        entries[i].move.to.vz = entries[i].move.from.vz;
        entries[i].move.from.vy = -( rand() & 0x1F ) << 8;
        entries[i].move.to.vy = entries[i].move.from.vy - ( ( ( rand() & 0x3F ) + 0x10 ) << 8 );
        entries[i].move.left = ( rand() & 0x1F ) + 1;
        entries[i].move.ease = 1;
    }
    id = Btl_StartUpperEffect( ctx, 0x259, 16, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
func_8017C328

Starts effect 0x25A on target: count entries of the given kind at its place, raised by its
height, each starting two frames after the one before
================
*/
// R36: no return value; falls off the end as retail does (retail keeps $v0 live at the exit:
// an implicit-int definition)
s32 func_8017C328( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 kind,
                   s32 count, s32 arg5, s32 time )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < count; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_3 = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( target );
        entries[i].move.left = i * 2;
    }
    id = Btl_StartUpperEffect( ctx, 0x25A, count, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = time;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = arg5;
        btlEffectArgs[id].unit = target;
    }
}

/*
================
func_8017C488

Starts effect 0x25B on target: one entry of the given kind at its place, 240 frames long
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as func_8017C328)
s32 func_8017C488( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 kind,
                   s32 arg4, s32 time )
{
    btlEffectEntry_t entries[1];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = kind;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.left = 240;
    }
    id = Btl_StartUpperEffect( ctx, 0x25B, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = time;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = arg4;
        btlEffectArgs[id].unit = target;
    }
}

/*
================
func_8017C5C4

Starts effect 0x25C on unit: 16 entries of the given kind at the unit's place, raised by its
height, each starting two frames after the one before
================
*/
s32 func_8017C5C4( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 time )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_3 = 0;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( unit );
        entries[i].move.left = i * 2;
    }
    n = Btl_StartUpperEffect( ctx, 0x25C, 16, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = time;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
    }
    return 0;
}

/*
================
func_8017C710

Starts effect 0x25F count times on unit, four frames apart: 16 entries of the given kind at its
place plus its offset; the records' btlEffectArgs word unk_C is arg4
================
*/
s32 func_8017C710( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 count, s32 arg4 )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = kind;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x25F, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = arg4;
        }
    }
    return 0;
}

/*
================
func_8017C854
================
*/
void func_8017C854( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C000( ctx, unit, target, 0 );
}

/*
================
func_8017C874

Command callback: unless target has state bit 0xB at 100 or more, and when it has unk_C, effect
0x25A with four entries of kind 0x65; then 0x258 for 5 frames
================
*/
void func_8017C874( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( ( Btl_TestBit( target->stateBits, UST_HYPER ) == 0 || target->stateValues[UST_HYPER] < 100 )
         && target->hp != 0 ) {
        func_8017C328( ctx, unit, target, 0x65, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 5 );
}

/*
================
func_8017C940

Starts effect 0x25D on target: 16 entries of kind 0x3B at its place plus its offset, on the
ground; the record keeps target and its Btl_SizeKindRadius value
================
*/
void func_8017C940( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = 0x3B;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x25D, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        btlEffectArgs[id].unit = target;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    }
}

/*
================
func_8017CA80

Starts effect 0x25E on target: eight entries of kind 0x3D at its place plus its offset, timer
0x60; the record keeps target's Btl_SizeKindRadius value and its height (Btl_GetUnitHeight), each
/ 2560; then func_8017C940 from unit on target (cdef06's func_8017C494 with effect 0x25E)
================
*/
void func_8017CA80( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = 0x3D;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, 0x25E, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x60;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 2560;
        btlEffectArgs[id].arg2 = Btl_GetUnitHeight( target ) / 2560;
    }
    func_8017C940( ctx, unit, target );
}

/*
================
func_8017CBF4
================
*/
void func_8017CBF4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C5C4( ctx, target, 0x58, -1 );
}

/*
================
func_8017CC1C

Starts effect 0x25C on target: 8 entries of the kinds D_8017F6DC at its place plus its offset,
raised by its height and 0x800, each two frames after the one before
================
*/
s32 func_8017CC1C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = D_8017F6DC[i % 8];
        entries[i].unk_3 = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( target );
        entries[i].move.left = i * 2;
    }
    id = Btl_StartUpperEffect( ctx, 0x25C, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( target ) / 256;
    }
    return 0;
}

/*
================
func_8017CD74
================
*/
void func_8017CD74( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C710( ctx, target, 0x1C, 1, 4 );
}

/*
================
func_8017CDA4

Starts effect 0x260: 7 entries of kind 0x53 at the origin, 8 frames
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as func_8017C328)
s32 func_8017CDA4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[7];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 7; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x53;
        entries[i].move.from.vx = entries[i].move.from.vy = entries[i].move.from.vz = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x260, 7, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = 0x80;
    }
}

/*
================
func_8017CE40

Starts effect 0x261 on target, 0x7F frames: one entry of kind 0x68 at its place plus its
offset, 48 frames, sized by its Btl_SizeKindRadius value and its height; the record keeps target
================
*/
s32 func_8017CE40( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.unk_1 = 0x68;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.to.vx = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) );
    entry.move.to.vz = entry.move.to.vx / 256;
    entry.move.left = 0x30;
    entry.move.frames = ( Btl_GetUnitHeight( target ) + 0xA00 ) / 32;
    entry.move.ease = entry.move.to.vx / 64;
    id = Btl_StartUpperEffect( ctx, 0x261, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x7F;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
func_8017CF80

Starts effect 0x261 on target, 0x2F frames: one entry of kind 0x8C at its place plus its
offset, 48 frames, sized by its Btl_SizeKindRadius value and its height; the record keeps target
================
*/
s32 func_8017CF80( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.unk_1 = 0x8C;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.to.vx = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) );
    entry.move.to.vz = entry.move.to.vx / 256;
    entry.move.left = 0x30;
    entry.move.frames = ( Btl_GetUnitHeight( target ) + 0xA00 ) / 32;
    entry.move.ease = entry.move.to.vx / 64;
    id = Btl_StartUpperEffect( ctx, 0x261, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x2F;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
func_8017D0C0

Starts effect 0x258 on target: 8 entries of kind 0x4F at its place plus its offset, on the
ground, 8 frames left; the effect's timer -1
================
*/
s32 func_8017D0C0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
        entries[i].move.left = 8;
    }
    id = Btl_StartUpperEffect( ctx, 0x258, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = -1;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
func_8017D1D8

Effect handler, as cdef07 func_8017D59C: step 1 shows each entry's model (Btl_SetModel, flags
0x1, 0x4, 0x8; model rec->unk_6, or entry i's kind from D_8017F6E4 when that is negative;
colour its frames unk_4) on a circle around its place: angle i * 0x1000 / n (unk_1C.vy) at
radius 0x32 (unk_1C.vz), Btl_CircleMoveXZ, turned 0x400 - angle, at height scale 0; the light fades
to 0x40 over 16 frames, the colour goes to the last model's and the camera looks at the
record's unit. Steps 2 and 3: each model turns back by 0x80 a frame, grows by 0x100 in height
and brightens each lit colour channel by its unk_4 and shows that colour; at step 2 an entry
reaching 0x80 turns its step round, at step 3 one reaching 0 goes. When no entry counts as
left, step 2 moves on to 3, and step 3 ends the record and takes one from btlEffectsLeft; the last
one sets the colours and view back
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D1D8( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    btlEffectEntry_t *entry;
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
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                move = &entry->move;
                model->flags |= 0x1;
                move->to.vy = angle;
                move->to.vz = 0x32;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &model->view );
                model->view.rot.vy = -move->to.vy + 0x400;
                model->view.scale.vy = 0;
                if ( rec->timer >= 0 ) {
                    model->unk_2 = rec->timer;
                } else {
                    model->unk_2 = D_8017F6E4[i];
                }
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = move->left;
                model->flags |= 0xC;
            }
        }
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, model->unk_6C[0], model->unk_6C[1], model->unk_6C[2], 0, 0, 4 );
        Btl_StopLight( ctx );
        pos = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].unit )->pos;
        Btl_PlaceLight( ctx, pos );
        break;
    case 2:
    case 3:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    move->to.vy -= 0x80;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &model->view );
                    model->view.rot.vy = -move->to.vy + 0x400;
                    model->view.scale.vy += 0x100;
                    if ( model->unk_6C[0] ) {
                        model->unk_6C[0] += move->left;
                    }
                    if ( model->unk_6C[1] ) {
                        model->unk_6C[1] += move->left;
                    }
                    if ( model->unk_6C[2] ) {
                        model->unk_6C[2] += move->left;
                    }
                    model->flags |= 0x8;
                    if ( rec->step == 2 ) {
                        if ( model->unk_6C[0] == 0x80 ) {
                            move->left = -move->left;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        } else {
                            live++;
                        }
                    }
                }
                Btl_SetLightColor( ctx, model->unk_6C[0], model->unk_6C[1], model->unk_6C[2], 0, 0,
                               4 );
                pos = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].unit )->pos;
                Btl_PlaceLight( ctx, pos );
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
            } else {
                rec->step = 0;
                if ( --btlEffectsLeft <= 0 ) {
                    btlEffectsLeft = 0;
                    Btl_ReturnLightColor( ctx, 0x20, 6 );
                    Btl_ReturnLight( ctx, 0x20 );
                    Btl_ReturnFieldColor( ctx, 0x20 );
                }
            }
        }
        break;
    }
}

/*
================
func_8017D770

Effect handler: shows the obj of each entry in use; then, per entry, counts down its delay
unk_4.unk_4 while unk_4.unk_8 is set (and restarts it as a 16-frame move when it runs out),
or moves the obj until it ends. The record ends when no entry is left; it takes one from
btlEffectsLeft
================
*/
void func_8017D770( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
    } else {
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left != 0 && entry->move.ease != 0 ) {
                    if ( --entry->move.left == 0 ) {
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                        entry->move.ease = 0;
                        entry->move.left = 16;
                        entry->move.frames = 16;
                    } else {
                        live++;
                    }
                } else if ( obj->flags ) {
                    Btl_StepMove( &entry->move );
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( !obj->anim.shown ) {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/*
================
func_8017D984

Effect handler. Step 1: the record moves on; each entry with a model turns it on
(Btl_SetModel, flags 0x1 and 0x8) at scale (0, 0x1000, 0) in the grey unk_4.unk_4, and each
one with an object shows it (kind unk_1, 1) on a circle around its place, angle
i * 0x1000 / n (unk_1C.vy) at the first entry's radius (unk_1C.vz). Step 2, while the
record's timer runs or an entry's unk_4.unk_4 is set: each model turns by 0x40 and grows by
0x400 a frame in x and z up to the first entry's unk_8 * 64, fading by 4 a frame while
unk_4.unk_4 is set; each object's radius grows by 4 up to the first entry's unk_8
(Btl_CircleMoveXZ), and once the timer has run out the objects go. The record ends when nothing
is left and takes one from btlEffectsLeft (as cdef07's func_8017DD20)
================
*/
void func_8017D984( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef06 func_8017CB60 uses it at sp+0x10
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
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    Btl_PlaceView( &entry->move, &model->view );
                    model->view.scale.vy = 0x1000;
                    model->view.scale.vx = model->view.scale.vz = 0;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->move.left;
                    model->flags |= 0x8;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    move = &entry->move;
                    move->to.vy = angle;
                    move->to.vz = rec->entries[0].move.to.vz;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        break;
    case 2:
        if ( rec->timer != 0 ) {
            rec->timer--;
        }
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    if ( rec->timer != 0 || move->left != 0 ) {
                        model->view.rot.vy += 0x40;
                        model->view.scale.vx += 0x400;
                        model->view.scale.vz += 0x400;
                        if ( model->view.scale.vz >= rec->entries[0].move.ease << 6 ) {
                            model->view.scale.vx = rec->entries[0].move.ease << 6;
                            model->view.scale.vz = rec->entries[0].move.ease << 6;
                        }
                        Btl_PlaceView( move, &model->view );
                        if ( move->left != 0 ) {
                            if ( model->unk_6C[0] ) {
                                model->unk_6C[0] -= 4;
                            }
                            if ( model->unk_6C[1] ) {
                                model->unk_6C[1] -= 4;
                            }
                            if ( model->unk_6C[2] ) {
                                model->unk_6C[2] -= 4;
                            }
                            model->flags |= 0x8;
                            if ( model->unk_6C[0] ) {
                                live++;
                            }
                        } else {
                            live++;
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                } else if ( rec->timer != 0 ) {
                    move = &entry->move;
                    move->to.vz += 4;
                    if ( move->to.vz >= rec->entries[0].move.ease ) {
                        move->to.vz = rec->entries[0].move.ease;
                    }
                    live++;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                } else {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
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
func_8017DD8C

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), Btl_CircleMoveXZ; the light goes to 0x40 and the camera looks at the first entry's
place. Step 2: each entry whose object plays widens its radius by 4 a frame up to the first
entry's unk_8, then waits out its frames; then it rises by 0x600 a frame to its place, where its
object stops, and one entry picked at random shows Btl_StartPlainEffect's kind 0, unk_1 + 1 at its place
(while the record's timer unk_6 is not negative). The camera follows the first entry still
playing; the record ends when none is left, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs)
and the colours and view go back. B2 holds for the unused 0x40 (cdef06 func_8017CB60's burst).
A byte twin of cdef06 func_8017C798 (and of cdef07 func_8017E128)
================
*/
void func_8017DD8C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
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
    s32                     pick;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                entry->move.to.vy = angle;
                entry->move.to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, 0x40, 0x40, 0x40, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
    } else {
        entry = rec->entries;
        pick = rand() % rec->count;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->unk_2];
                if ( obj->anim.shown ) {
                    entry->move.to.vz += 4;
                    move = &entry->move;
                    if ( move->to.vz >= rec->entries[0].move.ease ) {
                        move->to.vz = rec->entries[0].move.ease;
                        if ( move->left != 0 ) {
                            move->left--;
                        } else {
                            if ( move->pos.vy < 0 ) {
                                move->pos.vy += 0x600;
                            } else {
                                obj->anim.shown = 0;
                            }
                            if ( i == pick && rec->timer >= 0 ) {
                                Btl_StartPlainEffect( ctx, 0, entry->unk_1 + 1, move->pos, 0x7D00 );
                            }
                        }
                    }
                    Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, move->to.vy,
                                                  move->to.vz ),
                                   &obj->view );
                    live++;
                }
            }
        }
        if ( live ) {
            Btl_PlaceLight( ctx, rec->entries[rec->count - live].move.pos );
        } else {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
        }
    }
}

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017E154);

/*
================
func_8017E69C

Effect handler. Step 1 (after the record's delay): shows each entry's obj (kind unk_1, 1),
scatters it by a random amount in both directions within the record's btlEffectArgs ranges (unk_C
across, unk_10 up, in 10-unit steps), places it and starts it i * 4 + 1 frames later. Step 2:
counts each entry down, then lets its obj play (unk_66, unk_64 2) and drops the entry once it
has stopped; the record ends when no entry is left, and takes one from btlEffectsLeft. cdef10's
func_8017E69C is this function
================
*/
void func_8017E69C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     n;
    s32                     d;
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
                move = &entry->move;
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                n = rand() % btlEffectArgs[rec - btlEffects].arg * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vx += d;
                n = rand() % btlEffectArgs[rec - btlEffects].arg * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vz += d;
                n = rand() % btlEffectArgs[rec - btlEffects].arg2 * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vy += d;
                Btl_PlaceView( &entry->move, &obj->view );
                obj->anim.shown = 0;
                move->left = i * 4 + 1;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 0 ) {
                    if ( obj->flags != 0 ) {
                        if ( obj->anim.shown == 0 ) {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    if ( --entry->move.left == 0 ) {
                        obj->anim.shown = 1;
                        obj->anim.entrySet = -1;
                        obj->anim.loops = 2;
                    }
                    live++;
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
func_8017EA98

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's btlEffectArgs size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames; the light D_8017F714 starts
at 0x20 and the camera looks at the first entry's start (at height 0). Step 2: the models go
when the record's timer runs out; each object moves and shrinks with its frames left and goes
once its move ends; while something is left the light grows by one up to 0x80 and the camera
keeps looking, else the record ends, and once btlEffectsLeft runs out the colours go back
================
*/
void func_8017EA98( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     r;
    s32                     m;
    s32                     n;
    s32                     more;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        // R36: copied and never read, as retail (a dead store to the stack; func_8017D7F0 in
        // cdef00 has the same)
        center = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    Btl_PlaceView( &entry->move, &model->view );
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    obj->anim.scale.vx = obj->anim.scale.vy =
                        btlEffectArgs[rec - btlEffects].arg << 12;

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vx = entry->move.pos.vx;
                    entry->move.from.vx = entry->move.pos.vx + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vy = entry->move.pos.vy;
                    entry->move.from.vy = entry->move.pos.vy + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vz = entry->move.pos.vz;
                    entry->move.from.vz = entry->move.pos.vz + n * ( i + 1 );

                    entry->move.left = entry->move.frames = ( rand() & 0x1F ) + 12;
                    Btl_PlaceView( &entry->move, &obj->view );
                }
            }
        }
        D_8017F714.r = D_8017F714.g = D_8017F714.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017F714.r, D_8017F714.g, D_8017F714.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        pos = rec->entries[0].move.to;
        pos.vy = 0;
        Btl_PlaceLight( ctx, pos );
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register
        n = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    if ( model->used ) {
                        if ( rec->timer <= 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        } else {
                            n++;
                        }
                    }
                } else if ( obj->flags ) {
                    obj->anim.scale.vx = obj->anim.scale.vy =
                        btlEffectArgs[rec - btlEffects].arg *
                            ( entry->move.left << 12 ) / entry->move.frames;
                    more = Btl_StepMove( &entry->move );
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( !more ) {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                    } else {
                        n++;
                    }
                }
            }
        }
        if ( n ) {
            if ( D_8017F714.r < 0x80 ) {
                D_8017F714.r++;
                D_8017F714.g++;
                D_8017F714.b++;
                Btl_SetLightColor( ctx, D_8017F714.r, D_8017F714.g, D_8017F714.b, 0, 0, 4 );
            }
            pos = rec->entries[0].move.to;
            pos.vy = 0;
            Btl_PlaceLight( ctx, pos );
        } else {
            rec->step = 0;
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_ReturnLightColor( ctx, 0x20, 6 );
                Btl_ReturnLight( ctx, 0x20 );
            }
        }
    }
}

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017F028);

/*
================
func_8017F490

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) at
angle 0 and its radius (unk_1C.vz) around its place (Btl_CircleMoveXZ). Step 2: each entry's
radius follows unk_1C.vx, which shrinks by unk_8 a frame (in 1/256), while its angle turns by
0xC0 and its place sinks by unk_0; every fourth frame shows Btl_StartPlainEffect's kind 0, the record's
unk_6 at its place; the record ends when every entry's frames are out, takes one from btlEffectsLeft
and is freed (Btl_FreeEffectObjs). cdef04 func_8017C7F4 is the same handler
================
*/
void func_8017F490( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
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
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                entry->move.to.vy = 0;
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
                move->to.vy += 0xC0;
                move->to.vx -= move->ease;
                move->to.vz = move->to.vx / 256;
                move->pos.vy -= move->frames;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
                if ( !( move->left & 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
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
