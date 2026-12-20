// 966F8.c -- VRAM image helpers and the name entry panels; placeholder unit name (R7)

#include "common.h"
#include "main/main.h"

#include <memory.h>
#include <strings.h>

// .sdata
RECT    D_800D2930 = { 24, 76, 272, 144 };
RECT    D_800D2938 = { 88, 24, 48, 48 };
RECT    D_800D2940 = { 0, 0, 0, 0 };
char    D_800D2948[] = "%10s";
char    D_800D2950[] = " ";

// .sbss: this unit reaches them through $gp
s16     D_800D2B30;
s16     D_800D2B34;
s16     D_800D2B38;
s16     D_800D2B3C;
s16     D_800D2B40;
s16     D_800D2B44;
s16     D_800D2B48;
s16     D_800D2B4C;

u_long  *D_800D3000;                /* .sbss common: this unit reaches it through $gp */

/*
================
func_800A7318

Loads an image to VRAM and waits for it
================
*/
void func_800A7318( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    LoadImage( &rect, data );
    DrawSync( 0 );
}

/*
================
func_800A735C

Stores an image from VRAM and waits for it
================
*/
void func_800A735C( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    StoreImage( &rect, data );
    DrawSync( 0 );
}

/*
================
func_800A73A0

Loads the images of the data block D_80110630 to VRAM and copies its tables into place: the
character names, the item and name texts, the game state, the settings, the message block
================
*/
void func_800A73A0( void )
{
    s32 i;

    D_800D3000 = D_80110630;
    func_800A7318( D_800D3000, 0x382, 0x108, 8, 32 );
    func_800A7318( D_800D3000 + 0x80, 0x3D0, 0x100, 16, 1 );
    for ( i = 0; i < 6; i++ ) {
        func_800A7318( D_800D3000 + 0x94 + i * 0x20, 0x380 + i * 4, 0x128, 4, 16 );
        func_800A7318( D_800D3000 + 0x314 + i * 8, 0x3D0, 0x102 + i, 16, 1 );
    }
    for ( i = 6; i < 20; i++ ) {
        func_800A7318( D_800D3000 + 0x94 + i * 0x20, 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
        func_800A7318( D_800D3000 + 0x314 + i * 8, 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
    }
    // the block's tables, at byte offsets 0xED0 (names), 0xF14, 0x1494, 0x14AC (the game state),
    // 0x1928 (the settings), 0x1938, 0x19D8 (the message block), 0x1BD8 and 0x1C78
    memcpy( D_80011ABC, D_800D3000 + 0x3B4, 0x44 );
    memcpy( D_80016524[0], D_800D3000 + 0x3C5, 0x580 );
    memcpy( D_80015DD0[7], D_800D3000 + 0x525, 0x16 );
    memcpy( &gameState, D_800D3000 + 0x52B, 0x47C );
    memcpy( &gameSettings, D_800D3000 + 0x64A, 0x10 );
    memcpy( D_80104570, D_800D3000 + 0x64E, 0xA0 );
    memcpy( &D_8010DFB8, D_800D3000 + 0x676, 0x200 );
    memcpy( D_800C7654, D_800D3000 + 0x6F6, 0xA0 );
    memcpy( D_80019A98, D_800D3000 + 0x71E, 0x5A );
}

/*
================
func_800A7910
================
*/
s32 func_800A7910( void )
{
    D_800D3000 = D_80110630;
    return D_80111AE2;
}

/*
================
func_800A792C

Opens the three panels
================
*/
void func_800A792C( void )
{
    Menu_AddPanel( &D_800DD468, 0, &D_800D2930, PANELF_INSTANT );
    Menu_AddPanel( &D_800DD480, 0, &D_800D2938, PANELF_INSTANT );
    Menu_AddPanel( &D_800DD498, 0, &D_800D2940, PANELF_INSTANT );
}

/*
================
func_800A7998

Draws the name screen: the six letter rows, the buttons 3..5 (the one under the cursor bright),
the cursor box on the letter, the name with its text cursor, and for a character (type 0, 5)
its portrait; then the three panels
================
*/
void func_800A7998( u_long *ot, s32 buf )
{
    s32 i;

    Menu_SetDrawTarget( ot, &D_800DD468 );
    for ( i = 0; i < 6; i++ ) {
        Menu_DrawSprt( 16, i * 16 + 16, 240, 12, 0, D_800D2B30 * 72 + i * 12 + 12, 0x1A0, 0x1E6 );
    }
    for ( i = 3; i < 6; i++ ) {
        if ( D_800D2B3C == 6 && D_800D2B38 == i ) {
            D_800DD468.bright = 0x80;
        } else {
            D_800DD468.bright = 0x40;
        }
        Menu_DrawSprt( D_800CACB4[i].x, D_800CACB4[i].y, D_800CACB4[i].w, D_800CACB4[i].h,
                       D_800CACB4[i].u, D_800CACB4[i].v, 0x1A0, 0x1E6 );
    }
    D_800DD468.bright = 0x80;
    Menu_SetTPage( 0x180, 0x100 );
    if ( D_800D2B3C < 6 ) {
        // the letter box: NAME_LETTER_X - 26, with the group and column as shorts (retail
        // truncates both)
        Menu_DrawCursor( 12 + (s16)( D_800D2B38 / 5 ) * 84 + (s16)( D_800D2B38 % 5 ) * 16,
                         D_800D2B3C * 16 + 14, 16, 16, 2 );
    }
    Menu_SetDrawTarget( ot, &D_800DD498 );
    if ( D_800D2B34 < D_800D2B48 ) {
        Menu_DrawCursor( D_800D2B34 * 8 + 16, 9, 8, 14, 1 );
    }
    textSpacing.unk_0 = -8;
    Menu_Printf( 16, 10, textColour, 0, D_800D2948, D_800DD4B0 );
    Menu_SetTPage( 0x3C0, 0x100 );
    Menu_SetDrawTarget( ot, &D_800DD480 );
    if ( D_800D2B40 == 0 || D_800D2B40 == 5 ) {
        // RULE-EXCEPTION: R30, retail keeps the portrait in $s1, the loop counter's register (a
        // local of its own is allocated to $v0)
        i = func_80045F84( D_800D2B44 );
        Menu_DrawSprt( 12, 8, 24, 32, i % 2 * 72, i / 2 * 32 + 192, i * 16, 0x1EC );
        Menu_SetTPage( 0x3C0, 0x1C0 );
    }
    Menu_DrawPanel( &D_800DD468, ot, buf, 0 );
    Menu_DrawPanel( &D_800DD498, ot, buf, 0 );
    if ( D_800D2B40 == 0 || D_800D2B40 == 5 ) {
        Menu_DrawPanel( &D_800DD480, ot, buf, 0 );
    }
}

/*
================
func_800A7D28

Opens the three name panels on the name of id: a character (type 0, 5), a name of D_80015DD0
(1), D_80015F90 (2) or D_80016524 (3), or message argument id (4), padded with spaces to 20
characters
================
*/
void func_800A7D28( u8 type, u8 id )
{
    s32 i;

    D_800D2B30 = 2;
    D_800D2B40 = type;
    D_800D2B4C = 0;
    D_800D2B38 = 0;
    D_800D2B3C = 0;
    D_800D2B44 = id;
    switch ( D_800D2B40 ) {
    case 1:
        D_800D2B48 = 10;
        strcpy( D_800DD4B0, D_80015DD0[D_800D2B44] + 1 );
        break;
    case 2:
        D_800D2B48 = 10;
        strcpy( D_800DD4B0, D_80015F90[D_800D2B44] + 1 );
        break;
    case 3:
        D_800D2B48 = 10;
        strcpy( D_800DD4B0, D_80016524[D_800D2B44] + 1 );
        break;
    case 4:
        D_800D2B48 = 10;
        strcpy( D_800DD4B0, D_8010DFB8.unk_0[D_800D2B44].str );
        break;
    case 0:
    case 5:
        D_800D2B48 = 8;
        strcpy( D_800DD4B0, D_80011ABC[D_800D2B44] );
        break;
    }
    strncpy( D_800DD4B0 + strlen( D_800DD4B0 ), "                    ", 20 - strlen( D_800DD4B0 ) );
    for ( i = 9; i > 0; i-- ) {
        if ( D_800DD4B0[i] != ' ' ) {
            i++;
            break;
        }
    }
    D_800D2B34 = i;
    Menu_OpenPanel( &D_800DD468, &D_800D2930, PANELF_INSTANT );
    Menu_OpenPanel( &D_800DD480, &D_800D2938, PANELF_INSTANT );
    if ( D_800D2B40 == 0 || D_800D2B40 == 5 ) {
        setRECT( &D_800D2940, 136, 40, 96, 32 );
    } else {
        setRECT( &D_800D2940, 104, 40, 112, 32 );
    }
    Menu_OpenPanel( &D_800DD498, &D_800D2940, PANELF_INSTANT );
    D_80120340.unk_0 = 2;
    D_80120340.unk_6 = 0;
    D_80120340.unk_4 = 0;
    D_80120340.unk_A = 0;
    D_80120340.unk_8 = 0;
}

/*
================
func_800A7FA0

Closes the three panels
================
*/
void func_800A7FA0( void )
{
    Menu_ClosePanel( &D_800DD468 );
    Menu_ClosePanel( &D_800DD480 );
    Menu_ClosePanel( &D_800DD498 );
    D_80120340.unk_0 = 0;
}

// The left edge of letter column col on the name screen: groups of five, 16 apart, the groups 84
// apart (invented name)
#define NAME_LETTER_X( col )    ( 38 + ( col ) / 5 * 84 + ( col ) % 5 * 16 )

/*
================
func_800A7FF0

The mouse on the name screen, while one is read: the letter under it (6 rows of 15, in groups
of five) or the button (D_800CAC84, row 6) becomes the cursor D_800D2B3C, D_800D2B38, and a
click there (D_800D2FF4 bit 30) adds 0x200000 to buttons; bit 31 adds 0x80000
================
*/
u32 func_800A7FF0( u32 buttons )
{
    s32 col;
    s32 i;

    if ( D_8012D228.unk_1A == 0 ) {
        return buttons;
    }
    for ( i = 0; i < 6; i++ ) {
        for ( col = 0; col < 15; col++ ) {
            if ( D_8012D228.unk_0.x < NAME_LETTER_X( col )
                 || D_8012D228.unk_0.x > NAME_LETTER_X( col ) + 12
                 || D_8012D228.unk_0.y < i * 16 + 90 || D_8012D228.unk_0.y > i * 16 + 106 ) {
                continue;
            }
            if ( D_800D2B3C != i || D_800D2B38 != col ) {
                D_800D2B3C = i;
                D_800D2B38 = col;
            }
            if ( D_800D2FF4 & 0x40000000 ) {
                buttons |= 0x200000;
            }
        }
    }
    for ( i = 0; i < 6; i++ ) {
        if ( D_8012D228.unk_0.x < D_800CAC84[i].x
             || D_8012D228.unk_0.x > D_800CAC84[i].x + D_800CAC84[i].w
             || D_8012D228.unk_0.y < D_800CAC84[i].y
             || D_8012D228.unk_0.y > D_800CAC84[i].y + D_800CAC84[i].h ) {
            continue;
        }
        if ( D_800D2B3C != 6 || D_800D2B38 != i ) {
            D_800D2B3C = 6;
            D_800D2B38 = i;
        }
        if ( D_800D2FF4 & 0x40000000 ) {
            buttons |= 0x200000;
        }
    }
    if ( D_800D2FF4 & 0x80000000 ) {
        buttons |= 0x80000;
    }
    return buttons;
}


/*
================
func_800A8224

The name screen's input (pad: the buttons): up, down, left and right move the cursor over the six
letter rows (15 columns) and the button row 6 (buttons 3..5; D_800CACFC maps a button to the
column above it); select types the letter at the name's text cursor or presses a button (3, 4
move the text cursor, 5 ends: trailing spaces cut, the name stored by its type, then
func_800A6DE8); 0x80000 deletes the last letter, 0x400000 and 0x1000000 move the text cursor,
0x8000000 jumps to button 5. The first call only arms it
================
*/
void func_800A8224( s32 pad )
{
    s32 found;
    s32 i;

    if ( D_800D2B4C == 0 ) {
        D_800D2B4C = 1;
        return;
    }
    if ( pad & 0x4000 ) {
        if ( D_800D2B3C == 6 ) {
            D_800D2B38 = D_800CACFC[D_800D2B38];
        }
        if ( --D_800D2B3C < 0 ) {
            D_800D2B3C = 0;
        } else {
            func_800641E0( 0 );
        }
    }
    if ( pad & 0x8000 ) {
        if ( D_800D2B3C == 5 ) {
            for ( i = 3; i < 6; i++ ) {
                if ( D_800CACFC[i] >= D_800D2B38 ) {
                    D_800D2B38 = i;
                    break;
                }
            }
        }
        if ( ++D_800D2B3C >= 7 ) {
            D_800D2B3C = 6;
        } else {
            func_800641E0( 0 );
        }
    }
    if ( pad & 0x10000 ) {
        D_800D2B38--;
        if ( D_800D2B3C == 6 ) {
            if ( D_800D2B38 < 3 ) {
                D_800D2B38 = 3;
            } else {
                func_800641E0( 0 );
            }
        } else if ( D_800D2B38 < 0 ) {
            D_800D2B38 = 0;
        } else {
            func_800641E0( 0 );
        }
    }
    if ( pad & 0x20000 ) {
        if ( D_800D2B3C != 6 ) {
            if ( ++D_800D2B38 >= 15 ) {
                D_800D2B38 = 14;
            } else {
                func_800641E0( 0 );
            }
        } else {
            if ( ++D_800D2B38 >= 6 ) {
                D_800D2B38 = 5;
            } else {
                func_800641E0( 0 );
            }
        }
    }
    if ( pad & 0x200000 ) {
        if ( D_800D2B3C != 6 ) {
            if ( D_800D2B34 != D_800D2B48 ) {
                func_800641E0( 1 );
                strncpy( &D_800DD4B0[D_800D2B34], &D_800193FC[D_800D2B3C * 15 + D_800D2B38], 1 );
                D_800D2B34++;
            }
        } else {
            switch ( D_800D2B38 ) {
            case 3:
                if ( --D_800D2B34 < 0 ) {
                    D_800D2B34 = 0;
                } else {
                    func_800641E0( 0 );
                }
                break;
            case 4:
                if ( ++D_800D2B34 > D_800D2B48 ) {
                    D_800D2B34 = D_800D2B48;
                } else {
                    func_800641E0( 0 );
                }
                break;
            case 5:
                func_800641E0( 1 );
                D_800DD4B0[D_800D2B48] = 0;
                found = 0;
                for ( i = D_800D2B48 - 1; i >= 0; i-- ) {
                    if ( D_800DD4B0[i] != ' ' ) {
                        found = 1;
                        break;
                    }
                }
                if ( found ) {
                    for ( i = D_800D2B48 - 1; i >= 0; i-- ) {
                        if ( D_800DD4B0[i] != ' ' ) {
                            break;
                        }
                        D_800DD4B0[i] = 0;
                    }
                    switch ( D_800D2B40 ) {
                    case 0:
                        strcpy( D_80011ABC[D_800D2B44], D_800DD4B0 );
                        D_8010DFB8.unk_0[9].str = D_80011ABC[D_800D2B44];
                        break;
                    case 1:
                        strcpy( D_80015DD0[D_800D2B44] + 1, D_800DD4B0 );
                        break;
                    case 2:
                        strcpy( D_80015F90[D_800D2B44] + 1, D_800DD4B0 );
                        break;
                    case 3:
                        strcpy( D_80016524[D_800D2B44] + 1, D_800DD4B0 );
                        break;
                    case 4:
                        strcpy( D_8010DFB8.unk_0[D_800D2B44].str, D_800DD4B0 );
                        break;
                    case 5:
                        strcpy( (char *)&D_80019A98[D_8010DFB8.unk_0[9].n * 18], D_800DD4B0 );
                        break;
                    }
                    func_800A6DE8();
                }
                break;
            }
        }
    } else if ( pad & 0x80000 ) {
        if ( D_800D2B34 != 0 ) {
            func_800641E0( 2 );
            if ( --D_800D2B34 < 0 ) {
                D_800D2B34 = 0;
            }
            strncpy( &D_800DD4B0[D_800D2B34], D_800D2950, 1 );
        }
    } else {
        if ( pad & 0x400000 ) {
            if ( --D_800D2B34 < 0 ) {
                D_800D2B34 = 0;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x1000000 ) {
            if ( ++D_800D2B34 > D_800D2B48 ) {
                D_800D2B34 = D_800D2B48;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x8000000 ) {
            func_800641E0( 0 );
            D_800D2B38 = 5;
            D_800D2B3C = 6;
        }
    }
}
