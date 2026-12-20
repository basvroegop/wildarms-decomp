// 48D0C.c -- purpose open (placeholder unit name, R7): the party menu frame and its first window
// (boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
UnkStruct_800D2E04 D_800D2E0C;

// BUG: besides the record itself, this unit was compiled against a loose byte at D_800D2E0C + 6 (the low byte of the record's
// sound field unk_6), not the record (decision N in AGENTS.md): retail reads and writes it with
// lbu/sb, which no access to the s16 member gives
extern u8               D_800D2E12;     // RULE-EXCEPTION: R2, decision N (see above)

/*
================
func_8005992C

Fills D_800D2D00 with character ids 0..2 in party order (-1 for an absent one) and returns
the entry of the party leader
================
*/
s32 func_8005992C( void )
{
    s32 n;
    s32 leader;
    s32 id;
    s32 i;

    n = 0;
    leader = 0;
    for ( id = 0; id < 3; id++ ) {
        if ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 ) {
            D_800D2D00[n++] = id;
            leader = D_80133DD8.unk_8.unk_0[0];
        } else {
            D_800D2D00[n] = -1;
            for ( i = 0; i < D_800D2E68; i++ ) {
                if ( D_80133DD8.unk_8.unk_0[i] == id ) {
                    if ( i == 0 ) {
                        leader = n;
                    }
                    D_800D2D00[n++] = id;
                }
            }
        }
    }
    return leader;
}

s16 D_800C892C[3][2] = {
    { 24, 32 },
    { 12, 16 },
    { 0, 0 }
};

/*
================
func_80059A3C

Runs the party menu for one frame (the twin of 472B0's Menu_RunMainMenu for the record D_800D2E0C):
state 0 opens the n party windows (three in the flag-0x1F7 case, else the party size) on pad
0x8000000, placed by the party size; state 1 hands the pad to the active window, picks the
character (Fld_SetLeader) or cancels, and moves the cursor with 0x4000/0x8000. Returns the pad
bits left over
================
*/
s32 func_80059A3C( s32 pad )
{
    menuWindow_t *win;
    s32 n;
    s32 i;
    s32 ok;

    if ( !( D_800D2C50 & 0x20000000 ) ) {
        if ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 ) {
            n = 3;
        } else {
            n = D_800D2E68;
        }
        D_800D2C6C = &D_800D2E0C;
        switch ( D_800D2C6C->unk_0 ) {
        case 0:
            if ( func_80058A08() == 0 ) {
                break;
            }
            if ( D_800D2E12 == 0
                 && ( ( D_800D2C50 & 0x60000006 ) || D_800D2C38 != 0 || D_8010DFB8.unk_D4 != 0
                      || ( D_800D25FA | D_800D25FC ) != 0 || D_800D2638 != 0
                      || D_80133DD8.unk_410->unk_14A.unk_0 != 0 || D_800D2D44 != 0
                      || D_80133DD8.unk_410->unk_F2 != 0
                      || ( D_80133DD8.unk_410->unk_60.unk_0 != 0
                           && D_80133DD8.unk_410->unk_60.unk_2 != 3 ) ) ) {
                if ( D_800D2C4F != 0 && ( pad & 0x8000000 ) ) {
                    func_80024F48();
                }
                break;
            }
            if ( !( pad & 0x8000000 ) && D_800D2E12 == 0 ) {
                break;
            }
            D_800D2C6C->unk_2 = func_8005992C();
            D_800D2C50 |= 0x8000004;
            D_800D2C6C->unk_0 = 1;
            for ( i = 0; i < n; i++ ) {
                win = &D_8012F738[9 + i];
                win->flags = ( i == D_800D2C6C->unk_2 ) ? WINF_SHOWN | WINF_FOCUS : WINF_SHOWN;
                win->dispatch( WINMSG_OPEN, win, 0, 0, D_800D2D00[i] );
                // the y adds the same first entry of the row as the x (retail reads offset 0 for
                // both). The row is dereferenced (*row): written [n - 1][0], GCC keeps an addiu -1
                // that retail folds into the table address
                win->panel.rect.x = D_800C885C[9 + i].rect.x
                                     + ( ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 )
                                             ? 0 : *D_800C892C[n - 1] );
                win->panel.rect.y = D_800C885C[9 + i].rect.y
                                     + ( ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 )
                                             ? 0 : *D_800C892C[n - 1] );
            }
            func_800641E0( 0x18 );
            break;
        case 1:
            D_800D2CB4 &= ~0x4;
            for ( i = 0; i < D_800D2660; i++ ) {
                win = D_8012F978[D_8012FA18[i]];
                if ( !( win->flags & WINF_FOCUS ) ) {
                    continue;
                }
                win->dispatch( WINMSG_UPDATE, win );
                if ( pad & 0x8280000 ) {
                    ok = 1;
                    if ( pad & 0x8200000 ) {
                        if ( func_80050E4C( D_800D2D00[D_800D2C6C->unk_2] + 0x1F4 ) != 0 ) {
                            func_800641E0( 3 );
                            ok = 0;
                        } else {
                            func_800641E0( 1 );
                            D_8010DFB8.unk_12C = D_800D2D00[D_800D2C6C->unk_2];
                            Fld_SetLeader( D_800D2D00[D_800D2C6C->unk_2] );
                            pad &= ~0x28200000;
                        }
                    } else {
                        func_800641E0( 0x19 );
                        D_8010DFB8.unk_12C = D_80133DD8.unk_8.unk_0[0];
                    }
                    if ( ok ) {
                        D_800D2C6C->unk_0 = 0;
                        D_800D2C50 &= ~0x8000005;
                        for ( i = 0; i < D_800D2660; i++ ) {
                            win = D_8012F978[D_8012FA18[i]];
                            if ( win->flags & WINF_SHOWN ) {
                                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                                win->dispatch( WINMSG_CLOSE, win );
                            }
                        }
                        pad = 0;
                        D_800D2E12 = 0;
                    }
                }
                if ( pad & 0xC000 ) {
                    for ( i = 0; i < D_800D2660; i++ ) {
                        win = D_8012F978[D_8012FA18[i]];
                        if ( win->flags & WINF_FOCUS ) {
                            win->flags &= ~WINF_FOCUS;
                        }
                    }
                    if ( ( pad & 0x4000 ) && D_800D2C6C->unk_2 > 0 ) {
                        D_800D2C6C->unk_2--;
                        func_800641E0( 0 );
                    }
                    if ( ( pad & 0x8000 ) && D_800D2C6C->unk_2 < n - 1 ) {
                        D_800D2C6C->unk_2++;
                        func_800641E0( 0 );
                    }
                    for ( i = 0; i < n; i++ ) {
                        win = &D_8012F738[9 + i];
                        win->flags = ( i == D_800D2C6C->unk_2 ) ? WINF_SHOWN | WINF_FOCUS
                                                                : WINF_SHOWN;
                        win->dispatch( WINMSG_OPEN, win, 0, 0, D_800D2D00[i] );
                    }
                }
                break;
            }
            D_800D2CB4 |= 0x4;
            break;
        }
        if ( D_800D2C50 & 0x4 ) {
            D_800D2C50 |= 0x8000000;
        }
    }
    return pad;
}

/*
================
func_8005A164

Window handler 1 (open)
================
*/
void func_8005A164( menuWindow_t *win )
{
    win->mode = 0;
    if ( win->flags & 0x100 ) {
        win->mode = 900;
        win->top = 0;
        win->cursor[0] = D_800D2C58->unk_2;
    }
    if ( win->flags & 0x200 ) {
        win->mode = 902;
        win->top = 0;
        win->cursor[1] = 0;
    }
    Menu_OpenWindow( win, D_800DC8D8, 2 );
}

/*
================
func_8005A1E0

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005A1E0( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800DC8D8, 2 );
}

/*
================
func_8005A208

Window handler 3 (update): modes 900/901 pick a party slot, 902/903 pick a second one
================
*/
s32 func_8005A208( menuWindow_t *win )
{
    s32 result;

    result = 0;
    switch ( win->mode ) {
    case 900:
        D_800D2C58->unk_2 = win->cursor[0];
        switch ( Menu_MoveCursor( win, D_800D2E68, 3, 1, 0 ) ) {
        case 1:
            D_800D2C88 = 1;
            switch ( win->menu ) {
            case MENU_SKILL:
                result = WINR_OPEN | MENU_SKILL;
                break;
            case MENU_EQUIP:
                result = WINR_OPEN | MENU_EQUIP;
                break;
            case MENU_AUTO_BATTLE:
                result = WINR_OPEN | MENU_AUTO_BATTLE;
                break;
            case MENU_STATUS:
                result = WINR_OPEN | MENU_STATUS;
                break;
            default:
                result = WINR_ACTION;
                break;
            }
            if ( result != 0 ) {
                win->mode = 901;
            }
            break;
        case 2:
            win->mode = 0;
            result = WINR_BACK;
            break;
        case 3:
            break;
        }
        break;
    case 901:
        win->mode = 900;
        break;
    case 902:
        D_800D2C58->unk_4 = win->cursor[1];
        switch ( Menu_MoveCursor( win, D_800D2E68, 3, 1, 1 ) ) {
        case 1:
            result = WINR_ACTION;
            win->mode = 903;
            break;
        case 2:
            D_800D2C58->unk_4 = -1;
            result = WINR_BACK;
            win->mode = ( win->menu != MENU_ITEM ) ? 901 : 0;
            break;
        case 3:
            break;
        }
        break;
    case 903:
        win->mode = 902;
        break;
    }
    return result;
}

/*
================
func_8005A3EC

Window handler 4 (draw): the party status window. Per member the frame pieces, the face
(func_80045F84, func_80045FB0), the state icons of unk_1, the name, level and the two value
pairs; the tool of the leader; then, while picking (modes 902 and 903), the four stats of
D_801064C0 or the D_80011B4C word (item 0xF0 under the cursor) with their markers, else the
value of unk_404; last the cursors
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail leaves the slot of
// the mode test's beq empty because $v0 is live at the exit; decision A, as func_8005B5F8)
s32 func_8005A3EC( menuWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;
    menuPanel_t      *panel;
    unkCharacter_t  *ch;
    s32             i;      // RULE-EXCEPTION: R30, also the stat under the cursor: retail keeps it
                            // in the loop index's register (s3; US and EU)
    s32             id;
    s32             face;   // RULE-EXCEPTION: R30, also the state bit counter: retail keeps both in
                            // one pseudo (s2); a counter of its own costs 44 words in US and EU
    s32             pose;
    s32             col;    // the face's first column in the face sheet, as func_8005F278
    s32             tool;
    s32             pick;   // picking a stat or a word (modes 902, 903)
    s32             word;   // the item under the cursor is 0xF0: show the D_80011B4C word

    panel = &win->panel;
    if ( panel->state == PANEL_OPEN ) {
        pick = win->mode == 902 || win->mode == 903;
        if ( pick ) {
            word = 0;
            if ( win->menu == MENU_ITEM && D_80133DD8.unk_274[D_800D2C58->unk_C] != 0 ) {
                word = D_80133DD8.unk_174[D_800D2C58->unk_C] == 0xF0;
            }
        }
        Menu_SetDrawTarget( ot, panel );
        if ( !( win->flags & WINF_FOCUS ) && D_800D2C58->unk_2 >= 0 ) {
            win->cursor[0] = D_800D2C58->unk_2;
        }
        for ( i = 0; i < D_800D2E68; i++ ) {
            Menu_DrawSprt( 14, i * 48 + 44, 16, 8, 40, 16, 0x3C0, 0x107 );
            Menu_DrawSprt( 46, i * 48 + 21, 16, 8, 40, 0, 0x3C0, 0x107 );
            Menu_DrawSprt( 46, i * 48 + 31, 16, 8, 40, 8, 0x3C0, 0x107 );
        }
        if ( pick ) {
            if ( word ) {
                Menu_DrawSprt( 12, 172, 24, 8, 56, 0, 0x3C0, 0x107 );
            } else {
                for ( i = 0; i < 4; i++ ) {
                    Menu_DrawSprt( i % 2 * 56 + 12, i / 2 * 12 + 166, 24, 8, 112, i * 8 + 8, 0x3C0,
                                   0x107 );
                }
            }
        } else {
            Menu_DrawSprt( 96, 176, 24, 8, 144, 32, 0x3C0, 0x107 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80133DD8.unk_8.unk_0[i];
            ch = &D_80133DD8.unk_14[id];
            face = func_80045F84( id );
            pose = func_80045FB0( ch->unk_4, ch->unk_6, ch->unk_1 );
            col = face % 2 * 9;
            Menu_DrawSprt( 16, i * 48 + 8, 24, 32, ( pose * 3 + col ) * 8,
                           face / 2 * 32 + 192, face * 16, 0x1EC );
            Menu_SetTPage( 0x3C0, 0x1C0 );
        }
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80133DD8.unk_8.unk_0[i];
            ch = &D_80133DD8.unk_14[id];
            for ( face = 0; face < 8; face++ ) {
                if ( ch->unk_1 & ( 0x80 >> face ) ) {
                    Menu_DrawSprt( face * 8 + 52, i * 48 + 45, 8, 8, face * 8, 56, 0x3D0,
                                   0x101 );
                }
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
        ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[0]];
        tool = ch->unk_2F[ch->unk_0];
        if ( !pick && tool != 0xFF ) {
            Menu_DrawSprt( 14, 168, 16, 16, tool * 16, 104, 0x3F0, tool + 0x100 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80133DD8.unk_8.unk_0[i];
            D_800D2554.unk_0 = -8;
            ch = &D_80133DD8.unk_14[id];
            Menu_Printf( 52, i * 48 + 7, func_80045FEC( ch ), 0, "%8s", D_80011ABC[id] );
            D_800D2554.unk_0 = 8;
            Menu_Printf( 30, i * 48 + 42, D_800D2558, 0, "%2d", ch->unk_2 + 1 );
            D_800D2554.unk_0 = 6;
            Menu_Printf( 62, i * 48 + 19, func_8004600C( ch->unk_4, ch->unk_6 ), 0, "%4d/%4d",
                         ch->unk_4, ch->unk_6 );
            Menu_Printf( 62, i * 48 + 29, func_8004600C( ch->unk_8, ch->unk_A ), 0, "%4d/%4d",
                         ch->unk_8, ch->unk_A );
            D_800D2554.unk_0 = -8;
            if ( ch->unk_1 == 0 ) {
                Menu_Printf( 52, i * 48 + 42, D_800D2558, 0, D_800179EC[id * 6 + ch->unk_2E] );
            }
        }
        D_800D2554.unk_0 = 8;
        if ( pick ) {
            id = D_80133DD8.unk_8.unk_0[win->cursor[1]];
            func_80046274( &D_80133DD8.unk_14[id], -1, -1 );
            if ( win->menu == MENU_ITEM && D_80133DD8.unk_274[D_800D2C58->unk_C] != 0 ) {
                if ( word ) {
                    // the width of the word: a flat index into the 7-byte rows and a test at
                    // the top, as func_8005E17C
                    for ( i = 0; ; i++ ) {
                        if ( D_80011B4C[0][D_801064C0[0][8] * 7 + i] == ' '
                             || D_80011B4C[0][D_801064C0[0][8] * 7 + i] == '\0' ) {
                            break;
                        }
                    }
                    if ( D_801064C0[0][8] < 4 ) {
                        Menu_SetTPage( 0x3C0, 0x100 );
                        Menu_DrawSprt( i * 8 + 40, 172, 6, 8,
                                       ( D_801322B8.unk_0 << 1 & 0x18 ) + 208, 8, 0x3D0, 0x109 );
                        Menu_SetTPage( 0x380, 0x100 );
                    }
                } else {
                    if ( D_80133DD8.unk_174[D_800D2C58->unk_C] >= 28
                         && D_80133DD8.unk_174[D_800D2C58->unk_C] < 32 ) {
                        i = D_80133DD8.unk_174[D_800D2C58->unk_C] - 28;
                        if ( D_801064C0[0][i] < 999 ) {
                            Menu_SetTPage( 0x3C0, 0x100 );
                            Menu_DrawSprt( i % 2 * 56 + 60, i / 2 * 12 + 166, 6, 8,
                                           ( D_801322B8.unk_0 << 1 & 0x18 ) + 208, 8, 0x3D0,
                                           0x109 );
                            Menu_SetTPage( 0x380, 0x100 );
                        }
                    }
                }
            }
            if ( word ) {
                Menu_Printf( 40, 170, D_800D2558, 0, D_80011B4C[D_801064C0[0][8]] );
            } else {
                for ( i = 0; i < 4; i++ ) {
                    Menu_Printf( i % 2 * 56 + 36, i / 2 * 12 + 164, D_800D2558, 0, "%3d",
                                 D_801064C0[0][i] );
                }
            }
        } else {
            Menu_Printf( 38, 174, D_800D2558, 0, "%7ld", D_80133DD8.unk_404 );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        if ( win->mode != 0 ) {
            if ( win->mode == 900 ) {
                if ( win->flags & WINF_SELECT_ALL ) {
                    Menu_DrawCursor( 8, 8, 112, D_800D2E68 * 48, 2 );
                } else {
                    Menu_DrawCursor( 8, win->cursor[0] * 48 | 8, 112, 48, 2 );
                }
            }
            if ( win->mode == 901 ) {
                Menu_DrawCursor( 8, win->cursor[0] * 48 | 8, 112, 48, 1 );
            }
            if ( win->mode == 902 || win->mode == 903 ) {
                if ( win->menu != MENU_ITEM ) {
                    Menu_DrawCursor( 8, win->cursor[0] * 48 | 8, 112, 48, 1 );
                }
                if ( win->flags & WINF_SELECT_ALL ) {
                    Menu_DrawCursor( 8, 8, 112, D_800D2E68 * 48, 2 );
                } else {
                    Menu_DrawCursor( 8, win->cursor[1] * 48 | 8, 112, 48, 2 );
                }
            }
        }
    }
}

RECT D_800C8938[2] = {
    { 0, 0, 128, 160 },
    { 0, 160, 128, 32 }
};

menuWindowHandler_t D_800C8948[6] = {
    Menu_WinSetup,
    func_8005A164,
    func_8005A1E0,
    func_8005A208,
    func_8005A3EC,
    Menu_WinDrawPanels
};

/*
================
Menu_PartyWindow

Message dispatcher of the party window, D_8012F738[0]: picks a character for the menus of Skill,
Equip, Auto Battle and Status, and the target of an item; runs handler msg of D_800C8948
================
*/
void Menu_PartyWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8948[msg]( win, arg2, arg3, D_800DC8D8, D_800C8938, 2, 2 );
}
