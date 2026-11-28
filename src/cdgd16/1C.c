// 1C.c -- BIN\CDGD.BIN entry 16, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd16/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd16/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C430

Sets up the camera moves
================
*/
void func_8017C430( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x54A00;
    ctx->unk_7048.unk_2C.vy = -0x16800;
    ctx->unk_7048.unk_2C.vz = -0xEC00;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xA800;
    ctx->unk_7084.unk_1C.vz = -0x3A00;
    ctx->unk_710A = 0;
}

/*
================
func_8017C478

Sets up the camera moves
================
*/
void func_8017C478( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = -0x24C00;
    ctx->unk_7048.unk_1C.vy = -0xC200;
    ctx->unk_7048.unk_1C.vz = -0x14000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0x40 ) << 8);
    ctx->unk_7084.unk_1C.vz = unit->unk_14 << 8;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C4F8

Sets up the camera moves
================
*/
void func_8017C4F8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x2400;
    ctx->unk_7048.unk_1C.vy = -0x20000;
    ctx->unk_7048.unk_1C.vz = 0x12000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_710A = 0;
}

/*
================
func_8017C534

Sets up the camera moves
================
*/
void func_8017C534( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x3A400;
    ctx->unk_7048.unk_1C.vy = -0xF200;
    ctx->unk_7048.unk_1C.vz = 0x1B000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_710A = 0;
}

/*
================
func_8017C578

Sets up the camera moves
================
*/
void func_8017C578( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = -0x12800;
    ctx->unk_7048.unk_2C.vz = 0x4B400;
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x42800;
    ctx->unk_7048.unk_1C.vz = 0x4B400;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C5F4

Sets up the camera moves
================
*/
void func_8017C5F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x22A00;
    ctx->unk_7048.unk_2C.vy = -0x1F400;
    ctx->unk_7048.unk_2C.vz = -0x1C00;
    ctx->unk_7048.unk_1C.vx = -0x25A00;
    ctx->unk_7048.unk_1C.vy = -0x19000;
    ctx->unk_7048.unk_1C.vz = -0xEC00;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = ((unit->unk_10 + 0x10) << 8);
    ctx->unk_7084.unk_2C.vz = ((unit->unk_14 + 0x1A) << 8);
    ctx->unk_710A = 0;
}

/*
================
func_8017C68C

Sets up the camera moves
================
*/
void func_8017C68C( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x23A00;
    ctx->unk_7048.unk_1C.vy = -0x7800;
    ctx->unk_7048.unk_1C.vz = -0x35C00;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0x4000;
    ctx->unk_7084.unk_1C.vy = -0xC800;
    ctx->unk_7084.unk_1C.vz = -0xD000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C6F8

Sets up the camera moves
================
*/
void func_8017C6F8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0xA00;
    ctx->unk_7048.unk_1C.vy = -0x75800;
    ctx->unk_7048.unk_1C.vz = -0x1EC00;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = 0xBC00;
    ctx->unk_7084.unk_1C.vz = 0x4000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C758

Starts effect 0x5FA: 16 entries of kind 0x20 at pos moved by (0, -0xFA00, -0xDC00)
================
*/
s32 func_8017C758( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 0x20;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xFA00;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xDC00;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5FA, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017C838

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i * 2 + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from D_800D3034, running
func_8017CF28 when none is left (cdgd05's func_8017CFEC otherwise)
================
*/
void func_8017C838( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                    entry->unk_4.unk_8 = i * 2 + 1;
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
            if ( --D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_8017CF28( ctx );
            }
        }
    }
}

/*
================
func_8017CAEC

Starts effect 0x5FB: 1 entry
================
*/
s32 func_8017CAEC( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz - 0x13600;
    }
    id = func_800A1C6C( ctx, 0x5FB, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd16/nonmatchings/1C", func_8017CB94);

/*
================
func_8017CF28

Starts effect 0x626 8 times: 16 entries each, of kinds 0x17 and 0x18 by turns, at random places
ahead, each moving 0x20000 in z over 0x30..0x4F frames
================
*/
s32 func_8017CF28( UnkCtx_80071C48 *ctx )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 8; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = ( i & 1 ) + 0x17;
            entries[i].unk_4.unk_C.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].unk_4.unk_C.vy = -( ( rand() & 0xFF ) + 0x100 ) << 8;
            entries[i].unk_4.unk_C.vz = -( ( rand() & 0xFF ) + 0x200 ) << 8;
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
            entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz + 0x20000;
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_4 = ( rand() & 0x1F ) + 0x30;
            entries[i].unk_4.unk_8 = j * 16 + i;
        }
        func_800A1C6C( ctx, 0x626, 16, entries );
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd16/nonmatchings/1C", func_8017D044);
