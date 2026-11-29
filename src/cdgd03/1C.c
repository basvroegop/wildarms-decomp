// 1C.c -- BIN\CDGD.BIN entry 3, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd03/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C708

Sets up the camera moves
================
*/
void func_8017C708( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x38C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0xB000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x1F000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xFF00;
    ctx->unk_7024.unk_24[0].unk_0 = 13;
    ctx->unk_7024.unk_24[0].unk_4 = 13;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x7A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0x3000;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xB000;
    ctx->unk_7024.unk_24[1].unk_0 = 13;
    ctx->unk_7024.unk_24[1].unk_4 = 13;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C794

Moves the camera eye and target over 16 frames
================
*/
void func_8017C794( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x21400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x4000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xB000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C7F8

Sets up the camera moves
================
*/
void func_8017C7F8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x25400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xA000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x4000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C860

Sets up the camera moves
================
*/
void func_8017C860( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x19C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x14000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x44000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x8A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0x8000;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C8A8

Sets up the camera moves
================
*/
void func_8017C8A8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x3C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x19000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0xC400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x19000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x9A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = -0x6000;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C910

Sets up the camera moves
================
*/
void func_8017C910( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x19400;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x15000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x1F000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = -0x2000;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x9A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0xD000;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x2000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x9A00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0xD000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017C97C);

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017CC58);

/*
================
func_8017D018

Starts effect 0x5E4 D_8017DA80 + 1 times, five frames apart: 10 entries of kind 0x50 at (x, y, z)
================
*/
void func_8017D018( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    for ( i = 0; i < D_8017DA80 + 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5E4, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017D100

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017D100( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017D518

Starts effect 0x61A on unit: four entries of kinds 0x4A..0x4D at its place plus its offset, on
the ground, turning one way and the other; the effect's timer 8
================
*/
s32 func_8017D518( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i + 0x4A;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_4 = 4 - i;
        entries[i].unk_4.unk_C.vy = 0;
        if ( i & 1 ) {
            entries[i].unk_4.unk_8 = 0x10;
        } else {
            entries[i].unk_4.unk_8 = -0x10;
        }
        entries[i].unk_4.unk_0 = 0;
    }
    id = func_800A1C6C( ctx, 0x61A, 4, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017D630);
