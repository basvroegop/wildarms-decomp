// 13CAC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

s16 D_800D2D58;                     /* .sbss common: defined here, so this unit reaches it through $gp */

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800248CC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80024950);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80024C40);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80024F10);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80024F48);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80025130);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80025208);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80025440);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80025504);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80025584);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800255C0);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800256DC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800256E8);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800258EC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800258F4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026520);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002652C);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026538);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026674);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026770);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026798);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800267A8);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800267D0);

/*
================
func_800267E4

guess: returns 1 when the record is not in its reset state
================
*/
s32 func_800267E4( UnkStruct_800267E4 *rec )
{
    s32 ret = 0;

    if ( ( rec->unk_4 | rec->unk_6 | rec->unk_8 | rec->unk_C | rec->unk_10 ) || rec->unk_14 != 0x200 ) {
        ret = 1;
    }
    return ret;
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026838);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800268DC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026938);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026980);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026A40);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026B9C);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026CBC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026EF0);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800272C4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80027654);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002775C);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80027A94);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80027B58);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800286F4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80029854);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002A0EC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002A488);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002A49C);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002A6F4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002A83C);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002AD28);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002AE34);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B368);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B510);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B670);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B6A4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B6B4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B7AC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B7E8);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002BBAC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002BE88);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002C0F8);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002D518);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002DAC4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002DB64);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002DC34);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002DCCC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002DCFC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002E8C0);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002E9D8);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002EBBC);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002EC48);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002EF2C);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002EF54);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002EFC0);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F130);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F200);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F250);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F2F4);

/*
================
func_8002F328

Returns 1 if any of the first D_800D2D58 entries of D_800F7EE8 equals 2
================
*/
s32 func_8002F328( void )
{
    s32 i;
    s32 found = 0;

    for ( i = 0; i < D_800D2D58; i++ ) {
        if ( D_800F7EE8[i] == 2 ) {
            found = 1;
            break;
        }
    }
    return found;
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F388);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F42C);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F5D0);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F644);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F6E8);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F844);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F878);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F8F4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F934);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002FAA8);
