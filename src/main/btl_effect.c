// btl_effect.c -- the battle's effects (btlEffectFns, the kinds below 100), the field's tint and
// the light's colours, the tints and lights of the models
// Starts at file offset 0x76BC8 of WILDARMS.EXE; split from btl_spellcmd.c (formerly 7762C.c) in
// lane 138. Its start is a proven unit boundary, its end a group boundary, see reports/units.md,
// section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

CVECTOR objLightColor = { 64, 64, 64, 0 };

/* ===== The battle effects (btlEffectFns) ===== */

/*
================
Btl_StartEffect

Starts an effect of kind (btlEffectFns) with the n entries src in a free one of ctx's 32 effect
records, each with a free model or obj (Btl_FindFreeObjDown, from 0x47 down); returns its index,
or -1. Each entry is copied from src and then marked in use (bit 0 of flags; invented name, R7)
================
*/
s32 Btl_StartEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *src )
{
    btlEffect_t             *rec;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     idx;
    s32                     i;

    rec = ctx->effects;
    for ( idx = 0; idx < 32; idx++, rec++ ) {
        if ( rec->step != 0 ) {
            continue;
        }
        rec->kind = kind;
        rec->count = n;
        for ( i = 0; i < rec->count; i++, src++ ) {
            rec->entries[i].flags = src->flags;
            rec->entries[i].flags |= 0x1;
            rec->entries[i].gfxId = src->gfxId;
            rec->entries[i].arg = src->arg;
            if ( i != 0 ) {
                if ( ( rec->entries[i].objId =
                           Btl_FindFreeObjDown( ctx, rec->entries[i - 1].objId - 1, rec,
                                                i ) ) == 0xFF ) {
                    return -1;
                }
            } else {
                if ( ( rec->entries[0].objId = Btl_FindFreeObjDown( ctx, 0x47, rec,
                                                                    0 ) ) == 0xFF ) {
                    return -1;
                }
            }
            rec->entries[i].move = src->move;
            rec->entries[i].move.pos = rec->entries[i].move.from;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->used = 1;
                model->flags &= ~0x1;
                model->flags &= ~0x4;
                Gfx_ResetView( &model->view );
            } else {
                Btl_SetAnimObj( obj, 1, -1, 0, 0, 1 );
            }
        }
        rec->step = 1;
        return idx;
    }
    return -1;
}

/*
================
Btl_MoveEffectEntries

The body of effect kinds 0 and 5: shows the model or obj of each entry in use (placed at the unit
first when flag is set), then moves them with their entries until the timer runs out; with flag,
an obj also ends once the unit's record clears bit 0x1 of flags (invented name, R7)
================
*/
void Btl_MoveEffectEntries( btlCtx_t *ctx, btlEffect_t *rec, s32 flag )
{
    btlUnit_t               *unit;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     live;

    unit = rec->unit;
    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->move.left ) {
                    Btl_GetUnitAimPos( &entry->move.pos, unit, entry->move.frames );
                } else {
                    Btl_GetUnitPos( &entry->move.pos, unit, entry->move.frames );
                }
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
            } else {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->move.left ) {
                    Btl_GetUnitAimPos( &entry->move.pos, unit, entry->move.frames );
                } else {
                    Btl_GetUnitPos( &entry->move.pos, unit, entry->move.frames );
                }
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_PlaceView( &entry->move, &model->view );
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags = 0;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            } else {
                Btl_PlaceView( &entry->move, &obj->view );
                if ( obj->flags ) {
                    if ( rec->timer <= 0 || !obj->anim.shown
                         || ( flag && !( btlObjs[unit->objId].flags & 0x1 ) ) ) {
                        entry->flags = 0;
                        obj->flags = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
        }
    }
}

/*
================
Btl_EffectMove

Effect kind 0 (btlEffectFns): Btl_MoveEffectEntries with flag 0 (invented name, R7)
================
*/
void Btl_EffectMove( btlCtx_t *ctx, btlEffect_t *rec )
{
    Btl_MoveEffectEntries( ctx, rec, 0 );
}

/*
================
Btl_EffectMoveFromUnit

Effect kind 5 (btlEffectFns): Btl_MoveEffectEntries with flag 1 (invented name, R7)
================
*/
void Btl_EffectMoveFromUnit( btlCtx_t *ctx, btlEffect_t *rec )
{
    Btl_MoveEffectEntries( ctx, rec, 1 );
}

/*
================
Btl_EffectSpin

Effect kind 4 (btlEffectFns): shows the model of entry 0, then turns it by arg a frame until
the timer runs out (invented name, R7)
================
*/
void Btl_EffectSpin( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t          *model;
    btlAnimObj_t        *obj;

    if ( rec->step == 1 ) {
        rec->step++;
        Btl_GetEntryObj( &rec->entries[0], &model, &obj );
        Btl_SetModel( rec->entries[0].objId, rec->entries[0].gfxId );
        model->flags |= 0x1;
        Btl_PlaceView( &rec->entries[0].move, &model->view );
    } else {
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        Btl_GetEntryObj( &rec->entries[0], &model, &obj );
        model->view.rot.vy += rec->entries[0].arg;
        if ( rec->timer <= 0 ) {
            model->used = 0;
            rec->step = 0;
        }
    }
}

/*
================
Btl_EffectTrail

Effect kind 1 (btlEffectFns): shows the obj of entry 0, and every 16 frames starts an effect of
kind 2 at its position, until the timer runs out (invented name, R7)
================
*/
void Btl_EffectTrail( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     idx;
    btlEffect_t             *spawn;

    if ( rec->step == 1 ) {
        rec->step++;
        Btl_GetEntryObj( &rec->entries[0], &model, &obj );
        Btl_StartEntryAnim( &rec->entries[0], obj, rec->entries[0].gfxId, 0 );
        Btl_PlaceView( &rec->entries[0].move, &obj->view );
    } else {
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        Btl_GetEntryObj( &rec->entries[0], &model, &obj );
        if ( ( rec->entries[0].arg++ & 0xF ) == 0 ) {
            entry.flags = 0;
            entry.gfxId = rec->entries[0].gfxId;
            entry.move.from = rec->entries[0].move.pos;
            idx = Btl_StartEffect( ctx, 2, 1, &entry );
            if ( idx >= 0 ) {
                spawn = &ctx->effects[idx];
                spawn->unit = rec->unit;
                if ( entry.gfxId == 15 ) {
                    spawn->timer = 30;
                } else {
                    spawn->timer = 0x7D00;
                }
            }
        }
        if ( rec->timer <= 0 ) {
            obj->flags = 0;
            rec->step = 0;
        }
    }
}

/*
================
Btl_Sway

Counts n toward 0; on reaching it, restarts at a random 8..23 of the other sign (invented name,
R7)
================
*/
s32 Btl_Sway( s32 n )
{
    if ( n > 0 ) {
        if ( --n == 0 ) {
            n = -( ( rand() & 0xF ) + 8 );
        }
    } else {
        if ( ++n == 0 ) {
            n = ( rand() & 0xF ) + 8;
        }
    }
    return n;
}

/*
================
Btl_EffectRise

Effect kind 2 (btlEffectFns): shows the obj of entry 0 and lets it rise, swaying on x and z
(Btl_Sway), until the unit's record clears bit 0x1 of flags, the timer runs out or, without a
timer, the obj is done (invented name, R7)
================
*/
void Btl_EffectRise( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    s32                 done;

    if ( rec->step == 1 ) {
        rec->step++;
        Btl_GetEntryObj( &rec->entries[0], &model, &obj );
        Btl_StartEntryAnim( &rec->entries[0], obj, rec->entries[0].gfxId, 1 );
        rec->entries[0].move.from.vx = 0;
        rec->entries[0].move.from.vz = 0;
        Btl_PlaceView( &rec->entries[0].move, &obj->view );
    } else {
        Btl_GetEntryObj( &rec->entries[0], &model, &obj );
        rec->entries[0].move.pos.vy -= 0x300;
        rec->entries[0].move.pos.vx += rec->entries[0].move.from.vx * 64;
        rec->entries[0].move.from.vx = Btl_Sway( rec->entries[0].move.from.vx );
        rec->entries[0].move.pos.vz += rec->entries[0].move.from.vz * 64;
        rec->entries[0].move.from.vz = Btl_Sway( rec->entries[0].move.from.vz );
        Btl_PlaceView( &rec->entries[0].move, &obj->view );
        done = 0;
        if ( !( btlObjs[rec->unit->objId].flags & 0x1 ) ) {
            done = 1;
        } else if ( rec->timer < 0x7D00 ) {
            done = --rec->timer == 0;
        } else if ( obj->anim.shown == 0 ) {
            done = 1;
        }
        if ( done ) {
            obj->flags = 0;
            rec->step = 0;
        }
    }
}

/*
================
Btl_EffectCircle

Effect kind 3 (btlEffectFns): circles the obj of each entry in use around the unit (radius
move.frames, angle move.left turning by move.ease a frame), until the timer runs out or,
without a timer, the obj is done (invented name, R7)
================
*/
void Btl_EffectCircle( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlUnit_t               *unit;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;

    unit = rec->unit;
    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            Btl_GetEntryObj( entry, &model, &obj );
            Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
            Btl_GetUnitAimPos( &pos, unit, -0x1400 );
            entry->move.pos.vx =
                pos.vx + ( rsin( entry->move.left ) * entry->move.frames / 4096 << 8 );
            entry->move.pos.vz =
                pos.vz + ( rcos( entry->move.left ) * entry->move.frames / 4096 << 8 );
            Btl_PlaceView( &entry->move, &obj->view );
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            Btl_GetEntryObj( entry, &model, &obj );
            Btl_GetUnitAimPos( &pos, unit, -0x1400 );
            entry->move.left += entry->move.ease;
            entry->move.pos.vx =
                pos.vx + ( rsin( entry->move.left ) * entry->move.frames / 4096 << 8 );
            entry->move.pos.vz =
                pos.vz + ( rcos( entry->move.left ) * entry->move.frames / 4096 << 8 );
            Btl_PlaceView( &entry->move, &obj->view );
            if ( obj->flags ) {
                if ( rec->timer <= 0 || !obj->anim.shown ) {
                    entry->flags = 0;
                    obj->flags = 0;
                } else {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
        }
    }
}

/*
================
Btl_EmitEffects

Every n frames of src (its move's frames left, move.left), starts one effect of kind 0 at
src's end point with rec's timer as its gfxId; -1 when it starts none (or rec's timer is
negative). No caller in retail (invented name, R7).
guess: rec and src as an effect record and one of its entries (only rec's s16 at +6 and src's
word at +8 and VECTOR at +0x30 are read, which fits these types; nothing calls it)
================
*/
s32 Btl_EmitEffects( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *src,
                     s32 n )
{
    btlEffectEntry_t entry;
    s32                     idx;

    idx = -1;
    if ( rec->timer >= 0 && src->move.left % n == 0 ) {
        entry.flags = 1;
        entry.gfxId = rec->timer;
        entry.move.from = src->move.pos;
        idx = Btl_StartEffect( ctx, 0, 1, &entry );
    }
    return idx;
}

/*
================
func_800885C0

Empty
================
*/
void func_800885C0(void) {
}

/*
================
Btl_RunEffects

Runs the btlEffectFns handler of each effect record in the list btlEffectList (up to 32, -1
ends; invented name, R7)
================
*/
// R36: falls off the end, as retail ($v0 is live at the exit)
s32 Btl_RunEffects( btlCtx_t *ctx )
{
    btlEffect_t         *rec;
    s32                 i;

    for ( i = 0; i < 32; i++ ) {
        if ( btlEffectList[i] == -1 ) {
            break;
        }
        rec = &btlEffects[btlEffectList[i]];
        if ( rec->kind < 100 ) {
            btlEffectFns[rec->kind]( ctx, rec );
        }
    }
}

/*
================
Btl_StartUnitEffect

Starts an effect of kind 5 (Btl_EffectMoveFromUnit) with model 0x3E at the unit, for 60 frames
(invented name, R7)
================
*/
// R36: falls off the end, as retail ($v0 is live at the exit)
s32 Btl_StartUnitEffect( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entry;
    btlEffect_t             *rec;
    s32                     idx;

    entry.flags = 0xC;
    entry.gfxId = 0x3E;
    entry.arg = 0;
    entry.move.left = 1;
    entry.move.frames = -0x2800;
    Btl_GetUnitAimPos( &entry.move.from, unit, -0x2800 );
    idx = Btl_StartEffect( ctx, 5, 1, &entry );
    if ( idx >= 0 ) {
        rec = &ctx->effects[idx];
        rec->timer = 60;
        rec->unit = unit;
    }
}

/* ===== The field's tint and the light's colours ===== */

/*
================
Btl_SetFieldColor

Sets the field's tint fieldColor to r, g, b (all three plus its red level when relative), at
once or over frames (fieldColorMove; invented name, R7)
================
*/
void Btl_SetFieldColor( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative )
{
    if ( relative ) {
        // all three add the red level, as retail does
        r += ctx->fieldColor.r;
        g += ctx->fieldColor.r;
        b += ctx->fieldColor.r;
    }
    if ( !frames ) {
        ctx->fieldColor.r = r;
        ctx->fieldColor.g = g;
        ctx->fieldColor.b = b;
        ctx->fieldFlags &= ~0x2;
    } else {
        ctx->fieldColorMove.to.vx = r;
        ctx->fieldColorMove.to.vy = g;
        ctx->fieldColorMove.to.vz = b;
        ctx->fieldColorMove.frames = ctx->fieldColorMove.left = frames;
        ctx->fieldColorMove.from.vx = ctx->fieldColor.r;
        ctx->fieldColorMove.from.vy = ctx->fieldColor.g;
        ctx->fieldColorMove.from.vz = ctx->fieldColor.b;
        ctx->fieldFlags |= 0x2;
    }
}

/*
================
Btl_ReturnFieldColor

Moves fieldColor back to fieldColorHome over frames, unless they are equal (invented name, R7)
================
*/
void Btl_ReturnFieldColor( btlCtx_t *ctx, s32 frames )
{
    if ( ctx->fieldColorHome.r != ctx->fieldColor.r || ctx->fieldColorHome.g != ctx->fieldColor.g
         || ctx->fieldColorHome.b != ctx->fieldColor.b ) {
        Btl_SetFieldColor( ctx, ctx->fieldColorHome.r, ctx->fieldColorHome.g, ctx->fieldColorHome.b,
                           frames, 0 );
    }
}

/*
================
Btl_StepFieldColor

Steps the colour move of Btl_SetFieldColor (invented name, R7)
================
*/
void Btl_StepFieldColor( btlCtx_t *ctx )
{
    s32 busy;

    if ( ctx->fieldFlags & 0x2 ) {
        busy = Btl_StepMove( &ctx->fieldColorMove );
        ctx->fieldColor.r = ctx->fieldColorMove.pos.vx;
        ctx->fieldColor.g = ctx->fieldColorMove.pos.vy;
        ctx->fieldColor.b = ctx->fieldColorMove.pos.vz;
        if ( !busy ) {
            ctx->fieldFlags &= ~0x2;
        }
    }
}

/*
================
Btl_SetLightColor

Sets column 2 of the colour matrix light.color (kind LIGHTF_COLOR) or the colour light.back
(kind LIGHTF_BACK) to r, g, b (added to it when relative): at once, over frames, or at once and
then back over -frames (Btl_ReturnLightColor; invented name, R7)
================
*/
void Btl_SetLightColor( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative,
                        s32 kind )
{
    switch ( kind ) {
    case LIGHTF_COLOR:
        if ( relative ) {
            r += ctx->light.color.m[0][2];
            g += ctx->light.color.m[1][2];
            b += ctx->light.color.m[2][2];
        }
        if ( frames <= 0 ) {
            ctx->light.color.m[0][2] = r;
            ctx->light.color.m[1][2] = g;
            ctx->light.color.m[2][2] = b;
            if ( frames != 0 ) {
                Btl_ReturnLightColor( ctx, -frames, LIGHTF_COLOR );
            } else {
                ctx->light.flags &= ~LIGHTF_COLOR;
            }
        } else {
            ctx->light.colorMove.to.vx = r;
            ctx->light.colorMove.to.vy = g;
            ctx->light.colorMove.to.vz = b;
            ctx->light.colorMove.frames = ctx->light.colorMove.left = frames;
            ctx->light.colorMove.from.vx = ctx->light.color.m[0][2];
            ctx->light.colorMove.from.vy = ctx->light.color.m[1][2];
            ctx->light.colorMove.from.vz = ctx->light.color.m[2][2];
            ctx->light.flags |= LIGHTF_COLOR;
        }
        break;
    case LIGHTF_BACK:
        if ( relative ) {
            r += ctx->light.back.r;
            g += ctx->light.back.g;
            b += ctx->light.back.b;
        }
        if ( frames <= 0 ) {
            ctx->light.back.r = r;
            ctx->light.back.g = g;
            ctx->light.back.b = b;
            if ( frames != 0 ) {
                Btl_ReturnLightColor( ctx, -frames, LIGHTF_BACK );
            } else {
                ctx->light.flags &= ~LIGHTF_BACK;
            }
        } else {
            ctx->light.backMove.to.vx = r;
            ctx->light.backMove.to.vy = g;
            ctx->light.backMove.to.vz = b;
            ctx->light.backMove.frames = ctx->light.backMove.left = frames;
            ctx->light.backMove.from.vx = ctx->light.back.r;
            ctx->light.backMove.from.vy = ctx->light.back.g;
            ctx->light.backMove.from.vz = ctx->light.back.b;
            ctx->light.flags |= LIGHTF_BACK;
        }
        break;
    }
}

/*
================
Btl_ReturnLightColor

Moves what kinds selects (LIGHTF_COLOR, LIGHTF_BACK) back to light.colorHome and light.backHome
over frames (invented name, R7)
================
*/
void Btl_ReturnLightColor( btlCtx_t *ctx, s32 frames, s32 kinds )
{
    if ( kinds & LIGHTF_COLOR ) {
        if ( ctx->light.color.m[0][2] != ctx->light.colorHome.m[0][2]
             || ctx->light.color.m[1][2] != ctx->light.colorHome.m[1][2]
             || ctx->light.color.m[2][2] != ctx->light.colorHome.m[2][2] ) {
            Btl_SetLightColor( ctx, ctx->light.colorHome.m[0][2], ctx->light.colorHome.m[1][2],
                           ctx->light.colorHome.m[2][2], frames, 0, LIGHTF_COLOR );
        }
    }
    if ( kinds & LIGHTF_BACK ) {
        if ( ctx->light.back.r != ctx->light.backHome.r
             || ctx->light.back.g != ctx->light.backHome.g
             || ctx->light.back.b != ctx->light.backHome.b ) {
            Btl_SetLightColor( ctx, ctx->light.backHome.r, ctx->light.backHome.g,
                           ctx->light.backHome.b, frames, 0, LIGHTF_BACK );
        }
    }
}

/*
================
Btl_StepLightColor

Steps the colour moves of Btl_SetLightColor (invented name, R7)
================
*/
void Btl_StepLightColor( btlCtx_t *ctx )
{
    s32 busy;

    if ( ctx->light.flags & LIGHTF_COLOR ) {
        busy = Btl_StepMove( &ctx->light.colorMove );
        ctx->light.color.m[0][2] = ctx->light.colorMove.pos.vx;
        ctx->light.color.m[1][2] = ctx->light.colorMove.pos.vy;
        ctx->light.color.m[2][2] = ctx->light.colorMove.pos.vz;
        if ( !busy ) {
            ctx->light.flags &= ~LIGHTF_COLOR;
        }
    }
    if ( ctx->light.flags & LIGHTF_BACK ) {
        busy = Btl_StepMove( &ctx->light.backMove );
        ctx->light.back.r = ctx->light.backMove.pos.vx;
        ctx->light.back.g = ctx->light.backMove.pos.vy;
        ctx->light.back.b = ctx->light.backMove.pos.vz;
        if ( !busy ) {
            ctx->light.flags &= ~LIGHTF_BACK;
        }
    }
}

/* ===== The models' tints and lights ===== */

/*
================
Btl_SetObjTint

Starts tint mode (0..5) with n on the record id of btlObjs, run by Btl_UpdateObjTints;
Btl_SetStateTint picks the mode by the unit's states (invented name, R7)
================
*/
void Btl_SetObjTint( btlCtx_t *ctx, s32 id, s32 mode, s32 n )
{
    btlObj_t *obj;

    obj = &btlObjs[id];
    obj->flags |= 0x20;
    obj->colorMode = mode;
    obj->clutRow = n;
    switch ( mode ) {
    case 0:
    case 1:
    case 2:
    case 3:
        obj->colorStep = 0;
        obj->flags &= ~0x8;
        break;
    case 4:
        // the same start as modes 0..3, but its own case: retail tests 4 apart from 0..3
        // (GCC merged the two bodies, not the case labels)
        obj->colorStep = 0;
        obj->flags &= ~0x8;
        break;
    case 5:
        Btl_ResetObjColors( obj );
        obj->colorStep = 1;
        break;
    }
}

/*
================
Btl_UpdateObjTints

Runs the tint Btl_SetObjTint started on each of the three records of btlObjs in use, on the
CLUT row 0x1E8 + clutRow: modes 0..3 load a CLUT from file 0x2E + mode + 4 * clutRow (kind 2),
mode 4 blacks out two more entries a frame up to 0x80, mode 5 fills it with the grey colorStep a
frame up to 0x20 (invented name, R7)
================
*/
void Btl_UpdateObjTints( btlCtx_t *ctx )
{
    btlObj_t            *obj;
    clutRow_t   img;
    s32                 i;
    s32                 j;

    obj = btlObjs;
    for ( i = 0; i < 3; i++, obj++ ) {
        if ( !( obj->flags & 0x1 ) ) {
            continue;
        }
        if ( !( obj->flags & 0x20 ) ) {
            continue;
        }
        switch ( obj->colorMode ) {
        case 0:
        case 1:
        case 2:
        case 3:
            setRECT( &img.rect, 0, 0x1E8 + obj->clutRow, 0x70, 1 );
            DrawSync( 0 );
            LoadImage( &img.rect, Btl_GetFile( 2, obj->clutRow * 4 + 0x2E + obj->colorMode ) );
            break;
        case 4:
            obj->colorStep += 2;
            DrawSync( 0 );
            setRECT( &img.rect, 0, 0x1E8 + obj->clutRow, 0x70, 1 );
            StoreImage( &img.rect, (u_long *)img.clut );
            DrawSync( 0 );
            for ( j = 0; j < obj->colorStep; j++ ) {
                img.clut[j].raw = 0;
            }
            LoadImage( &img.rect, (u_long *)img.clut );
            DrawSync( 0 );
            if ( obj->colorStep < 0x80 ) {
                continue;
            }
            break;
        case 5:
            for ( j = 0; j < 256; j++ ) {
                img.clut[j].c.stp = 0;
                img.clut[j].c.r = obj->colorStep;
                img.clut[j].c.g = obj->colorStep;
                img.clut[j].c.b = obj->colorStep;
            }
            setRECT( &img.rect, 0, 0x1E8 + obj->clutRow, 0x70, 1 );
            DrawSync( 0 );
            LoadImage( &img.rect, (u_long *)img.clut );
            DrawSync( 0 );
            if ( ++obj->colorStep != 0x20 ) {
                continue;
            }
            break;
        default:
            continue;
        }
        obj->flags &= ~0x20;
    }
}

/*
================
Btl_ResetObjColors

Sets every colour of the kind 0xA and 0xE primitives in obj's model to 0x80, then flag 0x8
(invented name, R7)
================
*/
void Btl_ResetObjColors( btlObj_t *obj )
{
    btlMesh_t *tex;
    POLY_GT3        *gt3;
    POLY_G3         *g3;
    s32             i;
    s32             j;
    s32             k;
    s32             n;

    obj->mesh.cursor = (u_long *)( obj->mesh.data + 12 );
    obj->mesh.groups = *obj->mesh.cursor;
    obj->mesh.cursor++;
    tex = &obj->mesh;
    for ( i = 0; i < tex->groups; i++ ) {
        tex->blocksLeft = *tex->cursor;
        tex->cursor++;
        for ( j = 0; j < tex->blocksLeft; j++ ) {
            tex->block = (btlMeshBlock_t *)( tex->data + *tex->cursor );
            tex->cursor++;
            switch ( tex->block->kind & 0xF ) {
            case 0xA:
                tex->gt3 = (btlMeshGT3_t *)( tex->block + 1 );
                for ( k = 0; k < tex->block->count; k++ ) {
                    for ( n = 0; n < 2; n++ ) {
                        gt3 = &tex->gt3->poly[n];
                        setRGB0( gt3, 0x80, 0x80, 0x80 );
                        setRGB1( gt3, 0x80, 0x80, 0x80 );
                        setRGB2( gt3, 0x80, 0x80, 0x80 );
                    }
                    tex->gt3++;
                }
                break;
            case 0xE:
                tex->g3 = (btlMeshG3_t *)( tex->block + 1 );
                for ( k = 0; k < tex->block->count; k++ ) {
                    for ( n = 0; n < 2; n++ ) {
                        g3 = &tex->g3->poly[n];
                        setRGB0( g3, 0x80, 0x80, 0x80 );
                        setRGB1( g3, 0x80, 0x80, 0x80 );
                        setRGB2( g3, 0x80, 0x80, 0x80 );
                    }
                    tex->g3++;
                }
                break;
            }
        }
    }
    obj->flags |= 0x8;
}

/*
================
Btl_SetObjLight

Sets flag 0x10 of obj and stores the translation plus anchor, a colour matrix and a colour: the
model is drawn with its own light (invented name, R7)
================
*/
void Btl_SetObjLight( btlObj_t *obj, MATRIX colours, CVECTOR colour )
{
    VECTOR pos;

    obj->flags |= 0x10;
    pos = obj->view.trans;
    pos.vx += obj->anchor.vx;
    pos.vy += obj->anchor.vy;
    pos.vz += obj->anchor.vz;
    obj->lightPos = pos;
    obj->colorMatrix = colours;
    obj->backColor = colour;
}

/*
================
Btl_SetObjAbsorbLight

Btl_SetObjLight with a reddish colour matrix and objLightColor: the glow of a unit that absorbs a
spell (Btl_TryAbsorbMagic; invented name, R7)
================
*/
void Btl_SetObjAbsorbLight( btlObj_t *obj )
{
    MATRIX  colours = { { { 0x800, 0x400, 0x200 }, { 0x4000, 0x2000, 0x1000 },
                          { 0x800, 0x400, 0x200 } } };
    CVECTOR colour;

    colour = objLightColor;
    Btl_SetObjLight( obj, colours, colour );
}

/*
================
Btl_SetObjPlainLight

Btl_SetObjLight with the unit matrix and objLightColor (invented name, R7)
================
*/
void Btl_SetObjPlainLight( btlObj_t *obj )
{
    MATRIX  colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR colour;

    colour = objLightColor;
    Btl_SetObjLight( obj, colours, colour );
}

/*
================
Btl_ClearObjLight

The model is drawn with the battle's light again (clears flag 0x10; invented name, R7)
================
*/
void Btl_ClearObjLight( btlObj_t *obj )
{
    obj->flags &= ~0x10;
}
