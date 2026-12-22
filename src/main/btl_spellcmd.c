// btl_spellcmd.c -- the battle's effects and colour moves, and the battle commands of Rudy's ARMs,
// Jack's Fast Draws and the spells (to be split: reports/units.md, section 11)
// Starts at file offset 0x76BC8 of WILDARMS.EXE, formerly 7762C.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <rand.h>

CVECTOR objLightColor = { 64, 64, 64, 0 };
s32 armHoldFrames = 0;
s32 aimPitch = 0;
s32 bazookaFrames[2] = { 20, 8 };
s32 sonicBusterFrames[2] = { 13, 8 };

s16 meteorDiveFrame;                /* .sbss: the frame of Btl_FastDrawMeteorDive's jump */
s16 meteorDiveLen;                  /* .sbss: its length */

s16 mainTargetGroup;                     /* .sbss commons this unit reaches through $gp */
s16 mainTargetSlot;
s32 D_800D2CC4;
u8  sleepCount;
u8  wasBanished[8];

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

/* ===== Rudy's ARM commands (armCmds) ===== */

/*
================
Btl_AimAtTarget

Aims the unit's ARM at its command's target, held in way kind (armMuzzles): aimPitch gets the pitch
in eighths (0..7), muzzlePos the muzzle's offset from the unit (x, z turned to the target's
direction, y << 8; invented name, R7)
================
*/
void Btl_AimAtTarget( btlCtx_t *ctx, btlUnit_t *unit, s32 kind )
{
    armMuzzle_t     *ofs;
    VECTOR pos;
    VECTOR aim;
    s32             pitch;
    s32             yaw;
    s32             turn;
    s32             x;
    s32             y;
    s32             z;
    s32             dist;

    ofs = &armMuzzles[kind];
    pos = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos, Btl_GetUnitOffset( unit ) );
    pos.vy += ofs->y;
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &aim );
    pitch = ratan2( pos.vy / 256 - aim.vy / 256, ABS( aim.vz / 256 - pos.vz / 256 ) );
    yaw = ratan2( pos.vx / 256 - aim.vx / 256, pos.vz / 256 - aim.vz / 256 ) + 0x800;
    if ( pitch < 0 ) {
        aimPitch = 0;
    } else if ( pitch >= 0x220 ) {
        aimPitch = 7;
    } else {
        aimPitch = pitch / 68;
    }
    x = ofs->x;
    y = ofs->y - rsin( pitch ) * ofs->radius / 4096;
    z = ofs->z + ( rcos( pitch ) * ofs->radius / 4096 - ofs->radius );
    turn = ratan2( -x, -z ) + 0x800;
    dist = csqrt( ( x * x + z * z ) << 12 ) / 4096 << 8;
    muzzlePos.vx = rsin( yaw + turn ) * dist / 4096;
    muzzlePos.vy = y << 8;
    muzzlePos.vz = rcos( yaw + turn ) * dist / 4096;
}

/*
================
Btl_ArmShot

armCmds driver of "Hand Cann.", "Prism Ray" and "Phaser" (invented name, R7): a shot. Aims
(Btl_AimAtTarget, offset 1 with flag 0x800) and starts animation 9 (10), then at the pitch's
frame of armFireFrames runs act on the target and act2 on it (flag 0x200: on its group), keeping
the record's bit 0x1 of anim.flags for flags & 0xFF frames; after the frame counter, the end
and act3; returns 1 once the bit and the counter are done
================
*/
s32 Btl_ArmShot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                 btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    u8                  *frames;
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 ret;
    s32                 i;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = armFireFrames[0];
    } else {
        frames = armFireFrames[1];
    }
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( !( flags & 0x800 ) ) {
            Btl_AimAtTarget( ctx, unit, 0 );
            Btl_PlayAnim( ctx, unit->objId, 9, 4 );
        } else {
            Btl_AimAtTarget( ctx, unit, 1 );
            Btl_PlayAnim( ctx, unit->objId, 10, 4 );
        }
        Btl_CamCloseIn( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->anim.frame == frames[aimPitch] + 1 ) {
            unit->step++;
            obj->anim.flags |= 0x1;
            if ( ( flags & 0xFF ) == 0 ) {
                armHoldFrames = -1;
            } else {
                armHoldFrames = flags & 0xFF;
            }
            Snd_Play( SND_XA | SND_HOLD );
            if ( act != NULL ) {
                act( ctx, unit, target, 0 );
            }
            if ( act2 != NULL ) {
                if ( flags & 0x200 ) {
                    group = &ctx->groups.group[unit->cmd->targetGroup];
                    for ( i = 0; i < group->count; i++ ) {
                        target = &group->unit[group->ids[i]];
                        act2( ctx, unit, target, 0 );
                    }
                } else {
                    act2( ctx, unit, target, 0 );
                }
            }
        }
        break;
    case 2:
        if ( armHoldFrames > 0 && --armHoldFrames == 0 ) {
            obj->anim.flags &= ~0x1;
        }
        if ( btlEffectsLeft <= 0 ) {
            unit->step++;
            btlEffectsLeft = 0;
            obj->anim.flags &= ~0x1;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_FireArm( ctx, -1, 1 );
            Btl_UseArmBullet( ctx );
            if ( target->hitAmount != -1 && act3 != NULL ) {
                act3( ctx, unit, target, 0 );
            }
        }
        break;
    case 3:
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_ReturnFieldColor( ctx, 8 );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ArmRocket

armCmds driver of "Rocket L." (invented name, R7): Btl_ArmShot's shot with six hits. With flag
0x200 act2 hits every unit of the target's group once and the rest of the six at random ones,
counted per unit in armHits, which Btl_FireArm gets at the end
================
*/
s32 Btl_ArmRocket( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                   btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    u8                  *frames;
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 ret;
    s32                 i;
    s32                 k;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = armFireFrames[0];
    } else {
        frames = armFireFrames[1];
    }
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( !( flags & 0x800 ) ) {
            Btl_AimAtTarget( ctx, unit, 0 );
            Btl_PlayAnim( ctx, unit->objId, 9, 4 );
        } else {
            Btl_AimAtTarget( ctx, unit, 1 );
            Btl_PlayAnim( ctx, unit->objId, 10, 4 );
        }
        Btl_CamCloseIn( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->anim.frame == frames[aimPitch] + 1 ) {
            unit->step++;
            obj->anim.flags |= 0x1;
            if ( ( flags & 0xFF ) == 0 ) {
                armHoldFrames = -1;
            } else {
                armHoldFrames = flags & 0xFF;
            }
            Snd_Play( SND_XA | SND_HOLD );
            if ( act != NULL ) {
                act( ctx, unit, target, 0 );
            }
            if ( act2 != NULL ) {
                if ( flags & 0x200 ) {
                    group = &ctx->groups.group[unit->cmd->targetGroup];
                    for ( i = 0; i < group->count; i++ ) {
                        armHits[i] = 1;
                        act2( ctx, unit, &group->unit[group->ids[i]], i );
                    }
                    for ( ; i < 6; i++ ) {
                        k = rand() % group->count;
                        armHits[k]++;
                        act2( ctx, unit, &group->unit[group->ids[k]], i );
                    }
                } else {
                    act2( ctx, unit, target, 0 );
                }
            }
        }
        break;
    case 2:
        if ( armHoldFrames > 0 && --armHoldFrames == 0 ) {
            obj->anim.flags &= ~0x1;
        }
        if ( btlEffectsLeft <= 0 ) {
            unit->step++;
            btlEffectsLeft = 0;
            obj->anim.flags &= ~0x1;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            if ( flags & 0x200 ) {
                group = &ctx->groups.group[unit->cmd->targetGroup];
                for ( i = 0; i < group->count; i++ ) {
                    Btl_FireArm( ctx, group->ids[i], armHits[i] );
                }
            } else {
                Btl_FireArm( ctx, -1, 1 );
            }
            Btl_UseArmBullet( ctx );
            if ( target->hitAmount != -1 && act3 != NULL ) {
                act3( ctx, unit, target, 0 );
            }
        }
        break;
    case 3:
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_ReturnFieldColor( ctx, 8 );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ArmTwinOrbs

armCmds driver of "Twin Orbs" (invented name, R7): runs act2 once on the target (flag 0x200: on
every unit of its group), then waits for the frame counter and ends with Btl_HitTargetsStill
================
*/
s32 Btl_ArmTwinOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                     btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 i;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( act2 != NULL ) {
            armHits[0] = 1;
            unit->step++;
            Snd_Play( SND_XA | SND_HOLD );
            Btl_CamCloseIn( ctx, unit, 0x40 );
            if ( flags & 0x200 ) {
                group = &ctx->groups.group[unit->cmd->targetGroup];
                for ( i = 0; i < group->count; i++ ) {
                    act2( ctx, unit, &group->unit[group->ids[i]], 0 );
                }
            } else {
                act2( ctx, unit, target, 0 );
            }
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Btl_FireArm( ctx, -1, armHits[0] );
            Btl_UseArmBullet( ctx );
            Btl_ReturnFieldColor( ctx, 8 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ArmBazooka

armCmds driver of "Bazooka" and "Arch Smash" (invented name, R7): starts the unit's animation,
then at frame bazookaFrames[0] of the record runs act2 on the target, then waits for the frame
counter and ends with Btl_HitTargetsStill (flag 0x2000) or Btl_HitTargets
================
*/
s32 Btl_ArmBazooka( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                    btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, 12, 4 );
        Btl_CamCloseIn( ctx, unit, 0x40 );
        Snd_Play( SND_XA | SND_HOLD );
        break;
    case 1:
        if ( obj->anim.frame == bazookaFrames[0] ) {
            unit->step++;
            act2( ctx, unit, target, 0 );
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_FireArm( ctx, -1, 1 );
            Btl_UseArmBullet( ctx );
            Btl_ReturnFieldColor( ctx, 8 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ArmWildBunch

armCmds driver of "Wild Bunch" (invented name, R7): once the battle is ready
(Btl_IsCameraMoving) moves the unit towards the target and starts its animation; at frame
wildBunchFrames[0] of the record starts the unit's move for the frames up to wildBunchFrames[1]
(half again) and cdef01's effect Btl_FxWildBunchStart; at frame [1] its Btl_FxWildBunch on the
target and Btl_FxWildBunchSpray; at frame [2] the move back home; then waits for the move and the
frame counter, ends with Btl_HitTargetsStill (flag 0x2000) or Btl_HitTargets, and returns 2 once
the record's animation is done
================
*/
s32 Btl_ArmWildBunch( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                      btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( Btl_IsCameraMoving( ctx ) == 0 ) {
            unit->step++;
            Btl_ShortenMove( &unit->move, unit->radius + target->radius );
            Btl_PlayAnim( ctx, unit->objId, 11, 4 );
        }
        break;
    case 1:
        if ( obj->anim.frame == wildBunchFrames[0] ) {
            unit->step++;
            unit->move.left = unit->move.frames = ( wildBunchFrames[1]
                                                    - wildBunchFrames[0] ) * 3 / 2;
            unit->move.ease = 0xE0;
            Btl_CamCloseIn( ctx, unit, 0x40 );
            Btl_FxWildBunchStart( ctx, unit );
            Snd_Play( SND_XA | SND_HOLD );
        }
        break;
    case 2:
        Btl_EaseMove( &unit->move );
        if ( obj->anim.frame == wildBunchFrames[1] ) {
            unit->step++;
            Btl_FxWildBunch( ctx, unit, target );
            Btl_FxWildBunchSpray( ctx, unit );
        }
        break;
    case 3:
        if ( obj->anim.frame == wildBunchFrames[2] ) {
            unit->step++;
            Btl_SetMoveTo( &unit->move, &unit->home );
            unit->move.from = unit->move.pos;
            unit->move.left = unit->move.frames = ( wildBunchFrames[3]
                                                    - wildBunchFrames[2] ) * 3 / 2;
            unit->move.ease = 0xE0;
        }
        break;
    case 4:
        Btl_EaseMove( &unit->move );
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_FireArm( ctx, -1, 1 );
            Btl_UseArmBullet( ctx );
        }
        break;
    case 5:
        Btl_EaseMove( &unit->move );
        if ( obj->anim.flags & 0x1 ) {
            Btl_ReturnFieldColor( ctx, 8 );
            done = 2;
            unit->step++;
        }
        break;
    }
    return done;
}

/*
================
func_8008A668

The sum of its last two arguments; no caller
================
*/
s32 func_8008A668( s32 arg0, s32 arg1, s32 arg2, s32 arg3 )
{
    return arg2 + arg3;
}

/*
================
Btl_RunArmCmd

Runs Rudy's ARM command: the armCmds entry of the command's ARM id, with its flags and callbacks
(invented name, R7)
================
*/
s32 Btl_RunArmCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return armCmds[unit->cmd->action].run( ctx, unit, obj,
                                                   armCmds[unit->cmd->action].flags,
                                                   armCmds[unit->cmd->action].act,
                                                   armCmds[unit->cmd->action].act2,
                                                   armCmds[unit->cmd->action].act3 );
}

/* ===== Jack's Fast Draw commands (fastDrawCmds) ===== */

/*
================
Btl_FastDrawPsychoCrack

fastDrawCmds driver of "Psycho Crack" (invented name, R7): the unit's attack. Starts animation
1, then steps it through the frames of psychoCrackFrames (moving to the target and back), then waits
for the frame counter and for the record's bit 0x1 of anim.flags, and returns 2 when the fade is
started
================
*/
s32 Btl_FastDrawPsychoCrack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                             btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
        }
        break;
    case 1:
        if ( obj->anim.frame == psychoCrackFrames[0] ) {
            unit->step++;
            unit->move.frames = ( psychoCrackFrames[2] - psychoCrackFrames[0] ) * 3 / 2;
            unit->move.left = unit->move.frames;
            Btl_ShotAboveUnitNext( ctx, unit );
            Btl_ShotSpiralNext( ctx, unit );
            Btl_ShotCircleNext( ctx, unit );
            Btl_ShotUnitAndTargetNext( ctx, unit, target );
        }
        break;
    case 2:
        Btl_StepMove( &unit->move );
        if ( obj->anim.frame == psychoCrackFrames[1] ) {
            unit->step++;
            Btl_ShotUnitAndTargetNext( ctx, unit, target );
            Snd_Play( SND_XA | SND_HOLD );
            Btl_PlayAnim( ctx, unit->objId, -1, 1 );
            Btl_FxPsychoCrack( ctx, target );
        }
        if ( Btl_ShotTurnDue( ctx, unit->move.left, unit->move.frames ) ) {
            Btl_ShotBesideUnitNext( ctx, unit, target );
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, -1, 4 );
            Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Btl_UseFastDraw( ctx );
            Btl_FxFastDrawHit( ctx, unit, target );
            Btl_ShotBesideUnitNext( ctx, unit, target );
            Btl_ShotAboveUnitNext( ctx, unit );
            Btl_ShotSpiralNext( ctx, unit );
            Btl_ShotCircleNext( ctx, unit );
        }
        break;
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            unit->step++;
        }
        break;
    case 5:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            Btl_ShowMastered( ctx, unit );
            ret = 2;
        }
        break;
    }
    return ret;
}

/*
================
Btl_FastDrawMeteorDive

fastDrawCmds driver of "Meteor Dive" (invented name, R7): a jump attack. cdef02's
Btl_FxMeteorDiveStart (func_8017CFC8 here: that address is another function in other overlays) and
a frame wait, then animation 1 through the frames of meteorDiveFrames, the unit rising on a sine
over the move, Btl_FxMeteorDiveHit on the target at the middle frame; returns 2 once the fade is
done
================
*/
s32 Btl_FastDrawMeteorDive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                            btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_CamCloseIn( ctx, unit, 0x40 );
            func_8017CFC8( ctx, unit );         // cdef02: Btl_FxMeteorDiveStart
            Snd_Play( SND_XA | SND_HOLD );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
        }
        break;
    case 2:
        if ( obj->anim.frame == meteorDiveFrames[0] ) {
            unit->step++;
            unit->move.frames = ( meteorDiveFrames[2] - meteorDiveFrames[0] ) * 3 / 2;
            unit->move.left = unit->move.frames;
            meteorDiveFrame = 0;
            meteorDiveLen = unit->move.frames;
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        unit->move.pos.vy = unit->move.from.vy
                                   - ( rsin( 0x800 / meteorDiveLen
                                             * ++meteorDiveFrame ) << 8 ) / 10;
        if ( unit->move.pos.vy > 0 ) {
            unit->move.pos.vy = 0;
        }
        if ( obj->anim.frame == meteorDiveFrames[1] ) {
            unit->step++;
            Btl_FxMeteorDiveHit( ctx, unit, target );
            obj->anim.flags |= 0x1;
        }
        break;
    case 4:
        Btl_StepMove( &unit->move );
        meteorDiveFrame++;
        if ( unit->move.pos.vy > 0 ) {
            unit->move.pos.vy = 0;
        }
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Btl_UseFastDraw( ctx );
            Btl_ShowMastered( ctx, unit );
            obj->anim.flags &= ~0x1;
        }
        break;
    case 5:
        if ( obj->anim.flags & 0x1 ) {
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 6:
        if ( btlEffectsLeft <= 0 ) {
            ret = 2;
            btlEffectsLeft = 0;
        }
        break;
    }
    return ret;
}

/*
================
Btl_FastDrawHealBlade

fastDrawCmds driver of "Heal Blade" (invented name, R7): waits for Btl_IsCameraMoving, then for
the record's bit 0x1 of anim.flags to run Btl_FxHealBlade on the target, then for the frame
counter to end it
================
*/
s32 Btl_FastDrawHealBlade( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                           btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 8, 4 );
        }
        break;
    case 1:
        if ( obj->anim.flags & 0x1 ) {
            unit->step++;
            Btl_FxHealBlade( ctx, unit, target );
            Snd_Play( SND_XA | SND_HOLD );
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_UseFastDraw( ctx );
            Btl_ShowMastered( ctx, unit );
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_FastDrawSonicBuster

fastDrawCmds driver of "Sonic Buster", "Guilty Blade", "Shadow Bind", "Cosmic Nova" and "Void"
(invented name, R7): animation 10 (11 with flag 0x8) to frame sonicBusterFrames[0], a fade, act on
the target (flag 0x2: on its group), then after the frame counter the command's end (flag 0x4: for
no one, the target saved in mainTargetGroup/mainTargetSlot; flag 0x200: act3 on the group); returns
2 once the record's bit 0x1 of anim.flags is set
================
*/
s32 Btl_FastDrawSonicBuster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                             btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    btlGroup_t          *grp;
    s32                 ret;
    s32                 i;
    s32                 group;

    group = unit->cmd->targetGroup;
    target = &ctx->groups.group[group].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            if ( !( flags & 0x8 ) ) {
                Btl_PlayAnim( ctx, unit->objId, 10, 4 );
            } else {
                Btl_PlayAnim( ctx, unit->objId, 11, 4 );
            }
            Btl_CamCloseIn( ctx, unit, 0x40 );
        }
        break;
    case 1:
        if ( obj->anim.frame == sonicBusterFrames[0] ) {
            unit->step++;
        }
        break;
    case 2:
        unit->step++;
        if ( ( unit->cmd->action & 0xF ) != 1 ) {
            Btl_SetFieldColor( ctx, -0x40, -0x40, -0x40, 0, 1 );
        }
        break;
    case 3:
        unit->step++;
        if ( flags & 0x2 ) {
            group = unit->cmd->targetGroup;
            grp = &ctx->groups.group[group];
            for ( i = 0; i < grp->count; i++ ) {
                act( ctx, unit, &grp->unit[grp->ids[i]], 0 );
            }
        } else {
            act( ctx, unit, target, 0 );
        }
        Snd_Play( SND_XA | SND_HOLD );
        break;
    case 4:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x4 ) {
                mainTargetGroup = unit->cmd->targetGroup;
                mainTargetSlot = unit->cmd->targetSlot;
                unit->cmd->targetGroup = -1;
                unit->cmd->targetSlot = -1;
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                Btl_UseFastDraw( ctx );
            } else if ( flags & 0x200 ) {
                if ( flags & 0x40 ) {
                    Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
                Btl_UseFastDraw( ctx );
                if ( act3 != NULL ) {
                    group = unit->cmd->targetGroup;
                    grp = &ctx->groups.group[group];
                    for ( i = 0; i < grp->count; i++ ) {
                        act3( ctx, unit, &grp->unit[grp->ids[i]], 0 );
                    }
                }
            } else {
                if ( flags & 0x40 ) {
                    Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
                Btl_UseFastDraw( ctx );
            }
        }
        break;
    case 5:
        if ( unit->cmd->arg != 0 ) {
            if ( btlMsgBox.state != 0 ) {
                break;
            }
            Btl_ShowMastered( ctx, unit );
        }
        unit->step++;
        // fall through
    case 6:
        if ( btlEffectsLeft <= 0 ) {
            obj->anim.flags &= ~0x1;
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 7:
        if ( obj->anim.flags & 0x1 ) {
            ret = 2;
            btlEffectsLeft = 0;
        }
        break;
    }
    return ret;
}

/*
================
Btl_FastDrawTrickster

fastDrawCmds driver of "Trickster", "Divide Shot", "Blast Charge", "Slash Rave", "Soul Breaker",
"Magnum Fang", "Phazer Zapp" and "Trump Card" (invented name, R7): an attack in steps by the
record's frames (tricksterFrames[0], or [2] then [1] from step 5 on with flag 0x10). Starts
animation 1 (moving to the target with flag 0x80) and act2; marks the record at the first frame and
waits for the frame counter; then moves the unit over the frames up to the third; at the step's
frame (with flag 0x10 only while Btl_RollSlashRaveHit lets it, else on to step 5) runs act on the
target (flag 0x2: on every unit of its group, listing their slots in tricksterSlots); repeats act
while Btl_RollSlashRaveHit( ctx, 1 ) allows; runs act3, waits, ends with Btl_HitTargetsStill
(flag 0x40) or Btl_HitTargets (flag 0x4 first clears the command's target into
mainTargetGroup/mainTargetSlot), and returns 2 once the record's animation is done
================
*/
s32 Btl_FastDrawTrickster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                           btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    btlGroup_t          *grp;
    s32                 *frames;
    s32                 group;
    s32                 slot;
    s32                 i;
    s32                 ret;

    ret = 0;
    if ( flags & 0x10 ) {
        if ( unit->step < 5 ) {
            frames = tricksterFrames[1];
        } else {
            frames = tricksterFrames[2];
        }
    } else {
        frames = tricksterFrames[0];
    }
    group = unit->cmd->targetGroup;
    slot = unit->cmd->targetSlot;
    target = &ctx->groups.group[group].unit[slot];
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            if ( flags & 0x80 ) {
                Btl_ShotAboveUnitNext( ctx, unit );
                Btl_ShotSpiralNext( ctx, unit );
                Btl_ShotCircleNext( ctx, unit );
                Btl_ShotUnitAndTargetNext( ctx, unit, target );
            } else {
                Btl_CamCloseIn( ctx, unit, 0x40 );
            }
            unit->step++;
            for ( i = 0; i < 8; i++ ) {
                tricksterSlots[i] = -1;
            }
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
            if ( flags & 0x20 ) {
                Btl_SetTrumpCardLevel( ctx, 0 );
            }
            if ( act2 == NULL ) {
                unit->step++;
            } else {
                act2( ctx, unit, target, 0 );
                Snd_Play( SND_XA | SND_HOLD );
            }
            D_800D2CC4 = 0;
        }
        break;
    case 1:
        if ( obj->anim.frame == frames[0] ) {
            obj->anim.flags |= 0x1;
        }
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
        }
        break;
    case 2:
        if ( obj->anim.frame == frames[0] ) {
            unit->step++;
            obj->anim.flags &= ~0x1;
            unit->move.left = unit->move.frames = ( frames[2] - frames[0] ) * 3 / 2;
            if ( flags & 0x100 ) {
                unit->move.to.vz -= Btl_GetUnitRadius( unit );
            }
        }
        if ( ( flags & 0x80 ) && Btl_ShotTurnDue( ctx, unit->move.left, unit->move.frames ) ) {
            Btl_ShotBesideUnitNext( ctx, unit, target );
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        if ( obj->anim.frame == frames[unit->step - 2] ) {
            if ( flags & 0x10 ) {
                Snd_Play( 0x1F );
                if ( Btl_RollSlashRaveHit( ctx, 0 ) ) {
                    Btl_PlayAnim( ctx, unit->objId, 12, 4 );
                    unit->step++;
                } else {
                    obj->anim.flags |= 0x1;
                    unit->step = 5;
                    break;
                }
            } else {
                obj->anim.flags |= 0x1;
                unit->step = 5;
            }
            if ( flags & 0x2 ) {
                grp = &ctx->groups.group[group];
                for ( i = 0; i < grp->count; i++ ) {
                    target = &grp->unit[grp->ids[i]];
                    tricksterSlots[i] = grp->ids[i];
                    act( ctx, unit, target, 0 );
                }
            } else {
                tricksterSlots[0] = slot;
                act( ctx, unit, target, 0 );
            }
            if ( act2 == NULL ) {
                Snd_Play( SND_XA | SND_HOLD );
            }
            if ( flags & 0x80 ) {
                Btl_ShotUnitAndTargetNext( ctx, unit, target );
            }
        }
        if ( ( flags & 0x80 ) && Btl_ShotTurnDue( ctx, unit->move.left, unit->move.frames ) ) {
            Btl_ShotBesideUnitNext( ctx, unit, target );
        }
        break;
    case 4:
        if ( obj->anim.frame == frames[0] || obj->anim.frame == frames[1] ) {
            Snd_Play( 0x1F );
        }
        if ( obj->anim.flags & 0x1 ) {
            if ( Btl_RollSlashRaveHit( ctx, 1 ) ) {
                Btl_PlayAnim( ctx, unit->objId, 12, 4 );
                act( ctx, unit, target, 0 );
            } else {
                unit->step++;
            }
        }
        break;
    case 5:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( act3 != NULL ) {
                act3( ctx, unit, target, 0 );
                if ( flags & 0x80 ) {
                    Btl_ShotBesideUnitNext( ctx, unit, target );
                    Btl_ShotAboveUnitNext( ctx, unit );
                    Btl_ShotSpiralNext( ctx, unit );
                    Btl_ShotCircleNext( ctx, unit );
                }
            }
        }
    case 6:
        Btl_StepMove( &unit->move );
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x4 ) {
                mainTargetGroup = unit->cmd->targetGroup;
                mainTargetSlot = unit->cmd->targetSlot;
                unit->cmd->targetGroup = -1;
                unit->cmd->targetSlot = -1;
                if ( flags & 0x40 ) {
                    Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
            } else if ( flags & 0x40 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_UseFastDraw( ctx );
        }
        break;
    case 7:
        if ( unit->cmd->arg != 0 ) {
            if ( btlMsgBox.state != 0 ) {
                break;
            }
            Btl_ShowMastered( ctx, unit );
        }
        unit->step++;
    case 8:
        if ( btlEffectsLeft <= 0 ) {
            obj->anim.flags &= ~0x1;
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 9:
        if ( obj->anim.flags & 0x1 ) {
            ret = 2;
            btlEffectsLeft = 0;
        }
        break;
    }
    return ret;
}

/*
================
Btl_RunFastDrawCmd

Runs Jack's Fast Draw command: the fastDrawCmds entry of the command's Fast Draw, with its flags
and callbacks (invented name, R7)
================
*/
s32 Btl_RunFastDrawCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return fastDrawCmds[unit->cmd->action].run( ctx, unit, obj,
                                                   fastDrawCmds[unit->cmd->action].flags,
                                                   fastDrawCmds[unit->cmd->action].act,
                                                   fastDrawCmds[unit->cmd->action].act2,
                                                   fastDrawCmds[unit->cmd->action].act3 );
}

/* ===== The spell command drivers ===== */

/*
================
Btl_ClearReflects

Empties btlReflects (invented name, R7)
================
*/
void Btl_ClearReflects( void )
{
    s32 i;

    for ( i = 0; i < 20; i++ ) {
        btlReflects[i].caster = btlReflects[i].target = NULL;
    }
}

/*
================
Btl_RunAttackSpell

spellCmds driver of the attack spells ("Break", "Freeze", "Blast", "Flame", "Spark", "Vortex",
"Saint", "Rainbow", "Darkness", "Lucky Shot" and their stronger forms; invented name, R7): as
Btl_RunDrainSpell, with Btl_TryAbsorbMagic on each live target, and actAll after the first frame
wait on the targets that did not reflect it, unless they absorb it (UST_SUCTION,
ABIL_ABSORB_MAGIC)
================
*/
s32 Btl_RunAttackSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                        btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                        btlSlotFn_t slotFn )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;
    s32                 n;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->cmd->targetSlot < 0 ) {
            first = unit->cmd->targetGroup;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[group].unit[slot];
                    if ( !( unit->flags & 0x40 )
                         && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                        Btl_StartReflectEffect( ctx, unit, target );
                        btlReflects[n].caster = unit;
                        btlReflects[n].target = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        Btl_TryAbsorbMagic( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( !( unit->flags & 0x40 )
                 && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[0].caster = unit;
                btlReflects[0].target = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
            Btl_TryAbsorbMagic( ctx, target );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target == NULL && target->hp != 0
                             && !Btl_TestBit( target->stateBits, UST_SUCTION )
                             && !Btl_TestBit( target->abilities, ABIL_ABSORB_MAGIC )
                             && actAll != NULL ) {
                            actAll( ctx, unit, target );
                        }
                    }
                }
            } else {
                target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                if ( btlReflects[0].target == NULL && !Btl_TestBit( target->stateBits, UST_SUCTION )
                     && !Btl_TestBit( target->abilities, ABIL_ABSORB_MAGIC ) && actAll != NULL ) {
                    actAll( ctx, unit, target );
                }
            }
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        // R36: target is not used in this step: the loop head as in steps 0 and 1
                        // (only with it does the loop keep &ctx->groups.ids[i] unreduced, as
                        // retail)
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target != NULL ) {
                            Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                        } else if ( slotFn != NULL ) {
                            slotFn( ctx, group, slot );
                        }
                    }
                }
            } else if ( btlReflects[0].target != NULL ) {
                Btl_TryReflect( ctx, btlReflects[0].caster, btlReflects[0].target );
            } else if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_CastSpell( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_StartAwaken

Starts the wake-up of the party under BST_AWAKEN after a hit that put a member to sleep (invented
name, R7): sound 16, the camera wide on the centre and Btl_StartAwakenEffect
================
*/
void Btl_StartAwaken( btlCtx_t *ctx )
{
    battleMenuRing.sound = 16;
    Btl_CueSkillSound();
    Snd_Play( SND_XA | SND_HOLD );
    Btl_CamWideCentre( ctx );
    Btl_StartAwakenEffect( ctx, NULL, NULL );
}

/*
================
Btl_WakeParty

Wakes up every member of the party (Btl_WakeUp), once Btl_StartAwaken's effect is done (invented
name, R7)
================
*/
void Btl_WakeParty( btlCtx_t *ctx )
{
    s32 i;

    for ( i = 0; i < ctx->groups.group[GROUP_PARTY].count; i++ ) {
        Btl_WakeUp( ctx,
                    &ctx->groups.group[GROUP_PARTY].unit[ctx->groups.group[GROUP_PARTY].ids[i]] );
    }
}

/*
================
Btl_RunStateSpell

spellCmds driver of the spells that set a state (flags: the UST_* bit, 0: every target; "Arm. Down",
"Slow Down", "Sleep", "Dispell", "Flash", "Confusion", "Silence", "Banish" and the monsters'
ailments; invented name, R7): step 0 runs start, then on the command's target (no slot: on every
unit of the groups) notes UST_BANISH in wasBanished, lists in btlReflects each target under
UST_REFLECT (Btl_StartReflectEffect, once per unit) and runs act and Btl_TryAbsorbMagic on the live
ones; step 1, after the frame counter, runs actAll on each unreflected live target that has the
state flags (for UST_BANISH only without it before; UST_SLEEP counts the party's in sleepCount) and
act2 on the others; step 2 ends early through Btl_StartAwaken when sleepCount counted any and the
battle has BST_AWAKEN; step 3 bounces the reflected ones (Btl_TryReflect); returns 1 when done
================
*/
s32 Btl_RunStateSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                       btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                       btlActFn_t act2, s32 flags )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;
    s32                 n;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->cmd->targetSlot < 0 ) {
            first = unit->cmd->targetGroup;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            } else {
                end = first + 1;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[group].unit[slot];
                    wasBanished[n] = Btl_TestBit( target->stateBits, UST_BANISH );
                    if ( !( unit->flags & 0x40 )
                         && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                        Btl_StartReflectEffect( ctx, unit, target );
                        btlReflects[n].caster = unit;
                        btlReflects[n].target = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        Btl_TryAbsorbMagic( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            wasBanished[0] = Btl_TestBit( target->stateBits, UST_BANISH );
            if ( !( unit->flags & 0x40 )
                 && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[0].caster = unit;
                btlReflects[0].target = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
            Btl_TryAbsorbMagic( ctx, target );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            sleepCount = 0;
            Btl_CastSpell( ctx );
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                } else {
                    end = first + 1;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target == NULL && target->hp != 0 ) {
                            if ( Btl_TestBit( target->stateBits, flags ) || flags == 0 ) {
                                if ( flags == UST_BANISH ) {
                                    if ( wasBanished[n] == 0 && actAll != NULL ) {
                                        actAll( ctx, unit, target );
                                    }
                                } else {
                                    if ( actAll != NULL ) {
                                        actAll( ctx, unit, target );
                                    }
                                    if ( group == GROUP_PARTY && flags == UST_SLEEP ) {
                                        sleepCount++;
                                    }
                                }
                            } else if ( act2 != NULL ) {
                                act2( ctx, unit, target );
                            }
                        }
                    }
                }
            } else {
                target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                if ( btlReflects[0].target == NULL ) {
                    if ( Btl_TestBit( target->stateBits, flags ) || flags == 0 ) {
                        if ( flags == UST_BANISH ) {
                            if ( wasBanished[0] == 0 && actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                        } else {
                            if ( actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                            // BUG: group is not set on this path (only the loop above sets it)
                            if ( group == GROUP_PARTY && flags == UST_SLEEP ) {
                                sleepCount++;
                            }
                        }
                    } else if ( act2 != NULL ) {
                        act2( ctx, unit, target );
                    }
                }
            }
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( sleepCount != 0 && Btl_TestBit( ctx->states.bits, BST_AWAKEN ) ) {
                unit->step++;
                Btl_StartAwaken( ctx );
            }
        }
        break;
    case 3:
        if ( btlMsgBox.state == 0 ) {
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                } else {
                    end = first + 1;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        // R36: target is not used in this step: the loop head as in steps 0 and 1
                        // (only with it is the loop big enough that GCC leaves its addresses in it,
                        // as retail)
                        slot = ctx->groups.group[group].ids[j];
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target != NULL ) {
                            Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                        }
                    }
                }
            } else if ( btlReflects[0].target != NULL ) {
                Btl_TryReflect( ctx, btlReflects[0].caster, btlReflects[0].target );
            }
            ret = 1;
        }
        break;
    case 4:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_WakeParty( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_RunDrainSpell

spellCmds driver of "Life Drain" and "MP Drain" (invented name, R7): runs start and act on the
command's target (no slot: on every live unit of the groups), listing in btlReflects each target
under UST_REFLECT (Btl_StartReflectEffect, once per unit); then, after the frame counter, bounces
the listed ones (Btl_TryReflect) and runs slotFn on the others
================
*/
s32 Btl_RunDrainSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                       btlUnitFn_t start, btlActFn_t act, btlSlotFn_t slotFn )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;
    s32                 n;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->cmd->targetSlot < 0 ) {
            first = unit->cmd->targetGroup;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    // BUG: indexes the command's group, not group (Btl_RunAttackSpell and
                    // Btl_RunStateSpell use group); the two differ when the command names no group
                    // (targetGroup < 0)
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                    if ( !( unit->flags & 0x40 )
                         && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                        Btl_StartReflectEffect( ctx, unit, target );
                        btlReflects[n].caster = unit;
                        btlReflects[n].target = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 && act != NULL ) {
                        act( ctx, unit, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( !( unit->flags & 0x40 )
                 && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[0].caster = unit;
                btlReflects[0].target = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        // R36: target is not used in this step: the loop head as in step 0 (only with
                        // it is the loop big enough that GCC leaves its addresses in it, as retail)
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target != NULL ) {
                            Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                        } else if ( slotFn != NULL ) {
                            slotFn( ctx, group, slot );
                        }
                    }
                }
            } else if ( btlReflects[0].target != NULL ) {
                Btl_TryReflect( ctx, btlReflects[0].caster, btlReflects[0].target );
            } else if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_CastSpell( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_RunSupportSpell

spellCmds driver of the support spells ("Shield", "Heal", "Revive", "Quick", ...; invented name,
R7): runs start, then act on the command's target (with all and no slot: on every live unit of
the groups, or every unit for "Regenerate", 0x47), then waits for the frame counter
(Btl_CastSpell) and for btlMsgBox
================
*/
s32 Btl_RunSupportSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                         btlUnitFn_t start, btlActFn_t act, s32 all )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( start != NULL ) {
            start( ctx, unit );
        }
        if ( unit->cmd->targetSlot < 0 && all ) {
            first = unit->cmd->targetGroup;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                    if ( ( target->hp != 0 || unit->cmd->action == 0x47 ) && act != NULL ) {
                        act( ctx, unit, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_CastSpell( ctx );
        }
        break;
    case 2:
        if ( btlMsgBox.state == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/* ===== The spell commands (spellCmds, by spell id) ===== */

/*
================
Btl_SpellCmdShield

spellCmds handler of "Shield", "Hi-Shield": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdShield( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxShield, 1 );
}

/*
================
Btl_SpellCmdProtect

spellCmds handler of "Protect": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdProtect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxProtect, 1 );
}

/*
================
Btl_SpellCmdSuction

spellCmds handler of "Suction": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSuction( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxSuction, 1 );
}

/*
================
Btl_SpellCmdHide

spellCmds handler of "Hide": runs Btl_RunSupportSpell; when it is done and the target is
standing and the magic not blocked (Btl_IsMagicBlocked), the target's model takes flag 0x2
(invented name, R7)
================
*/
s32 Btl_SpellCmdHide( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->party->unit[unit->cmd->targetSlot];
    ret = Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHide, 1 );
    if ( ret && target->hp && !Btl_IsMagicBlocked( ctx, unit ) ) {
        btlObjs[target->objId].flags |= 0x2;
    }
    return ret;
}

/*
================
Btl_SpellCmdRevive

spellCmds handler of "Revive": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxRevive, 1 );
}

/*
================
Btl_SpellCmdHeal

spellCmds handler of "Heal", "Remedy": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdHeal( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHeal, 1 );
}

/*
================
Btl_SpellCmdAwaken

spellCmds handler of "Awaken": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAwaken( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_CamWideCentre, Btl_StartAwakenEffect, 0 );
}

/*
================
Btl_SpellCmdField

spellCmds handler of "Field": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdField( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_CamHighCentre, Btl_FxField, 0 );
}

/*
================
Btl_SpellCmdBlow

spellCmds handler of "Dark Blow", "Light Blow": runs the battle overlay's Btl_RunBlowSpell (invented
name, R7)
================
*/
s32 Btl_SpellCmdBlow( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunBlowSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdRage

spellCmds handler of "Rage", "Anger": runs Btl_RunSupportSpell (invented name, R7) with cdef07's
Btl_FxRage (func_8017D368 here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdRage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, func_8017D368, 1 );
}

/*
================
Btl_SpellCmdReflect

spellCmds handler of "Reflect", "Hi-Reflect": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdReflect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxReflect, 1 );
}

/*
================
Btl_SpellCmdAirScreen

spellCmds handler of "Air Screen", "Hi-Screen": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAirScreen( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxAirScreen, 1 );
}

/*
================
Btl_SpellCmdQuick

spellCmds handler of "Quick": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdQuick( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxQuick, 1 );
}

/*
================
Btl_SpellCmdBreak

spellCmds handler of "Break", "Hi-Break", "Gaia Crash", "Mega Break": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdBreak( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxBreak, Btl_FxBreakHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdArmDown

spellCmds handler of "Arm. Down": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdArmDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxArmDown, NULL, NULL, 0 );
}

/*
================
Btl_SpellCmdSlowDown

spellCmds handler of "Slow Down": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSlowDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSlowDown, NULL, NULL, 0 );
}

/*
================
Btl_SpellCmdSleep

spellCmds handler of "Sleep": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSleep( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSleepStart, Btl_FxSleep,
                              Btl_FxSleepHit, UST_SLEEP );
}

/*
================
Btl_SpellCmdAnalyze

spellCmds handler of "Analyze": runs the battle overlay's Btl_RunAnalyzeSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAnalyze( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAnalyzeSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdFreeze

spellCmds handler of "Freeze", "Hi-Freeze", "Ice Needle", "Blizard": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxFreeze, Btl_FxFreezeHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdDispell

spellCmds handler of "Dispell", "Eraser", "Hi-Dispell": runs Btl_RunStateSpell (invented name, R7)
with cdef08's Btl_FxDispell (func_8017CF28 here: that address is another function in other
overlays)
================
*/
s32 Btl_SpellCmdDispell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_SupportSpellShot, func_8017CF28, Btl_FxDispellHit,
                              NULL, 0 );
}

/*
================
Btl_SpellCmdPrison

spellCmds handler of "Prison", "Hi-Prison": runs the battle overlay's Btl_RunPrisonSpell (invented
name, R7)
================
*/
s32 Btl_SpellCmdPrison( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunPrisonSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdFlash

spellCmds handler of "Flash": runs Btl_RunStateSpell (invented name, R7) with cdef09's Btl_FxFlash
(func_8017C07C here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdFlash( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        Btl_FxFlashStart( ctx, unit, unit );
    }
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, NULL, func_8017C07C, NULL,
                              UST_FLASH );
}

/*
================
Btl_SpellCmdBlast

spellCmds handler of "Blast", "Hi-Blast": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdBlast( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxBlast, NULL,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdFlame

spellCmds handler of "Flame", "Hi-Flame", "Inferno", "Mega Flame": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdFlame( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxFlame, Btl_FxFlameHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdConfusion

spellCmds handler of "Confusion", "Chaos": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdConfusion( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxConfusion,
                              Btl_FxConfusionHit, NULL, UST_CONFUSION );
}

/*
================
Btl_SpellCmdValkyrie

spellCmds handler of "Valkyrie": runs the battle overlay's Btl_RunValkyrieSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdValkyrie( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunValkyrieSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdSpark

spellCmds handler of "Spark", "Hi-Spark", "Plasma": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSpark( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSpark, NULL,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdSilence

spellCmds handler of "Silence", "Mute": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSilence( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSilence, Btl_FxSilenceHit,
                              NULL, UST_SILENCE );
}

/*
================
Btl_SpellCmdVortex

spellCmds handler of "Vortex", "Hi-Vortex", "Keen Silf", "Twister": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdVortex( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxVortex, Btl_FxVortexHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdLifeGuard

spellCmds handler of "Life Guard": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLifeGuard( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxLifeGuard, 1 );
}

/*
================
Btl_SpellCmdHyper

spellCmds handler of "Hyper", "Hyper Plus": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdHyper( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHyper, 1 );
}

/*
================
Btl_SpellCmdHiRevive

spellCmds handler of "Hi-Revive", "Regenerate": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdHiRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHiRevive, 1 );
}

/*
================
Btl_SpellCmdHiHeal

spellCmds handler of "Hi-Heal", "Hi-Remedy": runs Btl_RunSupportSpell (invented name, R7) with
cdef10's Btl_FxHiHeal (func_8017CBF4 here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdHiHeal( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, func_8017CBF4, 1 );
}

/*
================
Btl_SpellCmdRestore

spellCmds handler of "Restore", "Hi-Restore": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdRestore( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxRestore, 1 );
}

/*
================
Btl_SpellCmdCounterUp

spellCmds handler of "Counter Up", "Hi-Cntr Up": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdCounterUp( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxCounterUp, 1 );
}

/*
================
Btl_SpellCmdAntiMagic

spellCmds handler of "Anti Magic": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAntiMagic( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_CamHighCentre, Btl_FxAntiMagic, 0 );
}

/*
================
Btl_SpellCmdBomb

spellCmds handler of "Bomb": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdBomb( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxBomb, 1 );
}

/*
================
func_8008DD28

spellCmds handler of spell 0x50 (no name in spellNames): runs Btl_RunAttackSpell
================
*/
s32 func_8008DD28( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, func_800A32A4, NULL,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdSoulGuard

spellCmds handler of "Soul Guard", "Soul Shield": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSoulGuard( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxSoulGuard, 1 );
}

/*
================
Btl_SpellCmdLockState

spellCmds handler of "Lock State": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLockState( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxLockState, 1 );
}

/*
================
Btl_SpellCmdDummyDoll

spellCmds handler of "Dummy Doll": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdDummyDoll( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_StartDummyDollEffect, 1 );
}

/*
================
Btl_SpellCmdSaint

spellCmds handler of "Saint", "Glow Blast", "Hi Saint": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSaint( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSaint, Btl_FxSaintHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdLifeDrain

spellCmds handler of "Life Drain": runs Btl_RunDrainSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLifeDrain( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunDrainSpell( ctx, unit, obj, Btl_CamWideCentre, Btl_FxLifeDrain,
                              Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdBanish

spellCmds handler of "Banish", "Hi Vanish": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdBanish( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxBanish, Btl_FxBanishHit,
                              NULL, UST_BANISH );
}

/*
================
Btl_SpellCmdRainbow

spellCmds handler of "Rainbow", "Hi Rainbow": runs Btl_RunAttackSpell (invented name, R7) with
cdef12's Btl_FxRainbow (func_8017C000 here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdRainbow( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, func_8017C000, Btl_FxRainbowHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdDarkness

spellCmds handler of "Darkness", "Dark Ray", "Hi Dark": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdDarkness( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxDarkness,
                               Btl_FxDarknessHit, Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdMpDrain

spellCmds handler of "MP Drain": runs Btl_RunDrainSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdMpDrain( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunDrainSpell( ctx, unit, obj, Btl_CamWideCentre, Btl_FxMpDrain, NULL );
}

/*
================
Btl_SpellCmdLuckyShot

spellCmds handler of "Lucky Shot", "Best Shot": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLuckyShot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxLuckyShot,
                               Btl_FxLuckyShotHit, Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdGrandBomb

spellCmds handler of "Grand Bomb": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdGrandBomb( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdGrandSol

spellCmds handler of "Grand Sol": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdGrandSol( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdBladeGale

spellCmds handler of "Blade Gale": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdBladeGale( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdGenocide

spellCmds handler of "Genocide": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdGenocide( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdBoltBreak

spellCmds handler of "Bolt Break": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdBoltBreak( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdTheEnd

spellCmds handler of "The End": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdTheEnd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdColdTask

spellCmds handler of "Cold Task": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdColdTask( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdSuperHero

spellCmds handler of "Super Hero": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdSuperHero( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdAilment

spellCmds handler of the monsters' ailment spells "Poison", "Nullify", "Sleep", "Confusion",
"Amnesia", "Disease", "Silence", "Bad Omen", "Heavy", "Senseless": runs Btl_RunStateSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdAilment( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSlowDown, NULL, NULL, 0 );
}

/*
================
Btl_RunSpellCmd

Runs the spell command: the spellCmds handler of the command's spell id, with a sound on its
first step; 1 (done) when there is none (invented name, R7)
================
*/
s32 Btl_RunSpellCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( spellCmds[unit->cmd->action] != NULL ) {
        if ( unit->step == 0 ) {
            Snd_Play( SND_XA | SND_HOLD );
        }
        return spellCmds[unit->cmd->action]( ctx, unit, obj );
    }
    return 1;
}

/* ===== An animation frame test ===== */

/*
================
Btl_IsAnimAt

Whether obj's animation is at frame frame or done (invented name, R7)
================
*/
s32 Btl_IsAnimAt( btlObj_t *obj, s32 frame )
{
    return obj->anim.frame == frame || ( obj->anim.flags & 0x1 );
}
