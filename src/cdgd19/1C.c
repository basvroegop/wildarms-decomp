// 1C.c -- BIN\CDGD.BIN entry 19, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd19/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C514

Sets up the camera moves
================
*/
void func_8017C514( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x2AC00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x10000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0xAA00;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x5C00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x10000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xAA00;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = ((unit->unk_C + 0x20) << 8);
    ctx->unk_7024.unk_24[1].unk_2C.vy = (( unit->unk_10 - 0x92 ) << 8);
    ctx->unk_7024.unk_24[1].unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C594

Sets up the camera moves
================
*/
void func_8017C594( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x4E400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xC200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x2E000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x12000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x9200;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xFA00;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C608

Sets up the camera moves
================
*/
void func_8017C608( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x50400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x1F200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x21000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x23000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xE00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C678

Starts effect 0x602 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017C678( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 0x10;
    }
    id = func_800A1C6C( ctx, 0x602, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017C770);
#ifdef NON_MATCHING
/*
================
func_8017C770

Effect handler: while its timer runs, on every fourth frame starts func_8017C8C8 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then it starts func_8017C980 at that start, and the record ends and takes one from
D_800D3034
NON_MATCHING: group B (unused stack). Retail's frame is 0x68, this one 0x28: 0x40 bytes of
locals nothing reads, one UnkEffectEntry_80087A74 (as in cdgd07 func_8017C82C and cdef08
func_8017E008). cdgd17's func_8017C6FC is this function
================
*/
void func_8017C770( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 3 ) ) {
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C8C8( ctx, &move->unk_2C );
            move->unk_4 += 0x20;
        }
        rec->unk_6--;
    } else {
        func_8017C980( ctx, &move->unk_C );
        rec->unk_0 = 0;
        D_800D3034--;
    }
}
#endif

/*
================
func_8017C8C8

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C8C8( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017C980

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C980( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x43;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 2;
        entries[i].unk_4.unk_8 = 0;
        entries[i].unk_4.unk_0 = 4;
    }
    id = func_800A1C6C( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017CA30);

/*
================
func_8017CE58

Starts effect 0x604: 8 entries
================
*/
s32 func_8017CE58( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx + 0xB400;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz + i * 0x1E00 - 0x1D600;
        entries[i].unk_4.unk_4 = i;
    }
    func_800A1C6C( ctx, 0x604, 8, entries );
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017CEE8);
#ifdef NON_MATCHING
/*
================
func_8017CEE8

Effect handler. Step 1: places each entry's model, turned half a turn, at full size. Step 2:
each model waits out its frames, is shown when they run out, then shrinks by 0x100 a frame
until it is gone and is dropped; the record ends when no entry is left, and takes one from
D_800D3034
NON_MATCHING: group B (unused stack), the 0x50 family: retail keeps model and obj at sp+0x60
with 0x50 bytes of locals below them that nothing reads (as cdgd06 func_8017D0B4). The body is
not exact yet either: retail shares step 2's shrink tail between the two arms (0x204 bytes,
this spelling 0x24C)
================
*/
void func_8017CEE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_4.vy = 0x800;
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x1000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 != 0 ) {
                    live++;
                    entry->unk_4.unk_4--;
                    if ( entry->unk_4.unk_4 == 0 ) {
                        model->unk_1 |= 0x1;
                        model->unk_4.unk_1C.vx -= 0x100;
                        model->unk_4.unk_1C.vz -= 0x100;
                        model->unk_4.unk_1C.vy -= 0x100;
                        if ( model->unk_4.unk_1C.vz <= 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    model->unk_4.unk_1C.vx -= 0x100;
                    model->unk_4.unk_1C.vz -= 0x100;
                    model->unk_4.unk_1C.vy -= 0x100;
                    if ( model->unk_4.unk_1C.vz <= 0 ) {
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
        break;
    }
}
#endif

/*
================
func_8017D0EC

Starts effect 0x62A from unit to target: 8 entries of kind 0x62 from target's place plus its
offset, scattered at random and at pos's depth less 0x190, to target's place a random way
further on, over 18 frames
================
*/
s32 func_8017D0EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
            entries[i].unk_4.unk_C.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
            entries[i].unk_4.unk_C.vy += ( ( rand() & 0x7F ) - 0xCF ) << 8;
            entries[i].unk_4.unk_C.vz = ( pos->vz - 0x190 ) << 8;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_1C.vz += ( rand() & 0x1FF ) << 8;
            entries[i].unk_4.unk_4 = 0x12;
            entries[i].unk_4.unk_0 = 0x12;
            entries[i].unk_4.unk_8 = j * 8 + i;
        }
        id = func_800A1C6C( ctx, 0x62A, 8, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017D2C8);

/*
================
func_8017D57C

Starts effect 0x62B: one entry of kind 0x62 from pos to dest
================
*/
s32 func_8017D57C( UnkCtx_80071C48 *ctx, VECTOR *pos, VECTOR *dest )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy;
            entries[i].unk_4.unk_C.vz = pos->vz;
            entries[i].unk_4.unk_1C.vx = dest->vx;
            entries[i].unk_4.unk_1C.vy = dest->vy;
            entries[i].unk_4.unk_1C.vz = dest->vz;
        }
        func_800A1C6C( ctx, 0x62B, 1, entries );
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017D66C);
