// 48D0C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005992C);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_80059A3C);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005A164);

/*
================
func_8005A1E0

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005A1E0( unkWindow_t *win )
{
    func_80057E68( win, D_800DC8D8, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005A208);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005A3EC);

/*
================
func_8005AF50

Window message dispatcher: runs handler msg of D_800C8948
================
*/
void func_8005AF50( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8948[msg]( win, arg2, arg3, D_800DC8D8, D_800C8938, 2, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005AFAC);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005B028);

/*
================
func_8005B0B8

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005B0B8( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005B0E0);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005B55C);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005B5F8);

#ifdef NON_MATCHING
/*
================
func_8005BB6C

Window message dispatcher: runs handler msg of D_800C8960
(no panels; retail passes the handler table as the rect list)
================
*/
void func_8005BB6C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8960[msg]( win, arg2, arg3, D_800D29E0, (RECT *)D_800C8960, 0, 2 );
}
#else
// Not matched: retail loads the rect argument through its own symbol at the handler
// table's address (an empty RECT list emitted just before the table). The cast reuses the
// table address and lets GCC fold both loads. Needs that data symbol (data conversion).
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005BB6C);
#endif

/*
================
func_8005BBC8

Window handler 1 (open)
================
*/
void func_8005BBC8( unkWindow_t *win )
{
    win->unk_20 = 5;
    win->unk_24 = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800D29E0, 0 );
}

/*
================
func_8005BC00

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005BC00( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005BC28);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005BDA8);

#ifdef NON_MATCHING
/*
================
func_8005BF18

Window message dispatcher: runs handler msg of D_800C8978
(no panels; retail passes the handler table as the rect list)
================
*/
void func_8005BF18( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8978[msg]( win, arg2, arg3, D_800D29E0, (RECT *)D_800C8978, 0, 2 );
}
#else
// Not matched: retail loads the rect argument through its own symbol at the handler
// table's address (an empty RECT list emitted just before the table). The cast reuses the
// table address and lets GCC fold both loads. Needs that data symbol (data conversion).
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005BF18);
#endif

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005BF74);

void func_8005C054(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005C05C);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005C130);

/*
================
func_8005C278

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005C278( unkWindow_t *win )
{
    func_80057E68( win, D_800DC908, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005C2A0);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005CA40);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005CBB8);

/*
================
func_8005D59C

Window message dispatcher: runs handler msg of D_800C89A0
================
*/
void func_8005D59C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89A0[msg]( win, arg2, arg3, D_800DC908, D_800C8990, 2, 2 );
}

/*
================
func_8005D5F8

Window handler 1 (open)
================
*/
void func_8005D5F8( unkWindow_t *win )
{
    win->unk_20 = 300;
    win->unk_24 = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800DC938, 2 );
}

/*
================
func_8005D630

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005D630( unkWindow_t *win )
{
    func_80057E68( win, D_800DC938, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005D658);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005D9F4);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005DA60);

/*
================
func_8005DDB0

Window message dispatcher: runs handler msg of D_800C89C8
================
*/
void func_8005DDB0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89C8[msg]( win, arg2, arg3, D_800DC938, D_800C89B8, 2, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005DE0C);

/*
================
func_8005DE80

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005DE80( unkWindow_t *win )
{
    func_80057E68( win, D_800DC968, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005DEA8);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005E17C);

/*
================
func_8005EDE4

Window message dispatcher: runs handler msg of D_800C89F0
================
*/
void func_8005EDE4( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89F0[msg]( win, arg2, arg3, D_800DC968, D_800C89E0, 2, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005EE40);

/*
================
func_8005EE88

Window handler 2 (release): releases the window and its 4 panels
================
*/
void func_8005EE88( unkWindow_t *win )
{
    func_80057E68( win, D_800DC998, 4 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005EEB0);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005F278);

/*
================
func_8005FA18

Window message dispatcher: runs handler msg of D_800C8AA0
================
*/
void func_8005FA18( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AA0[msg]( win, arg2, arg3, D_800DC998, D_800C8A08, 4, 2 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005FA78);

/*
================
func_8005FB08

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005FB08( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005FB30);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005FE24);

#ifdef NON_MATCHING
/*
================
func_80060060

Window message dispatcher: runs handler msg of D_800C8AB8
(no panels; retail passes the handler table as the rect list)
================
*/
void func_80060060( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AB8[msg]( win, arg2, arg3, D_800D29E0, (RECT *)D_800C8AB8, 0, 2 );
}
#else
// Not matched: retail loads the rect argument through its own symbol at the handler
// table's address (an empty RECT list emitted just before the table). The cast reuses the
// table address and lets GCC fold both loads. Needs that data symbol (data conversion).
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_80060060);
#endif

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_800600BC);

/*
================
func_8006012C

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8006012C( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_80060154);

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_800602F8);

#ifdef NON_MATCHING
/*
================
func_8006052C

Window message dispatcher: runs handler msg of D_800C8AD0
(no panels; retail passes the handler table as the rect list)
================
*/
void func_8006052C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AD0[msg]( win, arg2, arg3, D_800D29E0, (RECT *)D_800C8AD0, 0, 2 );
}
#else
// Not matched: retail loads the rect argument through its own symbol at the handler
// table's address (an empty RECT list emitted just before the table). The cast reuses the
// table address and lets GCC fold both loads. Needs that data symbol (data conversion).
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8006052C);
#endif
