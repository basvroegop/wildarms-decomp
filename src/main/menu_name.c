// menu_name.c -- the save data put back in place, and the name entry screen (MSCREEN_NAME)
// (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x966F8 of WILDARMS.EXE, formerly 966F8.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <memory.h>
#include <strings.h>

// .sdata: the placements of the name entry's panels
RECT    nameLetterRect = { 24, 76, 272, 144 };
RECT    nameFaceRect = { 88, 24, 48, 48 };
RECT    nameTextRect = { 0, 0, 0, 0 };

// .sbss: this unit reaches them through $gp (menu_name.h)
s16     namePage;
s16     nameCursor;
s16     nameCol;
s16     nameRow;
s16     nameKind;
s16     nameId;
s16     nameMax;
s16     nameArmed;

u_long  *saveBlock;                /* .sbss common: this unit reaches it through $gp */

/* ===== The save data ===== */

/*
================
Gfx_LoadImage

Loads an image to VRAM and waits for it (LoadImage, DrawSync)
================
*/
void Gfx_LoadImage( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    LoadImage( &rect, data );
    DrawSync( 0 );
}

/*
================
Gfx_StoreImage

Stores an image from VRAM and waits for it (StoreImage, DrawSync)
================
*/
void Gfx_StoreImage( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    StoreImage( &rect, data );
    DrawSync( 0 );
}

/*
================
Game_RestoreSave

Puts the save data in workBuffer back in place, as UT0.OVR's Card_Save laid it out (saveData_t): its
images to VRAM, then the character names, the spell and ARM names, the game state, the settings, the
flags, the message block, the button masks and the runners' names
================
*/
void Game_RestoreSave( void )
{
    s32 i;

    saveBlock = workBuffer;
    Gfx_LoadImage( saveBlock, 0x382, 0x108, 8, 32 );
    Gfx_LoadImage( saveBlock + 0x80, 0x3D0, 0x100, 16, 1 );
    for ( i = 0; i < 6; i++ ) {
        Gfx_LoadImage( saveBlock + 0x94 + i * 0x20, 0x380 + i * 4, 0x128, 4, 16 );
        Gfx_LoadImage( saveBlock + 0x314 + i * 8, 0x3D0, 0x102 + i, 16, 1 );
    }
    for ( i = 6; i < 20; i++ ) {
        Gfx_LoadImage( saveBlock + 0x94 + i * 0x20, 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
        Gfx_LoadImage( saveBlock + 0x314 + i * 8, 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
    }
    // the block's tables, at the byte offsets of UT0.OVR's saveData_t: 0xED0 (names), 0xF14,
    // 0x1494, 0x14AC (the game state), 0x1928 (the settings), 0x1938, 0x19D8 (the message block),
    // 0x1BD8 and 0x1C78
    memcpy( charNames, saveBlock + 0x3B4, 0x44 );
    memcpy( spellNames[0], saveBlock + 0x3C5, 0x580 );
    memcpy( armNames[7], saveBlock + 0x525, 0x16 );
    memcpy( &gameState, saveBlock + 0x52B, 0x47C );
    memcpy( &gameSettings, saveBlock + 0x64A, 0x10 );
    memcpy( gameFlags, saveBlock + 0x64E, 0xA0 );
    memcpy( &scriptBlock, saveBlock + 0x676, 0x200 );
    memcpy( padActionMasks, saveBlock + 0x6F6, 0xA0 );
    memcpy( runnerNames, saveBlock + 0x71E, 0x5A );
}

/*
================
Game_GetSavedMap

The map in the save data in workBuffer: its game state's map
================
*/
s32 Game_GetSavedMap( void )
{
    saveBlock = workBuffer;
    return savedMap;
}

/* ===== The name entry ===== */

/*
================
Menu_AddNamePanels

Adds the name entry's three panels (Menu_InitScreens)
================
*/
void Menu_AddNamePanels( void )
{
    Menu_AddPanel( &nameLetterPanel, 0, &nameLetterRect, PANELF_INSTANT );
    Menu_AddPanel( &nameFacePanel, 0, &nameFaceRect, PANELF_INSTANT );
    Menu_AddPanel( &nameTextPanel, 0, &nameTextRect, PANELF_INSTANT );
}

/*
================
Menu_DrawNameEntry

Draws the name entry: the six letter rows, the buttons NAMEBTN_LEFT .. NAMEBTN_END (the one under
the cursor bright), the cursor box on the letter, the name with its text cursor, and the face of a
character (NAME_CHAR, NAME_RUNNER); then the panels
================
*/
void Menu_DrawNameEntry( u_long *ot, s32 buf )
{
    s32 i;

    Menu_SetDrawTarget( ot, &nameLetterPanel );
    for ( i = 0; i < 6; i++ ) {
        Menu_DrawSprt( 16, i * 16 + 16, 240, 12, 0, namePage * 72 + i * 12 + 12, 0x1A0, 0x1E6 );
    }
    for ( i = NAMEBTN_LEFT; i < 6; i++ ) {
        if ( nameRow == NAME_BUTTON_ROW && nameCol == i ) {
            nameLetterPanel.bright = 0x80;
        } else {
            nameLetterPanel.bright = 0x40;
        }
        Menu_DrawSprt( nameButtonSprts[i].x, nameButtonSprts[i].y, nameButtonSprts[i].w,
                       nameButtonSprts[i].h, nameButtonSprts[i].u, nameButtonSprts[i].v, 0x1A0,
                       0x1E6 );
    }
    nameLetterPanel.bright = 0x80;
    Menu_SetTPage( 0x180, 0x100 );
    if ( nameRow < 6 ) {
        // the letter box: NAME_LETTER_X - 26, with the group and column as shorts (retail
        // truncates both)
        Menu_DrawCursor( 12 + (s16)( nameCol / 5 ) * 84 + (s16)( nameCol % 5 ) * 16,
                         nameRow * 16 + 14, 16, 16, 2 );
    }
    Menu_SetDrawTarget( ot, &nameTextPanel );
    if ( nameCursor < nameMax ) {
        Menu_DrawCursor( nameCursor * 8 + 16, 9, 8, 14, 1 );
    }
    textSpacing.advance = -8;
    Menu_Printf( 16, 10, textColour, 0, "%10s", nameText );
    Menu_SetTPage( 0x3C0, 0x100 );
    Menu_SetDrawTarget( ot, &nameFacePanel );
    if ( nameKind == NAME_CHAR || nameKind == NAME_RUNNER ) {
        // RULE-EXCEPTION: R30, retail keeps the portrait in $s1, the loop counter's register (a
        // local of its own is allocated to $v0)
        i = Game_GetCharLook( nameId );
        Menu_DrawSprt( 12, 8, 24, 32, i % 2 * 72, i / 2 * 32 + 192, i * 16, 0x1EC );
        Menu_SetTPage( 0x3C0, 0x1C0 );
    }
    Menu_DrawPanel( &nameLetterPanel, ot, buf, 0 );
    Menu_DrawPanel( &nameTextPanel, ot, buf, 0 );
    if ( nameKind == NAME_CHAR || nameKind == NAME_RUNNER ) {
        Menu_DrawPanel( &nameFacePanel, ot, buf, 0 );
    }
}

/*
================
Menu_OpenNameEntry

Opens the name entry on the name of id: of a character (NAME_CHAR, NAME_RUNNER), in armNames,
fastDrawNames or spellNames, or message argument id (NAME_ARG), padded with spaces to 20
characters
================
*/
void Menu_OpenNameEntry( u8 kind, u8 id )
{
    s32 i;

    namePage = 2;
    nameKind = kind;
    nameArmed = 0;
    nameCol = 0;
    nameRow = 0;
    nameId = id;
    switch ( nameKind ) {
    case NAME_ARM:
        nameMax = 10;
        strcpy( nameText, armNames[nameId] + 1 );
        break;
    case NAME_FASTDRAW:
        nameMax = 10;
        strcpy( nameText, fastDrawNames[nameId] + 1 );
        break;
    case NAME_SPELL:
        nameMax = 10;
        strcpy( nameText, spellNames[nameId] + 1 );
        break;
    case NAME_ARG:
        nameMax = 10;
        strcpy( nameText, scriptBlock.vars[nameId].str );
        break;
    case NAME_CHAR:
    case NAME_RUNNER:
        nameMax = 8;
        strcpy( nameText, charNames[nameId] );
        break;
    }
    strncpy( nameText + strlen( nameText ), "                    ", 20 - strlen( nameText ) );
    for ( i = 9; i > 0; i-- ) {
        if ( nameText[i] != ' ' ) {
            i++;
            break;
        }
    }
    nameCursor = i;
    Menu_OpenPanel( &nameLetterPanel, &nameLetterRect, PANELF_INSTANT );
    Menu_OpenPanel( &nameFacePanel, &nameFaceRect, PANELF_INSTANT );
    if ( nameKind == NAME_CHAR || nameKind == NAME_RUNNER ) {
        setRECT( &nameTextRect, 136, 40, 96, 32 );
    } else {
        setRECT( &nameTextRect, 104, 40, 112, 32 );
    }
    Menu_OpenPanel( &nameTextPanel, &nameTextRect, PANELF_INSTANT );
    viewClip.state = VIEWCLIP_HELD;
    viewClip.wTo = 0;
    viewClip.w = 0;
    viewClip.hTo = 0;
    viewClip.h = 0;
}

/*
================
Menu_CloseNameEntry

Closes the name entry's three panels
================
*/
void Menu_CloseNameEntry( void )
{
    Menu_ClosePanel( &nameLetterPanel );
    Menu_ClosePanel( &nameFacePanel );
    Menu_ClosePanel( &nameTextPanel );
    viewClip.state = VIEWCLIP_OFF;
}

// The left edge of letter column col on the name entry screen: groups of five, 16 apart, the groups
// 84 apart
#define NAME_LETTER_X( col )    ( 38 + ( col ) / 5 * 84 + ( col ) % 5 * 16 )

/*
================
Menu_NameEntryMouse

The mouse on the name entry, while one is read: the letter under it (6 rows of 15, in groups of
five) or the button (nameButtonRects, NAME_BUTTON_ROW) becomes the cursor nameRow, nameCol, and a
click there (padPressed bit 30) adds 0x200000 to buttons; bit 31 adds 0x80000
================
*/
u32 Menu_NameEntryMouse( u32 buttons )
{
    s32 col;
    s32 i;

    if ( padBlock.flags == 0 ) {
        return buttons;
    }
    for ( i = 0; i < 6; i++ ) {
        for ( col = 0; col < NAME_COLS; col++ ) {
            if ( padBlock.mouse.x < NAME_LETTER_X( col )
                 || padBlock.mouse.x > NAME_LETTER_X( col ) + 12
                 || padBlock.mouse.y < i * 16 + 90 || padBlock.mouse.y > i * 16 + 106 ) {
                continue;
            }
            if ( nameRow != i || nameCol != col ) {
                nameRow = i;
                nameCol = col;
            }
            if ( padPressed & 0x40000000 ) {
                buttons |= 0x200000;
            }
        }
    }
    for ( i = 0; i < 6; i++ ) {
        if ( padBlock.mouse.x < nameButtonRects[i].x
             || padBlock.mouse.x > nameButtonRects[i].x + nameButtonRects[i].w
             || padBlock.mouse.y < nameButtonRects[i].y
             || padBlock.mouse.y > nameButtonRects[i].y + nameButtonRects[i].h ) {
            continue;
        }
        if ( nameRow != NAME_BUTTON_ROW || nameCol != i ) {
            nameRow = NAME_BUTTON_ROW;
            nameCol = i;
        }
        if ( padPressed & 0x40000000 ) {
            buttons |= 0x200000;
        }
    }
    if ( padPressed & 0x80000000 ) {
        buttons |= 0x80000;
    }
    return buttons;
}

/*
================
Menu_NameEntryInput

The name entry's input (pad: the buttons): up, down, left and right move the cursor over the six
letter rows and the button row (nameButtonCols maps a button to the column above it); select types
the letter at the name's text cursor or presses a button (NAMEBTN_LEFT and NAMEBTN_RIGHT move the
text cursor, NAMEBTN_END ends: trailing spaces cut, the name stored by its kind, then
Menu_LeaveScreen); 0x80000 deletes the last letter, 0x400000 and 0x1000000 move the text cursor,
0x8000000 jumps to NAMEBTN_END. The first call only arms it
================
*/
void Menu_NameEntryInput( s32 pad )
{
    s32 found;
    s32 i;

    if ( nameArmed == 0 ) {
        nameArmed = 1;
        return;
    }
    if ( pad & 0x4000 ) {
        if ( nameRow == NAME_BUTTON_ROW ) {
            nameCol = nameButtonCols[nameCol];
        }
        if ( --nameRow < 0 ) {
            nameRow = 0;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( pad & 0x8000 ) {
        if ( nameRow == 5 ) {
            for ( i = NAMEBTN_LEFT; i < 6; i++ ) {
                if ( nameButtonCols[i] >= nameCol ) {
                    nameCol = i;
                    break;
                }
            }
        }
        if ( ++nameRow >= 7 ) {
            nameRow = 6;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( pad & 0x10000 ) {
        nameCol--;
        if ( nameRow == NAME_BUTTON_ROW ) {
            if ( nameCol < NAMEBTN_LEFT ) {
                nameCol = NAMEBTN_LEFT;
            } else {
                Snd_Play( 0 );
            }
        } else if ( nameCol < 0 ) {
            nameCol = 0;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( pad & 0x20000 ) {
        if ( nameRow != NAME_BUTTON_ROW ) {
            if ( ++nameCol >= NAME_COLS ) {
                nameCol = NAME_COLS - 1;
            } else {
                Snd_Play( 0 );
            }
        } else {
            if ( ++nameCol >= 6 ) {
                nameCol = NAMEBTN_END;
            } else {
                Snd_Play( 0 );
            }
        }
    }
    if ( pad & 0x200000 ) {
        if ( nameRow != NAME_BUTTON_ROW ) {
            if ( nameCursor != nameMax ) {
                Snd_Play( 1 );
                strncpy( &nameText[nameCursor], &nameLetters[nameRow * NAME_COLS + nameCol], 1 );
                nameCursor++;
            }
        } else {
            switch ( nameCol ) {
            case NAMEBTN_LEFT:
                if ( --nameCursor < 0 ) {
                    nameCursor = 0;
                } else {
                    Snd_Play( 0 );
                }
                break;
            case NAMEBTN_RIGHT:
                if ( ++nameCursor > nameMax ) {
                    nameCursor = nameMax;
                } else {
                    Snd_Play( 0 );
                }
                break;
            case NAMEBTN_END:
                Snd_Play( 1 );
                nameText[nameMax] = 0;
                found = 0;
                for ( i = nameMax - 1; i >= 0; i-- ) {
                    if ( nameText[i] != ' ' ) {
                        found = 1;
                        break;
                    }
                }
                if ( found ) {
                    for ( i = nameMax - 1; i >= 0; i-- ) {
                        if ( nameText[i] != ' ' ) {
                            break;
                        }
                        nameText[i] = 0;
                    }
                    switch ( nameKind ) {
                    case NAME_CHAR:
                        strcpy( charNames[nameId], nameText );
                        scriptBlock.vars[9].str = charNames[nameId];
                        break;
                    case NAME_ARM:
                        strcpy( armNames[nameId] + 1, nameText );
                        break;
                    case NAME_FASTDRAW:
                        strcpy( fastDrawNames[nameId] + 1, nameText );
                        break;
                    case NAME_SPELL:
                        strcpy( spellNames[nameId] + 1, nameText );
                        break;
                    case NAME_ARG:
                        strcpy( scriptBlock.vars[nameId].str, nameText );
                        break;
                    case NAME_RUNNER:
                        strcpy( (char *)&runnerNames[scriptBlock.vars[9].n * 18], nameText );
                        break;
                    }
                    Menu_LeaveScreen();
                }
                break;
            }
        }
    } else if ( pad & 0x80000 ) {
        if ( nameCursor != 0 ) {
            Snd_Play( 2 );
            if ( --nameCursor < 0 ) {
                nameCursor = 0;
            }
            strncpy( &nameText[nameCursor], " ", 1 );
        }
    } else {
        if ( pad & 0x400000 ) {
            if ( --nameCursor < 0 ) {
                nameCursor = 0;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x1000000 ) {
            if ( ++nameCursor > nameMax ) {
                nameCursor = nameMax;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x8000000 ) {
            Snd_Play( 0 );
            nameCol = NAMEBTN_END;
            nameRow = NAME_BUTTON_ROW;
        }
    }
}
