// 11D28.c -- screen set-up: the draw and display environments; placeholder unit name (R7;
// boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

u8              D_800D2EFC;         /* .sbss common: this unit reaches it through $gp */

/*
================
func_80022948

Sets the background colour of both draw environments
================
*/
void func_80022948( u8 r, u8 g, u8 b )
{
    D_80104D20[0].draw.r0 = D_80104D20[1].draw.r0 = r;
    D_80104D20[0].draw.g0 = D_80104D20[1].draw.g0 = g;
    D_80104D20[0].draw.b0 = D_80104D20[1].draw.b0 = b;
}

/*
================
func_80022980
================
*/
void func_80022980( s32 arg0 )
{
    D_800D2EFC = arg0;
}

#ifdef NON_MATCHING
// NON_MATCHING: exact if D_800D3024 is volatile (retail keeps its store ahead of the volatile
// stores to D_800D300C and D_801322B8; as a plain object GCC schedules it after them). The only
// evidence for volatile is this store order, so the declaration is left plain: deferred
// (AGENTS.md, "Uitgestelde besluiten").
/*
================
func_8002298C

Sets up the screen: the settings' screen size and offset, both frame buffers, the frame counters,
and clears VRAM
================
*/
void func_8002298C( void )
{
    RECT    rect;

    D_80134268.unk_4 = 5;
    D_80134268.unk_C = 320;
    D_80134268.unk_E = 232;
    D_80120240.unk_18 = D_800C7620;
    D_80134268.unk_0 = 0;
    D_80134268.unk_1 = 0;
    D_80134268.unk_3 = 0;
    D_80134268.unk_5 = 0;
    D_80134268.unk_2 = 0;
    D_80134268.unk_6 = 0;
    D_80134268.unk_8 = 0;
    D_80134268.unk_A = 0;
    SetDefDrawEnv( &D_80104D20[0].draw, 0, 0, 320, 232 );
    SetDefDrawEnv( &D_80104D20[1].draw, 0, D_80134268.unk_E, D_80134268.unk_C, D_80134268.unk_E );
    SetDefDispEnv( &D_80104D20[0].disp, 0, D_80134268.unk_E, D_80134268.unk_C, D_80134268.unk_E );
    SetDefDispEnv( &D_80104D20[1].disp, 0, 0, D_80134268.unk_C, D_80134268.unk_E );
    D_80104D20[0].draw.isbg = D_80104D20[1].draw.isbg = 1;
    D_80104D20[0].draw.dtd = D_80104D20[1].draw.dtd = 0;
    D_80104D20[0].disp.screen.y = D_80104D20[1].disp.screen.y = 0;
    D_80104D20[0].disp.screen.x = D_80104D20[1].disp.screen.x = 0;
    D_80104D20[0].disp.screen.w = D_80104D20[1].disp.screen.w = 256;
    D_80104D20[0].disp.screen.h = D_80104D20[1].disp.screen.h = D_80134268.unk_E;
    func_80022948( 0, 0, 0 );
    D_800D3024 = 0;
    D_800D300C = 0;
    D_801322B8.unk_0 = D_801322B8.unk_8 = 0;
    D_80104F00 = 1;
    D_800D3014 = 15;
    D_80104F04 = 0;
    D_80104F08 = 0;
    setRECT( &rect, 0, 0, 1024, D_80134268.unk_E * 2 );
    ClearImage( &rect, 0, 0, 0 );
    DrawSync( 0 );
}
#else
INCLUDE_ASM("asm/main/nonmatchings/11D28", func_8002298C);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 0x14 bytes short. Retail keeps left and top apart from left - 32 and top - 32
// and adds them to each ( x - 32 ) term; GCC here reassociates left + ( x - 32 ) into
// ( left - 32 ) + x, sharing the D_800D2FE0 value. The source form that blocks it is open.
/*
================
func_80022BB8

Sets the bounds around the screen centre: the screen's, and those of the two records
D_8012D288[0] and [1]
================
*/
void func_80022BB8( void )
{
    s16     w;
    s16     h;
    s32     left;
    s32     top;

    w = D_800D3064;
    h = D_800D3066;
    left = -w / 2;
    top = -h / 2;
    D_800D2FE0 = left - 32;
    D_800D2FE2 = w / 2 + 32;
    D_800D2FE8 = h / 2 + 64;
    D_800D2FE4 = top - 32;
    D_800D2FE6 = left + ( D_8012D288[0].unk_8 - 32 );
    D_800D2FF2 = top + ( D_8012D288[0].unk_A - 32 );
    D_800D2FF0 = left + ( D_8012D288[0].unk_8 + 32 ) + D_8012D288[0].unk_4 * 16;
    D_800D2FFA = top + ( D_8012D288[0].unk_A + 64 ) + D_8012D288[0].unk_6 * 16;
    D_800D2FF8 = left + ( D_8012D288[1].unk_8 - 32 );
    D_800D2FFE = top + ( D_8012D288[1].unk_A - 32 );
    D_800D2FFC = left + ( D_8012D288[1].unk_8 + 32 ) + D_8012D288[1].unk_4 * 16;
    D_800D3008 = top + ( D_8012D288[1].unk_A + 64 ) + D_8012D288[1].unk_6 * 16;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/11D28", func_80022BB8);
#endif

/*
================
func_80022D28

Sets the GTE screen offset, shaken by the D_800C7620 offsets, and the projection distance
================
*/
void func_80022D28( void )
{
    s32     x;
    s32     y;
    s32     h;

    if ( ( D_800D2C50 & 0x40000000 )
         || ( ( D_800D2C50 & 0x20000000 ) && D_801136AC[D_800D2C84] == 13 ) ) {
        SetGeomOffset( D_80134268.unk_8 + 160, D_80134268.unk_A + 120 );
        h = 512;
    } else {
        x = D_800C7620[D_80120240.unk_1C.half.unk_0] + 160;
        y = D_800C7620[D_80120240.unk_20.half.unk_0] + 120;
        SetGeomOffset( D_80134268.unk_8 + x, D_80134268.unk_A + y );
        h = D_800D3068;
    }
    SetGeomScreen( h );
}

#ifdef NON_MATCHING
// NON_MATCHING: same stores and branches, register/schedule wall. Retail loads the four settings
// halfwords with lhu (sign-extending unk_E for the multiply with sll/sra, testing unk_8's sign
// with srl 15) and has an 0x18-byte frame; plain member reads give lh, a bgez test and 0x20, and
// s16 locals for them do not change it. The source form behind the HImode loads is open
/*
================
func_80022E0C

Sets the draw area D_80120230[0] to the settings' screen in frame buffer frame (below its 8-line
top border), clipped to the frame buffer, then the GTE screen offset
================
*/
void func_80022E0C( s32 frame )
{
    s16 top;
    s16 bottom;
    s16 y;

    top = D_80134268.unk_E * frame + 8;
    bottom = D_80134268.unk_E - 8;
    y = D_80134268.unk_A + top;
    D_80120230[0].x = D_80134268.unk_8;
    D_80120230[0].w = D_80134268.unk_C - D_80134268.unk_8;
    D_80120230[0].h = bottom - D_80134268.unk_A;
    D_80120230[0].y = y;
    if ( D_80134268.unk_8 < 0 ) {
        D_80120230[0].x = 0;
        D_80120230[0].w = D_80134268.unk_C + D_80134268.unk_8;
    }
    if ( y < top ) {
        D_80120230[0].y = top;
        D_80120230[0].h = bottom - ( top - y );
    }
    func_80022D28();
}
#else
INCLUDE_ASM("asm/main/nonmatchings/11D28", func_80022E0C);
#endif

/*
================
func_80022EE0

Puts the display and draw environments of frame buffer frame (both of frame buffer 0 and 1 while
D_800D2C50 bit 0x4000000 is set) and applies the display mask
================
*/
void func_80022EE0( u_long *ot, s32 frame )
{
    if ( D_800D2C50 & 0x4000000 ) {
        D_80104D20[0].draw.isbg = 0;
        D_80104D20[1].draw.isbg = 0;
        PutDispEnv( &D_80104D20[1].disp );
        PutDrawEnv( &D_80104D20[0].draw );
    } else {
        D_80104D20[0].draw.dtd = D_80104D20[1].draw.dtd = ( D_800D2C50 & 0x40000000 ) != 0;
        D_80104D20[0].draw.isbg = D_80104D20[1].draw.isbg = !( D_800D2C50 & 0x80000000 );
        PutDispEnv( &D_80104D20[frame].disp );
        PutDrawEnv( &D_80104D20[frame].draw );
    }
    if ( D_80104F00 != D_80104F04 ) {
        D_80104F04 = D_80104F00;
        SetDispMask( D_80104F00 );
    }
}
