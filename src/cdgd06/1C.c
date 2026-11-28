// 1C.c -- BIN\CDGD.BIN entry 6, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd06/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C428

Command callback: moves the camera eye over 30 frames, and puts the camera target 0x9C above
the unit
================
*/
void func_8017C428( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = -0x16300;
    ctx->unk_7048.unk_1C.vy = -0x32000;
    ctx->unk_7048.unk_1C.vz = -0x38400;
    ctx->unk_7048.unk_0 = 30;
    ctx->unk_7048.unk_4 = 30;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = ( unit->unk_10 - 0x9C ) << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C4B0

Sets up the camera moves
================
*/
void func_8017C4B0( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x34000;
    ctx->unk_7048.unk_1C.vy = -0xE400;
    ctx->unk_7048.unk_1C.vz = 0x46000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_8017C4F0

Sets up the camera moves
================
*/
void func_8017C4F0( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x3B400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x6E000;
    ctx->unk_7048.unk_0 = 24;
    ctx->unk_7048.unk_4 = 24;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x2BC00;
    ctx->unk_7084.unk_1C.vz = -0xFA00;
    ctx->unk_7084.unk_0 = 24;
    ctx->unk_7084.unk_4 = 24;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C558

Places the camera's two ends and starts camera step 8
================
*/
void func_8017C558( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = -0x3E800;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = 0;
    ctx->unk_7084.unk_2C.vz = 0xFA00;
    func_80079E64( ctx, 8 );
}

/*
================
func_8017C5A4

Starts effect 0x5E5 from unit to target: 16 entries of kind 2 at target's place plus its offset,
moved at random around it and raised by 0x200..0x3FF, over 8 frames, two frames apart; with
D_8017D498 one entry of kind 0 straight above it instead
================
*/
s32 func_8017C5A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 n;
    s32 id;

    n = 16;
    if ( D_8017D498 ) {
        n = 1;
    }
    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].unk_0 = 2;
            if ( D_8017D498 ) {
                entries[i].unk_1 = 0;
                entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
                func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
                entries[i].unk_4.unk_C.vx = 0;
                entries[i].unk_4.unk_C.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
                entries[i].unk_4.unk_1C.vy = 0;
                entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
                entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz;
            } else {
                entries[i].unk_1 = 2;
                entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
                func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
                entries[i].unk_4.unk_C.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
                entries[i].unk_4.unk_C.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
                entries[i].unk_4.unk_C.vz += ( ( rand() & 0x1FF ) - 0xFF ) << 8;
                entries[i].unk_4.unk_1C.vy = 0;
                entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
                entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz;
            }
            entries[i].unk_4.unk_4 = 8;
            entries[i].unk_4.unk_0 = 8;
            entries[i].unk_4.unk_8 = j * 32 + i * 2;
        }
        id = func_800A1C6C( ctx, 0x5E5, n, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017C7D8);

/*
================
func_8017CAD8

Starts effect 0x5E6: 10 entries
================
*/
void func_8017CAD8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5E6, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017CB9C

Effect handler: waits out the record's timer, then shows the model of each entry in use at six
times scale (eight with D_8017D498) and a random turn, spread around the first entry's place
(func_800A385C), as a 20-frame move (with D_8017D498 40 frames, to four times its end point).
After that it spins the models a little faster each frame and shrinks them to nothing over 20
frames (40); the record ends when no model is left, and takes one from D_800D3034 (as cdgd01's
func_8017CFA4)
================
*/
void func_8017CB9C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz =
                    D_8017D498 ? 0x8000 : 0x6000;
                model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz =
                    rand() & 0xFFF;
                func_800A385C( entry, pos, i, 1 );
                if ( D_8017D498 ) {
                    entry->unk_4.unk_1C.vx *= 4;
                    entry->unk_4.unk_1C.vy *= 4;
                    entry->unk_4.unk_1C.vz *= 4;
                }
                entry->unk_4.unk_4 = entry->unk_4.unk_0 = D_8017D498 ? 40 : 20;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            }
        }
        rec->unk_6 = 20;
    } else {
        live = 0;
        scale = D_8017D498 ? 8 : 6;
        frames = D_8017D498 ? 40 : 20;
        entry = rec->unk_8;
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
func_8017D028

Starts effect 0x5E7: 1 entry
================
*/
s32 func_8017D028( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 1;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    id = func_800A1C6C( ctx, 0x5E7, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017D0B4);
#ifdef NON_MATCHING
/*
================
func_8017D0B4

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models, each after its delay unk_4.unk_0, lowering all but the first, and fades
their colours by the record's step unk_6: up to 0x80 (step 2), then, with the step negated,
down to 0 (step 3), when the record ends and takes one from D_800D3034
NON_MATCHING: retail's frame has 0x50 more bytes of locals below model and obj (an unused
local of that size closes it, which the rules do not allow), and its loop keeps a pointer to
entry->unk_4.unk_2C.vz where this spelling keeps one to entry->unk_4
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D0B4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                entry->unk_4.unk_0 = 0;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vx = 0;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vz = 0;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                model->unk_1 |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_1C.vx += 0x100;
                model->unk_4.unk_1C.vy += 0x100;
                model->unk_4.unk_1C.vz += 0x100;
                if ( entry->unk_4.unk_0 != 0 ) {
                    if ( --entry->unk_4.unk_0 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        entry->unk_4.unk_2C.vz -= entry->unk_4.unk_4;
                        func_8006CF9C( &entry->unk_4, &model->unk_4 );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->unk_6;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->unk_6;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->unk_6;
                    }
                    model->unk_1 |= 0x8;
                    if ( rec->unk_0 == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
                rec->unk_6 = -rec->unk_6;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}
#endif
