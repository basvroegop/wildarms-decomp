// 1C.c -- BIN\CDGD.BIN entry 2, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd02/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C610

Sets up the camera moves
================
*/
void func_8017C610( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x3B000;
    ctx->unk_7048.unk_2C.vy = -0x12C00;
    ctx->unk_7048.unk_2C.vz = 0x4A000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0xA000;
    ctx->unk_7084.unk_2C.vy = -0xA800;
    ctx->unk_7084.unk_2C.vz = -0xFA00;
    ctx->unk_710A = 0;
}

/*
================
func_8017C660

Sets up the camera moves
================
*/
void func_8017C660( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x3C000;
    ctx->unk_7048.unk_2C.vy = -0x3400;
    ctx->unk_7048.unk_2C.vz = 0x4A000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x15800;
    ctx->unk_7084.unk_2C.vz = -0x6A00;
    ctx->unk_710A = 0;
}

/*
================
func_8017C6A4

Sets up the camera moves
================
*/
void func_8017C6A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x13400;
    ctx->unk_7048.unk_2C.vy = -0x8400;
    ctx->unk_7048.unk_2C.vz = 0x12700;
    ctx->unk_7048.unk_1C.vx = 0x22C00;
    ctx->unk_7048.unk_1C.vy = -0x8400;
    ctx->unk_7048.unk_1C.vz = 0x12700;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = (( unit->unk_10 - 0x30 ) << 8);
    ctx->unk_7084.unk_2C.vz = ((unit->unk_14 + 0xAA) << 8);
    ctx->unk_710A = 0;
}

/*
================
func_8017C730

Sets up the camera moves
================
*/
void func_8017C730( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x3F000;
    ctx->unk_7048.unk_2C.vy = -0x2C00;
    ctx->unk_7048.unk_2C.vz = 0x19000;
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0xC800;
    ctx->unk_7048.unk_1C.vz = -0x64000;
    ctx->unk_7048.unk_0 = 48;
    ctx->unk_7048.unk_4 = 48;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C7B8

Sets up the camera moves
================
*/
void func_8017C7B8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x73600;
    ctx->unk_7048.unk_1C.vy = -0x1B400;
    ctx->unk_7048.unk_1C.vz = -0x35900;
    ctx->unk_7048.unk_0 = 96;
    ctx->unk_7048.unk_4 = 96;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xB400;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 64;
    ctx->unk_7084.unk_4 = 64;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C820

Sets up the camera moves
================
*/
void func_8017C820( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C854

Sets up the camera moves
================
*/
void func_8017C854( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_2C.vx = 0x46000;
    ctx->unk_7048.unk_2C.vy = -0x2A800;
    ctx->unk_7048.unk_2C.vz = -0x4E000;
    ctx->unk_7108 = 0;
}

/*
================
func_8017C880

Starts effect 0x5E0 twice from unit to target: 10 entries scattered at random around pos (every
fourth of kind 0x71, the others of kind 0x68), each moving a random way on in z over 13..16
frames; with D_8017DAF4 set their unk_8 counts on from 8 (12 the second time)
================
*/
s32 func_8017C880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 n;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 10; i++ ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = ( i & 3 ) ? 0x68 : 0x71;
            entries[i].unk_4.unk_C.vx = pos->vx + ( ( ( rand() & 0x1FF ) - 0xFF ) << 8 );
            entries[i].unk_4.unk_C.vy = pos->vy - ( ( ( rand() & 0x1FF ) - 0x3F ) << 8 );
            entries[i].unk_4.unk_C.vz = pos->vz - 0xC800;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
            entries[i].unk_4.unk_1C.vz += ( ( rand() & 0x1FF ) - 0x3F ) << 8;
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_4 = 0x10 - ( rand() & 3 );
            n = 0;
            if ( D_8017DAF4 != 0 ) {
                n = i + ( j + 2 ) * 4;
            }
            entries[i].unk_4.unk_8 = n;
        }
        id = func_800A1C6C( ctx, 0x5E0, 10, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017CA50);

/*
================
func_8017CD60

Starts effect 0x5E1 D_8017DAF4 + 1 times, five frames apart: 10 entries of kind 0x50 at (x, y, z)
================
*/
void func_8017CD60( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
        entries[i].unk_4.unk_4 = delay;
    }
    for ( i = 0; i < D_8017DAF4 + 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5E1, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017CE48

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017CE48( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;
    s32                     scale;
    s32                     frames;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        pos = rec->unk_8[0].unk_4.unk_2C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                if ( entry->unk_4.unk_4 >= 0 ) {
                    model->unk_1 |= 0x4;
                    model->unk_2 = entry->unk_4.unk_4;
                }
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x6000;
                model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz =
                    rand() & 0xFFF;
                func_800A385C( entry, pos, i, 1 );
                entry->unk_4.unk_0 = 20;
                entry->unk_4.unk_4 = 20;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            }
        }
        rec->unk_6 = 20;
    } else {
        live = 0;
        entry = rec->unk_8;
        scale = 6;
        frames = 20;
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
        }
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vx += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
                model->unk_4.unk_4.vy += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
                model->unk_4.unk_4.vz += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
                model->unk_4.unk_1C.vx -= ( scale << 12 ) / frames;
                model->unk_4.unk_1C.vy -= ( scale << 12 ) / frames;
                model->unk_4.unk_1C.vz -= ( scale << 12 ) / frames;
                func_8006C250( &entry->unk_4 );
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( model->unk_0 ) {
                    if ( rec->unk_6 <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

/*
================
func_8017D260

Starts effect 0x5E2 times times, four frames apart: count entries at (x, y, z), every fourth of
kind kind0 and the others of kind kind1
================
*/
s32 func_8017D260( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 times, s32 count, s32 kind0,
                   s32 kind1 )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < count; i++ ) {
        entries[i].unk_0 = 0;
        if ( ( i & 3 ) == 0 ) {
            entries[i].unk_1 = kind0;
        } else {
            entries[i].unk_1 = kind1;
        }
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    for ( i = 0; i < times; i++ ) {
        id = func_800A1C6C( ctx, 0x5E2, count, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017D34C

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017D34C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     far;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        pos = rec->unk_8[0].unk_4.unk_C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                far = i & 3;
                if ( !func_800A1778( entry, &model, &obj ) ) {
                    func_800A17F0( entry, obj, entry->unk_1, 0 );
                    func_800A385C( entry, pos, far, 1 );
                    entry->unk_4.unk_8 = i + 1;
                    entry->unk_4.unk_4 = entry->unk_4.unk_0 = far ? 16 : 8;
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                }
            }
        }
    } else {
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_8 != 0 ) {
                    if ( --entry->unk_4.unk_8 == 0 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    func_8006C250( &entry->unk_4 );
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                    if ( obj->unk_0 ) {
                        if ( !obj->unk_66 ) {
                            entry->unk_0 &= ~0x1;
                            obj->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

/*
================
func_8017D5D4

Starts effect 0x619: four entries of kinds 0x4A..0x4D at pos on the ground, turning one way and
the other; the effect's timer 8
================
*/
s32 func_8017D5D4( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i + 0x4A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 4 - i;
        if ( i & 1 ) {
            entries[i].unk_4.unk_8 = 0x10;
        } else {
            entries[i].unk_4.unk_8 = -0x10;
        }
        entries[i].unk_4.unk_0 = 0;
    }
    id = func_800A1C6C( ctx, 0x619, 4, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017D69C);
