// 6491C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

s16 D_800D2E68;                     /* .sbss common: this unit reaches it through $gp */

/*
================
func_8007553C

Runs battle state handler state of D_800C8FD0, then moves the view of every party unit and of
every unit in the groups in use along with the unit (func_8006CF9C)
================
*/
s32 func_8007553C( s32 state, UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48   *group;
    UnkUnit_80071C48    *unit;
    s32                 i;
    s32                 j;

    D_800C8FD0[state]( ctx );
    for ( i = 0; i < D_800D2E68; i++ ) {
        unit = &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]];
        func_8006CF9C( &unit->unk_194, &D_800D2C3C[unit->unk_1D0].unk_0 );
    }
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = &ctx->unk_64[ctx->unk_54[i]];
        for ( j = 0; j < group->unk_A; j++ ) {
            unit = &group->unk_1C[group->unk_C[j]];
            func_8006CF9C( &unit->unk_194, &D_800D2C3C[unit->unk_1D0].unk_0 );
        }
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80075704);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80075D00);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80075F38);

void func_80076104(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_8007610C);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800761D4);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076714);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076908);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076B88);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076DF0);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076F40);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800770C4);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80077180);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800776F0);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_8007790C);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80077A98);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80077D08);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80078280);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800784E4);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800787E0);

/*
================
func_800789BC

Opens model id for rec: ids below 64 are kind 6 from 9, the others kind 1 from 2
================
*/
void func_800789BC( UnkModel_800789BC *rec, s32 id )
{
    UnkTmd_800789BC *tmd;
    u_long          *top;

    tmd = &rec->unk_54;
    if ( id >= 64 ) {
        rec->unk_54.unk_0 = func_8006760C( 1, id - 62 );
    } else {
        rec->unk_54.unk_0 = func_8006760C( 6, id + 9 );
    }
    top = tmd->unk_0 + 3;
    tmd->unk_4 = (u_long)top;
    tmd->unk_8 = top;
    tmd->unk_C = tmd->unk_4 + top[0];
    tmd->unk_10 = tmd->unk_4 + tmd->unk_8[2];
    tmd->unk_14 = tmd->unk_4 + tmd->unk_8[4];
    rec->unk_3 = id;
}

/*
================
func_80078A7C
================
*/
void func_80078A7C( s32 idx, s32 id )
{
    UnkModel_800789BC *rec;

    rec = &D_800D2C54[idx];
    func_800789BC( rec, id );
    rec->unk_1 = 0;
}

/*
================
func_80078AC0

func_80078A7C, but sets unk_1 to flags unless they are negative
================
*/
void func_80078AC0( s32 idx, s32 id, s32 flags )
{
    UnkModel_800789BC *rec;

    rec = &D_800D2C54[idx];
    func_800789BC( rec, id );
    if ( flags >= 0 ) {
        rec->unk_1 = flags;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80078B18);

/*
================
func_80078D84

Frees the 16 parts and their D_800D2CEC records
================
*/
void func_80078D84( void )
{
    UnkPart_80078DB0    *part;
    s32                 i;

    part = D_800D2C44;
    for ( i = 0; i < 16; i++ ) {
        part->unk_0 = 0;
        part++;
    }
    D_800D2EB0 = 0;
}

/*
================
func_80078DB0

Sets up part idx with count records of D_800D2CEC, taken after the ones in use
================
*/
UnkPart_80078DB0 *func_80078DB0( s32 idx, s16 count, u8 flags, s16 arg3 )
{
    UnkPart_80078DB0 *part;

    part = &D_800D2C44[idx];
    part->unk_0 = 1;
    part->unk_1 = flags;
    func_8006CE70( &part->unk_4 );
    part->unk_52 = count;
    part->unk_2 = arg3;
    part->unk_50 = D_800D2EB0;
    D_800D2EB0 += count;
    part->unk_54 = &D_800D2CEC[part->unk_50];
    return part;
}
