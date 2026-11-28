// 1C.c -- BIN\CDGD.BIN entry 18, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd18/1C.h"

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C49C

Sets up the camera moves
================
*/
void func_8017C49C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x2B400;
    ctx->unk_7048.unk_1C.vy = -0x11000;
    ctx->unk_7048.unk_1C.vz = 0x37000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = ((unit->unk_14 + 0xFA) << 8);
    ctx->unk_710A = 0;
}

/*
================
func_8017C52C

Sets up the camera moves
================
*/
void func_8017C52C( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 8;
    ctx->unk_7048.unk_4 = 8;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_8017C568

Sets up the camera moves
================
*/
void func_8017C568( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x1200;
    ctx->unk_7048.unk_1C.vz = 0x15000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8800;
    ctx->unk_7084.unk_1C.vz = -0xFA00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C5C8

Sets up the camera moves
================
*/
void func_8017C5C8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x1200;
    ctx->unk_7048.unk_1C.vz = 0x15000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8800;
    ctx->unk_7084.unk_1C.vz = -0xFA00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C628

Starts effect 0x5FF 4 times on target, the n-th with timer n: 16 entries of kind 0x4F at pos
moved by (0, 0x5000, -0xFA00), their unk_0 four times their index
================
*/
s32 func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 4; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy + 0x5000;
            entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
            entries[i].unk_4.unk_4 = 2;
            entries[i].unk_4.unk_0 = i * 4;
            entries[i].unk_4.unk_8 = 0x400;
        }
        id = func_800A1C6C( ctx, 0x5FF, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = j;
            D_8012D3F0[id].unk_0 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017C760);

/*
================
func_8017CBB4

Starts effect 0x600 four times, four frames apart: 16 entries of kind 0x15 at pos, raised by
0xC8 and moved 0xFA back (in 1/256 units); the records' D_8012D3F0 word unk_C is 4
================
*/
s32 func_8017CBB4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x15;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x600, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = 4;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017CCC0);

/*
================
func_8017D0E8

Starts effect 0x601 8 times, four frames apart: 16 entries at pos moved by (0, -0xC800,
-0xFA00), every fourth of kind 0x15 and the others of kind 0x16
================
*/
s32 func_8017D0E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 0;
        if ( ( i & 3 ) == 0 ) {
            entries[i].unk_1 = 0x15;
        } else {
            entries[i].unk_1 = 0x16;
        }
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
    }
    for ( i = 0; i < 8; i++ ) {
        id = func_800A1C6C( ctx, 0x601, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017D1E0

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i + 1 frames, moving over 16 frames (8 for every fourth), and runs func_8017D480 at that
place. Step 2: counts each delay down and shows the obj (1) when it runs out, then steps its
move until the obj is done and drops it; the record ends when no entry is left, and takes one
from D_800D3034 (cdgd02's func_8017D34C with the func_8017D480 call)
================
*/
void func_8017D1E0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
        func_8017D480( ctx, &rec->unk_8[0].unk_4.unk_C );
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
func_8017D480

Starts effect 0x629: 1 entry
================
*/
s32 func_8017D480( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x57;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x629, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017D52C);
