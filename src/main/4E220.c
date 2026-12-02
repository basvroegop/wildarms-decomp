// 4E220.c -- purpose open (placeholder unit name, R7): main menu windows split off 48D0C by their
// own copies of "%2d", "%4d/%4d", "%3d", "%2d%%" and "%7ld" (boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E28;
s16 D_800D2E68;
s16 D_800D2D50;

/*
================
func_8005EE40

Window handler 1 (open)
================
*/
void func_8005EE40( unkWindow_t *win )
{
    win->unk_20 = 500;
    func_80057DEC( win, D_800DC998, 4 );
    func_800458D0( D_800D2C58->unk_2 );
}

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

/*
================
func_8005EEB0

Window handler 3 (update). While D_800D2C5C bit 0 is set, pad bit 0x1000 with 0x8000000,
0x200000 or 0x80000 cycles unk_1C, raises or lowers the current character's level (unk_2)
================
*/
s32 func_8005EEB0( unkWindow_t *win )
{
    s32 refresh;
    s32 result;
    s32 pad;
    s32 id;
    unkCharacter_t *ch;
    unkLevel_t *levels;
    s32 i;

    refresh = 0;
    result = 0;
    if ( ( D_800D2C5C & 1 ) && ( ( pad = func_80026520() ) & 0x1000 ) ) {
        id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
        ch = &D_80133DD8.unk_14[id];
        levels = D_800187A4[id];
        if ( pad & 0x8000000 ) {
            ch->unk_1C++;
            if ( ch->unk_1C >= 5 ) {
                ch->unk_1C = 0;
            }
        }
        if ( pad & 0x200000 ) {
            if ( ch->unk_2 < 98 ) {
                ch->unk_2++;
                func_800465D8( id, ch->unk_2 );
                ch->unk_20 = levels[ch->unk_2].unk_0;
            }
        }
        if ( pad & 0x80000 ) {
            if ( ch->unk_2 > 0 ) {
                ch->unk_4 -= levels[ch->unk_2].unk_4_0;
                ch->unk_6 -= levels[ch->unk_2].unk_4_0;
                ch->unk_8 -= levels[ch->unk_2].unk_4_8;
                ch->unk_A -= levels[ch->unk_2].unk_4_8;
                ch->unk_C -= levels[ch->unk_2].unk_4_16;
                ch->unk_E -= levels[ch->unk_2].unk_4_20;
                ch->unk_10 -= levels[ch->unk_2].unk_4_24;
                ch->unk_12 -= levels[ch->unk_2].unk_4_28;
                ch->unk_14 = ch->unk_C;
                ch->unk_16 = ch->unk_E / 2;
                ch->unk_18 = ch->unk_10 / 2;
                ch->unk_1A = ch->unk_12 / 10;
                ch->unk_2--;
                ch->unk_20 = levels[ch->unk_2].unk_0;
            }
        }
    } else {
        switch ( func_80057FF0( win, 1, 1, 1, 0 ) ) {
        case -1:
            break;
        case 1:
            if ( D_800D2C4E & 0x22 ) {
                // R36 guess: retail counts an empty three-pass loop here (a body compiled out,
                // such as a debug macro that expands to nothing); without the loop it does not match
                for ( i = 0; i < 3; i++ ) {
                }
            }
            break;
        case 2:
            result = 0x20000;
            break;
        case 5:
            D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
            refresh = 1;
            break;
        case 6:
            D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
            refresh = 1;
            break;
        }
    }
    if ( refresh ) {
        func_800458D0( D_800D2C58->unk_2 );
    }
    return result;
}

// interim: the .sdata literals of func_8005F278, named while it is still asm (its C will
// use them as string literals)
char D_800D26D4[] = "%2d";
char D_800D26D8[] = "%4d/%4d";
char D_800D26E0[] = "%3d";
char D_800D26E4[] = "%2d%%";
char D_800D26EC[] = "%7ld";

INCLUDE_ASM("asm/main/nonmatchings/4E220", func_8005F278);
#ifdef NON_MATCHING
/*
================
func_8005F278

Window handler 4 (draw): the status of the current character. The frame pieces of
D_800C8A28.., the face (func_80045F84, func_80045FB0), the state icons of unk_1, the equipment
icons, the tool of unk_2F[unk_0]; then the level, the two value pairs coloured by
func_8004600C, the nine stats of D_801064C0 (func_80046274), the experience and what the next
level needs (D_800187A4; none at the top level D_800D2D50), the class name, the equipment
names, the tool name and, with unk_1 clear, the character's D_800179EC text

NON_MATCHING (same size, calls, CFG and data; 34 of 488 words): (1) the frame: retail's is 0x58,
GCC makes 0x50; retail has 8 bytes below the saved registers that no instruction touches, the
48D0C window-draw family of func_8005FE24, func_800602F8 and func_8005DA60 (an unused RECT
gives it, which is the deferred case, so it is not used here); (2) registers in the face's
texture u: retail computes face / 2 into $t0, face % 2 * 9 into $t1 and pose * 3 into $v1,
GCC here pose * 3 first. Tried: the call inside the argument, pose * 24 + face % 2 * 72,
(face % 2 * 3 + pose) * 24, both operand orders, `<< 4` and hex constants. With the RECT in
place only those 12 words of (2) are left. Its literals are string literals; while it is
asm, 48D0C keeps them as the named arrays below
================
*/
void func_8005F278( unkWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;
    unkCharacter_t  *ch;
    s32             id;
    unkLevel_t      *levels;
    s32             i;
    s32             face;
    s32             pose;
    s32             tool;

    id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
    ch = &D_80133DD8.unk_14[id];
    levels = D_800187A4[id];
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        func_80046274( ch, -1, -1 );
        for ( i = 0; i < 20; i++ ) {
            func_80057310( D_800C8A28[i], D_800C8A3C[i], D_800C8A50[i], D_800C8A64[i], D_800C8A78[i],
                           D_800C8A8C[i], 0x3C0, 0x107 );
        }
        func_80057424( 0x380, 0x100 );
        func_80057310( 20, 10, 96, 12, 0, 244, 0x3C0, 0x10F );
        func_80057424( 0, 0x1F4 );
        face = func_80045F84( id );
        pose = func_80045FB0( ch->unk_4, ch->unk_6, ch->unk_1 );
        func_80057310( 136, 8, 24, 32, ( pose * 3 + face % 2 * 9 ) * 8, face / 2 * 32 + 192,
                       face * 16, 0x1EC );
        func_80057424( 0x3C0, 0x1C0 );
        for ( i = 0; i < 8; i++ ) {
            if ( ch->unk_1 & ( 0x80 >> i ) ) {
                func_80057310( i * 8 + 192, 32, 8, 8, i * 8, 56, 0x3D0, 0x101 );
            }
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057310( 40, i * 16 + 56, 12, 12, ch->unk_24[i] % 20 * 12,
                               ch->unk_24[i] / 20 * 12, D_80011C3C[ch->unk_24[i]]->unk_0 * 16,
                               0x1F3 );
            }
        }
        func_80057424( 0x340, 0x100 );
        tool = ch->unk_2F[ch->unk_0];
        if ( tool != 0xFF ) {
            func_80057310( 40, 152, 16, 16, tool * 16, 104, 0x3F0, tool + 0x100 );
            func_80057424( 0x380, 0x100 );
        }
        D_800D2554.unk_0 = 8;
        func_80057704( 28, 28, D_800D2558, 0, "%2d", ch->unk_2 + 1 );
        func_80057704( 184, 6, func_8004600C( ch->unk_4, ch->unk_6 ), 0, "%4d/%4d", ch->unk_4,
                       ch->unk_6 );
        func_80057704( 184, 16, func_8004600C( ch->unk_8, ch->unk_A ), 0, "%4d/%4d", ch->unk_8,
                       ch->unk_A );
        D_800D2554.unk_0 = 7;
        for ( i = 0; i < 4; i++ ) {
            func_80057704( 192, i * 18 + 56, D_800D2558, 0, "%3d", D_801064C0[0][i] );
        }
        for ( ; i < 7; i++ ) {
            func_80057704( 244, i * 18 - 16, D_800D2558, 0, "%3d", D_801064C0[0][i] );
        }
        func_80057704( 244, 110, D_800D2558, 0, "%2d%%", D_801064C0[0][7] );
        func_80057704( 200, 128, D_800D2558, 0, D_80011B4C[D_801064C0[0][8]] );
        func_80057704( 208, 146, D_800D2558, 0, "%7ld", ch->unk_20 );
        if ( ch->unk_2 == D_800D2D50 ) {
            func_80057704( 208, 158, D_800D2558, 0, D_80017FAC[0] );
        } else {
            func_80057704( 208, 158, D_800D2558, 0, "%7ld", levels[ch->unk_2 + 1].unk_0 - ch->unk_20 );
        }
        D_800D2554.unk_0 = -8;
        func_80057704( 48, 28, D_800D2558, 0, D_80011B00[id] );
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057704( 56, i * 16 + 57, D_800D2558, 0, D_80011C3C[ch->unk_24[i]]->unk_1 );
            }
        }
        D_800D2554.unk_0 = -8;
        if ( tool != 0xFF ) {
            func_80057704( 60, 156, D_800D2558, 0, D_80017FD0[tool] );
        }
        if ( ch->unk_1 == 0 ) {
            func_80057704( 192, 30, D_800D2558, 0, D_800179EC[id * 6 + ch->unk_2E] );
        }
        func_80057424( 0x3C0, 0x100 );
    }
}
#endif

RECT D_800C8A08[4] = {
    { 0, 0, 272, 48 },
    { 0, 48, 160, 96 },
    { 0, 144, 160, 32 },
    { 160, 48, 112, 128 }
};

// read by func_8005F278
u8 D_800C8A28[20] = { 12, 168, 168, 8, 8, 8, 8, 8, 8, 168, 168, 168, 168, 220, 220, 220, 220, 168, 176, 176 };
u8 D_800C8A3C[20] = { 30, 8, 18, 60, 76, 92, 108, 124, 159, 58, 76, 94, 112, 58, 76, 94, 112, 130, 148, 160 };
u8 D_800C8A50[20] = { 16, 16, 16, 32, 32, 32, 32, 32, 32, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24 };
u8 D_800C8A64[20] = { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8 };
u8 D_800C8A78[20] = { 40, 40, 40, 80, 80, 80, 80, 80, 112, 112, 112, 112, 112, 144, 144, 144, 144, 56, 56, 56 };
u8 D_800C8A8C[20] = { 16, 0, 8, 0, 8, 16, 24, 32, 0, 8, 16, 24, 32, 0, 8, 16, 24, 0, 8, 16 };

unkWindowHandler_t D_800C8AA0[6] = {
    func_800584F8,
    func_8005EE40,
    func_8005EE88,
    func_8005EEB0,
    func_8005F278,
    func_8005852C
};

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

/*
================
func_8005FA78

Window handler 1 (open)
================
*/
void func_8005FA78( unkWindow_t *win )
{
    win->unk_20 = 400;
    win->unk_22 = 0;
    win->unk_24[0] = D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_2E;
    func_80057DEC( win, D_800D29E0_panels, 0 );
    func_800458BC( D_800D2C58->unk_2 );
}

/*
================
func_8005FB08

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005FB08( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005FB30

Window handler 3 (update): picks one of the six D_80017ACC entries for the current character;
left/right step through the party
================
*/
s32 func_8005FB30( unkWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;

    refresh = 0;
    cursor = -1;
    changed = 0;
    result = 0;
    prev = win->unk_24[0];
    switch ( func_80057FF0( win, D_800D2D5A, 6, 1, 0 ) ) {
    case -1:
        cursor = win->unk_24[0];
        if ( prev != cursor || func_80057238() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
        if ( ( ch->unk_1 & 0x10 ) || ( D_800D2C86 != 0 && win->unk_24[0] != 0 ) ) {
            D_800D2C88 = 3;
        } else {
            D_800D2C88 = 1;
            ch->unk_2E = win->unk_24[0];
        }
        break;
    case 2:
        result = 0x20000;
        break;
    case 4:
        refresh = 1;
        break;
    case 5:
        D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
        refresh = 1;
        win->unk_24[0] = D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_2E;
        break;
    case 6:
        D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
        refresh = 1;
        win->unk_24[0] = D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_2E;
        break;
    }
    if ( refresh ) {
        func_800458BC( D_800D2C58->unk_2 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        D_8010DFB8.unk_0[0].n = D_80017BC4[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
        func_8005715C( D_80017ACC[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] * 6 + win->unk_24[0]], changed, 24, 190, 272,
                       32, 8 );
    } else {
        func_80057208();
    }
    return result;
}

/*
================
func_8005FE24

Window handler 4 (draw): the six D_800179EC texts of the current character and the cursor
================
*/
void func_8005FE24( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    s32 id;
    unkCharacter_t *ch;
    s32 shade;
    s32 i;
    s32 colour;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source; cdk makes no phantom slots), below
    // the reload slot of panel; the window functions use RECTs. R36: declared, unused
    RECT rect;

    id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
    ch = &D_80133DD8.unk_14[id];
    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        win->unk_0.unk_6 = func_8005D9F4( win, shade );
        func_80057310( 10, ( ch->unk_2E * 16 ) | 10, 12, 12, 0, 180, 32, 0x1F3 );
        for ( i = 0; i < 6; i++ ) {
            func_80057310( 10, i * 16 + 10, 12, 12, 12, 180, 48, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = -8;
        for ( i = 0; i < 6; i++ ) {
            if ( i == 0 || D_800D2C86 == 0 ) {
                colour = D_800D2558;
            } else {
                colour = 6;
            }
            func_80057704( 22, i * 16 + 11, colour, 0, D_800179EC[id * 6 + i] );
        }
        func_80057424( 0x3C0, 0x100 );
        panel->unk_6 = shade;
        if ( win->unk_20 == 400 ) {
            func_800574CC( 8, ( ( win->unk_24[0] - win->unk_22 ) * 16 ) | 10, 80, 12, 2 );
        }
    }
}

RECT D_800C8AB8_rects[] = {};
unkWindowHandler_t D_800C8AB8[6] = {
    func_800584F8,
    func_8005FA78,
    func_8005FB08,
    func_8005FB30,
    func_8005FE24,
    func_8005852C
};

/*
================
func_80060060

Window message dispatcher: runs handler msg of D_800C8AB8 (no panels, no rects)
================
*/
void func_80060060( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AB8[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8AB8_rects, 0, 2 );
}

/*
================
func_800600BC

Window handler 1 (open)
================
*/
void func_800600BC( unkWindow_t *win )
{
    s16 rows;

    win->unk_20 = 600;
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800D29E0_panels, 0 );
    rows = 9;
    if ( D_800D2C4E & 0x22 ) {
        rows = 10;
    }
    D_800D2E28 = rows;
    win->unk_0.unk_8.h = ( rows + 1 ) * 16;
}

/*
================
func_8006012C

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8006012C( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_80060154

Window handler 3 (update): runs the cursor over D_800D2E28 rows and shows the help line of the
entry under it
================
*/
s32 func_80060154( unkWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;

    cursor = -1;
    changed = 0;
    result = 0;
    prev = win->unk_24[0];
    switch ( func_80057FF0( win, D_800D2E28, D_800D2E28, 1, 0 ) ) {
    case -1:
        cursor = win->unk_24[0];
        if ( prev != cursor || func_80057238() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        if ( win->unk_24[0] == 0 || win->unk_24[0] == 6 || win->unk_24[0] == 7 ) {
            D_800D2C88 = 1;
            result = 0x80000;
        } else if ( win->unk_24[0] == 8 ) {
            if ( func_80050E4C( 0x1FC ) != 0 ) {
                D_800D2C88 = 3;
            } else {
                D_800D2C88 = 1;
                result = 0x680000;
            }
        } else {
            result = ( win->unk_24[0] << 24 ) | 0x4000C;
        }
        break;
    case 2:
        result = 0x20000;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        func_8005715C( D_80017C7C[cursor], changed, 24, 190, 272, 32, 8 );
    } else {
        func_80057208();
    }
    return result;
}

/*
================
func_800602F8

Window handler 4 (draw): the D_800D2E28 entries of D_80017BEC with their icons, and the cursor;
entry 8 is dimmed while flag 0x1FC is set
================
*/
void func_800602F8( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    s32 i;
    s32 shade;
    s32 colour;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source; cdk makes no phantom slots), so it
    // is a declared object; the window functions use RECTs. R36: declared, unused
    RECT rect;

    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        for ( i = 0; i < D_800D2E28; i++ ) {
            panel->unk_6 = ( i == 8 && func_80050E4C( 0x1FC ) != 0 ) ? shade / 2 : shade;
            func_80057310( 10, i * 16 + 10, 12, 12, D_80017BEC[i]->unk_0 * 12, D_80017BEC[i]->unk_1 * 12,
                           D_80017BEC[i]->unk_2 * 16, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        panel->unk_6 = shade;
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < D_800D2E28; i++ ) {
            if ( i != 8 || func_80050E4C( 0x1FC ) == 0 ) {
                colour = D_800D2558;
            } else {
                colour = 6;
            }
            func_80057704( 22, i * 16 + 11, colour, 0, D_80017BEC[i]->unk_3 );
        }
        func_80057424( 0x3C0, 0x100 );
        if ( win->unk_1C & 0x40000000 ) {
            func_800574CC( 8, ( ( win->unk_24[0] - win->unk_22 ) * 16 ) | 10, 96, 13, 2 );
        } else {
            func_800574CC( 8, ( ( win->unk_24[0] - win->unk_22 ) * 16 ) | 10, 96, 13, 1 );
        }
    }
}

RECT D_800C8AD0_rects[] = {};
unkWindowHandler_t D_800C8AD0[6] = {
    func_800584F8,
    func_800600BC,
    func_8006012C,
    func_80060154,
    func_800602F8,
    func_8005852C
};

/*
================
func_8006052C

Window message dispatcher: runs handler msg of D_800C8AD0 (no panels, no rects)
================
*/
void func_8006052C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AD0[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8AD0_rects, 0, 2 );
}
