// 33EE8.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

// this unit's .sdata
s32 D_800D2620 = 0;
s32 D_800D2624 = 0;
s16 D_800D2628 = 0;
s16 D_800D262A = 0;
s16 D_800D262C = 0;
s32 D_800D2630 = -1;
s32 D_800D2634 = -1;
s32 D_800D2638 = 0;
s32 D_800D263C = -1;
s32 D_800D2640 = 0;

s16 D_800D2E54;                     /* .sbss common: this unit reaches it through $gp */
s16 D_800D2E68;

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80044B08);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80044BF4);

/*
================
func_80044F64

Sets D_800D2EE8 (subtracted from the view's translation z) to 32
================
*/
void func_80044F64( void )
{
    D_800D2EE8 = 32;
}

/*
================
func_80044F78

Clears D_800D2EE8
================
*/
void func_80044F78( void )
{
    D_800D2EE8 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80044F88);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800452BC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800457C8);

/*
================
func_800458BC

Sets the list length D_800D2D5A to 6 (slot is not read)
================
*/
void func_800458BC( s32 slot )
{
    D_800D2D5A = 6;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800458D0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045954);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045B58);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045BC0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045D3C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045DC8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045E74);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045F84);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80045FB0);

/*
================
func_80045FEC

Text colour for ch: 3, or D_800D2558 when its unk_2E is 0
================
*/
s32 func_80045FEC( unkCharacter_t *ch )
{
    s32 colour;

    colour = 3;
    if ( ch->unk_2E == 0 ) {
        colour = D_800D2558;
    }
    return colour;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004600C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046058);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800460CC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046124);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046178);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800461DC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046274);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800465D8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800467C4);

/*
================
func_800468F8

Clears D_800D2628 and D_800D262A
================
*/
void func_800468F8( void )
{
    D_800D262A = 0;
    D_800D2628 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046908);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046BFC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046CE8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046E1C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80046EE0);

/*
================
func_8004702C

The D_800139CC record of id
================
*/
UnkStruct_800139CC *func_8004702C( s32 id )
{
    return &D_800139CC[id];
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047048);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047090);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800470BC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047114);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800475B8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047718);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800477B4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047874);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800478AC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047928);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047B24);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047B88);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047C88);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047D0C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047D58);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047E08);

/*
================
func_80047EE4

The D_800173E4 entry of id
================
*/
UnkEntry_800173E4 *func_80047EE4( s32 id )
{
    return &D_800173E4[id];
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047F00);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047F48);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047F74);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047FC4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047FFC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048038);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800483A0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800483F4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048444);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048494);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004854C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048604);

/*
================
func_80048660

D_800C839C handler: sets state bit 18 of the unit (func_80070600); 1
================
*/
s32 func_80048660( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 18 );
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048684);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004874C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800487F0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800489BC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048A40);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048AC4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048B7C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048BD8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048C90);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048D48);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048E14);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048EE0);

/*
================
func_80048FF0

Returns 1
================
*/
s32 func_80048FF0( void )
{
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048FF8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800493C4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004946C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049508);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800495E0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049704);

/*
================
func_800497C8

D_800C839C handler: sets state bit 26 of the unit (func_80070600); 1
================
*/
s32 func_800497C8( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 26 );
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800497EC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800498CC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049984);

/*
================
func_800499E8

D_800C839C handler: sets state bit 29 of the unit (func_80070600); 1
================
*/
s32 func_800499E8( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 29 );
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049A0C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049A68);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049AC4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049B00);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049B70);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049C64);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049D50);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049EBC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80049EFC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A0F4);

/*
================
func_8004A150

D_800C839C handler: func_80049EFC with mode 3
================
*/
s32 func_8004A150( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 3 );
}

/*
================
func_8004A170

D_800C839C handler: func_80049EFC with mode 8
================
*/
s32 func_8004A170( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 8 );
}

/*
================
func_8004A190

D_800C839C handler: func_80049EFC with mode 4
================
*/
s32 func_8004A190( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 4 );
}

/*
================
func_8004A1B0

D_800C839C handler: func_80049EFC with mode 5
================
*/
s32 func_8004A1B0( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 5 );
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A1D0);

/*
================
func_8004A22C

D_800C839C handler: func_80049EFC with mode 2
================
*/
s32 func_8004A22C( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 2 );
}

/*
================
func_8004A24C

D_800C839C handler: func_80049EFC with mode 6
================
*/
s32 func_8004A24C( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 6 );
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A26C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A338);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A3B4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A45C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A4E4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A964);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004A9F8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004AA24);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004AA90);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004AB98);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004BB0C);

/*
================
func_8004BBC4

Resets D_800D2630..D_800D2640
================
*/
void func_8004BBC4( void )
{
    D_800D2630 = -1;
    D_800D2634 = -1;
    D_800D2638 = 0;
    D_800D263C = -1;
    D_800D2640 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004BBE4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004BD4C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004BF6C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004BFCC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C0BC);

/*
================
func_8004C140

D_8012D108.unk_20
================
*/
s16 func_8004C140( void )
{
    return D_8012D108.unk_20;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C150);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C34C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C41C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C454);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C660);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C6DC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004C9E0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CA10);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CA4C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CAA4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CAEC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CBFC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CC68);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CD30);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CDD0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CE8C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CEF8);

/*
================
func_8004CF6C

D_800D2630
================
*/
s32 func_8004CF6C( void )
{
    return D_800D2630;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004CF78);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004D000);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004D174);

/*
================
func_8004D5E0

With arg0 set, clears D_800D2E54 and returns -2; else 0
================
*/
s32 func_8004D5E0( s32 arg0 )
{
    if ( arg0 != 0 ) {
        D_800D2E54 = 0;
        return -2;
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004D5FC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004D968);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004DB04);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004DFDC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004E264);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004E418);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004E9F0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004EAF0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004ECB0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004ECF8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004ED94);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004EEE8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004F1B0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004F394);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004F458);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004F618);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004F9D8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004FBC4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004FC5C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004FCD8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8004FFDC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050014);

void func_80050084(void) {
}

/*
================
func_8005008C

func_80021D14 (back to main's setjmp)
================
*/
void func_8005008C( void )
{
    func_80021D14();
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800500AC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800500F4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800502E0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050354);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800503F0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050464);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050BD4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050C14);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050C4C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050C78);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050CC4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050CF0);

/*
================
func_80050D24

Draws a random number and drops it
================
*/
void func_80050D24( void )
{
    rand();
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050D44);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050DC0);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050E04);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050E4C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050E90);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050F88);

/*
================
func_80050FD0

The party size D_800D2E68
================
*/
s16 func_80050FD0( void )
{
    return D_800D2E68;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050FDC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051010);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800513C4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051450);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800514DC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051568);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051714);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051780);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800518B8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051A20);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051B80);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051D7C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051DBC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051DFC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051E38);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051E78);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051EB4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051EF4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051F2C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051F64);

/*
================
func_80051F9C

1 when the script step at the cursor (func_80050C78) returns 0
================
*/
s32 func_80051F9C( u8 **cursor )
{
    return func_80050C78( cursor ) == 0;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051FBC);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80051FF4);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_8005202C);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80052068);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_800520C8);

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80052128);
