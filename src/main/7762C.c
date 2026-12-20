// 7762C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <rand.h>

CVECTOR D_800D2880 = { 64, 64, 64, 0 };
s32 D_800D2884 = 0;
s32 D_800D2888 = 0;
s32 D_800D288C[2] = { 20, 8 };
s32 D_800D2894[2] = { 13, 8 };

s16 D_800D2AD0;                     /* .sbss: the frame of func_8008AA74's jump */
s16 D_800D2AD4;                     /* .sbss: its length */

s16 D_800D3050;                     /* .sbss commons this unit reaches through $gp */
s16 D_800D303C;
s32 D_800D2CC4;
u8  D_800D2AD8;
u8  D_800D2ADC[8];

/*
================
func_800877E8

Starts an effect of kind with the n entries src in a free one of ctx's 32 effect records, each
with a free model or obj (func_8006DBF8, from 0x47 down); returns its index, or -1. Each entry
is copied from src and then marked in use (bit 0 of unk_0)
================
*/
s32 func_800877E8( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *src )
{
    btlEffect_t             *rec;
    btlEffectEntry_t *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
            rec->entries[i].unk_1 = src->unk_1;
            rec->entries[i].unk_3 = src->unk_3;
            if ( i != 0 ) {
                if ( ( rec->entries[i].unk_2 =
                           func_8006DBF8( ctx, rec->entries[i - 1].unk_2 - 1, rec, i ) ) == 0xFF ) {
                    return -1;
                }
            } else {
                if ( ( rec->entries[0].unk_2 = func_8006DBF8( ctx, 0x47, rec, 0 ) ) == 0xFF ) {
                    return -1;
                }
            }
            rec->entries[i].move = src->move;
            rec->entries[i].move.pos = rec->entries[i].move.from;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( func_800A1778( entry, &model, &obj ) ) {
                model->unk_0 = 1;
                model->unk_1 &= ~0x1;
                model->unk_1 &= ~0x4;
                Gfx_ResetView( &model->unk_4 );
            } else {
                func_800718F0( obj, 1, -1, 0, 0, 1 );
            }
        }
        rec->step = 1;
        return idx;
    }
    return -1;
}

/*
================
func_80087A74

Effect handler body: shows the model or obj of each entry in use (placed at the unit first
when flag is set), then moves them with their entries until the timer runs out; with flag,
an obj also ends once the unit's record clears bit 0x1 of unk_A54
================
*/
void func_80087A74( btlCtx_t *ctx, btlEffect_t *rec, s32 flag )
{
    btlUnit_t               *unit;
    btlEffectEntry_t *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
                    func_8007197C( &entry->move.pos, unit, entry->move.frames );
                } else {
                    func_800719E8( &entry->move.pos, unit, entry->move.frames );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                Btl_PlaceView( &entry->move, &model->unk_4 );
            } else {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                Btl_PlaceView( &entry->move, &obj->unk_4 );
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
                    func_8007197C( &entry->move.pos, unit, entry->move.frames );
                } else {
                    func_800719E8( &entry->move.pos, unit, entry->move.frames );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                Btl_PlaceView( &entry->move, &model->unk_4 );
                if ( model->unk_0 ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags = 0;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            } else {
                Btl_PlaceView( &entry->move, &obj->unk_4 );
                if ( obj->unk_0 ) {
                    if ( rec->timer <= 0 || !obj->unk_50.unk_16
                         || ( flag && !( D_800D2C3C[unit->objId].unk_A54 & 0x1 ) ) ) {
                        entry->flags = 0;
                        obj->unk_0 = 0;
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
func_80087DA8

Effect handler (this unit's D_800C9614): func_80087A74 with flag 0
================
*/
void func_80087DA8( btlCtx_t *ctx, btlEffect_t *rec )
{
    func_80087A74( ctx, rec, 0 );
}

/*
================
func_80087DC8

Effect handler (this unit's D_800C9614): func_80087A74 with flag 1
================
*/
void func_80087DC8( btlCtx_t *ctx, btlEffect_t *rec )
{
    func_80087A74( ctx, rec, 1 );
}

/*
================
func_80087DE8

Effect handler (this unit's D_800C9614): shows the model of entry 0, then turns it by unk_3 a frame
until the timer runs out
================
*/
void func_80087DE8( btlCtx_t *ctx, btlEffect_t *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;

    if ( rec->step == 1 ) {
        rec->step++;
        func_800A1778( &rec->entries[0], &model, &obj );
        func_80078A7C( rec->entries[0].unk_2, rec->entries[0].unk_1 );
        model->unk_1 |= 0x1;
        Btl_PlaceView( &rec->entries[0].move, &model->unk_4 );
    } else {
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        func_800A1778( &rec->entries[0], &model, &obj );
        model->unk_4.rot.vy += rec->entries[0].unk_3;
        if ( rec->timer <= 0 ) {
            model->unk_0 = 0;
            rec->step = 0;
        }
    }
}

/*
================
func_80087ED0

Effect handler (this unit's D_800C9614): shows the obj of entry 0, and every 16 frames starts an
effect of kind 2 at its position, until the timer runs out
================
*/
void func_80087ED0( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     idx;
    btlEffect_t             *spawn;

    if ( rec->step == 1 ) {
        rec->step++;
        func_800A1778( &rec->entries[0], &model, &obj );
        func_800A17F0( &rec->entries[0], obj, rec->entries[0].unk_1, 0 );
        Btl_PlaceView( &rec->entries[0].move, &obj->unk_4 );
    } else {
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        func_800A1778( &rec->entries[0], &model, &obj );
        if ( ( rec->entries[0].unk_3++ & 0xF ) == 0 ) {
            entry.flags = 0;
            entry.unk_1 = rec->entries[0].unk_1;
            entry.move.from = rec->entries[0].move.pos;
            idx = func_800877E8( ctx, 2, 1, &entry );
            if ( idx >= 0 ) {
                spawn = &ctx->effects[idx];
                spawn->unit = rec->unit;
                if ( entry.unk_1 == 15 ) {
                    spawn->timer = 30;
                } else {
                    spawn->timer = 0x7D00;
                }
            }
        }
        if ( rec->timer <= 0 ) {
            obj->unk_0 = 0;
            rec->step = 0;
        }
    }
}

/*
================
func_80088044

Counts n toward 0; on reaching it, restarts at a random 8..23 of the other sign
================
*/
s32 func_80088044( s32 n )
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
func_800880A4

Effect handler (this unit's D_800C9614): shows the obj of entry 0 and lets it rise, swaying on x and
z (func_80088044), until the unit's record clears bit 0x1 of unk_A54, the timer runs out or,
without a timer, the obj is done
================
*/
void func_800880A4( btlCtx_t *ctx, btlEffect_t *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;
    s32                 done;

    if ( rec->step == 1 ) {
        rec->step++;
        func_800A1778( &rec->entries[0], &model, &obj );
        func_800A17F0( &rec->entries[0], obj, rec->entries[0].unk_1, 1 );
        rec->entries[0].move.from.vx = 0;
        rec->entries[0].move.from.vz = 0;
        Btl_PlaceView( &rec->entries[0].move, &obj->unk_4 );
    } else {
        func_800A1778( &rec->entries[0], &model, &obj );
        rec->entries[0].move.pos.vy -= 0x300;
        rec->entries[0].move.pos.vx += rec->entries[0].move.from.vx * 64;
        rec->entries[0].move.from.vx = func_80088044( rec->entries[0].move.from.vx );
        rec->entries[0].move.pos.vz += rec->entries[0].move.from.vz * 64;
        rec->entries[0].move.from.vz = func_80088044( rec->entries[0].move.from.vz );
        Btl_PlaceView( &rec->entries[0].move, &obj->unk_4 );
        done = 0;
        if ( !( D_800D2C3C[rec->unit->objId].unk_A54 & 0x1 ) ) {
            done = 1;
        } else if ( rec->timer < 0x7D00 ) {
            done = --rec->timer == 0;
        } else if ( obj->unk_50.unk_16 == 0 ) {
            done = 1;
        }
        if ( done ) {
            obj->unk_0 = 0;
            rec->step = 0;
        }
    }
}

/*
================
func_8008824C

Effect handler (this unit's D_800C9614): circles the obj of each entry in use around the unit
(radius unk_4.unk_0, angle unk_4.unk_4 turning by unk_4.unk_8 a frame), until the timer runs out
or, without a timer, the obj is done
================
*/
void func_8008824C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlUnit_t               *unit;
    btlEffectEntry_t *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;

    unit = rec->unit;
    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            func_800A1778( entry, &model, &obj );
            func_800A17F0( entry, obj, entry->unk_1, 1 );
            func_8007197C( &pos, unit, -0x1400 );
            entry->move.pos.vx =
                pos.vx + ( rsin( entry->move.left ) * entry->move.frames / 4096 << 8 );
            entry->move.pos.vz =
                pos.vz + ( rcos( entry->move.left ) * entry->move.frames / 4096 << 8 );
            Btl_PlaceView( &entry->move, &obj->unk_4 );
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
            func_800A1778( entry, &model, &obj );
            func_8007197C( &pos, unit, -0x1400 );
            entry->move.left += entry->move.ease;
            entry->move.pos.vx =
                pos.vx + ( rsin( entry->move.left ) * entry->move.frames / 4096 << 8 );
            entry->move.pos.vz =
                pos.vz + ( rcos( entry->move.left ) * entry->move.frames / 4096 << 8 );
            Btl_PlaceView( &entry->move, &obj->unk_4 );
            if ( obj->unk_0 ) {
                if ( rec->timer <= 0 || !obj->unk_50.unk_16 ) {
                    entry->flags = 0;
                    obj->unk_0 = 0;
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
func_8008850C

Every n frames of src (its move's frames left, unk_4.unk_4), starts one effect of kind 0 at
src's end point with rec's unk_6 as its unk_1; -1 when it starts none (or rec's unk_6 is
negative). No caller in retail
================
*/
// guess: rec and src as an effect record and one of its entries (only rec's s16 at +6 and src's
// word at +8 and VECTOR at +0x30 are read, which fits these types; nothing calls it)
s32 func_8008850C( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *src,
                   s32 n )
{
    btlEffectEntry_t entry;
    s32                     idx;

    idx = -1;
    if ( rec->timer >= 0 && src->move.left % n == 0 ) {
        entry.flags = 1;
        entry.unk_1 = rec->timer;
        entry.move.from = src->move.pos;
        idx = func_800877E8( ctx, 0, 1, &entry );
    }
    return idx;
}

void func_800885C0(void) {
}

/*
================
func_800885C8

Runs the D_800C9614 handler of each effect record in the list D_8012D7C0 (up to 32, -1 ends)
================
*/
// R36: falls off the end, as retail ($v0 is live at the exit)
s32 func_800885C8( btlCtx_t *ctx )
{
    btlEffect_t         *rec;
    s32                 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_8012D7C0[i] == -1 ) {
            break;
        }
        rec = &D_800D2CDC[D_8012D7C0[i]];
        if ( rec->kind < 100 ) {
            D_800C9614[rec->kind]( ctx, rec );
        }
    }
}

/*
================
func_80088680

Starts an effect of kind 5 (func_8008824C) for the unit, for 60 frames
================
*/
// R36: falls off the end, as retail ($v0 is live at the exit)
s32 func_80088680( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entry;
    btlEffect_t             *rec;
    s32                     idx;

    entry.flags = 0xC;
    entry.unk_1 = 0x3E;
    entry.unk_3 = 0;
    entry.move.left = 1;
    entry.move.frames = -0x2800;
    func_8007197C( &entry.move.from, unit, -0x2800 );
    idx = func_800877E8( ctx, 5, 1, &entry );
    if ( idx >= 0 ) {
        rec = &ctx->effects[idx];
        rec->timer = 60;
        rec->unit = unit;
    }
}

/*
================
func_80088728

Sets the colour unk_6DE4 to r, g, b (added to it when relative), at once or over frames
================
*/
void func_80088728( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative )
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
func_800887AC

Moves the colour unk_6DE4 back to unk_6DE0 over frames, unless they are equal
================
*/
void func_800887AC( btlCtx_t *ctx, s32 frames )
{
    if ( ctx->fieldColorHome.r != ctx->fieldColor.r || ctx->fieldColorHome.g != ctx->fieldColor.g
         || ctx->fieldColorHome.b != ctx->fieldColor.b ) {
        func_80088728( ctx, ctx->fieldColorHome.r, ctx->fieldColorHome.g, ctx->fieldColorHome.b, frames, 0 );
    }
}

/*
================
func_80088804

Steps the colour move of func_80088728
================
*/
void func_80088804( btlCtx_t *ctx )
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
func_80088870

Sets column 2 of the colour matrix unk_6EE4.unk_78 (kind 2) or the colour unk_6EE4.unk_B8 (kind 4)
to r, g, b (added to it when relative): at once, over frames, or at once and then back over -frames
(func_800889E8)
================
*/
void func_80088870( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative,
                    s32 kind )
{
    switch ( kind ) {
    case 2:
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
                func_800889E8( ctx, -frames, 2 );
            } else {
                ctx->light.flags &= ~0x2;
            }
        } else {
            ctx->light.colorMove.to.vx = r;
            ctx->light.colorMove.to.vy = g;
            ctx->light.colorMove.to.vz = b;
            ctx->light.colorMove.frames = ctx->light.colorMove.left = frames;
            ctx->light.colorMove.from.vx = ctx->light.color.m[0][2];
            ctx->light.colorMove.from.vy = ctx->light.color.m[1][2];
            ctx->light.colorMove.from.vz = ctx->light.color.m[2][2];
            ctx->light.flags |= 0x2;
        }
        break;
    case 4:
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
                func_800889E8( ctx, -frames, 4 );
            } else {
                ctx->light.flags &= ~0x4;
            }
        } else {
            ctx->light.backMove.to.vx = r;
            ctx->light.backMove.to.vy = g;
            ctx->light.backMove.to.vz = b;
            ctx->light.backMove.frames = ctx->light.backMove.left = frames;
            ctx->light.backMove.from.vx = ctx->light.back.r;
            ctx->light.backMove.from.vy = ctx->light.back.g;
            ctx->light.backMove.from.vz = ctx->light.back.b;
            ctx->light.flags |= 0x4;
        }
        break;
    }
}

/*
================
func_800889E8

Moves what kinds selects (func_80088870) back to unk_6EE4.unk_98 and unk_6EE4.unk_BC over frames
================
*/
void func_800889E8( btlCtx_t *ctx, s32 frames, s32 kinds )
{
    if ( kinds & 0x2 ) {
        if ( ctx->light.color.m[0][2] != ctx->light.colorHome.m[0][2]
             || ctx->light.color.m[1][2] != ctx->light.colorHome.m[1][2]
             || ctx->light.color.m[2][2] != ctx->light.colorHome.m[2][2] ) {
            func_80088870( ctx, ctx->light.colorHome.m[0][2], ctx->light.colorHome.m[1][2],
                           ctx->light.colorHome.m[2][2], frames, 0, 2 );
        }
    }
    if ( kinds & 0x4 ) {
        if ( ctx->light.back.r != ctx->light.backHome.r
             || ctx->light.back.g != ctx->light.backHome.g
             || ctx->light.back.b != ctx->light.backHome.b ) {
            func_80088870( ctx, ctx->light.backHome.r, ctx->light.backHome.g,
                           ctx->light.backHome.b, frames, 0, 4 );
        }
    }
}

/*
================
func_80088AD4

Steps the colour moves of func_80088870
================
*/
void func_80088AD4( btlCtx_t *ctx )
{
    s32 busy;

    if ( ctx->light.flags & 0x2 ) {
        busy = Btl_StepMove( &ctx->light.colorMove );
        ctx->light.color.m[0][2] = ctx->light.colorMove.pos.vx;
        ctx->light.color.m[1][2] = ctx->light.colorMove.pos.vy;
        ctx->light.color.m[2][2] = ctx->light.colorMove.pos.vz;
        if ( !busy ) {
            ctx->light.flags &= ~0x2;
        }
    }
    if ( ctx->light.flags & 0x4 ) {
        busy = Btl_StepMove( &ctx->light.backMove );
        ctx->light.back.r = ctx->light.backMove.pos.vx;
        ctx->light.back.g = ctx->light.backMove.pos.vy;
        ctx->light.back.b = ctx->light.backMove.pos.vz;
        if ( !busy ) {
            ctx->light.flags &= ~0x4;
        }
    }
}

/*
================
func_80088B88

Starts mode (0..5) with n on the record id of D_800D2C3C, run by func_80088C70
================
*/
void func_80088B88( btlCtx_t *ctx, s32 id, s32 mode, s32 n )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[id];
    obj->unk_A54 |= 0x20;
    obj->unk_A56_0 = mode;
    obj->unk_A56_4 = n;
    switch ( mode ) {
    case 0:
    case 1:
    case 2:
    case 3:
        obj->unk_A57 = 0;
        obj->unk_A54 &= ~0x8;
        break;
    case 4:
        // the same start as modes 0..3, but its own case: retail tests 4 apart from 0..3
        // (GCC merged the two bodies, not the case labels)
        obj->unk_A57 = 0;
        obj->unk_A54 &= ~0x8;
        break;
    case 5:
        func_80088EF4( obj );
        obj->unk_A57 = 1;
        break;
    }
}

/*
================
func_80088C70

Runs the mode func_80088B88 started on each of the three records of D_800D2C3C in use, on the
CLUT row 0x1E8 + unk_A56_4: modes 0..3 load a CLUT from file 0x2E + mode + 4 * unk_A56_4 (kind
2), mode 4 blacks out two more entries a frame up to 0x80, mode 5 fills it with the grey
unk_A57 a frame up to 0x20
================
*/
void func_80088C70( btlCtx_t *ctx )
{
    UnkObj_8008E14C     *obj;
    UnkImage_80088C70   img;
    s32                 i;
    s32                 j;

    obj = D_800D2C3C;
    for ( i = 0; i < 3; i++, obj++ ) {
        if ( !( obj->unk_A54 & 0x1 ) ) {
            continue;
        }
        if ( !( obj->unk_A54 & 0x20 ) ) {
            continue;
        }
        switch ( obj->unk_A56_0 ) {
        case 0:
        case 1:
        case 2:
        case 3:
            setRECT( &img.rect, 0, 0x1E8 + obj->unk_A56_4, 0x70, 1 );
            DrawSync( 0 );
            LoadImage( &img.rect, func_8006760C( 2, obj->unk_A56_4 * 4 + 0x2E + obj->unk_A56_0 ) );
            break;
        case 4:
            obj->unk_A57 += 2;
            DrawSync( 0 );
            setRECT( &img.rect, 0, 0x1E8 + obj->unk_A56_4, 0x70, 1 );
            StoreImage( &img.rect, (u_long *)img.clut );
            DrawSync( 0 );
            for ( j = 0; j < obj->unk_A57; j++ ) {
                img.clut[j].raw = 0;
            }
            LoadImage( &img.rect, (u_long *)img.clut );
            DrawSync( 0 );
            if ( obj->unk_A57 < 0x80 ) {
                continue;
            }
            break;
        case 5:
            for ( j = 0; j < 256; j++ ) {
                img.clut[j].c.stp = 0;
                img.clut[j].c.r = obj->unk_A57;
                img.clut[j].c.g = obj->unk_A57;
                img.clut[j].c.b = obj->unk_A57;
            }
            setRECT( &img.rect, 0, 0x1E8 + obj->unk_A56_4, 0x70, 1 );
            DrawSync( 0 );
            LoadImage( &img.rect, (u_long *)img.clut );
            DrawSync( 0 );
            if ( ++obj->unk_A57 != 0x20 ) {
                continue;
            }
            break;
        default:
            continue;
        }
        obj->unk_A54 &= ~0x20;
    }
}

/*
================
func_80088EF4

Sets every colour of the kind 0xA and 0xE primitives in obj's model to 0x80, then bit 0x8 of
unk_A54
================
*/
void func_80088EF4( UnkObj_8008E14C *obj )
{
    UnkTex_8006C95C *tex;
    POLY_GT3        *gt3;
    POLY_G3         *g3;
    s32             i;
    s32             j;
    s32             k;
    s32             n;

    obj->unk_5C.unk_C = (u_long *)( obj->unk_5C.unk_0 + 12 );
    obj->unk_5C.unk_2A = *obj->unk_5C.unk_C;
    obj->unk_5C.unk_C++;
    tex = &obj->unk_5C;
    for ( i = 0; i < tex->unk_2A; i++ ) {
        tex->unk_28 = *tex->unk_C;
        tex->unk_C++;
        for ( j = 0; j < tex->unk_28; j++ ) {
            tex->unk_10 = (UnkTexHdr_8006C95C *)( tex->unk_0 + *tex->unk_C );
            tex->unk_C++;
            switch ( tex->unk_10->unk_2 & 0xF ) {
            case 0xA:
                tex->unk_18 = (UnkTexGT3_8006C95C *)( tex->unk_10 + 1 );
                for ( k = 0; k < tex->unk_10->unk_0; k++ ) {
                    for ( n = 0; n < 2; n++ ) {
                        gt3 = &tex->unk_18->unk_0[n];
                        setRGB0( gt3, 0x80, 0x80, 0x80 );
                        setRGB1( gt3, 0x80, 0x80, 0x80 );
                        setRGB2( gt3, 0x80, 0x80, 0x80 );
                    }
                    tex->unk_18++;
                }
                break;
            case 0xE:
                tex->unk_1C = (UnkTexG3_8006C95C *)( tex->unk_10 + 1 );
                for ( k = 0; k < tex->unk_10->unk_0; k++ ) {
                    for ( n = 0; n < 2; n++ ) {
                        g3 = &tex->unk_1C->unk_0[n];
                        setRGB0( g3, 0x80, 0x80, 0x80 );
                        setRGB1( g3, 0x80, 0x80, 0x80 );
                        setRGB2( g3, 0x80, 0x80, 0x80 );
                    }
                    tex->unk_1C++;
                }
                break;
            }
        }
    }
    obj->unk_A54 |= 0x8;
}

/*
================
func_800890F8

Sets bit 0x10 of obj->unk_A54 and stores the translation plus unk_4C, a colour matrix and a
colour
================
*/
void func_800890F8( UnkObj_8008E14C *obj, MATRIX colours, CVECTOR colour )
{
    VECTOR pos;

    obj->unk_A54 |= 0x10;
    pos = obj->unk_0.trans;
    pos.vx += obj->unk_4C.vx;
    pos.vy += obj->unk_4C.vy;
    pos.vz += obj->unk_4C.vz;
    obj->unk_A58 = pos;
    obj->unk_A70 = colours;
    obj->unk_A90 = colour;
}

/*
================
func_800891F4
================
*/
void func_800891F4( UnkObj_8008E14C *obj )
{
    MATRIX  colours = { { { 0x800, 0x400, 0x200 }, { 0x4000, 0x2000, 0x1000 },
                          { 0x800, 0x400, 0x200 } } };
    CVECTOR colour;

    colour = D_800D2880;
    func_800890F8( obj, colours, colour );
}

/*
================
func_800892C4
================
*/
void func_800892C4( UnkObj_8008E14C *obj )
{
    MATRIX  colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR colour;

    colour = D_800D2880;
    func_800890F8( obj, colours, colour );
}

/*
================
func_80089394
================
*/
void func_80089394( UnkObj_8008E14C *obj )
{
    obj->unk_A54 &= ~0x10;
}

/*
================
func_800893A8

Aims the unit at its command's target with offset kind of D_800C963C: D_800D2888 gets the
pitch in eighths (0..7), D_800C962C the offset (x, z turned to the target's direction, y << 8)
================
*/
void func_800893A8( btlCtx_t *ctx, btlUnit_t *unit, s32 kind )
{
    UnkOfs_800C963C *ofs;
    VECTOR pos;
    VECTOR aim;
    s32             pitch;
    s32             yaw;
    s32             turn;
    s32             x;
    s32             y;
    s32             z;
    s32             dist;

    ofs = &D_800C963C[kind];
    pos = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos, func_80071A94( unit ) );
    pos.vy += ofs->unk_2;
    func_8006FC2C( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &aim );
    pitch = ratan2( pos.vy / 256 - aim.vy / 256, ABS( aim.vz / 256 - pos.vz / 256 ) );
    yaw = ratan2( pos.vx / 256 - aim.vx / 256, pos.vz / 256 - aim.vz / 256 ) + 0x800;
    if ( pitch < 0 ) {
        D_800D2888 = 0;
    } else if ( pitch >= 0x220 ) {
        D_800D2888 = 7;
    } else {
        D_800D2888 = pitch / 68;
    }
    x = ofs->unk_0;
    y = ofs->unk_2 - rsin( pitch ) * ofs->unk_6 / 4096;
    z = ofs->unk_4 + ( rcos( pitch ) * ofs->unk_6 / 4096 - ofs->unk_6 );
    turn = ratan2( -x, -z ) + 0x800;
    dist = csqrt( ( x * x + z * z ) << 12 ) / 4096 << 8;
    D_800C962C.vx = rsin( yaw + turn ) * dist / 4096;
    D_800C962C.vy = y << 8;
    D_800C962C.vz = rcos( yaw + turn ) * dist / 4096;
}

/*
================
func_80089688

Effect command (D_800C966C): a shot. Aims (func_800893A8, offset 1 with flag 0x800) and starts
animation 9 (10), then at the pitch's frame of D_800C964C runs act on the target and act2 on it
(flag 0x200: on its group), keeping the record's bit 0x1 of unk_A38.unk_C for flags & 0xFF frames;
after the frame counter, the end and act3; returns 1 once the bit and the counter are done
================
*/
s32 func_80089688( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    u8                  *frames;
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 ret;
    s32                 i;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = D_800C964C[0];
    } else {
        frames = D_800C964C[1];
    }
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( !( flags & 0x800 ) ) {
            func_800893A8( ctx, unit, 0 );
            func_8006DCA0( ctx, unit->objId, 9, 4 );
        } else {
            func_800893A8( ctx, unit, 1 );
            func_8006DCA0( ctx, unit->objId, 10, 4 );
        }
        func_80079BF8( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == frames[D_800D2888] + 1 ) {
            unit->step++;
            obj->unk_A38.unk_C |= 0x1;
            if ( ( flags & 0xFF ) == 0 ) {
                D_800D2884 = -1;
            } else {
                D_800D2884 = flags & 0xFF;
            }
            func_800641E0( 0x180000 );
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
        if ( D_800D2884 > 0 && --D_800D2884 == 0 ) {
            obj->unk_A38.unk_C &= ~0x1;
        }
        if ( D_800D3034 <= 0 ) {
            unit->step++;
            D_800D3034 = 0;
            obj->unk_A38.unk_C &= ~0x1;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            func_8009DD08( ctx, -1, 1 );
            func_8009D8F8( ctx );
            if ( target->unk_154 != -1 && act3 != NULL ) {
                act3( ctx, unit, target, 0 );
            }
        }
        break;
    case 3:
        if ( ( obj->unk_A38.unk_C & 0x1 ) && D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_800887AC( ctx, 8 );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_80089A50

Effect command (D_800C966C): func_80089688's shot with six hits. With flag 0x200 act2 hits every
unit of the target's group once and the rest of the six at random ones, counted per unit in
D_8012D860, which func_8009DD08 gets at the end
================
*/
s32 func_80089A50( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    u8                  *frames;
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 ret;
    s32                 i;
    s32                 k;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = D_800C964C[0];
    } else {
        frames = D_800C964C[1];
    }
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( !( flags & 0x800 ) ) {
            func_800893A8( ctx, unit, 0 );
            func_8006DCA0( ctx, unit->objId, 9, 4 );
        } else {
            func_800893A8( ctx, unit, 1 );
            func_8006DCA0( ctx, unit->objId, 10, 4 );
        }
        func_80079BF8( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == frames[D_800D2888] + 1 ) {
            unit->step++;
            obj->unk_A38.unk_C |= 0x1;
            if ( ( flags & 0xFF ) == 0 ) {
                D_800D2884 = -1;
            } else {
                D_800D2884 = flags & 0xFF;
            }
            func_800641E0( 0x180000 );
            if ( act != NULL ) {
                act( ctx, unit, target, 0 );
            }
            if ( act2 != NULL ) {
                if ( flags & 0x200 ) {
                    group = &ctx->groups.group[unit->cmd->targetGroup];
                    for ( i = 0; i < group->count; i++ ) {
                        D_8012D860[i] = 1;
                        act2( ctx, unit, &group->unit[group->ids[i]], i );
                    }
                    for ( ; i < 6; i++ ) {
                        k = rand() % group->count;
                        D_8012D860[k]++;
                        act2( ctx, unit, &group->unit[group->ids[k]], i );
                    }
                } else {
                    act2( ctx, unit, target, 0 );
                }
            }
        }
        break;
    case 2:
        if ( D_800D2884 > 0 && --D_800D2884 == 0 ) {
            obj->unk_A38.unk_C &= ~0x1;
        }
        if ( D_800D3034 <= 0 ) {
            unit->step++;
            D_800D3034 = 0;
            obj->unk_A38.unk_C &= ~0x1;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            if ( flags & 0x200 ) {
                group = &ctx->groups.group[unit->cmd->targetGroup];
                for ( i = 0; i < group->count; i++ ) {
                    func_8009DD08( ctx, group->ids[i], D_8012D860[i] );
                }
            } else {
                func_8009DD08( ctx, -1, 1 );
            }
            func_8009D8F8( ctx );
            if ( target->unk_154 != -1 && act3 != NULL ) {
                act3( ctx, unit, target, 0 );
            }
        }
        break;
    case 3:
        if ( ( obj->unk_A38.unk_C & 0x1 ) && D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_800887AC( ctx, 8 );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_80089F54

Effect command (D_800C966C): runs act2 once on the target (flag 0x200: on every unit of its
group), then waits for the frame counter and ends with func_80080F24
================
*/
s32 func_80089F54( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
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
            D_8012D860[0] = 1;
            unit->step++;
            func_800641E0( 0x180000 );
            func_80079BF8( ctx, unit, 0x40 );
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
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            func_8009DD08( ctx, -1, D_8012D860[0] );
            func_8009D8F8( ctx );
            func_800887AC( ctx, 8 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008A158

Effect command (D_800C966C): starts the unit's animation, then at frame D_800D288C[0] of the
record runs act2 on the target, then waits for the frame counter and ends with func_80080F24
(flag 0x2000) or func_80080F04
================
*/
s32 func_8008A158( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        func_8006DCA0( ctx, unit->objId, 12, 4 );
        func_80079BF8( ctx, unit, 0x40 );
        func_800641E0( 0x180000 );
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800D288C[0] ) {
            unit->step++;
            act2( ctx, unit, target, 0 );
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            func_8009DD08( ctx, -1, 1 );
            func_8009D8F8( ctx );
            func_800887AC( ctx, 8 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008A320

Effect command (D_800C966C): once the battle is ready (func_8007BD28) moves the unit towards the
target and starts its animation; at frame D_800C965C[0] of the record starts the unit's move
along unk_194 for the frames up to D_800C965C[1] (half again) and the overlay's effect
func_8017CE20; at frame [1] the overlay's func_8017CEB0 on the target and func_8017CFD0; at
frame [2] the move back to its place (unk_158); then waits for the move and the frame counter,
ends with func_80080F24 (flag 0x2000) or func_80080F04, and returns 2 once the record's
animation is done
================
*/
s32 func_8008A320( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( func_8007BD28( ctx ) == 0 ) {
            unit->step++;
            Btl_ShortenMove( &unit->move, unit->unk_104 + target->unk_104 );
            func_8006DCA0( ctx, unit->objId, 11, 4 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800C965C[0] ) {
            unit->step++;
            unit->move.left = unit->move.frames = ( D_800C965C[1] - D_800C965C[0] ) * 3 / 2;
            unit->move.ease = 0xE0;
            func_80079BF8( ctx, unit, 0x40 );
            func_8017CE20( ctx, unit );
            func_800641E0( 0x180000 );
        }
        break;
    case 2:
        Btl_EaseMove( &unit->move );
        if ( obj->unk_A38.unk_14 == D_800C965C[1] ) {
            unit->step++;
            func_8017CEB0( ctx, unit, target );
            func_8017CFD0( ctx, unit );
        }
        break;
    case 3:
        if ( obj->unk_A38.unk_14 == D_800C965C[2] ) {
            unit->step++;
            Btl_SetMoveTo( &unit->move, &unit->home );
            unit->move.from = unit->move.pos;
            unit->move.left = unit->move.frames = ( D_800C965C[3] - D_800C965C[2] ) * 3 / 2;
            unit->move.ease = 0xE0;
        }
        break;
    case 4:
        Btl_EaseMove( &unit->move );
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            func_8009DD08( ctx, -1, 1 );
            func_8009D8F8( ctx );
        }
        break;
    case 5:
        Btl_EaseMove( &unit->move );
        if ( obj->unk_A38.unk_C & 0x1 ) {
            func_800887AC( ctx, 8 );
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
================
*/
s32 func_8008A668( s32 arg0, s32 arg1, s32 arg2, s32 arg3 )
{
    return arg2 + arg3;
}

/*
================
func_8008A670

Runs entry unk_1 of D_800C966C for the unit's command
================
*/
s32 func_8008A670( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return D_800C966C[unit->cmd->action].unk_0( ctx, unit, obj,
                                                   D_800C966C[unit->cmd->action].unk_4,
                                                   D_800C966C[unit->cmd->action].unk_8,
                                                   D_800C966C[unit->cmd->action].unk_C,
                                                   D_800C966C[unit->cmd->action].unk_10 );
}

/*
================
func_8008A738

Effect command (D_800C976C): the unit's attack. Starts animation 1, then steps it through the
frames of D_800C970C (moving to the target and back), then waits for the
frame counter and for the record's bit 0x1 of unk_A38.unk_C, and returns 2 when the fade is started
================
*/
s32 func_8008A738( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            unit->step++;
            func_8006DCA0( ctx, unit->objId, 1, 4 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800C970C[0] ) {
            unit->step++;
            unit->move.frames = ( D_800C970C[2] - D_800C970C[0] ) * 3 / 2;
            unit->move.left = unit->move.frames;
            func_8007BEAC( ctx, unit );
            func_8007BF20( ctx, unit );
            func_8007BFCC( ctx, unit );
            func_8007C06C( ctx, unit, target );
        }
        break;
    case 2:
        Btl_StepMove( &unit->move );
        if ( obj->unk_A38.unk_14 == D_800C970C[1] ) {
            unit->step++;
            func_8007C06C( ctx, unit, target );
            func_800641E0( 0x180000 );
            func_8006DCA0( ctx, unit->objId, -1, 1 );
            func_8017CC44( ctx, target );
        }
        if ( func_8007BD34( ctx, unit->move.left, unit->move.frames ) ) {
            func_8007BE14( ctx, unit, target );
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            func_8006DCA0( ctx, unit->objId, -1, 4 );
            func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            func_8009EBE8( ctx );
            func_8017CDE4( ctx, unit, target );
            func_8007BE14( ctx, unit, target );
            func_8007BEAC( ctx, unit );
            func_8007BF20( ctx, unit );
            func_8007BFCC( ctx, unit );
        }
        break;
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            unit->step++;
        }
        break;
    case 5:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_800887AC( ctx, 8 );
            func_800889E8( ctx, 8, 6 );
            func_80079FE4( ctx, 0x20 );
            func_8007001C( ctx, unit );
            ret = 2;
        }
        break;
    }
    return ret;
}

/*
================
func_8008AA74

Effect command (D_800C976C): a jump attack. func_8017CFC8 and a frame wait, then animation 1
through the frames of D_800C9718, the unit rising on a sine over the move, func_8017D040 on the
target at the middle frame; returns 2 once the fade is done
================
*/
s32 func_8008AA74( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            unit->step++;
            func_80079BF8( ctx, unit, 0x40 );
            func_8017CFC8( ctx, unit );
            func_800641E0( 0x180000 );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            func_8006DCA0( ctx, unit->objId, 1, 4 );
        }
        break;
    case 2:
        if ( obj->unk_A38.unk_14 == D_800C9718[0] ) {
            unit->step++;
            unit->move.frames = ( D_800C9718[2] - D_800C9718[0] ) * 3 / 2;
            unit->move.left = unit->move.frames;
            D_800D2AD0 = 0;
            D_800D2AD4 = unit->move.frames;
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        unit->move.pos.vy = unit->move.from.vy
                                   - ( rsin( 0x800 / D_800D2AD4 * ++D_800D2AD0 ) << 8 ) / 10;
        if ( unit->move.pos.vy > 0 ) {
            unit->move.pos.vy = 0;
        }
        if ( obj->unk_A38.unk_14 == D_800C9718[1] ) {
            unit->step++;
            func_8017D040( ctx, unit, target );
            obj->unk_A38.unk_C |= 0x1;
        }
        break;
    case 4:
        Btl_StepMove( &unit->move );
        D_800D2AD0++;
        if ( unit->move.pos.vy > 0 ) {
            unit->move.pos.vy = 0;
        }
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            func_8009EBE8( ctx );
            func_8007001C( ctx, unit );
            obj->unk_A38.unk_C &= ~0x1;
        }
        break;
    case 5:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            func_800887AC( ctx, 8 );
            func_800889E8( ctx, 8, 6 );
            func_80079FE4( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 6:
        if ( D_800D3034 <= 0 ) {
            ret = 2;
            D_800D3034 = 0;
        }
        break;
    }
    return ret;
}

/*
================
func_8008AE00

Effect command (D_800C976C): waits for func_8007BD28, then for the record's bit 0x1 of unk_A38.unk_C
to run func_8017D214 on the target, then for the frame counter to end it
================
*/
s32 func_8008AE00( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            unit->step++;
            func_8006DCA0( ctx, unit->objId, 8, 4 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            unit->step++;
            func_8017D214( ctx, unit, target );
            func_800641E0( 0x180000 );
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            func_8009EBE8( ctx );
            func_8007001C( ctx, unit );
            func_800887AC( ctx, 8 );
            func_800889E8( ctx, 8, 6 );
            func_80079FE4( ctx, 0x20 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008AF94

Effect command (D_800C976C): animation 10 (11 with flag 0x8) to frame D_800D2894[0], a fade,
act on the target (flag 0x2: on its group), then after the frame counter the command's end
(flag 0x4: for no one, the target saved in D_800D3050/D_800D303C; flag 0x200: act3 on the group);
returns 2 once the record's bit 0x1 of unk_A38.unk_C is set
================
*/
s32 func_8008AF94( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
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
        if ( !func_8007BD28( ctx ) ) {
            unit->step++;
            if ( !( flags & 0x8 ) ) {
                func_8006DCA0( ctx, unit->objId, 10, 4 );
            } else {
                func_8006DCA0( ctx, unit->objId, 11, 4 );
            }
            func_80079BF8( ctx, unit, 0x40 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800D2894[0] ) {
            unit->step++;
        }
        break;
    case 2:
        unit->step++;
        if ( ( unit->cmd->action & 0xF ) != 1 ) {
            func_80088728( ctx, -0x40, -0x40, -0x40, 0, 1 );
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
        func_800641E0( 0x180000 );
        break;
    case 4:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            if ( flags & 0x4 ) {
                D_800D3050 = unit->cmd->targetGroup;
                D_800D303C = unit->cmd->targetSlot;
                unit->cmd->targetGroup = -1;
                unit->cmd->targetSlot = -1;
                func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                func_8009EBE8( ctx );
            } else if ( flags & 0x200 ) {
                if ( flags & 0x40 ) {
                    func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
                func_8009EBE8( ctx );
                if ( act3 != NULL ) {
                    group = unit->cmd->targetGroup;
                    grp = &ctx->groups.group[group];
                    for ( i = 0; i < grp->count; i++ ) {
                        act3( ctx, unit, &grp->unit[grp->ids[i]], 0 );
                    }
                }
            } else {
                if ( flags & 0x40 ) {
                    func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
                func_8009EBE8( ctx );
            }
        }
        break;
    case 5:
        if ( unit->cmd->unk_3 != 0 ) {
            if ( D_80104C88.unk_0 != 0 ) {
                break;
            }
            func_8007001C( ctx, unit );
        }
        unit->step++;
        // fall through
    case 6:
        if ( D_800D3034 <= 0 ) {
            obj->unk_A38.unk_C &= ~0x1;
            func_800887AC( ctx, 8 );
            func_800889E8( ctx, 8, 6 );
            func_80079FE4( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 7:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            ret = 2;
            D_800D3034 = 0;
        }
        break;
    }
    return ret;
}

/*
================
func_8008B468

Effect command (D_800C976C): an attack in steps by the record's frames (D_800C9724[0], or [2]
then [1] from step 5 on with flag 0x10). Starts animation 1 (moving to the target with flag 0x80)
and act2; marks the record at the first frame and waits for the frame counter; then moves the
unit over the frames up to the third; at the step's frame (with flag 0x10 only while
func_8009EA30 lets it, else on to step 5) runs act on the target (flag 0x2: on every unit of its
group, listing their slots in D_800DCCC8); repeats act while func_8009EA30( ctx, 1 ) allows; runs
act3, waits, ends with func_80080F24 (flag 0x40) or func_80080F04 (flag 0x4 first clears the
command's target into D_800D3050/D_800D303C), and returns 2 once the record's animation is done
================
*/
s32 func_8008B468( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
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
            frames = D_800C9724[1];
        } else {
            frames = D_800C9724[2];
        }
    } else {
        frames = D_800C9724[0];
    }
    group = unit->cmd->targetGroup;
    slot = unit->cmd->targetSlot;
    target = &ctx->groups.group[group].unit[slot];
    switch ( unit->step ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            if ( flags & 0x80 ) {
                func_8007BEAC( ctx, unit );
                func_8007BF20( ctx, unit );
                func_8007BFCC( ctx, unit );
                func_8007C06C( ctx, unit, target );
            } else {
                func_80079BF8( ctx, unit, 0x40 );
            }
            unit->step++;
            for ( i = 0; i < 8; i++ ) {
                D_800DCCC8[i] = -1;
            }
            func_8006DCA0( ctx, unit->objId, 1, 4 );
            if ( flags & 0x20 ) {
                func_8009E300( ctx, 0 );
            }
            if ( act2 == NULL ) {
                unit->step++;
            } else {
                act2( ctx, unit, target, 0 );
                func_800641E0( 0x180000 );
            }
            D_800D2CC4 = 0;
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == frames[0] ) {
            obj->unk_A38.unk_C |= 0x1;
        }
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
        }
        break;
    case 2:
        if ( obj->unk_A38.unk_14 == frames[0] ) {
            unit->step++;
            obj->unk_A38.unk_C &= ~0x1;
            unit->move.left = unit->move.frames = ( frames[2] - frames[0] ) * 3 / 2;
            if ( flags & 0x100 ) {
                unit->move.to.vz -= func_80071AE8( unit );
            }
        }
        if ( ( flags & 0x80 ) && func_8007BD34( ctx, unit->move.left, unit->move.frames ) ) {
            func_8007BE14( ctx, unit, target );
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        if ( obj->unk_A38.unk_14 == frames[unit->step - 2] ) {
            if ( flags & 0x10 ) {
                func_800641E0( 0x1F );
                if ( func_8009EA30( ctx, 0 ) ) {
                    func_8006DCA0( ctx, unit->objId, 12, 4 );
                    unit->step++;
                } else {
                    obj->unk_A38.unk_C |= 0x1;
                    unit->step = 5;
                    break;
                }
            } else {
                obj->unk_A38.unk_C |= 0x1;
                unit->step = 5;
            }
            if ( flags & 0x2 ) {
                grp = &ctx->groups.group[group];
                for ( i = 0; i < grp->count; i++ ) {
                    target = &grp->unit[grp->ids[i]];
                    D_800DCCC8[i] = grp->ids[i];
                    act( ctx, unit, target, 0 );
                }
            } else {
                D_800DCCC8[0] = slot;
                act( ctx, unit, target, 0 );
            }
            if ( act2 == NULL ) {
                func_800641E0( 0x180000 );
            }
            if ( flags & 0x80 ) {
                func_8007C06C( ctx, unit, target );
            }
        }
        if ( ( flags & 0x80 ) && func_8007BD34( ctx, unit->move.left, unit->move.frames ) ) {
            func_8007BE14( ctx, unit, target );
        }
        break;
    case 4:
        if ( obj->unk_A38.unk_14 == frames[0] || obj->unk_A38.unk_14 == frames[1] ) {
            func_800641E0( 0x1F );
        }
        if ( obj->unk_A38.unk_C & 0x1 ) {
            if ( func_8009EA30( ctx, 1 ) ) {
                func_8006DCA0( ctx, unit->objId, 12, 4 );
                act( ctx, unit, target, 0 );
            } else {
                unit->step++;
            }
        }
        break;
    case 5:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            if ( act3 != NULL ) {
                act3( ctx, unit, target, 0 );
                if ( flags & 0x80 ) {
                    func_8007BE14( ctx, unit, target );
                    func_8007BEAC( ctx, unit );
                    func_8007BF20( ctx, unit );
                    func_8007BFCC( ctx, unit );
                }
            }
        }
    case 6:
        Btl_StepMove( &unit->move );
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            if ( flags & 0x4 ) {
                D_800D3050 = unit->cmd->targetGroup;
                D_800D303C = unit->cmd->targetSlot;
                unit->cmd->targetGroup = -1;
                unit->cmd->targetSlot = -1;
                if ( flags & 0x40 ) {
                    func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
            } else if ( flags & 0x40 ) {
                func_80080F24( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                func_80080F04( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            func_8009EBE8( ctx );
        }
        break;
    case 7:
        if ( unit->cmd->unk_3 != 0 ) {
            if ( D_80104C88.unk_0 != 0 ) {
                break;
            }
            func_8007001C( ctx, unit );
        }
        unit->step++;
    case 8:
        if ( D_800D3034 <= 0 ) {
            obj->unk_A38.unk_C &= ~0x1;
            func_800887AC( ctx, 8 );
            func_800889E8( ctx, 8, 6 );
            func_80079FE4( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 9:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            ret = 2;
            D_800D3034 = 0;
        }
        break;
    }
    return ret;
}

/*
================
func_8008BB90

Runs entry unk_1 of D_800C976C for the unit's command
================
*/
s32 func_8008BB90( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return D_800C976C[unit->cmd->action].unk_0( ctx, unit, obj,
                                                   D_800C976C[unit->cmd->action].unk_4,
                                                   D_800C976C[unit->cmd->action].unk_8,
                                                   D_800C976C[unit->cmd->action].unk_C,
                                                   D_800C976C[unit->cmd->action].unk_10 );
}

/*
================
func_8008BC58
================
*/
void func_8008BC58( void )
{
    s32 i;

    for ( i = 0; i < 20; i++ ) {
        D_80104458[i].unk_0 = D_80104458[i].unk_4 = NULL;
    }
}

/*
================
func_8008BC8C

Command driver: func_8008CC7C with func_80081E2C on each live target, and actAll after the
first frame wait on the targets func_800705D0 did not list
================
*/
s32 func_8008BC8C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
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
        func_8008BC58();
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
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i] : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[group].unit[slot];
                    if ( !( unit->flags & 0x40 ) && func_800705D0( target->stateBits, 23 ) ) {
                        func_800A3060( ctx, unit, target );
                        D_80104458[n].unk_0 = unit;
                        D_80104458[n].unk_4 = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        func_80081E2C( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( !( unit->flags & 0x40 ) && func_800705D0( target->stateBits, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[0].unk_0 = unit;
                D_80104458[0].unk_4 = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
            func_80081E2C( ctx, target );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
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
                        if ( D_80104458[n].unk_4 == NULL && target->hp != 0
                             && !func_800705D0( target->stateBits, 17 )
                             && !func_800705D0( target->unk_F5, 14 ) && actAll != NULL ) {
                            actAll( ctx, unit, target );
                        }
                    }
                }
            } else {
                target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                if ( D_80104458[0].unk_4 == NULL && !func_800705D0( target->stateBits, 17 )
                     && !func_800705D0( target->unk_F5, 14 ) && actAll != NULL ) {
                    actAll( ctx, unit, target );
                }
            }
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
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
                        // (only with it does the loop keep &ctx->unk_50.unk_4[i] unreduced, as
                        // retail)
                        target = &ctx->groups.group[group].unit[slot];
                        if ( D_80104458[n].unk_4 != NULL ) {
                            func_80081C1C( ctx, D_80104458[n].unk_0, D_80104458[n].unk_4 );
                        } else if ( slotFn != NULL ) {
                            slotFn( ctx, group, slot );
                        }
                    }
                }
            } else if ( D_80104458[0].unk_4 != NULL ) {
                func_80081C1C( ctx, D_80104458[0].unk_0, D_80104458[0].unk_4 );
            } else if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            func_8004A4E4( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008C35C
================
*/
void func_8008C35C( btlCtx_t *ctx )
{
    battleMenuRing.sound = 16;
    func_80090540();
    func_800641E0( 0x180000 );
    func_8007CBD8( ctx );
    func_800A3170( ctx, NULL, NULL );
}

/*
================
func_8008C3B0
================
*/
void func_8008C3B0( btlCtx_t *ctx )
{
    s32 i;

    for ( i = 0; i < ctx->groups.group[4].count; i++ ) {
        func_8008086C( ctx, &ctx->groups.group[4].unit[ctx->groups.group[4].ids[i]] );
    }
}

/*
================
func_8008C438

Command driver: step 0 runs start, then on the command's target (no slot: on every unit of the
groups) notes bit 32 in D_800D2ADC, lists in D_80104458 each target func_800705D0 finds with bit
23 (func_800A3060, once per unit) and runs act and func_80081E2C on the live ones; step 1, after
the frame counter, runs actAll on each unlisted live target that has bit flags (for flags 32 only
without bit 32 before; flags 8 counts group 4's in D_800D2AD8) and act2 on the others; step 2
ends early through func_8008C35C when D_800D2AD8 counted any and the battle has state bit 0;
step 3 runs func_80081C1C on the listed ones; returns 1 when done
================
*/
s32 func_8008C438( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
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
        func_8008BC58();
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
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i] : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[group].unit[slot];
                    D_800D2ADC[n] = func_800705D0( target->stateBits, 32 );
                    if ( !( unit->flags & 0x40 ) && func_800705D0( target->stateBits, 23 ) ) {
                        func_800A3060( ctx, unit, target );
                        D_80104458[n].unk_0 = unit;
                        D_80104458[n].unk_4 = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        func_80081E2C( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            D_800D2ADC[0] = func_800705D0( target->stateBits, 32 );
            if ( !( unit->flags & 0x40 ) && func_800705D0( target->stateBits, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[0].unk_0 = unit;
                D_80104458[0].unk_4 = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
            func_80081E2C( ctx, target );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            D_800D2AD8 = 0;
            func_8004A4E4( ctx );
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
                        if ( D_80104458[n].unk_4 == NULL && target->hp != 0 ) {
                            if ( func_800705D0( target->stateBits, flags ) || flags == 0 ) {
                                if ( flags == 32 ) {
                                    if ( D_800D2ADC[n] == 0 && actAll != NULL ) {
                                        actAll( ctx, unit, target );
                                    }
                                } else {
                                    if ( actAll != NULL ) {
                                        actAll( ctx, unit, target );
                                    }
                                    if ( group == 4 && flags == 8 ) {
                                        D_800D2AD8++;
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
                if ( D_80104458[0].unk_4 == NULL ) {
                    if ( func_800705D0( target->stateBits, flags ) || flags == 0 ) {
                        if ( flags == 32 ) {
                            if ( D_800D2ADC[0] == 0 && actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                        } else {
                            if ( actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                            // BUG: group is not set on this path (only the loop above sets it)
                            if ( group == 4 && flags == 8 ) {
                                D_800D2AD8++;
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
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            if ( D_800D2AD8 != 0 && func_800705D0( ctx->states.bits, 0 ) ) {
                unit->step++;
                func_8008C35C( ctx );
            }
        }
        break;
    case 3:
        if ( D_80104C88.unk_0 == 0 ) {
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
                        if ( D_80104458[n].unk_4 != NULL ) {
                            func_80081C1C( ctx, D_80104458[n].unk_0, D_80104458[n].unk_4 );
                        }
                    }
                }
            } else if ( D_80104458[0].unk_4 != NULL ) {
                func_80081C1C( ctx, D_80104458[0].unk_0, D_80104458[0].unk_4 );
            }
            ret = 1;
        }
        break;
    case 4:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_8008C3B0( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008CC7C

Command driver: runs start and act on the command's target (no slot: on every live unit of the
groups), listing in D_80104458 each target func_800705D0 finds with bit 23 (func_800A3060, once
per unit); then, after the frame counter, runs func_80081C1C on the listed ones and slotFn on
the others
================
*/
s32 func_8008CC7C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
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
        func_8008BC58();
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
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i] : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    // BUG: indexes the command's group, not group (func_8008BC8C and func_8008C438
                    // use group); the two differ when the command names no group (unk_4 < 0)
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                    if ( !( unit->flags & 0x40 ) && func_800705D0( target->stateBits, 23 ) ) {
                        func_800A3060( ctx, unit, target );
                        D_80104458[n].unk_0 = unit;
                        D_80104458[n].unk_4 = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 && act != NULL ) {
                        act( ctx, unit, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( !( unit->flags & 0x40 ) && func_800705D0( target->stateBits, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[0].unk_0 = unit;
                D_80104458[0].unk_4 = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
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
                        if ( D_80104458[n].unk_4 != NULL ) {
                            func_80081C1C( ctx, D_80104458[n].unk_0, D_80104458[n].unk_4 );
                        } else if ( slotFn != NULL ) {
                            slotFn( ctx, group, slot );
                        }
                    }
                }
            } else if ( D_80104458[0].unk_4 != NULL ) {
                func_80081C1C( ctx, D_80104458[0].unk_0, D_80104458[0].unk_4 );
            } else if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            func_8004A4E4( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008D10C

Command driver: runs start, then act on the command's target (with all and no slot: on every
live unit of the groups, or every unit for command 0x47), then waits for the frame counter
(func_8004A4E4) and for D_80104C88
================
*/
s32 func_8008D10C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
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
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i] : unit->cmd->targetGroup;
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
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->step++;
            func_8004A4E4( ctx );
        }
        break;
    case 2:
        if ( D_80104C88.unk_0 == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008D3C8
================
*/
s32 func_8008D3C8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C848, 1 );
}

/*
================
func_8008D400
================
*/
s32 func_8008D400( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C8E8, 1 );
}

/*
================
func_8008D438
================
*/
s32 func_8008D438( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C988, 1 );
}

/*
================
func_8008D470
================
*/
s32 func_8008D470( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->party->unit[unit->cmd->targetSlot];
    ret = func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C9A8, 1 );
    if ( ret && target->hp && !func_8004A45C( ctx, unit ) ) {
        D_800D2C3C[target->objId].unk_A54 |= 0x2;
    }
    return ret;
}

/*
================
func_8008D574
================
*/
s32 func_8008D574( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CC30, 1 );
}

/*
================
func_8008D5AC
================
*/
s32 func_8008D5AC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CC50, 1 );
}

/*
================
func_8008D5E4
================
*/
s32 func_8008D5E4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007CBD8, func_800A3170, 0 );
}

/*
================
func_8008D618
================
*/
s32 func_8008D618( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007CAB8, func_8017CC98, 0 );
}

/*
================
func_8008D64C
================
*/
s32 func_8008D64C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8017CFD4( ctx, unit, obj );
}

/*
================
func_8008D66C
================
*/
s32 func_8008D66C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D368, 1 );
}

/*
================
func_8008D6A4
================
*/
s32 func_8008D6A4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D3E8, 1 );
}

/*
================
func_8008D6DC
================
*/
s32 func_8008D6DC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D408, 1 );
}

/*
================
func_8008D714
================
*/
s32 func_8008D714( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D4FC, 1 );
}

/*
================
func_8008D74C
================
*/
s32 func_8008D74C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C1F0, func_8017C354,
                          func_80080EE4 );
}

/*
================
func_8008D794
================
*/
s32 func_8008D794( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C3D0, NULL, NULL, 0 );
}

/*
================
func_8008D7D0
================
*/
s32 func_8008D7D0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C3F8, NULL, NULL, 0 );
}

/*
================
func_8008D80C
================
*/
s32 func_8008D80C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C420, func_8017C4D8,
                          func_8017C634, 8 );
}

/*
================
func_8008D85C
================
*/
s32 func_8008D85C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8017C6F4( ctx, unit, obj );
}

/*
================
func_8008D87C
================
*/
s32 func_8008D87C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017CC60, func_8017CE90,
                          func_80080EE4 );
}

/*
================
func_8008D8C4
================
*/
s32 func_8008D8C4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D564, func_8017CF28, func_8017CF98, NULL, 0 );
}

/*
================
func_8008D908
================
*/
s32 func_8008D908( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8017D1D8( ctx, unit, obj );
}

/*
================
func_8008D928
================
*/
s32 func_8008D928( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    if ( unit->step == 0 ) {
        func_8017C054( ctx, unit, unit );
    }
    return func_8008C438( ctx, unit, obj, func_8007D5B8, NULL, func_8017C07C, NULL, 7 );
}

/*
================
func_8008D9AC
================
*/
s32 func_8008D9AC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C23C, NULL, func_80080EE4 );
}

/*
================
func_8008D9EC
================
*/
s32 func_8008D9EC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C528, func_8017C6E8,
                          func_80080EE4 );
}

/*
================
func_8008DA34
================
*/
s32 func_8008DA34( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C764, func_8017C878, NULL, 4 );
}

/*
================
func_8008DA7C
================
*/
s32 func_8008DA7C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8017CBCC( ctx, unit, obj );
}

/*
================
func_8008DA9C
================
*/
s32 func_8008DA9C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017CFE8, NULL, func_80080EE4 );
}

/*
================
func_8008DADC
================
*/
s32 func_8008DADC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017D140, func_8017D2B0, NULL, 2 );
}

/*
================
func_8008DB24
================
*/
s32 func_8008DB24( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017D398, func_8017D468,
                          func_80080EE4 );
}

/*
================
func_8008DB6C
================
*/
s32 func_8008DB6C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C854, 1 );
}

/*
================
func_8008DBA4
================
*/
s32 func_8008DBA4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C874, 1 );
}

/*
================
func_8008DBDC
================
*/
s32 func_8008DBDC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CA80, 1 );
}

/*
================
func_8008DC14
================
*/
s32 func_8008DC14( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CBF4, 1 );
}

/*
================
func_8008DC4C
================
*/
s32 func_8008DC4C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CC1C, 1 );
}

/*
================
func_8008DC84
================
*/
s32 func_8008DC84( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CD74, 1 );
}

/*
================
func_8008DCBC
================
*/
s32 func_8008DCBC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007CAB8, func_8017CDA4, 0 );
}

/*
================
func_8008DCF0
================
*/
s32 func_8008DCF0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CE40, 1 );
}

/*
================
func_8008DD28
================
*/
s32 func_8008DD28( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_800A32A4, NULL, func_80080EE4 );
}

/*
================
func_8008DD68
================
*/
s32 func_8008DD68( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CF80, 1 );
}

/*
================
func_8008DDA0
================
*/
s32 func_8008DDA0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D0C0, 1 );
}

/*
================
func_8008DDD8
================
*/
s32 func_8008DDD8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_800A33B0, 1 );
}

/*
================
func_8008DE10
================
*/
s32 func_8008DE10( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C024, func_8017C168,
                          func_80080EE4 );
}

/*
================
func_8008DE58
================
*/
s32 func_8008DE58( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008CC7C( ctx, unit, obj, func_8007CBD8, func_8017C208, func_80080EE4 );
}

/*
================
func_8008DE94
================
*/
s32 func_8008DE94( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C34C, func_8017C3BC, NULL, 32 );
}

/*
================
func_8008DEDC
================
*/
s32 func_8008DEDC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C000, func_8017C258,
                          func_80080EE4 );
}

/*
================
func_8008DF24
================
*/
s32 func_8008DF24( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C2D0, func_8017C414,
                          func_80080EE4 );
}

/*
================
func_8008DF6C
================
*/
s32 func_8008DF6C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008CC7C( ctx, unit, obj, func_8007CBD8, func_8017C4AC, NULL );
}

/*
================
func_8008DFA0
================
*/
s32 func_8008DFA0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C5F0, func_8017C7EC,
                          func_80080EE4 );
}

/*
================
func_8008DFE8
================
*/
s32 func_8008DFE8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008DFF0
================
*/
s32 func_8008DFF0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008DFF8
================
*/
s32 func_8008DFF8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E000
================
*/
s32 func_8008E000( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E008
================
*/
s32 func_8008E008( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E010
================
*/
s32 func_8008E010( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E018
================
*/
s32 func_8008E018( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E020
================
*/
s32 func_8008E020( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E028
================
*/
s32 func_8008E028( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C3F8, NULL, NULL, 0 );
}

/*
================
func_8008E064

Runs handler unk_1 of D_800C98AC for the unit's command; 1 (done) when there is none
================
*/
s32 func_8008E064( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj )
{
    if ( D_800C98AC[unit->cmd->action] != NULL ) {
        if ( unit->step == 0 ) {
            func_800641E0( 0x180000 );
        }
        return D_800C98AC[unit->cmd->action]( ctx, unit, obj );
    }
    return 1;
}

/*
================
func_8008E11C
================
*/
s32 func_8008E11C( UnkObj_8008E14C *obj, s32 arg1 )
{
    return obj->unk_A38.unk_14 == arg1 || ( obj->unk_A38.unk_C & 0x1 );
}
