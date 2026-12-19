// 4C9D8.c -- purpose open (placeholder unit name, R7): the equipment slot window and the picker it opens,
// split off 4A38C (its own copies of "%3d" and "%2d%%"; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;

/*
================
func_8005D5F8

Window handler 1 (open)
================
*/
void func_8005D5F8( menuWindow_t *win )
{
    win->unk_20 = 300;
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800DC938, 2 );
}

/*
================
func_8005D630

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005D630( menuWindow_t *win )
{
    func_80057E68( win, D_800DC938, 2 );
}

/*
================
func_8005D658

Window handler 3 (update): the five equipment slots of the current character; entry 5 fills the
slots other than 1 and 4 from D_8010E6C0, left/right step through the party

Its stack frame has bytes no instruction touches: GCC 2.7.2 gives a stack slot to every pseudo
that combine leaves dead (a folded slt or sign extension, or the address of a member of
D_80133DD8), so the frame records how the source was written
================
*/
s32 func_8005D658( menuWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;
    s32 slot;
    s32 id;
    char *text;

    cursor = -1;
    changed = 0;
    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    result = 0;
    switch ( win->unk_20 ) {
    case 300:
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, 6, 6, 1, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( ch->unk_1 & 0x10 ) {
                D_800D2C88 = 3;
            } else {
                D_800D2C88 = 1;
                if ( win->unk_24[0] == 5 ) {
                    for ( slot = 0; slot < 5; slot++ ) {
                        if ( slot != 1 && slot != 4 ) {
                            func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], slot );
                            func_80045E74();
                            while ( D_800D2D5A != 0 ) {
                                D_800D2D5A--;
                                if ( D_80104E00[D_800D2D5A] != 0 ) {
                                    id = D_8010E6C0[D_800D2D5A];
                                    if ( ch->unk_24[slot] < D_80133DD8.unk_174[id] ) {
                                        func_80046EE0( ch, slot, id );
                                    }
                                }
                            }
                        }
                    }
                    win->unk_24[0] = 5;
                } else {
                    result = 0x40005;
                    win->unk_20 = 301;
                    D_800D2C58->unk_6 = win->unk_24[0];
                }
            }
            break;
        case 2:
            win->unk_20 = 300;
            result = 0x20000;
            break;
        case 5:
            D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_24[0] = 0;
            win->unk_22 = 0;
            break;
        case 6:
            D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_24[0] = 0;
            win->unk_22 = 0;
            break;
        }
        break;
    case 301:
        win->unk_20 = 300;
        break;
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( cursor == 5 || ch->unk_24[cursor] < 0 ) {
            text = D_80017EFC[cursor];
        } else {
            text = D_80012B18[ch->unk_24[cursor]];
        }
        func_8005715C( text, changed, 24, 190, 272, 32, PANELF_INSTANT );
    } else {
        func_80057208();
    }
    return result;
}

/*
================
func_8005D9F4

Halves value when the current character has flag 0x10 set
================
*/
s32 func_8005D9F4( menuWindow_t *win, s32 value )
{
    if ( D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_1 & 0x10 ) {
        value /= 2;
    }
    return value;
}

/*
================
func_8005DA60

Window handler 4 (draw): the five equipment slots of the current character, their entries
from D_80011C3C, and the cursor
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail fills the last
// bne slot with li a0 because $v0 is live at the exit; decision A)
s32 func_8005DA60( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    unkCharacter_t *ch;
    s32 shade;
    s32 i;
    s32 y;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source), as in func_8005FE24 and
    // func_800602F8; the window functions use RECTs. R36: declared, unused
    RECT rect;

    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    panel = &win->unk_0;
    if ( win->unk_0.state == PANEL_OPEN ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.bright;
        win->unk_0.bright = func_8005D9F4( win, shade );
        for ( i = 0; i < 5; i++ ) {
            func_80057310( 8, i * 16 + 16, 32, 8, 80, i * 8, 0x3C0, 0x107 );
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057310( 38, i * 16 + 12, 12, 12, ch->unk_24[i] % 20 * 12, ch->unk_24[i] / 20 * 12,
                               D_80011C3C[ch->unk_24[i]]->unk_0 * 16, 0x1F3 );
            }
        }
        func_80057424( 0x340, 0x100 );
        func_80057310( 36, 108, 72, 8, 176, 0, 0x3C0, 0x107 );
        func_80057424( 0x380, 0x100 );
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057704( 50, i * 16 + 13, D_800D2558, 0, D_80011C3C[ch->unk_24[i]]->unk_1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        panel->bright = shade;
        if ( win->unk_24[0] != 5 ) {
            y = win->unk_24[0] * 16 + 12;
        } else {
            y = 106;
        }
        if ( win->unk_20 == 300 ) {
            func_800574CC( 8, y, 129, 12, 2 );
        }
        if ( win->unk_20 == 301 ) {
            func_800574CC( 8, y, 129, 12, 1 );
        }
    }
}

RECT D_800C89B8[2] = {
    { 0, 0, 144, 96 },
    { 0, 96, 144, 32 }
};

menuWindowHandler_t D_800C89C8[6] = {
    func_800584F8,
    func_8005D5F8,
    func_8005D630,
    func_8005D658,
    func_8005DA60,
    func_8005852C
};

/*
================
func_8005DDB0

Window message dispatcher: runs handler msg of D_800C89C8
================
*/
void func_8005DDB0( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89C8[msg]( win, arg2, arg3, D_800DC938, D_800C89B8, 2, 2 );
}

/*
================
func_8005DE0C

Window handler 1 (open)
================
*/
void func_8005DE0C( menuWindow_t *win )
{
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800DC968, 2 );
    func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], D_800D2C58->unk_6 );
    D_800D2F88 = 14;
}

/*
================
func_8005DE80

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005DE80( menuWindow_t *win )
{
    func_80057E68( win, D_800DC968, 2 );
}

/*
================
func_8005DEA8

Window handler 3 (update): picks an entry of D_8010E6C0 for the current character and shows its
D_80012B18 text; left/right step through the party
================
*/
s32 func_8005DEA8( menuWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;
    s32 slot;
    char *text;

    refresh = 0;
    cursor = -1;
    changed = 0;
    result = 0;
    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    prev = win->unk_24[0];
    switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88, 1, 0 ) ) {
    case -1:
        cursor = win->unk_24[0];
        if ( prev != cursor || func_80057238() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        slot = win->unk_24[0];
        D_800D2C88 = 1;
        func_80046EE0( ch, D_800D2C58->unk_6, D_80104E00[slot] != 0 ? D_8010E6C0[slot] : -1 );
        refresh = 1;
        // fall through
    case 2:
        result = 0x20000;
        break;
    case 5:
        refresh = 1;
        D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
        win->unk_24[0] = 0;
        win->unk_22 = 0;
        break;
    case 6:
        refresh = 1;
        D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
        win->unk_24[0] = 0;
        win->unk_22 = 0;
        break;
    }
    if ( refresh ) {
        func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], D_800D2C58->unk_6 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( D_80104E00[cursor] != 0 ) {
            text = D_80012B18[D_80133DD8.unk_174[D_8010E6C0[cursor]]];
        } else {
            text = NULL;
        }
        func_8005715C( text, changed, win->unk_0.rect.x,
                       win->unk_0.rect.y + win->unk_0.rect.h - 32, win->unk_0.rect.w, 32, PANELF_NO_SHADOW | PANELF_INSTANT );
        D_800D2F88 = 12;
        if ( cursor - win->unk_22 >= 12 ) {
            win->unk_22++;
        }
    } else {
        func_80057208();
        D_800D2F88 = 14;
    }
    return result;
}

/*
================
func_8005E17C

Window handler 4 (draw): the status of the current character beside the D_8010E6C0 list. The
frame pieces, the face (func_80045F84, func_80045FB0), the state icons of unk_1, the icon of
equipment slot D_800D2C58->unk_6, the changed-stat markers of D_801064C0, the list icons from
row unk_22; then the name, level, the two value pairs coloured by func_8004600C, the stats with
the new values beside the changed ones, the slot's entry name, the character's D_800179EC text
(unk_1 clear), the counts and names of the list, and the cursors
================
*/
void func_8005E17C( menuWindow_t *win, u_long *ot )
{
    unkCharacter_t  *ch;
    s32             id;
    s32             i;
    s32             pose;
    s32             col;    // the n's first column in the n sheet, in 8-pixel units
    s32             n;
    s32             count;
    s32             y;      // the cursor's row, in pixels
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;

    id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
    ch = &D_80133DD8.unk_14[id];
    if ( win->unk_0.state == PANEL_OPEN ) {
        func_80057ADC( ot, &win->unk_0 );
        if ( D_800D2F88 < D_800D2D5A ) {
            y = win->unk_24[0] * 12;
            func_80057A7C( y * ( D_800D2F88 - 1 ) / ( D_800D2D5A - 1 ) + 12 );
        }
        func_80046274( ch, D_800D2C58->unk_6, win->unk_24[0] );
        func_80057310( 14, 44, 16, 8, 40, 16, 0x3C0, 0x107 );
        func_80057310( 46, 21, 16, 8, 40, 0, 0x3C0, 0x107 );
        func_80057310( 46, 31, 16, 8, 40, 8, 0x3C0, 0x107 );
        func_80057310( 16, 60, 32, 8, 80, D_800D2C58->unk_6 * 8, 0x3C0, 0x107 );
        for ( i = 0; i < 4; i++ ) {
            func_80057310( 16, i * 10 + 92, 24, 8, 112, i * 8 + 8, 0x3C0, 0x107 );
        }
        for ( i = 0; i < 4; i++ ) {
            func_80057310( 16, i * 10 + 132, 24, 8, 144, i * 8, 0x3C0, 0x107 );
        }
        func_80057310( 16, 172, 24, 8, 56, 0, 0x3C0, 0x107 );
        func_80057424( 0x380, 0x100 );
        n = func_80045F84( id );
        pose = func_80045FB0( ch->unk_4, ch->unk_6, ch->unk_1 );
        col = n % 2 * 9;
        func_80057310( 16, 8, 24, 32, ( pose * 3 + col ) * 8, n / 2 * 32 + 192, n * 16,
                       0x1EC );
        func_80057424( 0x3C0, 0x1C0 );
        for ( i = 0; i < 8; i++ ) {
            if ( ch->unk_1 & ( 0x80 >> i ) ) {
                func_80057310( i * 8 + 52, 45, 8, 8, i * 8, 56, 0x3D0, 0x101 );
            }
        }
        func_80057424( 0x380, 0x100 );
        // RULE-EXCEPTION: R30, i is the equipment slot here and below: retail loads it into the
        // loop index's register (s3); a slot local of its own stays in v0
        i = D_800D2C58->unk_6;
        if ( ch->unk_24[i] >= 0 ) {
            func_80057310( 16, 68, 12, 12, ch->unk_24[i] % 20 * 12, ch->unk_24[i] / 20 * 12,
                           D_80011C3C[ch->unk_24[i]]->unk_0 * 16, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        for ( i = 0; i < 8; i++ ) {
            if ( D_801064C0[0][i] != D_801064C0[1][i] ) {
                func_80057310( 68, i * 10 + 91, 8, 12, ( D_801322B8.unk_0 << 1 & 0x18 ) + 176,
                               D_801064C0[0][i] > D_801064C0[1][i] ? 20 : 8, 0x3D0, 0x109 );
            }
        }
        if ( D_801064C0[0][i] != D_801064C0[1][i] ) {
            // the width of the condition word: a flat index into the 7-byte rows and a test at the
            // top (retail indexes row * 7 + n every pass and tests before the jump back)
            for ( n = 0; ; n++ ) {
                if ( D_80011B4C[0][D_801064C0[0][8] * 7 + n] == ' '
                     || D_80011B4C[0][D_801064C0[0][8] * 7 + n] == '\0' ) {
                    break;
                }
            }
            func_80057310( n * 8 + 48, i * 10 + 91, 8, 12, ( D_801322B8.unk_0 << 1 & 0x18 ) + 176,
                           D_801064C0[0][i] > D_801064C0[1][i] ? 20 : 8, 0x3D0, 0x109 );
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 64 ) {
                n = D_80133DD8.unk_174[D_8010E6C0[i + win->unk_22]];
                func_80057310( 140, i * 12 + 12, 12, 12, n % 20 * 12, n / 20 * 12,
                               D_80011C3C[n]->unk_0 * 16, 0x1F3 );
            }
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = -8;
        func_80057704( 52, 7, func_80045FEC( ch ), 0, "%8s", D_80011ABC[id] );
        D_800D2554.unk_0 = 8;
        func_80057704( 30, 42, D_800D2558, 0, "%2d", ch->unk_2 + 1 );
        D_800D2554.unk_0 = 6;
        func_80057704( 62, 19, func_8004600C( ch->unk_4, ch->unk_6 ), 0, "%4d/%4d", ch->unk_4,
                       ch->unk_6 );
        func_80057704( 62, 29, func_8004600C( ch->unk_8, ch->unk_A ), 0, "%4d/%4d", ch->unk_8,
                       ch->unk_A );
        D_800D2554.unk_0 = 7;
        for ( i = 0; i < 7; i++ ) {
            func_80057704( 40, i * 10 + 90, D_800D2558, 0, "%3d", D_801064C0[0][i] );
        }
        func_80057704( 40, 160, D_800D2558, 0, "%2d%%", D_801064C0[0][7] );
        func_80057704( 48, 170, D_800D2558, 0, D_80011B4C[D_801064C0[0][8]] );
        for ( i = 0; i < 7; i++ ) {
            if ( D_801064C0[0][i] > D_801064C0[1][i] ) {
                func_80057704( 80, i * 10 + 90, 7, 0, "%3d", D_801064C0[1][i] );
            } else if ( D_801064C0[0][i] < D_801064C0[1][i] ) {
                func_80057704( 80, i * 10 + 90, 3, 0, "%3d", D_801064C0[1][i] );
            }
        }
        if ( D_801064C0[0][7] > D_801064C0[1][7] ) {
            func_80057704( 80, 160, 7, 0, "%2d%%", D_801064C0[1][7] );
        } else if ( D_801064C0[0][7] < D_801064C0[1][7] ) {
            func_80057704( 80, 160, 3, 0, "%2d%%", D_801064C0[1][7] );
        }
        D_800D2554.unk_0 = -7;
        i = D_800D2C58->unk_6;
        if ( ch->unk_24[i] >= 0 ) {
            func_80057704( 32, 69, D_800D2558, 0, D_80011C3C[ch->unk_24[i]]->unk_1 );
        }
        if ( ch->unk_1 == 0 ) {
            func_80057704( 52, 42, D_800D2558, 0, D_800179EC[id * 6 + ch->unk_2E] );
        }
        D_800D2554.unk_0 = 8;
        for ( i = 0; i < D_800D2F88; i++ ) {
            count = D_80104E00[i + win->unk_22];
            if ( count != 0 && i + win->unk_22 < 64 ) {
                func_80057704( 244, i * 12 + 13, D_800D2558, 0, "%2d", count );
            }
        }
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 64 ) {
                n = D_80133DD8.unk_174[D_8010E6C0[i + win->unk_22]];
                func_80057704( 152, i * 12 + 13, D_800D2558, 0, D_80011C3C[n]->unk_1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        func_800574CC( 138, ( win->unk_24[0] - win->unk_22 ) * 12 + 12, 124, 12, 2 );
        func_800574CC( 15, 60, 102, 21, 1 );
    }
}

RECT D_800C89E0[2] = {
    { 0, 0, 128, 192 },
    { 128, 0, 144, 192 }
};

menuWindowHandler_t D_800C89F0[6] = {
    func_800584F8,
    func_8005DE0C,
    func_8005DE80,
    func_8005DEA8,
    func_8005E17C,
    func_8005852C
};

/*
================
func_8005EDE4

Window message dispatcher: runs handler msg of D_800C89F0
================
*/
void func_8005EDE4( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89F0[msg]( win, arg2, arg3, D_800DC968, D_800C89E0, 2, 2 );
}
