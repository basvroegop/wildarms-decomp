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
s32 func_800877E8( UnkCtx_80071C48 *ctx, s32 kind, s32 n, UnkEffectEntry_80087A74 *src )
{
    UnkEffect_800877E8      *rec;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     idx;
    s32                     i;

    rec = ctx->unk_711C;
    for ( idx = 0; idx < 32; idx++, rec++ ) {
        if ( rec->unk_0 != 0 ) {
            continue;
        }
        rec->unk_2 = kind;
        rec->unk_4 = n;
        for ( i = 0; i < rec->unk_4; i++, src++ ) {
            rec->unk_8[i].unk_0 = src->unk_0;
            rec->unk_8[i].unk_0 |= 0x1;
            rec->unk_8[i].unk_1 = src->unk_1;
            rec->unk_8[i].unk_3 = src->unk_3;
            if ( i != 0 ) {
                if ( ( rec->unk_8[i].unk_2 =
                           func_8006DBF8( ctx, rec->unk_8[i - 1].unk_2 - 1, rec, i ) ) == 0xFF ) {
                    return -1;
                }
            } else {
                if ( ( rec->unk_8[0].unk_2 = func_8006DBF8( ctx, 0x47, rec, 0 ) ) == 0xFF ) {
                    return -1;
                }
            }
            rec->unk_8[i].unk_4 = src->unk_4;
            rec->unk_8[i].unk_4.unk_2C = rec->unk_8[i].unk_4.unk_C;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( func_800A1778( entry, &model, &obj ) ) {
                model->unk_0 = 1;
                model->unk_1 &= ~0x1;
                model->unk_1 &= ~0x4;
                func_80026674( &model->unk_4 );
            } else {
                func_800718F0( obj, 1, -1, 0, 0, 1 );
            }
        }
        rec->unk_0 = 1;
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
void func_80087A74( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 flag )
{
    UnkUnit_80071C48        *unit;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    unit = rec->unk_408;
    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->unk_4.unk_4 ) {
                    func_8007197C( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                } else {
                    func_800719E8( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            } else {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            }
        }
    } else {
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->unk_4.unk_4 ) {
                    func_8007197C( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                } else {
                    func_800719E8( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( model->unk_0 ) {
                    if ( rec->unk_6 <= 0 ) {
                        entry->unk_0 = 0;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            } else {
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                if ( obj->unk_0 ) {
                    if ( rec->unk_6 <= 0 || !obj->unk_50.unk_16
                         || ( flag && !( D_800D2C3C[unit->unk_1D0].unk_A54 & 0x1 ) ) ) {
                        entry->unk_0 = 0;
                        obj->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
        }
    }
}

/*
================
func_80087DA8

Effect handler (this unit's D_800C9614): func_80087A74 with flag 0
================
*/
void func_80087DA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    func_80087A74( ctx, rec, 0 );
}

/*
================
func_80087DC8

Effect handler (this unit's D_800C9614): func_80087A74 with flag 1
================
*/
void func_80087DC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
void func_80087DE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_80078A7C( rec->unk_8[0].unk_2, rec->unk_8[0].unk_1 );
        model->unk_1 |= 0x1;
        func_8006CF9C( &rec->unk_8[0].unk_4, &model->unk_4 );
    } else {
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        func_800A1778( &rec->unk_8[0], &model, &obj );
        model->unk_4.unk_4.vy += rec->unk_8[0].unk_3;
        if ( rec->unk_6 <= 0 ) {
            model->unk_0 = 0;
            rec->unk_0 = 0;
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
void func_80087ED0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     idx;
    UnkEffect_800877E8      *spawn;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_800A17F0( &rec->unk_8[0], obj, rec->unk_8[0].unk_1, 0 );
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
    } else {
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        func_800A1778( &rec->unk_8[0], &model, &obj );
        if ( ( rec->unk_8[0].unk_3++ & 0xF ) == 0 ) {
            entry.unk_0 = 0;
            entry.unk_1 = rec->unk_8[0].unk_1;
            entry.unk_4.unk_C = rec->unk_8[0].unk_4.unk_2C;
            idx = func_800877E8( ctx, 2, 1, &entry );
            if ( idx >= 0 ) {
                spawn = &ctx->unk_711C[idx];
                spawn->unk_408 = rec->unk_408;
                if ( entry.unk_1 == 15 ) {
                    spawn->unk_6 = 30;
                } else {
                    spawn->unk_6 = 0x7D00;
                }
            }
        }
        if ( rec->unk_6 <= 0 ) {
            obj->unk_0 = 0;
            rec->unk_0 = 0;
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
void func_800880A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;
    s32                 done;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_800A17F0( &rec->unk_8[0], obj, rec->unk_8[0].unk_1, 1 );
        rec->unk_8[0].unk_4.unk_C.vx = 0;
        rec->unk_8[0].unk_4.unk_C.vz = 0;
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
    } else {
        func_800A1778( &rec->unk_8[0], &model, &obj );
        rec->unk_8[0].unk_4.unk_2C.vy -= 0x300;
        rec->unk_8[0].unk_4.unk_2C.vx += rec->unk_8[0].unk_4.unk_C.vx * 64;
        rec->unk_8[0].unk_4.unk_C.vx = func_80088044( rec->unk_8[0].unk_4.unk_C.vx );
        rec->unk_8[0].unk_4.unk_2C.vz += rec->unk_8[0].unk_4.unk_C.vz * 64;
        rec->unk_8[0].unk_4.unk_C.vz = func_80088044( rec->unk_8[0].unk_4.unk_C.vz );
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
        done = 0;
        if ( !( D_800D2C3C[rec->unk_408->unk_1D0].unk_A54 & 0x1 ) ) {
            done = 1;
        } else if ( rec->unk_6 < 0x7D00 ) {
            done = --rec->unk_6 == 0;
        } else if ( obj->unk_50.unk_16 == 0 ) {
            done = 1;
        }
        if ( done ) {
            obj->unk_0 = 0;
            rec->unk_0 = 0;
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
void func_8008824C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkUnit_80071C48        *unit;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;

    unit = rec->unk_408;
    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            func_800A1778( entry, &model, &obj );
            func_800A17F0( entry, obj, entry->unk_1, 1 );
            func_8007197C( &pos, unit, -0x1400 );
            entry->unk_4.unk_2C.vx =
                pos.vx + ( rsin( entry->unk_4.unk_4 ) * entry->unk_4.unk_0 / 4096 << 8 );
            entry->unk_4.unk_2C.vz =
                pos.vz + ( rcos( entry->unk_4.unk_4 ) * entry->unk_4.unk_0 / 4096 << 8 );
            func_8006CF9C( &entry->unk_4, &obj->unk_4 );
        }
    } else {
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            func_800A1778( entry, &model, &obj );
            func_8007197C( &pos, unit, -0x1400 );
            entry->unk_4.unk_4 += entry->unk_4.unk_8;
            entry->unk_4.unk_2C.vx =
                pos.vx + ( rsin( entry->unk_4.unk_4 ) * entry->unk_4.unk_0 / 4096 << 8 );
            entry->unk_4.unk_2C.vz =
                pos.vz + ( rcos( entry->unk_4.unk_4 ) * entry->unk_4.unk_0 / 4096 << 8 );
            func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            if ( obj->unk_0 ) {
                if ( rec->unk_6 <= 0 || !obj->unk_50.unk_16 ) {
                    entry->unk_0 = 0;
                    obj->unk_0 = 0;
                } else {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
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
s32 func_8008850C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *src,
                   s32 n )
{
    UnkEffectEntry_80087A74 entry;
    s32                     idx;

    idx = -1;
    if ( rec->unk_6 >= 0 && src->unk_4.unk_4 % n == 0 ) {
        entry.unk_0 = 1;
        entry.unk_1 = rec->unk_6;
        entry.unk_4.unk_C = src->unk_4.unk_2C;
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
s32 func_800885C8( UnkCtx_80071C48 *ctx )
{
    UnkEffect_800877E8  *rec;
    s32                 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_8012D7C0[i] == -1 ) {
            break;
        }
        rec = &D_800D2CDC[D_8012D7C0[i]];
        if ( rec->unk_2 < 100 ) {
            D_800C9614[rec->unk_2]( ctx, rec );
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
s32 func_80088680( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8      *rec;
    s32                     idx;

    entry.unk_0 = 0xC;
    entry.unk_1 = 0x3E;
    entry.unk_3 = 0;
    entry.unk_4.unk_4 = 1;
    entry.unk_4.unk_0 = -0x2800;
    func_8007197C( &entry.unk_4.unk_C, unit, -0x2800 );
    idx = func_800877E8( ctx, 5, 1, &entry );
    if ( idx >= 0 ) {
        rec = &ctx->unk_711C[idx];
        rec->unk_6 = 60;
        rec->unk_408 = unit;
    }
}

/*
================
func_80088728

Sets the colour unk_6DE4 to r, g, b (added to it when relative), at once or over frames
================
*/
void func_80088728( UnkCtx_80071C48 *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative )
{
    if ( relative ) {
        // all three add the red level, as retail does
        r += ctx->unk_6DE4.r;
        g += ctx->unk_6DE4.r;
        b += ctx->unk_6DE4.r;
    }
    if ( !frames ) {
        ctx->unk_6DE4.r = r;
        ctx->unk_6DE4.g = g;
        ctx->unk_6DE4.b = b;
        ctx->unk_6D64 &= ~0x2;
    } else {
        ctx->unk_6DEC.unk_1C.vx = r;
        ctx->unk_6DEC.unk_1C.vy = g;
        ctx->unk_6DEC.unk_1C.vz = b;
        ctx->unk_6DEC.unk_0 = ctx->unk_6DEC.unk_4 = frames;
        ctx->unk_6DEC.unk_C.vx = ctx->unk_6DE4.r;
        ctx->unk_6DEC.unk_C.vy = ctx->unk_6DE4.g;
        ctx->unk_6DEC.unk_C.vz = ctx->unk_6DE4.b;
        ctx->unk_6D64 |= 0x2;
    }
}

/*
================
func_800887AC

Moves the colour unk_6DE4 back to unk_6DE0 over frames, unless they are equal
================
*/
void func_800887AC( UnkCtx_80071C48 *ctx, s32 frames )
{
    if ( ctx->unk_6DE0.r != ctx->unk_6DE4.r || ctx->unk_6DE0.g != ctx->unk_6DE4.g
         || ctx->unk_6DE0.b != ctx->unk_6DE4.b ) {
        func_80088728( ctx, ctx->unk_6DE0.r, ctx->unk_6DE0.g, ctx->unk_6DE0.b, frames, 0 );
    }
}

/*
================
func_80088804

Steps the colour move of func_80088728
================
*/
void func_80088804( UnkCtx_80071C48 *ctx )
{
    s32 busy;

    if ( ctx->unk_6D64 & 0x2 ) {
        busy = func_8006C250( &ctx->unk_6DEC );
        ctx->unk_6DE4.r = ctx->unk_6DEC.unk_2C.vx;
        ctx->unk_6DE4.g = ctx->unk_6DEC.unk_2C.vy;
        ctx->unk_6DE4.b = ctx->unk_6DEC.unk_2C.vz;
        if ( !busy ) {
            ctx->unk_6D64 &= ~0x2;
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
void func_80088870( UnkCtx_80071C48 *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative,
                    s32 kind )
{
    switch ( kind ) {
    case 2:
        if ( relative ) {
            r += ctx->unk_6EE4.unk_78.m[0][2];
            g += ctx->unk_6EE4.unk_78.m[1][2];
            b += ctx->unk_6EE4.unk_78.m[2][2];
        }
        if ( frames <= 0 ) {
            ctx->unk_6EE4.unk_78.m[0][2] = r;
            ctx->unk_6EE4.unk_78.m[1][2] = g;
            ctx->unk_6EE4.unk_78.m[2][2] = b;
            if ( frames != 0 ) {
                func_800889E8( ctx, -frames, 2 );
            } else {
                ctx->unk_6EE4.unk_0 &= ~0x2;
            }
        } else {
            ctx->unk_6EE4.unk_C0.unk_1C.vx = r;
            ctx->unk_6EE4.unk_C0.unk_1C.vy = g;
            ctx->unk_6EE4.unk_C0.unk_1C.vz = b;
            ctx->unk_6EE4.unk_C0.unk_0 = ctx->unk_6EE4.unk_C0.unk_4 = frames;
            ctx->unk_6EE4.unk_C0.unk_C.vx = ctx->unk_6EE4.unk_78.m[0][2];
            ctx->unk_6EE4.unk_C0.unk_C.vy = ctx->unk_6EE4.unk_78.m[1][2];
            ctx->unk_6EE4.unk_C0.unk_C.vz = ctx->unk_6EE4.unk_78.m[2][2];
            ctx->unk_6EE4.unk_0 |= 0x2;
        }
        break;
    case 4:
        if ( relative ) {
            r += ctx->unk_6EE4.unk_B8.r;
            g += ctx->unk_6EE4.unk_B8.g;
            b += ctx->unk_6EE4.unk_B8.b;
        }
        if ( frames <= 0 ) {
            ctx->unk_6EE4.unk_B8.r = r;
            ctx->unk_6EE4.unk_B8.g = g;
            ctx->unk_6EE4.unk_B8.b = b;
            if ( frames != 0 ) {
                func_800889E8( ctx, -frames, 4 );
            } else {
                ctx->unk_6EE4.unk_0 &= ~0x4;
            }
        } else {
            ctx->unk_6EE4.unk_FC.unk_1C.vx = r;
            ctx->unk_6EE4.unk_FC.unk_1C.vy = g;
            ctx->unk_6EE4.unk_FC.unk_1C.vz = b;
            ctx->unk_6EE4.unk_FC.unk_0 = ctx->unk_6EE4.unk_FC.unk_4 = frames;
            ctx->unk_6EE4.unk_FC.unk_C.vx = ctx->unk_6EE4.unk_B8.r;
            ctx->unk_6EE4.unk_FC.unk_C.vy = ctx->unk_6EE4.unk_B8.g;
            ctx->unk_6EE4.unk_FC.unk_C.vz = ctx->unk_6EE4.unk_B8.b;
            ctx->unk_6EE4.unk_0 |= 0x4;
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
void func_800889E8( UnkCtx_80071C48 *ctx, s32 frames, s32 kinds )
{
    if ( kinds & 0x2 ) {
        if ( ctx->unk_6EE4.unk_78.m[0][2] != ctx->unk_6EE4.unk_98.m[0][2]
             || ctx->unk_6EE4.unk_78.m[1][2] != ctx->unk_6EE4.unk_98.m[1][2]
             || ctx->unk_6EE4.unk_78.m[2][2] != ctx->unk_6EE4.unk_98.m[2][2] ) {
            func_80088870( ctx, ctx->unk_6EE4.unk_98.m[0][2], ctx->unk_6EE4.unk_98.m[1][2],
                           ctx->unk_6EE4.unk_98.m[2][2], frames, 0, 2 );
        }
    }
    if ( kinds & 0x4 ) {
        if ( ctx->unk_6EE4.unk_B8.r != ctx->unk_6EE4.unk_BC.r
             || ctx->unk_6EE4.unk_B8.g != ctx->unk_6EE4.unk_BC.g
             || ctx->unk_6EE4.unk_B8.b != ctx->unk_6EE4.unk_BC.b ) {
            func_80088870( ctx, ctx->unk_6EE4.unk_BC.r, ctx->unk_6EE4.unk_BC.g,
                           ctx->unk_6EE4.unk_BC.b, frames, 0, 4 );
        }
    }
}

/*
================
func_80088AD4

Steps the colour moves of func_80088870
================
*/
void func_80088AD4( UnkCtx_80071C48 *ctx )
{
    s32 busy;

    if ( ctx->unk_6EE4.unk_0 & 0x2 ) {
        busy = func_8006C250( &ctx->unk_6EE4.unk_C0 );
        ctx->unk_6EE4.unk_78.m[0][2] = ctx->unk_6EE4.unk_C0.unk_2C.vx;
        ctx->unk_6EE4.unk_78.m[1][2] = ctx->unk_6EE4.unk_C0.unk_2C.vy;
        ctx->unk_6EE4.unk_78.m[2][2] = ctx->unk_6EE4.unk_C0.unk_2C.vz;
        if ( !busy ) {
            ctx->unk_6EE4.unk_0 &= ~0x2;
        }
    }
    if ( ctx->unk_6EE4.unk_0 & 0x4 ) {
        busy = func_8006C250( &ctx->unk_6EE4.unk_FC );
        ctx->unk_6EE4.unk_B8.r = ctx->unk_6EE4.unk_FC.unk_2C.vx;
        ctx->unk_6EE4.unk_B8.g = ctx->unk_6EE4.unk_FC.unk_2C.vy;
        ctx->unk_6EE4.unk_B8.b = ctx->unk_6EE4.unk_FC.unk_2C.vz;
        if ( !busy ) {
            ctx->unk_6EE4.unk_0 &= ~0x4;
        }
    }
}

/*
================
func_80088B88

Starts mode (0..5) with n on the record id of D_800D2C3C, run by func_80088C70
================
*/
void func_80088B88( UnkCtx_80071C48 *ctx, s32 id, s32 mode, s32 n )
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
void func_80088C70( UnkCtx_80071C48 *ctx )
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
    pos = obj->unk_0.unk_C;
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
void func_800893A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind )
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
    pos = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos, func_80071A94( unit ) );
    pos.vy += ofs->unk_2;
    func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &aim );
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

#ifdef NON_MATCHING
// NON_MATCHING (12 of 242 words): flags and the target swap $s0 and $s1, all else exact. The
// frame and register shift came from the count of frames: written as an if/else on flags & 0xFF
// (EU's code has that shape too, make eucheck: EU@cdk 5 words) it gives retail's 0x40 frame.
/*
================
func_80089688

Effect command (D_800C966C): a shot. Aims (func_800893A8, offset 1 with flag 0x800) and starts
animation 9 (10), then at the pitch's frame of D_800C964C runs act on the target and act2 on it
(flag 0x200: on its group), keeping the record's bit 0x1 of unk_A38.unk_C for flags & 0xFF frames;
after the frame counter, the end and act3; returns 1 once the bit and the counter are done
================
*/
s32 func_80089688( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    u8                  *frames;
    UnkUnit_80071C48    *target;
    UnkGroup_80071C48   *group;
    s32                 ret;
    s32                 i;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = D_800C964C[0];
    } else {
        frames = D_800C964C[1];
    }
    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( !( flags & 0x800 ) ) {
            func_800893A8( ctx, unit, 0 );
            func_8006DCA0( ctx, unit->unk_1D0, 9, 4 );
        } else {
            func_800893A8( ctx, unit, 1 );
            func_8006DCA0( ctx, unit->unk_1D0, 10, 4 );
        }
        func_80079BF8( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == frames[D_800D2888] + 1 ) {
            unit->unk_18D++;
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
                    group = &ctx->unk_64[unit->unk_128->unk_4];
                    for ( i = 0; i < group->unk_A; i++ ) {
                        act2( ctx, unit, &group->unk_1C[group->unk_C[i]], 0 );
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
            unit->unk_18D++;
            D_800D3034 = 0;
            obj->unk_A38.unk_C &= ~0x1;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            } else {
                func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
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
#else
INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80089688);
#endif

/*
================
func_80089A50

Effect command (D_800C966C): func_80089688's shot with six hits. With flag 0x200 act2 hits every
unit of the target's group once and the rest of the six at random ones, counted per unit in
D_8012D860, which func_8009DD08 gets at the end
================
*/
s32 func_80089A50( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    u8                  *frames;
    UnkUnit_80071C48    *target;
    UnkGroup_80071C48   *group;
    s32                 ret;
    s32                 i;
    s32                 k;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = D_800C964C[0];
    } else {
        frames = D_800C964C[1];
    }
    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( !( flags & 0x800 ) ) {
            func_800893A8( ctx, unit, 0 );
            func_8006DCA0( ctx, unit->unk_1D0, 9, 4 );
        } else {
            func_800893A8( ctx, unit, 1 );
            func_8006DCA0( ctx, unit->unk_1D0, 10, 4 );
        }
        func_80079BF8( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == frames[D_800D2888] + 1 ) {
            unit->unk_18D++;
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
                    group = &ctx->unk_64[unit->unk_128->unk_4];
                    for ( i = 0; i < group->unk_A; i++ ) {
                        D_8012D860[i] = 1;
                        act2( ctx, unit, &group->unk_1C[group->unk_C[i]], i );
                    }
                    for ( ; i < 6; i++ ) {
                        k = rand() % group->unk_A;
                        D_8012D860[k]++;
                        act2( ctx, unit, &group->unk_1C[group->unk_C[k]], i );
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
            unit->unk_18D++;
            D_800D3034 = 0;
            obj->unk_A38.unk_C &= ~0x1;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            } else {
                func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            if ( flags & 0x200 ) {
                group = &ctx->unk_64[unit->unk_128->unk_4];
                for ( i = 0; i < group->unk_A; i++ ) {
                    func_8009DD08( ctx, group->unk_C[i], D_8012D860[i] );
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
s32 func_80089F54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    UnkGroup_80071C48   *group;
    s32                 i;
    s32                 done;

    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        if ( act2 != NULL ) {
            D_8012D860[0] = 1;
            unit->unk_18D++;
            func_800641E0( 0x180000 );
            func_80079BF8( ctx, unit, 0x40 );
            if ( flags & 0x200 ) {
                group = &ctx->unk_64[unit->unk_128->unk_4];
                for ( i = 0; i < group->unk_A; i++ ) {
                    act2( ctx, unit, &group->unk_1C[group->unk_C[i]], 0 );
                }
            } else {
                act2( ctx, unit, target, 0 );
            }
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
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
s32 func_8008A158( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    s32                 done;

    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006DCA0( ctx, unit->unk_1D0, 12, 4 );
        func_80079BF8( ctx, unit, 0x40 );
        func_800641E0( 0x180000 );
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800D288C[0] ) {
            unit->unk_18D++;
            act2( ctx, unit, target, 0 );
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            } else {
                func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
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
s32 func_8008A320( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    s32                 done;

    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        if ( func_8007BD28( ctx ) == 0 ) {
            unit->unk_18D++;
            func_8006D158( &unit->unk_194, unit->unk_104 + target->unk_104 );
            func_8006DCA0( ctx, unit->unk_1D0, 11, 4 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800C965C[0] ) {
            unit->unk_18D++;
            unit->unk_194.unk_4 = unit->unk_194.unk_0 = ( D_800C965C[1] - D_800C965C[0] ) * 3 / 2;
            unit->unk_194.unk_8 = 0xE0;
            func_80079BF8( ctx, unit, 0x40 );
            func_8017CE20( ctx, unit );
            func_800641E0( 0x180000 );
        }
        break;
    case 2:
        func_8006C37C( &unit->unk_194 );
        if ( obj->unk_A38.unk_14 == D_800C965C[1] ) {
            unit->unk_18D++;
            func_8017CEB0( ctx, unit, target );
            func_8017CFD0( ctx, unit );
        }
        break;
    case 3:
        if ( obj->unk_A38.unk_14 == D_800C965C[2] ) {
            unit->unk_18D++;
            func_8006CF68( &unit->unk_194, &unit->unk_158 );
            unit->unk_194.unk_C = unit->unk_194.unk_2C;
            unit->unk_194.unk_4 = unit->unk_194.unk_0 = ( D_800C965C[3] - D_800C965C[2] ) * 3 / 2;
            unit->unk_194.unk_8 = 0xE0;
        }
        break;
    case 4:
        func_8006C37C( &unit->unk_194 );
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            if ( flags & 0x2000 ) {
                func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            } else {
                func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_8009DD08( ctx, -1, 1 );
            func_8009D8F8( ctx );
        }
        break;
    case 5:
        func_8006C37C( &unit->unk_194 );
        if ( obj->unk_A38.unk_C & 0x1 ) {
            func_800887AC( ctx, 8 );
            done = 2;
            unit->unk_18D++;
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
s32 func_8008A670( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return D_800C966C[unit->unk_128->unk_1].unk_0( ctx, unit, obj,
                                                   D_800C966C[unit->unk_128->unk_1].unk_4,
                                                   D_800C966C[unit->unk_128->unk_1].unk_8,
                                                   D_800C966C[unit->unk_128->unk_1].unk_C,
                                                   D_800C966C[unit->unk_128->unk_1].unk_10 );
}

/*
================
func_8008A738

Effect command (D_800C976C): the unit's attack. Starts animation 1, then steps it through the
frames of D_800C970C (moving to the target and back), then waits for the
frame counter and for the record's bit 0x1 of unk_A38.unk_C, and returns 2 when the fade is started
================
*/
s32 func_8008A738( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    s32                 ret;

    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800C970C[0] ) {
            unit->unk_18D++;
            unit->unk_194.unk_0 = ( D_800C970C[2] - D_800C970C[0] ) * 3 / 2;
            unit->unk_194.unk_4 = unit->unk_194.unk_0;
            func_8007BEAC( ctx, unit );
            func_8007BF20( ctx, unit );
            func_8007BFCC( ctx, unit );
            func_8007C06C( ctx, unit, target );
        }
        break;
    case 2:
        func_8006C250( &unit->unk_194 );
        if ( obj->unk_A38.unk_14 == D_800C970C[1] ) {
            unit->unk_18D++;
            func_8007C06C( ctx, unit, target );
            func_800641E0( 0x180000 );
            func_8006DCA0( ctx, unit->unk_1D0, -1, 1 );
            func_8017CC44( ctx, target );
        }
        if ( func_8007BD34( ctx, unit->unk_194.unk_4, unit->unk_194.unk_0 ) ) {
            func_8007BE14( ctx, unit, target );
        }
        break;
    case 3:
        func_8006C250( &unit->unk_194 );
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, -1, 4 );
            func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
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
            unit->unk_18D++;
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
s32 func_8008AA74( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    s32                 ret;

    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            unit->unk_18D++;
            func_80079BF8( ctx, unit, 0x40 );
            func_8017CFC8( ctx, unit );
            func_800641E0( 0x180000 );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
        }
        break;
    case 2:
        if ( obj->unk_A38.unk_14 == D_800C9718[0] ) {
            unit->unk_18D++;
            unit->unk_194.unk_0 = ( D_800C9718[2] - D_800C9718[0] ) * 3 / 2;
            unit->unk_194.unk_4 = unit->unk_194.unk_0;
            D_800D2AD0 = 0;
            D_800D2AD4 = unit->unk_194.unk_0;
        }
        break;
    case 3:
        func_8006C250( &unit->unk_194 );
        unit->unk_194.unk_2C.vy = unit->unk_194.unk_C.vy
                                   - ( rsin( 0x800 / D_800D2AD4 * ++D_800D2AD0 ) << 8 ) / 10;
        if ( unit->unk_194.unk_2C.vy > 0 ) {
            unit->unk_194.unk_2C.vy = 0;
        }
        if ( obj->unk_A38.unk_14 == D_800C9718[1] ) {
            unit->unk_18D++;
            func_8017D040( ctx, unit, target );
            obj->unk_A38.unk_C |= 0x1;
        }
        break;
    case 4:
        func_8006C250( &unit->unk_194 );
        D_800D2AD0++;
        if ( unit->unk_194.unk_2C.vy > 0 ) {
            unit->unk_194.unk_2C.vy = 0;
        }
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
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
            unit->unk_18D++;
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
s32 func_8008AE00( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    s32                 done;

    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, 8, 4 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            unit->unk_18D++;
            func_8017D214( ctx, unit, target );
            func_800641E0( 0x180000 );
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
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

#ifdef NON_MATCHING
// NON_MATCHING: register wall, 14 words. Same calls, branches and frame; three times retail
// loads the command's group (unk_128->unk_4) into $a0 where GCC here takes $v0/$v1 (the target
// at the top, the two group loops). A cmd local, the group spelling and the order of the
// D_800D3050 stores tried.
// Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8,
// u8; func_8007E340 closed with a u8 flag): none closer than the base
/*
================
func_8008AF94

Effect command (D_800C976C): animation 10 (11 with flag 0x8) to frame D_800D2894[0], a fade,
act on the target (flag 0x2: on its group), then after the frame counter the command's end
(flag 0x4: for no one, the target saved in D_800D3050/D_800D303C; flag 0x200: act3 on the group);
returns 2 once the record's bit 0x1 of unk_A38.unk_C is set
================
*/
s32 func_8008AF94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    UnkGroup_80071C48   *group;
    s32                 ret;
    s32                 i;

    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        if ( !func_8007BD28( ctx ) ) {
            unit->unk_18D++;
            if ( !( flags & 0x8 ) ) {
                func_8006DCA0( ctx, unit->unk_1D0, 10, 4 );
            } else {
                func_8006DCA0( ctx, unit->unk_1D0, 11, 4 );
            }
            func_80079BF8( ctx, unit, 0x40 );
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800D2894[0] ) {
            unit->unk_18D++;
        }
        break;
    case 2:
        unit->unk_18D++;
        if ( ( unit->unk_128->unk_1 & 0xF ) != 1 ) {
            func_80088728( ctx, -0x40, -0x40, -0x40, 0, 1 );
        }
        break;
    case 3:
        unit->unk_18D++;
        if ( flags & 0x2 ) {
            group = &ctx->unk_64[unit->unk_128->unk_4];
            for ( i = 0; i < group->unk_A; i++ ) {
                act( ctx, unit, &group->unk_1C[group->unk_C[i]], 0 );
            }
        } else {
            act( ctx, unit, target, 0 );
        }
        func_800641E0( 0x180000 );
        break;
    case 4:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            if ( flags & 0x4 ) {
                D_800D3050 = unit->unk_128->unk_4;
                D_800D303C = unit->unk_128->unk_6;
                unit->unk_128->unk_4 = -1;
                unit->unk_128->unk_6 = -1;
                func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
                func_8009EBE8( ctx );
            } else if ( flags & 0x200 ) {
                if ( flags & 0x40 ) {
                    func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
                } else {
                    func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
                }
                func_8009EBE8( ctx );
                if ( act3 != NULL ) {
                    group = &ctx->unk_64[unit->unk_128->unk_4];
                    for ( i = 0; i < group->unk_A; i++ ) {
                        act3( ctx, unit, &group->unk_1C[group->unk_C[i]], 0 );
                    }
                }
            } else {
                if ( flags & 0x40 ) {
                    func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
                } else {
                    func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
                }
                func_8009EBE8( ctx );
            }
        }
        break;
    case 5:
        if ( unit->unk_128->unk_3 != 0 ) {
            if ( D_80104C88.unk_0 != 0 ) {
                break;
            }
            func_8007001C( ctx, unit );
        }
        unit->unk_18D++;
        // fall through
    case 6:
        if ( D_800D3034 <= 0 ) {
            obj->unk_A38.unk_C &= ~0x1;
            func_800887AC( ctx, 8 );
            func_800889E8( ctx, 8, 6 );
            func_80079FE4( ctx, 0x20 );
            unit->unk_18D++;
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
#else
INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008AF94);
#endif

#ifdef NON_MATCHING
// (2026-12-02, lane 14) frames for flag 0x10 as an if/else: same US bytes, and EU (make eucheck)
// goes from 140 words off to the same 2 words as US, so the remaining wall is in both builds.
// NON_MATCHING: 3 words, the schedule of the step-0 loop's set-up only (retail loads the -1 into
// $a0 before i = 7, here after: the -1 is the first insn of the join block, which the then-arm's
// j steals into its delay slot; for/do/while forms, for ( i = 8; --i >= 0; ), the place of i = 7
// and the loop before the increment tried; the permuter closes it only with a local set to -1
// before unit->unk_18D++, a fakematch)
// Sweep 2 (2026-12-02): the clear loop counting up with D_800DCCC8[7 - i] (GCC does not reverse it;
// worse, 4105 against 2730). The -1 and i = 7 are independent leaves of the join block, so sched
// keeps their RTL order: the -1 must have been set before i = 7, which the loop's hoisting does not
// give (loop.c puts moved constants right before the loop, after the init)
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
s32 func_8008B468( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 )
{
    UnkUnit_80071C48    *target;
    UnkGroup_80071C48   *grp;
    s32                 *frames;
    s32                 group;
    s32                 slot;
    s32                 i;
    s32                 ret;

    ret = 0;
    if ( flags & 0x10 ) {
        if ( unit->unk_18D < 5 ) {
            frames = D_800C9724[1];
        } else {
            frames = D_800C9724[2];
        }
    } else {
        frames = D_800C9724[0];
    }
    group = unit->unk_128->unk_4;
    slot = unit->unk_128->unk_6;
    target = &ctx->unk_64[group].unk_1C[slot];
    switch ( unit->unk_18D ) {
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
            unit->unk_18D++;
            for ( i = 7; i >= 0; i-- ) {
                D_800DCCC8[i] = -1;
            }
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
            if ( flags & 0x20 ) {
                func_8009E300( ctx, 0 );
            }
            if ( act2 == NULL ) {
                unit->unk_18D++;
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
            unit->unk_18D++;
        }
        break;
    case 2:
        if ( obj->unk_A38.unk_14 == frames[0] ) {
            unit->unk_18D++;
            obj->unk_A38.unk_C &= ~0x1;
            unit->unk_194.unk_4 = unit->unk_194.unk_0 = ( frames[2] - frames[0] ) * 3 / 2;
            if ( flags & 0x100 ) {
                unit->unk_194.unk_1C.vz -= func_80071AE8( unit );
            }
        }
        if ( ( flags & 0x80 ) && func_8007BD34( ctx, unit->unk_194.unk_4, unit->unk_194.unk_0 ) ) {
            func_8007BE14( ctx, unit, target );
        }
        break;
    case 3:
        func_8006C250( &unit->unk_194 );
        if ( obj->unk_A38.unk_14 == frames[unit->unk_18D - 2] ) {
            if ( flags & 0x10 ) {
                func_800641E0( 0x1F );
                if ( func_8009EA30( ctx, 0 ) ) {
                    func_8006DCA0( ctx, unit->unk_1D0, 12, 4 );
                    unit->unk_18D++;
                } else {
                    obj->unk_A38.unk_C |= 0x1;
                    unit->unk_18D = 5;
                    break;
                }
            } else {
                obj->unk_A38.unk_C |= 0x1;
                unit->unk_18D = 5;
            }
            if ( flags & 0x2 ) {
                grp = &ctx->unk_64[group];
                for ( i = 0; i < grp->unk_A; i++ ) {
                    target = &grp->unk_1C[grp->unk_C[i]];
                    D_800DCCC8[i] = grp->unk_C[i];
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
        if ( ( flags & 0x80 ) && func_8007BD34( ctx, unit->unk_194.unk_4, unit->unk_194.unk_0 ) ) {
            func_8007BE14( ctx, unit, target );
        }
        break;
    case 4:
        if ( obj->unk_A38.unk_14 == frames[0] || obj->unk_A38.unk_14 == frames[1] ) {
            func_800641E0( 0x1F );
        }
        if ( obj->unk_A38.unk_C & 0x1 ) {
            if ( func_8009EA30( ctx, 1 ) ) {
                func_8006DCA0( ctx, unit->unk_1D0, 12, 4 );
                act( ctx, unit, target, 0 );
            } else {
                unit->unk_18D++;
            }
        }
        break;
    case 5:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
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
        func_8006C250( &unit->unk_194 );
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            if ( flags & 0x4 ) {
                D_800D3050 = unit->unk_128->unk_4;
                D_800D303C = unit->unk_128->unk_6;
                unit->unk_128->unk_4 = -1;
                unit->unk_128->unk_6 = -1;
                if ( flags & 0x40 ) {
                    func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
                } else {
                    func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
                }
            } else if ( flags & 0x40 ) {
                func_80080F24( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            } else {
                func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_8009EBE8( ctx );
        }
        break;
    case 7:
        if ( unit->unk_128->unk_3 != 0 ) {
            if ( D_80104C88.unk_0 != 0 ) {
                break;
            }
            func_8007001C( ctx, unit );
        }
        unit->unk_18D++;
    case 8:
        if ( D_800D3034 <= 0 ) {
            obj->unk_A38.unk_C &= ~0x1;
            func_800887AC( ctx, 8 );
            func_800889E8( ctx, 8, 6 );
            func_80079FE4( ctx, 0x20 );
            unit->unk_18D++;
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
#else
INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008B468);
#endif

/*
================
func_8008BB90

Runs entry unk_1 of D_800C976C for the unit's command
================
*/
s32 func_8008BB90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return D_800C976C[unit->unk_128->unk_1].unk_0( ctx, unit, obj,
                                                   D_800C976C[unit->unk_128->unk_1].unk_4,
                                                   D_800C976C[unit->unk_128->unk_1].unk_8,
                                                   D_800C976C[unit->unk_128->unk_1].unk_C,
                                                   D_800C976C[unit->unk_128->unk_1].unk_10 );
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

#ifdef NON_MATCHING
// (2026-12-02, lane 14) the loop variables declared per case block, as in func_8008CC7C (450 ->
// 408 words).
// NON_MATCHING: the register wall of func_8008CC7C (frame 0x70 here, 0x58 in retail: GCC here
// gives act a saved register and spills the loop bounds, retail reads act from its incoming
// slot). The code after the frame is not verified.
/*
================
func_8008BC8C

Command driver: func_8008CC7C with func_80081E2C on each live target, and actAll after the
first frame wait on the targets func_800705D0 did not list
================
*/
s32 func_8008BC8C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, UnkActFn_8008E25C actAll,
                   UnkSlotFn_8008E25C slotFn )
{
    UnkUnit_80071C48    *target;
    s32                 ret;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0: {
        s32                 i;
        s32                 first;
        s32                 end;
        s32                 group;
        s32                 j;
        s32                 slot;
        s32                 n;

        unit->unk_18D++;
        func_8008BC58();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->unk_128->unk_6 < 0 ) {
            first = unit->unk_128->unk_4;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->unk_50;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
                    slot = ctx->unk_64[group].unk_C[j];
                    target = &ctx->unk_64[group].unk_1C[slot];
                    if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                        func_800A3060( ctx, unit, target );
                        D_80104458[n].unk_0 = unit;
                        D_80104458[n].unk_4 = target;
                        target->unk_100 |= 0x40;
                    }
                    if ( target->unk_C != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        func_80081E2C( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
            if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[0].unk_0 = unit;
                D_80104458[0].unk_4 = target;
                target->unk_100 |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
            func_80081E2C( ctx, target );
        }
        break;
    }
    case 1:
        if ( D_800D3034 <= 0 ) {
            s32                 i;
            s32                 first;
            s32                 end;
            s32                 group;
            s32                 j;
            s32                 slot;
            s32                 n;

            D_800D3034 = 0;
            unit->unk_18D++;
            n = 0;
            if ( unit->unk_128->unk_6 < 0 ) {
                first = unit->unk_128->unk_4;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->unk_50;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                    for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
                        slot = ctx->unk_64[group].unk_C[j];
                        target = &ctx->unk_64[group].unk_1C[slot];
                        if ( D_80104458[n].unk_4 == NULL && target->unk_C != 0
                             && !func_800705D0( target->unk_1D, 17 )
                             && !func_800705D0( target->unk_F5, 14 ) && actAll != NULL ) {
                            actAll( ctx, unit, target );
                        }
                    }
                }
            } else {
                target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
                if ( D_80104458[0].unk_4 == NULL && !func_800705D0( target->unk_1D, 17 )
                     && !func_800705D0( target->unk_F5, 14 ) && actAll != NULL ) {
                    actAll( ctx, unit, target );
                }
            }
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            s32                 i;
            s32                 first;
            s32                 end;
            s32                 group;
            s32                 j;
            s32                 slot;
            s32                 n;

            D_800D3034 = 0;
            n = 0;
            if ( unit->unk_128->unk_6 < 0 ) {
                first = unit->unk_128->unk_4;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->unk_50;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                    for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
                        slot = ctx->unk_64[group].unk_C[j];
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
                slotFn( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_8004A4E4( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008BC8C);
#endif

/*
================
func_8008C35C
================
*/
void func_8008C35C( UnkCtx_80071C48 *ctx )
{
    D_800D2DF4.unk_6 = 16;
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
void func_8008C3B0( UnkCtx_80071C48 *ctx )
{
    s32 i;

    for ( i = 0; i < ctx->unk_64[4].unk_A; i++ ) {
        func_8008086C( ctx, &ctx->unk_64[4].unk_1C[ctx->unk_64[4].unk_C[i]] );
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: the register wall of func_8008CC7C and func_8008BC8C (same calls, cases and loop
// nest). Retail gives flags $s3 and reads act, actAll and act2 from their incoming stack slots
// into $t0 at each use (so the actAll and act2 calls of step 1 share one tail by cross-jumping),
// with end spilled to 0x18; GCC here keeps act2 in $s6 (frame 0x60, retail 0x68). Also open: on
// the single-target path of step 1 retail tests group == 4 with group never set there (a BUG,
// kept as in retail)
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
s32 func_8008C438( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, UnkActFn_8008E25C actAll,
                   UnkActFn_8008E25C act2, s32 flags )
{
    UnkUnit_80071C48    *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;
    s32                 n;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8008BC58();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->unk_128->unk_6 < 0 ) {
            first = unit->unk_128->unk_4;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->unk_50;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
                    slot = ctx->unk_64[group].unk_C[j];
                    target = &ctx->unk_64[group].unk_1C[slot];
                    D_800D2ADC[n] = func_800705D0( target->unk_1D, 32 );
                    if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                        func_800A3060( ctx, unit, target );
                        D_80104458[n].unk_0 = unit;
                        D_80104458[n].unk_4 = target;
                        target->unk_100 |= 0x40;
                    }
                    if ( target->unk_C != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        func_80081E2C( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
            D_800D2ADC[0] = func_800705D0( target->unk_1D, 32 );
            if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[0].unk_0 = unit;
                D_80104458[0].unk_4 = target;
                target->unk_100 |= 0x40;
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
            unit->unk_18D++;
            D_800D2AD8 = 0;
            func_8004A4E4( ctx );
            n = 0;
            if ( unit->unk_128->unk_6 < 0 ) {
                first = unit->unk_128->unk_4;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->unk_50;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                    for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
                        slot = ctx->unk_64[group].unk_C[j];
                        target = &ctx->unk_64[group].unk_1C[slot];
                        if ( D_80104458[n].unk_4 == NULL && target->unk_C != 0 ) {
                            if ( func_800705D0( target->unk_1D, flags ) || flags == 0 ) {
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
                target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
                if ( D_80104458[0].unk_4 == NULL ) {
                    if ( func_800705D0( target->unk_1D, flags ) || flags == 0 ) {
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
            unit->unk_18D++;
            if ( D_800D2AD8 != 0 && func_800705D0( ctx->unk_25EC.unk_0, 0 ) ) {
                unit->unk_18D++;
                func_8008C35C( ctx );
            }
        }
        break;
    case 3:
        if ( D_80104C88.unk_0 == 0 ) {
            n = 0;
            if ( unit->unk_128->unk_6 < 0 ) {
                first = unit->unk_128->unk_4;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->unk_50;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                    for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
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
#else
INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008C438);
#endif

#ifdef NON_MATCHING
// (2026-12-02, lane 14) the loop variables declared per case block: end then gets $fp and the
// frame shrinks (298 -> 255 words, frame 0x58 against 0x50, ctx in $s3 as retail); slot read
// before the test as retail does. Left: in step 1 GCC strength-reduces &ctx->unk_54[i] into its
// own register (cc1 -dL: "giv ... reduced", 62 vs 60 insns in the outer loop), which spills end
// to 0x18; retail recomputes it, so its step-1 loop has at least 63 insns (source not found).
// NON_MATCHING: register wall (allocation). Same calls, branches and stack use of ret; GCC here
// keeps act in a saved register and spills end and slotFn (frame 0x68), where retail keeps end in
// $fp and slotFn in $s4 and reads act from its incoming slot each time (frame 0x50). Declaration
// orders (41 permutations), the slot local and the place of n = 0 tried.
/*
================
func_8008CC7C

Command driver: runs start and act on the command's target (no slot: on every live unit of the
groups), listing in D_80104458 each target func_800705D0 finds with bit 23 (func_800A3060, once
per unit); then, after the frame counter, runs func_80081C1C on the listed ones and slotFn on
the others
================
*/
s32 func_8008CC7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, UnkSlotFn_8008E25C slotFn )
{
    UnkUnit_80071C48    *target;
    s32                 ret;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0: {
        s32             i;
        s32             first;
        s32             end;
        s32             group;
        s32             j;
        s32             n;

        unit->unk_18D++;
        func_8008BC58();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->unk_128->unk_6 < 0 ) {
            first = unit->unk_128->unk_4;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->unk_50;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
                    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[ctx->unk_64[group].unk_C[j]];
                    if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                        func_800A3060( ctx, unit, target );
                        D_80104458[n].unk_0 = unit;
                        D_80104458[n].unk_4 = target;
                        target->unk_100 |= 0x40;
                    }
                    if ( target->unk_C != 0 && act != NULL ) {
                        act( ctx, unit, target );
                    }
                }
            }
        } else {
            target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
            if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[0].unk_0 = unit;
                D_80104458[0].unk_4 = target;
                target->unk_100 |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
        }
        break;
    }
    case 1:
        if ( D_800D3034 <= 0 ) {
            s32                 i;
            s32                 slot;
            s32                 first;
            s32                 end;
            s32                 group;
            s32                 j;
            s32                 n;

            D_800D3034 = 0;
            n = 0;
            if ( unit->unk_128->unk_6 < 0 ) {
                first = unit->unk_128->unk_4;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->unk_50;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                    for ( j = 0; j < ctx->unk_64[group].unk_A; j++, n++ ) {
                        slot = ctx->unk_64[group].unk_C[j];
                        if ( D_80104458[n].unk_4 == NULL ) {
                            if ( slotFn != NULL ) {
                                slotFn( ctx, group, slot );
                            }
                        } else {
                            func_80081C1C( ctx, D_80104458[n].unk_0, D_80104458[n].unk_4 );
                        }
                    }
                }
            } else if ( D_80104458[0].unk_4 != NULL ) {
                func_80081C1C( ctx, D_80104458[0].unk_0, D_80104458[0].unk_4 );
            } else if ( slotFn != NULL ) {
                slotFn( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_8004A4E4( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008CC7C);
#endif

/*
================
func_8008D10C

Command driver: runs start, then act on the command's target (with all and no slot: on every
live unit of the groups, or every unit for command 0x47), then waits for the frame counter
(func_8004A4E4) and for D_80104C88
================
*/
s32 func_8008D10C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, s32 all )
{
    UnkUnit_80071C48    *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( start != NULL ) {
            start( ctx, unit );
        }
        if ( unit->unk_128->unk_6 < 0 && all ) {
            first = unit->unk_128->unk_4;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->unk_50;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_54[i] : unit->unk_128->unk_4;
                for ( j = 0; j < ctx->unk_64[group].unk_A; j++ ) {
                    slot = ctx->unk_64[group].unk_C[j];
                    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[slot];
                    if ( ( target->unk_C != 0 || unit->unk_128->unk_1 == 0x47 ) && act != NULL ) {
                        act( ctx, unit, target );
                    }
                }
            }
        } else {
            target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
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
s32 func_8008D3C8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C848, 1 );
}

/*
================
func_8008D400
================
*/
s32 func_8008D400( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C8E8, 1 );
}

/*
================
func_8008D438
================
*/
s32 func_8008D438( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C988, 1 );
}

/*
================
func_8008D470
================
*/
s32 func_8008D470( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkUnit_80071C48    *target;
    s32                 ret;

    target = &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6];
    ret = func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C9A8, 1 );
    if ( ret && target->unk_C && !func_8004A45C( ctx, unit ) ) {
        D_800D2C3C[target->unk_1D0].unk_A54 |= 0x2;
    }
    return ret;
}

/*
================
func_8008D574
================
*/
s32 func_8008D574( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CC30, 1 );
}

/*
================
func_8008D5AC
================
*/
s32 func_8008D5AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CC50, 1 );
}

/*
================
func_8008D5E4
================
*/
s32 func_8008D5E4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007CBD8, func_800A3170, 0 );
}

/*
================
func_8008D618
================
*/
s32 func_8008D618( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007CAB8, func_8017CC98, 0 );
}

/*
================
func_8008D64C
================
*/
s32 func_8008D64C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8017CFD4( ctx, unit, obj );
}

/*
================
func_8008D66C
================
*/
s32 func_8008D66C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D368, 1 );
}

/*
================
func_8008D6A4
================
*/
s32 func_8008D6A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D3E8, 1 );
}

/*
================
func_8008D6DC
================
*/
s32 func_8008D6DC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D408, 1 );
}

/*
================
func_8008D714
================
*/
s32 func_8008D714( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D4FC, 1 );
}

/*
================
func_8008D74C
================
*/
s32 func_8008D74C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C1F0, func_8017C354,
                          func_80080EE4 );
}

/*
================
func_8008D794
================
*/
s32 func_8008D794( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C3D0, NULL, NULL, 0 );
}

/*
================
func_8008D7D0
================
*/
s32 func_8008D7D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C3F8, NULL, NULL, 0 );
}

/*
================
func_8008D80C
================
*/
s32 func_8008D80C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C420, func_8017C4D8,
                          func_8017C634, 8 );
}

/*
================
func_8008D85C
================
*/
s32 func_8008D85C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8017C6F4( ctx, unit, obj );
}

/*
================
func_8008D87C
================
*/
s32 func_8008D87C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017CC60, func_8017CE90,
                          func_80080EE4 );
}

/*
================
func_8008D8C4
================
*/
s32 func_8008D8C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D564, func_8017CF28, func_8017CF98, NULL, 0 );
}

/*
================
func_8008D908
================
*/
s32 func_8008D908( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8017D1D8( ctx, unit, obj );
}

/*
================
func_8008D928
================
*/
s32 func_8008D928( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        func_8017C054( ctx, unit, unit );
    }
    return func_8008C438( ctx, unit, obj, func_8007D5B8, NULL, func_8017C07C, NULL, 7 );
}

/*
================
func_8008D9AC
================
*/
s32 func_8008D9AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C23C, NULL, func_80080EE4 );
}

/*
================
func_8008D9EC
================
*/
s32 func_8008D9EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C528, func_8017C6E8,
                          func_80080EE4 );
}

/*
================
func_8008DA34
================
*/
s32 func_8008DA34( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C764, func_8017C878, NULL, 4 );
}

/*
================
func_8008DA7C
================
*/
s32 func_8008DA7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8017CBCC( ctx, unit, obj );
}

/*
================
func_8008DA9C
================
*/
s32 func_8008DA9C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017CFE8, NULL, func_80080EE4 );
}

/*
================
func_8008DADC
================
*/
s32 func_8008DADC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017D140, func_8017D2B0, NULL, 2 );
}

/*
================
func_8008DB24
================
*/
s32 func_8008DB24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017D398, func_8017D468,
                          func_80080EE4 );
}

/*
================
func_8008DB6C
================
*/
s32 func_8008DB6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C854, 1 );
}

/*
================
func_8008DBA4
================
*/
s32 func_8008DBA4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017C874, 1 );
}

/*
================
func_8008DBDC
================
*/
s32 func_8008DBDC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CA80, 1 );
}

/*
================
func_8008DC14
================
*/
s32 func_8008DC14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CBF4, 1 );
}

/*
================
func_8008DC4C
================
*/
s32 func_8008DC4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CC1C, 1 );
}

/*
================
func_8008DC84
================
*/
s32 func_8008DC84( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CD74, 1 );
}

/*
================
func_8008DCBC
================
*/
s32 func_8008DCBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007CAB8, func_8017CDA4, 0 );
}

/*
================
func_8008DCF0
================
*/
s32 func_8008DCF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CE40, 1 );
}

/*
================
func_8008DD28
================
*/
s32 func_8008DD28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_800A32A4, NULL, func_80080EE4 );
}

/*
================
func_8008DD68
================
*/
s32 func_8008DD68( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017CF80, 1 );
}

/*
================
func_8008DDA0
================
*/
s32 func_8008DDA0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_8017D0C0, 1 );
}

/*
================
func_8008DDD8
================
*/
s32 func_8008DDD8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008D10C( ctx, unit, obj, func_8007D564, func_800A33B0, 1 );
}

/*
================
func_8008DE10
================
*/
s32 func_8008DE10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C024, func_8017C168,
                          func_80080EE4 );
}

/*
================
func_8008DE58
================
*/
s32 func_8008DE58( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008CC7C( ctx, unit, obj, func_8007CBD8, func_8017C208, func_80080EE4 );
}

/*
================
func_8008DE94
================
*/
s32 func_8008DE94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C34C, func_8017C3BC, NULL, 32 );
}

/*
================
func_8008DEDC
================
*/
s32 func_8008DEDC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C000, func_8017C258,
                          func_80080EE4 );
}

/*
================
func_8008DF24
================
*/
s32 func_8008DF24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C2D0, func_8017C414,
                          func_80080EE4 );
}

/*
================
func_8008DF6C
================
*/
s32 func_8008DF6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008CC7C( ctx, unit, obj, func_8007CBD8, func_8017C4AC, NULL );
}

/*
================
func_8008DFA0
================
*/
s32 func_8008DFA0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008BC8C( ctx, unit, obj, func_8007D5B8, func_8017C5F0, func_8017C7EC,
                          func_80080EE4 );
}

/*
================
func_8008DFE8
================
*/
s32 func_8008DFE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008DFF0
================
*/
s32 func_8008DFF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008DFF8
================
*/
s32 func_8008DFF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E000
================
*/
s32 func_8008E000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E008
================
*/
s32 func_8008E008( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E010
================
*/
s32 func_8008E010( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E018
================
*/
s32 func_8008E018( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E020
================
*/
s32 func_8008E020( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return 1;
}

/*
================
func_8008E028
================
*/
s32 func_8008E028( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008C438( ctx, unit, obj, func_8007D5B8, func_8017C3F8, NULL, NULL, 0 );
}

/*
================
func_8008E064

Runs handler unk_1 of D_800C98AC for the unit's command; 1 (done) when there is none
================
*/
s32 func_8008E064( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( D_800C98AC[unit->unk_128->unk_1] != NULL ) {
        if ( unit->unk_18D == 0 ) {
            func_800641E0( 0x180000 );
        }
        return D_800C98AC[unit->unk_128->unk_1]( ctx, unit, obj );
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
