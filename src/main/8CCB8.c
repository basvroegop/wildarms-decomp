// 8CCB8.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

/*
================
func_8009D8D8

The unk_4 of slot i of character 0's list (D_80133DD8.unk_374)
================
*/
u16 func_8009D8D8( s32 i )
{
    return D_80133DD8.unk_374[i].unk_4;
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009D8F8);

void func_8009D950(void) {
}

void func_8009D958(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009D960);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009D99C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009DA64);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009DB60);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009DC80);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009DD08);

/*
================
func_8009DFD8

The D_80016460 record of id's kind (its low four bits)
================
*/
UnkEntry_80016460 *func_8009DFD8( s32 id )
{
    return &D_80016460[id & 0xF];
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009DFF8);

/*
================
func_8009E040

The 5-bit target field of id's D_80016460 record
================
*/
s32 func_8009E040( s32 id )
{
    return func_8009DFD8( id )->unk_4_2;
}

/*
================
func_8009E06C

The chance class (unk_0) of id's D_80016460 record
================
*/
s32 func_8009E06C( s32 id )
{
    return func_8009DFD8( id )->unk_0;
}

/*
================
func_8009E090

The unk_8 of id's D_80016460 record
================
*/
s32 func_8009E090( s32 id )
{
    return func_8009DFD8( id )->unk_8;
}

/*
================
func_8009E0B4

1 when character 1 can pay for slot i of its list (D_80133DD8.unk_3A4): the entry's cost
against the character's unk_8
================
*/
s32 func_8009E0B4( s32 i )
{
    return D_80133DD8.unk_14[1].unk_8 - D_80133DD8.unk_3A4[i].unk_1 >= 0;
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E0E0);

void func_8009E154(void) {
}

void func_8009E15C(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E164);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E1A0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E1F0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E228);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E300);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E3A4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E4E0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E614);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E754);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E814);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009E908);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EA30);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EAB4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EB60);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EBE8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EEB8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EED4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EEF8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EF1C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EF48);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F188);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F244);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F2F8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F398);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F430);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F454);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F540);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F564);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F588);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F5A8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F5CC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F62C);

/*
================
func_8009F650

Returns 1
================
*/
s32 func_8009F650( void )
{
    return 1;
}

/*
================
func_8009F658

Returns 1
================
*/
s32 func_8009F658( void )
{
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F660);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F76C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FA58);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FA90);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FBA0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FC08);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FC98);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FD78);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FDE0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FE80);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FEE8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FF68);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FFF0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A00AC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0168);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A01D0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A02DC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0318);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0338);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A03A0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0458);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0514);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A05C8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0674);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0788);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A091C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0A54);

/*
================
func_800A0D2C

The D_8001DA30 entry of id
================
*/
UnkEntry_8001DA30 *func_800A0D2C( s32 id )
{
    return &D_8001DA30[id];
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0D48);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0E40);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0EE8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0F88);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A10E8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1264);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A152C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1778);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A17F0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A189C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1918);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A19B0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1A50);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1B10);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1BB0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1C3C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1C6C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1F24);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2194);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2310);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2470);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A25B0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A287C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A28E0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2968);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A29F4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2ACC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2BBC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2C08);

void func_800A2C54(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2C5C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2D5C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2D98);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2E04);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2E80);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2F24);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A3060);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A3170);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A32A4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A33B0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A34B0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A3514);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A3620);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A385C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A39A4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A3FEC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A43C8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A4794);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A4AA8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A4EB4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A52C4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A5730);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A5AC4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A5EAC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A6510);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A6548);

INCLUDE_RODATA("asm/main/nonmatchings/8CCB8", D_8001EFC0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A67B0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A6DE8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A6FB0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A7128);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A72C0);
