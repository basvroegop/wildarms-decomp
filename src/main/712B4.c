// 712B4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include "main/712B4.h"     // not in main.h yet (shared-headers lane)

#include <rand.h>

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80081ED4);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80081F84);

/*
================
func_80082084
================
*/
void func_80082084( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800701DC( unit, 6 );
    func_80070600( unit, unit->unk_1D, 9 );
    unit->unk_100 |= 0x200;
}

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800820D4);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80082140);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_8008225C);

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EADC);

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB00);

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB24);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800829C4);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80082DE0);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80082ED0);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083078);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800832AC);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800833C8);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083580);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083874);

/*
================
func_80083B1C

Resolves the target of cmd: a negative group (or group 4) becomes one of ctx's groups and a
negative slot one of that group's units, both at random
================
*/
void func_80083B1C( UnkCtx_80071C48 *ctx, UnkCmd_8008EE10 *cmd )
{
    s32 group;
    s32 slot;
    s32 r;

    cmd->unk_0 = 1;
    cmd->unk_1 = 0;
    if ( cmd->unk_4 < 0 || cmd->unk_4 == 4 ) {
        r = ctx->unk_50 != 0 ? rand() % ctx->unk_50 : 0;
        group = ctx->unk_54[r];
    } else {
        group = cmd->unk_4;
    }
    if ( cmd->unk_6 < 0 ) {
        r = ctx->unk_64[group].unk_A != 0 ? rand() % ctx->unk_64[group].unk_A : 0;
        slot = ctx->unk_64[group].unk_C[r];
    } else {
        slot = cmd->unk_6;
    }
    cmd->unk_4 = group;
    cmd->unk_6 = slot;
}

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB30);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083C74);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_8008457C);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800846F4);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80084A00);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80084A88);

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB3C);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80084DD4);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80085138);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80085238);

/*
================
func_80085288
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085288( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
    }
}
