// 0.c -- BIN\CDEF.BIN entry 7, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef07/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0x190 on target: 8 entries of kind 0x4F at its place on the ground, n frames long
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
    id = Btl_StartUpperEffect( ctx, 0x190, 8, entries );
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

Starts effect 0x191 on target: 16 entries of the given kind that rise from random points within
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
    id = Btl_StartUpperEffect( ctx, 0x191, 16, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
func_8017C328

Starts effect 0x192 on target: count entries of the given kind at its place, raised by its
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
    id = Btl_StartUpperEffect( ctx, 0x192, count, entries );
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

Starts effect 0x193 on target: one entry of the given kind at its place, 240 frames long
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
    id = Btl_StartUpperEffect( ctx, 0x193, 1, entries );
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

Starts effect 0x194 on unit: 16 entries of the given kind at the unit's place, raised by its
height, each starting two frames after the one before (cdef06's func_8017C000 with another
effect and no timer)
================
*/
s32 func_8017C5C4( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 arg3 )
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
    n = Btl_StartUpperEffect( ctx, 0x194, 16, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = 0;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
    }
    return 0;
}

/*
================
func_8017C704

Starts effect 0x195 count times on unit, four frames apart: 16 entries of the given kind at its
place plus its offset; the records' btlEffectArgs word unk_C is arg4
================
*/
s32 func_8017C704( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 count, s32 arg4 )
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
        id = Btl_StartUpperEffect( ctx, 0x195, 16, entries );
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
func_8017C848

Command callback: when target has unk_C, effect 0x192 with four entries of kind 0x61; then 0x190
for 2 frames
================
*/
void func_8017C848( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( target->hp != 0 ) {
        func_8017C328( ctx, unit, target, 0x61, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 2 );
}

/*
================
func_8017C8E8

Command callback: when target has unk_C, effect 0x192 with four entries of kind 0x62; then 0x190
for 3 frames
================
*/
void func_8017C8E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( target->hp != 0 ) {
        func_8017C328( ctx, unit, target, 0x62, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 3 );
}

/*
================
func_8017C988
================
*/
void func_8017C988( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartAbsorbEffect( ctx, unit, target );
}

/*
================
func_8017C9A8

Command callback: effect 0x196 from unit to target (one entry of kind 0x53 at target's place
plus its offset, on the ground; the effect's timer 60), then an effect of kind 0x22 on target
================
*/
s32 func_8017C9A8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[1];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x53;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x196, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    func_8017C120( ctx, unit, target, 0x22, 0x40 );
    return 0;
}

/*
================
func_8017CAF0

Starts effect 0x197 on target: 16 entries of kind 0x3B at its place plus its offset, on the
ground; the record keeps target and its Btl_SizeKindRadius value
================
*/
void func_8017CAF0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, 0x197, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        btlEffectArgs[id].unit = target;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    }
}

/*
================
func_8017CC30
================
*/
void func_8017CC30( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017CAF0( ctx, unit, target );
}

/*
================
func_8017CC50
================
*/
void func_8017CC50( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C5C4( ctx, target, 0x15, 0 );
}

/*
================
func_8017CC78
================
*/
void func_8017CC78( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartAwakenEffect( ctx, unit, target );
}

/*
================
func_8017CC98

Starts effect 0x198: 7 entries of kind 0x54 at the origin, 8 frames
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as func_8017C328)
s32 func_8017CC98( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[7];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 7; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x54;
        entries[i].move.from.vx = entries[i].move.from.vy = entries[i].move.from.vz = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x198, 7, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = 0x80;
    }
}

/*
================
func_8017CD34
================
*/
void func_8017CD34( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C000( ctx, unit, target, 8 );
}

/*
================
func_8017CD54
================
*/
void func_8017CD54( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C000( ctx, unit, target, 2 );
}

/*
================
func_8017CD74

Sets up the n lines from the rays of D_8017FCD4 around obj's screen position: grey to black from the
inner to the outer end, the outer end shrinking and the ray turning each frame. Returns the rays
still running. Main's Btl_StepBeatenRays (74684) is this function with its own rays, turning 16 a
frame instead of 32
================
*/
s32 func_8017CD74( btlLine_t *line, s32 n, btlObj_t *obj )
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
        ray = &D_8017FCD4[i];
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
            ray->angle = ( ray->angle + 32 ) % 4096;
            live++;
        }
    }
    return live;
}

/*
================
func_8017CFD4

Command handler: step 0 turns the view (func_8017CD34 for command kind 9, else func_8017CD54),
sets up 64 ray lines (part kind 9) with random lengths, angles and start delays around the
target's model; step 1 redraws them, restarting each ray that ran out, until no effect is left,
then frees the parts and runs Btl_CastSpell; step 2 waits for btlMsgBox. As main's 74684
handler around Btl_StepBeatenRays
================
*/
s32 func_8017CFD4( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlUnit_t            *target;
    btlLine_t *lines;
    s32                  done;
    s32                  i;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SupportSpellShot( ctx, unit );
        if ( unit->cmd->action == 9 ) {
            func_8017CD34( ctx, unit, target );
            lines = Btl_NewLineSet( 0, 64, 9, 2 )->lines;
        } else {
            func_8017CD54( ctx, unit, target );
            lines = Btl_NewLineSet( 0, 64, 9, 1 )->lines;
        }
        for ( i = 0; i < 64; i++ ) {
            D_8017FCD4[i].length = rand() % 50 + 100;
            D_8017FCD4[i].outer = 200;
            D_8017FCD4[i].angle = rand() % 4096;
            D_8017FCD4[i].delay = i + rand() % 10;
        }
        func_8017CD74( lines, 64, Btl_GetUnitObj( target ) );
        break;
    case 1:
        lines = btlLineSets->lines;
        func_8017CD74( lines, 64, Btl_GetUnitObj( target ) );
        for ( i = 0; i < 64; i++ ) {
            if ( D_8017FCD4[i].outer == 0 ) {
                D_8017FCD4[i].length = rand() % 50 + 100;
                D_8017FCD4[i].outer = 200;
                D_8017FCD4[i].angle = rand() % 4096;
                D_8017FCD4[i].delay = 0;
            }
        }
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_FreeLineSets();
            Btl_CastSpell( ctx );
        }
        break;
    case 2:
        if ( btlMsgBox.state == 0 ) {
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8017D368

Command callback: effects of kind 0x52 and 0x51 on target
================
*/
void func_8017D368( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C120( ctx, unit, target, 0x52, 0x40 );
    func_8017C488( ctx, unit, target, 0x51, Btl_GetUnitRadius( target ) / 256, 0x3C );
}

/*
================
func_8017D3E8
================
*/
void func_8017D3E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartReflectEffect( ctx, unit, target );
}

/*
================
func_8017D408

Command callback: effect of kind 0xC on target, then effect 0x199: one entry of kind 0x47 at
its place, 4 frames left
================
*/
s32 func_8017D408( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[1];
    s32 i;
    s32 id;

    func_8017C120( ctx, unit, target, 0xC, 0x60 );
    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x47;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        entries[i].move.left = 4;
    }
    id = Btl_StartUpperEffect( ctx, 0x199, 1, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
func_8017D4FC

Command callback: when target has unk_C, effect 0x192 with four entries of kind 0x64; then 0x190
for 6 frames
================
*/
void func_8017D4FC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( target->hp != 0 ) {
        func_8017C328( ctx, unit, target, 0x64, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 6 );
}

/*
================
func_8017D59C

Effect handler. Step 1: the record moves on and each entry's model shows (Btl_SetModel, flags
0x1, 0x4, 0x8, model rec->unk_6, colour its frames unk_4) on a circle around its place: angle
i * 0x1000 / n (unk_1C.vy) at radius 0x32 (unk_1C.vz), Btl_CircleMoveXZ, turned 0x400 - angle, at
height scale 0; the light fades to 0x40 over 16 frames, the colour goes to the last model's and
the camera looks at the record's unit. Steps 2 and 3: each model turns back by 0x80 a frame,
grows by 0x100 in height and brightens each lit colour channel by its unk_4 and shows that
colour; at step 2 an entry reaching 0x80 turns its step round, at step 3 one reaching 0 goes.
When no entry counts as left, step 2 moves on to 3, and step 3 ends the record and takes one
from btlEffectsLeft; the last one sets the colours and view back
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D59C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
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
                model->flags |= 0x1;
                entry->move.to.vy = angle;
                entry->move.to.vz = 0x32;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy, entry->move.to.vz ),
                               &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy = 0;
                model->unk_2 = rec->timer;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->move.left;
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
                        entry->move.to.vy -= 0x80;
                    Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy, entry->move.to.vz ),
                                   &model->view );
                    model->view.rot.vy = -entry->move.to.vy + 0x400;
                    model->view.scale.vy += 0x100;
                    if ( model->unk_6C[0] ) {
                        model->unk_6C[0] += entry->move.left;
                    }
                    if ( model->unk_6C[1] ) {
                        model->unk_6C[1] += entry->move.left;
                    }
                    if ( model->unk_6C[2] ) {
                        model->unk_6C[2] += entry->move.left;
                    }
                    model->flags |= 0x8;
                    if ( rec->step == 2 ) {
                        if ( model->unk_6C[0] == 0x80 ) {
                            entry->move.left = -entry->move.left;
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
func_8017DB0C

Effect handler: shows the obj of each entry in use; then, per entry, counts down its delay
unk_4.unk_4 while unk_4.unk_8 is set (and restarts it as a 16-frame move when it runs out),
or moves the obj until it ends. The record ends when no entry is left; it takes one from
btlEffectsLeft
================
*/
void func_8017DB0C( btlCtx_t *ctx, btlEffect_t *rec )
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
func_8017DD20

Effect handler. Step 1: the record moves on; each entry with a model turns it on
(Btl_SetModel, flags 0x1 and 0x8) at scale (0, 0x1000, 0) in the grey unk_4.unk_4, and each
one with an object shows it (kind unk_1, 1) on a circle around its place, angle
i * 0x1000 / n (unk_1C.vy) at the first entry's radius (unk_1C.vz). Step 2, while the
record's timer runs or an entry's unk_4.unk_4 is set: each model turns by 0x40 and grows by
0x400 a frame in x and z up to the first entry's unk_8 * 64, fading by 4 a frame while
unk_4.unk_4 is set; each object's radius grows by 4 up to the first entry's unk_8
(Btl_CircleMoveXZ), and once the timer has run out the objects go. The record ends when nothing
is left and takes one from btlEffectsLeft (the template of cdef06's func_8017CB60)
================
*/
void func_8017DD20( btlCtx_t *ctx, btlEffect_t *rec )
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
func_8017E128

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), Btl_CircleMoveXZ; the light goes to 0x40 and the camera looks at the first entry's
place. Step 2: each entry whose object plays widens its radius by 4 a frame up to the first
entry's unk_8, then waits out its frames; then it rises by 0x600 a frame to its place, where its
object stops, and one entry picked at random shows Btl_StartPlainEffect's kind 0, unk_1 + 1 at its place
(while the record's timer unk_6 is not negative). The camera follows the first entry still
playing; the record ends when none is left, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs)
and the colours and view go back. B2 holds for the unused 0x40 (cdef06 func_8017CB60's burst).
A byte twin of cdef06 func_8017C798 (and of cdef10 func_8017DD8C)
================
*/
void func_8017E128( btlCtx_t *ctx, btlEffect_t *rec )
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

/*
================
func_8017E4F0

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's btlEffectArgs size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames; the light D_8017FED4 starts
at 0x20 and the camera looks at the first entry's start (at height 0). Step 2: the models go
when the record's timer runs out; each object moves and shrinks with its frames left and goes
once its move ends; while something is left the light grows by one up to 0x80 and the camera
keeps looking, else the record ends, and once btlEffectsLeft runs out the colours go back
================
*/
void func_8017E4F0( btlCtx_t *ctx, btlEffect_t *rec )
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
        D_8017FED4.r = D_8017FED4.g = D_8017FED4.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017FED4.r, D_8017FED4.g, D_8017FED4.b, 0, 0, 4 );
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
            if ( D_8017FED4.r < 0x80 ) {
                D_8017FED4.r++;
                D_8017FED4.g++;
                D_8017FED4.b++;
                Btl_SetLightColor( ctx, D_8017FED4.r, D_8017FED4.g, D_8017FED4.b, 0, 0, 4 );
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

/*
================
func_8017EA80

Effect handler. Step 1: the record moves on and each entry's model shows (Btl_SetModel, flag
0x1) at its place with no width or depth scale; the light D_8017FED8 starts at 0x20 and the
camera looks at the first entry's place. Step 2: each model grows by 0x100 in width and depth
until 0x1000. Step 3: waits while the record's target object still has its colour mode on
(unk_A54 0x20). Step 4: each model shrinks by 0x100 and goes at 0, while the light dims to
0x20; in steps 2 and 3 it brightens to 0x80. When nothing counts as left the record moves on;
after step 2 the target gets colour mode 4 (Btl_SetObjTint) unless it has no character, no
unk_C or its command is over (Btl_IsMagicBlocked), else step 3 is skipped; after step 4 the record
ends, takes one from btlEffectsLeft and sets the colours and view back
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017EA80( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    // R36: declared, unused; cdef07 func_8017D59C uses it at sp+0x60
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlUnit_t               *target = btlEffectArgs[rec - btlEffects].target;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0;
            }
        }
        D_8017FED8.r = D_8017FED8.g = D_8017FED8.b = 0x20;
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017FED8.r, D_8017FED8.g, D_8017FED8.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
    case 3:
    case 4:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( rec->step == 2 ) {
                    model->view.scale.vx += 0x100;
                    model->view.scale.vz += 0x100;
                    if ( model->view.scale.vx < 0x1000 ) {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    if ( Btl_GetUnitObj( target )->flags & 0x20 ) {
                        live++;
                    }
                } else if ( rec->step == 4 ) {
                    model->view.scale.vx -= 0x100;
                    model->view.scale.vz -= 0x100;
                    if ( model->view.scale.vx <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( rec->step == 4 ) {
            if ( D_8017FED8.r > 0x20 ) {
                Btl_SetLightColor( ctx, --D_8017FED8.r, --D_8017FED8.g, --D_8017FED8.b, 0, 0, 4 );
            }
        } else if ( D_8017FED8.r < 0x80 ) {
            Btl_SetLightColor( ctx, ++D_8017FED8.r, ++D_8017FED8.g, ++D_8017FED8.b, 0, 0, 4 );
        }
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        if ( !live ) {
            if ( rec->step == 2 ) {
                if ( target->chr && target->hp
                     && !Btl_IsMagicBlocked( ctx, btlEffectArgs[rec - btlEffects].unit ) ) {
                    Btl_SetObjTint( ctx, Btl_GetUnitObjId( target ), 4, Btl_GetUnitSlot( target ) );
                } else {
                    rec->step++;
                }
            }
            if ( ++rec->step >= 5 ) {
                rec->step = 0;
                btlEffectsLeft--;
                Btl_ReturnLightColor( ctx, 0x20, 6 );
                Btl_ReturnLight( ctx, 0x20 );
                Btl_ReturnFieldColor( ctx, 0x20 );
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef07/nonmatchings/0", func_8017EFC8);

INCLUDE_ASM("asm/cdef07/nonmatchings/0", func_8017F510);
#ifdef NON_MATCHING
/*
================
func_8017F510

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1, 0x4 and 0x8, colour slot i, grey 0x80) at its place with no width or
depth, at an angle i * 0x1000 / n and the first entry's unk_4.unk_1C.vz; the screen fades to
grey (Btl_SetFieldColor), the light goes to 0x2000 and 0x80 and the camera looks at the first
entry's start. Then every frame each entry turns by 0x40 on its circle (Btl_CircleMoveXZ); step 2
widens each model by 0x100 up to 0x3000 while its radius grows by 4 up to the first entry's
unk_4.unk_8, step 3 waits out the record's unk_6 and then fades the colours back, step 4 fades
the models by 2 a frame and drops them. When no entry is left in a step, the next one starts;
after step 4 the record ends and takes one from btlEffectsLeft
NON_MATCHING: one word: retail computes move as entry + 4 ($s5 = $s1 + 4); this spelling copies
the loop's &entry->unk_4 register. The frame is exact with the B3 view. EU (cdk) agrees with
move-> for every access and &entry->unk_4 as the two calls' first argument (EU differs only in
which of $s4/$s5 holds rec). Tried (2026-12-03): move set per step, one nested call, move as the
first argument; a permuter run (15 min) found no exact state
Lane 43 (cc1 -dL): in steps 2-4 move's giv (add 4, not replaceable) is combined with the giv of
the calls' &entry->unk_4 and copied from it; retail leaves move unreduced ($s1 + 4) while that
giv still carries the field addresses. move as the calls' argument (9 words; then nothing is
left to combine with), move set at the loop top, the step accesses through entry->unk_4:
unchanged
Lane 45: exact (US) with a second, dead `move = &entry->unk_4` in both for headers (move set
twice per loop, so not a giv); EU (cdk) gets worse (55 -> 66 words): a dead store, not taken
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017F510( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0;
                model->unk_2 = i;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                model->flags |= 0x4 | 0x8;
            }
        }
        Btl_SetFieldColor( ctx, 0x20, 0x20, 0x20, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0x10, 0, 2 );
        Btl_SetLightColor( ctx, 0x80, 0x80, 0x80, 0x10, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->entries;
        if ( rec->step == 3 && rec->timer != 0 ) {
            rec->timer--;
        }
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0x40;
                if ( rec->step == 2 ) {
                    if ( model->view.scale.vx < 0x3000 ) {
                        model->view.scale.vx += 0x100;
                        model->view.scale.vz += 0x100;
                    }
                    move->to.vz += 4;
                    if ( move->to.vz < rec->entries[0].move.ease ) {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    if ( rec->timer != 0 ) {
                        live++;
                    } else {
                        Btl_ReturnLightColor( ctx, 0x40, 6 );
                        Btl_ReturnLight( ctx, 0x40 );
                        Btl_ReturnFieldColor( ctx, 0x40 );
                    }
                } else if ( rec->step == 4 ) {
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] -= 2;
                        model->unk_6C[1] -= 2;
                        model->unk_6C[2] -= 2;
                    }
                    if ( model->unk_6C[0] == 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
                Btl_CircleMoveXZ( &entry->move, move->to.vy, move->to.vz );
                Btl_PlaceView( &entry->move, &model->view );
            }
        }
        if ( !live ) {
            if ( ++rec->step >= 5 ) {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}
#endif

/*
================
func_8017F978

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1 and 0x4, colour slot 1) at its place at scale 0, red unk_4.unk_4.
Steps 2 and 3: each model turns by -0x200 a frame and its red moves by unk_4.unk_4; in step 2
it grows by 0x80 a frame and a red of 0x80 turns the fade around; in step 3 the entry sinks by
0x2000 and its model narrows by 0x100 a frame, and a model whose red is 0 goes. When nothing is
left step 2 moves on to step 3, and step 3 ends the record and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017F978( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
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
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vy = model->view.scale.vx = model->view.scale.vz = 0;
                model->unk_6C[0] = entry->move.left;
                model->flags |= 0x4;
                model->unk_2 = 1;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( rec->step != 2 ) {
                    entry->move.pos.vy -= 0x2000;
                }
                Btl_PlaceView( move, &model->view );
                if ( rec->step == 2 ) {
                    model->view.scale.vy += 0x80;
                    model->view.scale.vx += 0x80;
                    model->view.scale.vz += 0x80;
                } else {
                    model->view.scale.vx -= 0x100;
                    model->view.scale.vz -= 0x100;
                }
                model->view.rot.vy -= 0x200;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += move->left;
                }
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
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}
