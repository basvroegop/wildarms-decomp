// card_savescreen.c -- UT0.OVR: the save screen, which saves and loads the game and picks the first
// character of a new one
// Unit boundaries and evidence: reports/overlays.md.
// Starts at file offset 0x5A48 of UT0.OVR, formerly 5A48.c; the file name is invented (R7).

#include "common.h"
#include "ut0/ut0.h"

/* ===== Drawing ===== */

/*
================
Card_DrawSaveScreen

Draws the save screen's panels to ot, buf: in CARDSTATE_START_CHAR the three characters', the
picked one lit; else the question of a format, of CARDSTATE_ASK or the text of CARDSTATE_RUN, the
menu of saveScreenMode with the item of cardCursor lit, the two cards and their saves, the
cursor, and the picked save's party, levels, name, place and play time. Nothing in
CARD_STEP_DONE
================
*/
void Card_DrawSaveScreen( u_long *ot, s32 buf )
{
    // RULE-EXCEPTION: R30, i is the loops' index, state 4's message width and the mode buttons'
    // brightness: retail keeps all three in $s5; with a width of its own the frame grows by 8
    // bytes, with a brightness of its own that goes to $s0
    s32 i;
    // RULE-EXCEPTION: R30, j is the party member (state 5) and the save column: retail's column
    // loops give j + 1 the higher register ($s0) only with one pseudo for both
    s32 j;
    // RULE-EXCEPTION: R30, face is the portrait and a save icon's u: retail has the icon's u in
    // the portrait's $t1; a u of its own goes to $t0
    s32 face;
    s32 w;
    s32 u;
    s16 *shade;     // the brightness of the panel being drawn (bright): retail holds this
                    // address, not the panel's, in state 3 (and derives the panel from it)

    if ( cardScreenState == CARD_STEP_DONE ) {
        return;
    }
    if ( cardScreenState == CARDSTATE_START_CHAR ) {
        for ( i = 0; i < 3; i++ ) {
            j = startCharOrder[startChar][i];
            Menu_SetDrawTarget( ot, &startCharPanels[j] );
            startCharPanels[j].bright = ( i == 0 ) ? 0x80 : 0x40;
            Menu_DrawSprt( 0xC, 0x1C, 0xA8, 0xC, 0x40, j * 12, 0x3C0, 0x10F );
            Menu_SetTPage( 0x180, 0x100 );
            if ( i == 0 ) {
                Menu_DrawCursor( 8, 0x1B, 0xB0, 0xE, 2 );
            } else {
                Menu_DrawCursor( 8, 0x1C, 0xB0, 0xC, 0x1F40 );
            }
            face = Game_GetCharLook( j );
            Menu_DrawSprt( 0xC, 8, 0x18, 0x20, face % 2 * 0x48, face / 2 * 32 + 0xC0, face * 16,
                           0x1EC );
            Menu_SetTPage( 0x3C0, 0x1C0 );
            Menu_DrawPanel( &startCharPanels[j], ot, buf, 0 );
            if ( j == 1 ) {
                startCharPanels[1].bright = 0x80;
                textSpacing.advance = -8;
                Menu_Printf( -8, 0x66, textColour, 0, cardTexts[CARDTEXT_PICK_CHAR] );
                Menu_SetTPage( 0x3C0, 0x100 );
                Menu_SetTPage( 0x180, 0x100 );
            }
        }
        return;
    }

    Menu_SetDrawTarget( ot, &saveAskPanel );
    if ( cardMode == CARDMODE_FORMAT ) {
        Menu_DrawSprt( 0x20, 0x10, 0x90, 0xC, 0, 0x7C, 0x1A0, 0x1E9 );
        Menu_DrawSprt( 0x70, 0x10, 8, 0xC, curCard * 8, 0x8C, 0x1A0, 0x1E9 );
        saveAskPanel.bright = ( cardPick == 0 ) ? 0x80 : 0x40;
        Menu_DrawSprt( 0x20, 0x24, 0x20, 0xC, 0x80, 0x60, 0x1A0, 0x1E7 );
        saveAskPanel.bright = ( cardPick == 1 ) ? 0x80 : 0x40;
        Menu_DrawSprt( 0x60, 0x24, 0x20, 0xC, 0x80, 0x6C, 0x1A0, 0x1E7 );
        Menu_SetTPage( 0x180, 0x100 );
        saveAskPanel.bright = 0x80;
        Menu_DrawPanel( &saveAskPanel, ot, buf, 0 );
    }
    if ( cardScreenState == CARDSTATE_ASK ) {
        u = ( saveScreenMode == SAVEMODE_SAVE ) ? 0 : 0x58;
        w = 0x40;
        if ( saveScreenMode == SAVEMODE_SAVE ) {
            w = 0x58;
        }
        Menu_DrawSprt( ( saveAskRect.w - w ) / 2, 0x10, w, 0xC, u, 0xF4, 0x3C0, 0x10F );
        Menu_SetTPage( 0x100, 0x1F4 );
        shade = &saveAskPanel.bright;
        *shade = ( cardPick == 0 ) ? 0x80 : 0x40;
        Menu_DrawSprt( 0x20, 0x24, 0x20, 0xC, 0x80, 0x60, 0x1A0, 0x1E7 );
        *shade = ( cardPick == 1 ) ? 0x80 : 0x40;
        Menu_DrawSprt( 0x60, 0x24, 0x20, 0xC, 0x80, 0x6C, 0x1A0, 0x1E7 );
        Menu_SetTPage( 0x180, 0x100 );
        *shade = 0x80;
        Menu_DrawPanel( &saveAskPanel, ot, buf, 0 );
    }
    if ( cardScreenState == CARDSTATE_RUN ) {
        if ( cardStep < 101 ) {
            i = 0x60;
            if ( saveScreenMode == SAVEMODE_SAVE ) {
                i = 0x58;
            }
            Menu_DrawSprt( ( 0xA0 - i ) / 2, 0x1A, i, 0xC, 0, 0xF4, 0x3C0, 0x10F );
        } else {
            Menu_DrawSprt( 0x40, 0x24, 0x20, 0xC, 0x80, 0x60, 0x1A0, 0x1E7 );
            Menu_SetTPage( 0x180, 0x100 );
            Menu_DrawSprt( 0x20, 0x10, 0x60, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            saveAskPanel.bright = 0x80;
        }
        Menu_SetTPage( 0xC0, 0x1F4 );
        Menu_DrawPanel( &saveAskPanel, ot, buf, 0 );
    }

    Menu_SetDrawTarget( ot, &saveSlotsPanel );
    if ( cardScreenState == CARDSTATE_MENU ) {
        i = Card_PulseBright();
    } else {
        i = 0x80;
    }
    switch ( saveScreenMode ) {
    case SAVEMODE_START:
        saveSlotsPanel.bright = ( cardCursor == 0 ) ? i : 0x40;
        Menu_DrawSprt( 0, -0x10, 0x60, 0x10, 0xA0, 0x28, 0x1A0, 0x1E7 );
        saveSlotsPanel.bright = ( cardCursor == 1 ) ? i : 0x40;
        Menu_DrawSprt( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x48, 0x1A0, 0x1E7 );
        saveSlotsPanel.bright = ( cardCursor == 2 ) ? i : 0x40;
        Menu_DrawSprt( 0xC0, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    case SAVEMODE_SAVE:
        saveSlotsPanel.bright = ( cardCursor == 0 ) ? i : 0x40;
        Menu_DrawSprt( 0, -0x10, 0x60, 0x10, 0xA0, 0x38, 0x1A0, 0x1E7 );
        saveSlotsPanel.bright = ( cardCursor == 1 ) ? i : 0x40;
        Menu_DrawSprt( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    case SAVEMODE_LOAD:
        saveSlotsPanel.bright = ( cardCursor == 0 ) ? i : 0x40;
        Menu_DrawSprt( 0, -0x10, 0x60, 0x10, 0xA0, 0x28, 0x1A0, 0x1E7 );
        saveSlotsPanel.bright = ( cardCursor == 1 ) ? i : 0x40;
        Menu_DrawSprt( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    }
    for ( i = 0; i < 2; i++ ) {
        saveSlotsPanel.bright = ( cardStatus[i] == CARD_READY ) ? 0x80 : 0x20;
        Menu_DrawSprt( 8, i * 40 + 7, 0x20, 0xC, 0x80, i * 12 + 0x48, 0x1A0, 0x1E7 );
    }
    Menu_SetTPage( 0x180, 0x100 );
    saveSlotsPanel.bright = 0x80;
    textSpacing.advance = 6;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < CARD_FILES; j++ ) {
            if ( cardSaves[i][j].state != -2 && cardStatus[i] == CARD_READY ) {
                saveSlotsPanel.bright = 0x80;
                if ( j < 9 ) {
                    Menu_Printf( j * 18 + 9, i * 40 + 0x23, 3, 1, "%2d", j + 1 );
                } else {
                    Menu_Printf( j * 18 + 12, i * 40 + 0x23, 3, 1, "%2d", j + 1 );
                }
            }
        }
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    saveSlotsPanel.bright = 0x80;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < CARD_FILES; j++ ) {
            if ( cardSaves[i][j].state != -2 ) {
                face = 0xA0;
                if ( cardStatus[i] == CARD_READY ) {
                    face = cardSaves[i][j].state * 16 + 0xB0;
                    saveSlotsPanel.bright = 0x80;
                } else {
                    saveSlotsPanel.bright = 0x20;
                }
                Menu_DrawSprt( j * 18 + 10, i * 40 + 0x15, 0x10, 0x10, face, 0x68, 0x1A0, 0x1E9 );
            }
        }
    }
    Menu_SetTPage( 0x180, 0x100 );
    saveSlotsPanel.bright = 0x80;
    if ( cardScreenState >= CARDSTATE_PICK ) {
        Menu_DrawCursor( saveSlot * 18 + 8, saveCard * 40 + 0x15, 0x14, 0x17, 2 );
    }

    Menu_SetDrawTarget( ot, &saveInfoPanel );
    if ( cardScreenState == CARDSTATE_READ ) {
        if ( cardMode == CARDMODE_FORMAT ) {
            Menu_DrawSprt( 0x1E, 0x12, 0xE4, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            Menu_SetTPage( 0x40, 0x1F4 );
        } else if ( cardMode == CARDMODE_COPY ) {
            Menu_DrawSprt( 0x2A, 0x12, 0xCC, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            Menu_SetTPage( 0x40, 0x1F4 );
        } else {
            Menu_DrawSprt( 0x3C, 0x12, 0xA8, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            Menu_SetTPage( 0, 0x1F4 );
        }
    } else if ( cardScreenState >= CARDSTATE_PICK ) {
        if ( cardSaves[saveCard][saveSlot].state == -1 ) {
            Menu_DrawSprt( 0x68, 0x12, 0x50, 0xC, 8, 0xF4, 0x3C0, 0x10F );
        }
        if ( cardSaves[saveCard][saveSlot].state == 0 ) {
            Menu_DrawSprt( 0x70, 0x12, 0x40, 0xC, 0x58, 0xF4, 0x3C0, 0x10F );
        }
        Menu_SetTPage( 0x80, 0x1F4 );
        if ( cardSaves[saveCard][saveSlot].state == 1 ) {
            for ( i = 0; i < 3; i++ ) {
                j = cardSaves[saveCard][saveSlot].party[i];
                if ( j != -1 ) {
                    face = j;
                    if ( j == 2 && cardSaves[saveCard][saveSlot].ceciliaLook == 0 ) {
                        face = 3;
                    }
                    Menu_DrawSprt( i * 0x2C + 0x94, 8, 0x18, 0x20, face % 2 * 0x48,
                                   face / 2 * 32 + 0xC0, face * 16, 0x1EC );
                    Menu_SetTPage( 0x3C0, 0x1C0 );
                }
            }
            Menu_DrawSprt( 0x50, 0xD, 0x18, 8, 0xE8, 0x18, 0x3C0, 0x107 );
            for ( i = 0; i < 3; i++ ) {
                if ( cardSaves[saveCard][saveSlot].party[i] != -1 ) {
                    Menu_DrawSprt( i * 0x2C + 0xAC, 0xF, 0x10, 8, 0x28, 0x10, 0x3C0, 0x107 );
                }
            }
            Menu_SetTPage( 0x380, 0x100 );
            textSpacing.advance = -8;
            Menu_Printf( 0xC, 0xA, textColour, 0, "%8s",
                         cardSaves[saveCard][saveSlot].name );
            textSpacing.advance = 8;
            Menu_Printf( 0x68, 0xA, textColour, 0, "%02d",
                         cardSaves[saveCard][saveSlot].hours );
            Menu_Printf( 0x78, 0xA, textColour, 0, ":" );
            Menu_Printf( 0x80, 0xA, textColour, 0, "%02d",
                         cardSaves[saveCard][saveSlot].minutes );
            for ( i = 0; i < 3; i++ ) {
                if ( cardSaves[saveCard][saveSlot].party[i] != -1 ) {
                    Menu_Printf( i * 0x2C + 0xAC, 0x1A, textColour, 0, "%2d",
                                 cardSaves[saveCard][saveSlot].levels[i] + 1 );
                }
            }
            Menu_SetTPage( 0x3C0, 0x100 );
            Menu_DrawSprt( 0xC, 0x1A, 0x84, 0xC, 0, 0x28, 0x3C0, 0x10F );
            Menu_SetTPage( 0x180, 0x100 );
        }
    }
    Menu_DrawPanel( &saveInfoPanel, ot, buf, 0 );
    Menu_DrawPanel( &saveSlotsPanel, ot, buf, 0 );
}

/* ===== Opening and closing ===== */

/*
================
Card_OpenSaveScreen

Opens the save screen: the memory card events, its panels and frame style, the state (mode in
saveScreenMode; the demo of demoMode bit 0x2 starts at CARDSTATE_START_CHAR), all saves unknown
(-2), the game's own frame style and the texts
================
*/
void Card_OpenSaveScreen( u8 mode )
{
    s32 i;
    s32 j;

    saveScreenMode = mode;
    Card_OpenEvents();
    Menu_OpenPanel( &saveSlotsPanel, &saveSlotsRect, PANELF_INSTANT );
    panelStyles[1].tpage = 0x36;
    panelStyles[1].clut = getClut( 0x3D0, 0x100 );
    panelStyles[1].twX = 8;
    panelStyles[1].twY = 8;
    Menu_OpenPanel( &saveInfoPanel, &saveInfoRect, PANELF_INSTANT | PANELF_STYLE( 1 ) );
    Menu_OpenPanel( &saveAskPanel, &saveAskRect, PANELF_INSTANT );
    for ( i = 0; i < 3; i++ ) {
        Menu_OpenPanel( &startCharPanels[i], &startCharRects[i], PANELF_INSTANT );
    }
    startChar = 0;
    if ( demoMode & 2 ) {
        cardScreenState = CARDSTATE_START_CHAR;
    } else {
        cardScreenState = CARDSTATE_READ;
    }
    cardStep = 0;
    watchStep = 0;
    cardCursor = 0;
    cardMode = CARDMODE_MENU;
    pulseFrame = 0;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 14; j >= 0; j-- ) {
            cardSaves[i][j].state = -2;
        }
    }
    cardsToCheck = 3;
    saveBlock = workBuffer;
    // RULE-EXCEPTION: R25, no prototype in scope (game_save.h); the arguments are
    // constants, so the bytes are the same either way
    Gfx_StoreImage( saveBlock, 0x382, 0x108, 8, 32 );
    Gfx_LoadImage( saveBlock, 0x182, 0x108, 8, 32 );
    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_CHECKING], 0, 500, 26, 0, 0x304 );
    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_NO_DATA], 0x80, 500, 29, 0, textColour | 0x300 );
    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_BUSY], 0xC0, 500, 32, 0, textColour | 0x300 );
    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_CONFIRM], 0x100, 500, 24, 0, textColour | 0x300 );
    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_YOUTH], 0x190, 0x100, 21, 0, 0x303 );
    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_HUNTER], 0x190, 0x10C, 21, 0, 0x303 );
    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_GIRL], 0x190, 0x118, 21, 0, 0x303 );
}

/*
================
Card_CloseSaveScreen

Closes the memory card events and the panels
================
*/
void Card_CloseSaveScreen( void )
{
    s32 i;

    Card_CloseEvents();
    Menu_ClosePanel( &saveSlotsPanel );
    Menu_ClosePanel( &saveInfoPanel );
    Menu_ClosePanel( &saveAskPanel );
    for ( i = 0; i < 3; i++ ) {
        Menu_ClosePanel( &startCharPanels[i] );
    }
}

/* ===== Each frame ===== */

/*
================
Card_SaveScreenFrame

The save screen's update for pad: CARDSTATE_READ reads both cards (formats an unformatted one on
request) and lists their saves, CARDSTATE_MENU picks what to do (the last item opens the file
screen), _PICK the save, _ASK asks, _RUN loads or saves, _START_CHAR picks the first character of
a new game; CARD_STEP_DONE leaves, a save loaded
================
*/
void Card_SaveScreenFrame( s32 pad )
{
    // RULE-EXCEPTION: R30, i is case 0's card, case 14's and case 32's file, case 21's x and state
    // 2's moved flag; retail keeps them all in $a1. As two locals case 21's x lands in $v0 (one
    // word more); with the card or the moved flag apart, the card loses $a1 to
    // &cardFileCounts[card] (13 words) or the state tests' constant 1 becomes a global pseudo
    // (600+ words)
    s32 i;
    s32 j;
    s32 y;
    u32 event;

    if ( cardScreenState >= CARDSTATE_MENU && cardScreenState <= CARDSTATE_ASK ) {
        Card_WatchCards( 1 );
    }
    if ( cardScreenState == CARDSTATE_READ ) {
        if ( cardMode == CARDMODE_FORMAT ) {
            if ( pad & 0x10000 ) {
                if ( --cardPick < 0 ) {
                    cardPick = 0;
                } else {
                    Snd_Play( 0 );
                }
            }
            if ( pad & 0x20000 ) {
                if ( ++cardPick >= 2 ) {
                    cardPick = 1;
                } else {
                    Snd_Play( 0 );
                }
            }
            if ( pad & 0x200000 ) {
                Snd_Play( 1 );
                cardMode = CARDMODE_MENU;
            }
            if ( pad & 0x80000 ) {
                Snd_Play( 2 );
                cardMode = CARDMODE_MENU;
                cardPick = 1;
            }
        }
        switch ( cardStep ) {
        case 0:
            for ( i = 0; i < 2; i++ ) {
                for ( j = 0; j < CARD_FILES; j++ ) {
                    cardSaves[i][j].state = -2;
                }
                cardFileCounts[i] = 0;
            }
            if ( cardsToCheck & 1 ) {
                cardStatus[0] = 0;
            }
            if ( cardsToCheck & 2 ) {
                cardStatus[1] = 0;
            }
            cardStatus[2] = 0;
            cardStatus[3] = 0;
            curCard = 0;
            watchStep = 0;
            cardStep++;
            break;
        case 1:
            if ( cardsToCheck & ( curCard + 1 ) ) {
                if ( Card_CheckCard( curCard ) == 1 ) {
                    cardStep = 3;
                    cardsToCheck -= curCard + 1;
                }
            } else {
                cardStep = 3;
            }
            break;
        case 3:
            if ( cardStatus[curCard] == CARD_UNFORMATTED ) {
                scriptBlock.vars[0].n = curCard + 1;
                Menu_DrawText( (u8 *)cardTexts[CARDTEXT_NOT_FORMATTED], 0x40, 500, 29, 0, 0x304 );
                cardMode = CARDMODE_FORMAT;
                cardPick = 1;
                cardStep++;
            } else {
                cardStep = 9;
            }
            break;
        case 4:
            if ( cardMode == CARDMODE_MENU ) {
                cardMode = CARDMODE_COPY;
                cardStep++;
                scriptBlock.vars[0].n = curCard + 1;
                Menu_DrawText( (u8 *)cardTexts[CARDTEXT_FORMATTING], 0x40, 500, 26, 0, 0x304 );
                if ( cardPick != 0 ) {
                    cardStep = 9;
                    cardMode = CARDMODE_MENU;
                    cardStatus[curCard] = CARD_NONE;
                }
            }
            break;
        case 5:
            cardStatus[curCard] = 0;
            cardsToCheck += curCard + 1;
            cardStep++;
            break;
        case 6:
            while ( _card_info( curCard * 16 ) != 1 ) {
            }
            cardStep++;
            break;
        case 7:
            event = Card_GetEvent();
            if ( event != 0 ) {
                if ( event & CARDEV_IOE ) {
                    cardStep++;
                } else {
                    cardStep = 9;
                }
            }
            break;
        case 8:
            sprintf( cardPath, cardDeviceFormat, CARD_PORT( curCard ) );
            format( cardPath );
            cardStep++;
            break;
        case 9:
            cardMode = CARDMODE_MENU;
            cardStep = 1;
            if ( ++curCard >= 2 ) {
                if ( cardsToCheck != 0 ) {
                    cardStep = 1;
                } else {
                    cardStep = 10;
                }
                curCard = 0;
            }
            break;
        case 10:
            cardStep++;
            if ( cardStatus[curCard] != CARD_READY ) {
                cardStep = 12;
            }
            break;
        case 11:
            sprintf( cardPath, tmpFileName, CARD_PORT( curCard ) );
            erase( cardPath );
            curFile = 0;
            sprintf( cardPath, cardPatternFormat, CARD_PORT( curCard ) );
            if ( firstfile( cardPath, &cardDirEntry ) != NULL ) {
                curFile += cardDirEntry.size / CARD_BLOCK_SIZE;
                while ( nextfile( &cardDirEntry ) != NULL ) {
                    curFile += cardDirEntry.size / CARD_BLOCK_SIZE;
                }
            }
            cardFileCounts[curCard] = curFile;
            cardStep++;
            break;
        case 12:
            cardStep = 10;
            if ( ++curCard >= 2 ) {
                cardStep = 14;
                curCard = 0;
            }
            break;
        case 14:
            curFile = 0;
            cardCounter = 0;
            cardStep++;
            if ( cardStatus[curCard] != CARD_READY ) {
                for ( i = 0; i < CARD_FILES; i++ ) {
                    cardSaves[curCard][i].state = -1;
                }
                cardStep = 33;
            }
            break;
        case 15:
            if ( demoMode == 0 ) {
                sprintf( savePath, saveName, CARD_PORT( curCard ), curFile );
            } else {
                sprintf( savePath, demoSaveName, CARD_PORT( curCard ), curFile );
            }
            cardFd = open( savePath, O_RDONLY | O_NOWAIT );
            if ( cardFd != -1 ) {
                cardStep = 19;
                eraseTries = 0;
                cardCounter++;
            } else {
                cardStep = 31;
            }
            break;
        case 19:
            lseek( cardFd, CARD_HEADER_SIZE, SEEK_SET );
            while ( read( cardFd, saveBlock, 0x280 ) != 0 ) {
            }
            cardStep++;
            break;
        case 20:
            event = Card_GetEvent();
            if ( event != 0 ) {
                if ( event & CARDEV_IOE ) {
                    cardStep++;
                } else if ( ( event & CARDEV_ERROR ) && ++eraseTries < 30 ) {
                    cardStep = 19;
                } else {
                    cardStep = 0;
                    cardsToCheck = 3;
                }
            }
            break;
        case 21:
            *( cardSaves[curCard] + curFile ) = SAVE_DATA->save;
            cardSaves[curCard][curFile].state = 1;
            i = 0x140 + curFile % 8 * 8;
            y = 0x180 + curCard * 64 + curFile / 8 * 32;
            Gfx_LoadImage( saveBlock, i, y, 8, 32 );
            Gfx_LoadImage( SAVE_DATA->imageClut, 0x180 + curCard * 16, 0x1E6 + curFile, 16, 1 );
            cardStep = 30;
            break;
        case 30:
            close( cardFd );
            cardStep++;
            break;
        case 31:
            cardStep = 15;
            if ( ++curFile >= 15 ) {
                cardStep = 32;
            }
            break;
        case 32:
            cardCounter = CARD_FILES - cardFileCounts[curCard];
            for ( i = 0; i < CARD_FILES; i++ ) {
                if ( cardSaves[curCard][i].state == -2 ) {
                    cardSaves[curCard][i].state = -1;
                }
            }
            if ( cardCounter != 0 ) {
                for ( i = 0; cardCounter > 0 && i < CARD_FILES; i++ ) {
                    if ( cardSaves[curCard][i].state == -1 ) {
                        cardSaves[curCard][i].state = 0;
                        cardCounter--;
                    }
                }
            }
            cardStep++;
            break;
        case 33:
            cardStep = 14;
            if ( ++curCard >= 2 ) {
                cardStep = CARD_STEP_DONE;
            }
            break;
        case CARD_STEP_DONE:
            cardScreenState = CARDSTATE_MENU;
            cardStep = 0;
            break;
        }
    } else if ( cardScreenState == CARDSTATE_MENU ) {
        if ( pad & 0x10000 ) {
            if ( --cardCursor < 0 ) {
                cardCursor = 0;
            } else {
                pulseFrame = 0;
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            switch ( saveScreenMode ) {
            case SAVEMODE_START:
                if ( ++cardCursor >= 3 ) {
                    cardCursor = 2;
                } else {
                    pulseFrame = 0;
                    Snd_Play( 0 );
                }
                break;
            case SAVEMODE_SAVE:
            case SAVEMODE_LOAD:
                if ( ++cardCursor >= 2 ) {
                    cardCursor = 1;
                } else {
                    pulseFrame = 0;
                    Snd_Play( 0 );
                }
                break;
            }
        }
        if ( pad & 0x200000 ) {
            if ( ( saveScreenMode == SAVEMODE_START && cardCursor == 2 )
                 || ( saveScreenMode == SAVEMODE_SAVE && cardCursor == 1 )
                 || ( saveScreenMode == SAVEMODE_LOAD && cardCursor == 1 ) ) {
                Snd_Play( 1 );
                Card_CloseSaveScreen();
                Menu_EnterScreen( MSCREEN_CARD_FILES, 0, 0 );
                return;
            }
            if ( saveScreenMode == SAVEMODE_START && cardCursor == 1 ) {
                Snd_Play( 1 );
                cardScreenState = CARDSTATE_START_CHAR;
                startChoice = CARDSTATE_MENU;      // where cancelling state 5 returns to
                Card_CopyNames();
                return;
            }
            if ( Card_PickFirstSave() == 1 ) {
                Snd_Play( 1 );
                cardScreenState = CARDSTATE_PICK;
                return;
            }
            Snd_Play( 3 );
        }
        if ( ( pad & 0x80000 ) && saveScreenMode != SAVEMODE_START ) {
            Snd_Play( 2 );
            if ( saveScreenMode == SAVEMODE_LOAD ) {
                startChoice = START_NONE;
            }
            Menu_LeaveScreen();
            return;
        }
    } else if ( cardScreenState == CARDSTATE_PICK ) {
        i = 0;
        if ( ( pad & 0x4000 ) && saveCard == 1 && cardStatus[0] == CARD_READY ) {
            saveCard = 0;
            i = 1;
        }
        if ( ( pad & 0x8000 ) && saveCard == 0 && cardStatus[1] == CARD_READY ) {
            saveCard = 1;
            i = 1;
        }
        if ( pad & 0x10000 ) {
            if ( --saveSlot < 0 ) {
                saveSlot = 0;
            } else {
                i = 1;
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++saveSlot >= 15 ) {
                saveSlot = 14;
            } else {
                i = 1;
            }
        }
        if ( i == 1 ) {
            Snd_Play( 0 );
            Card_ShowSave();
        }
        if ( pad & 0x200000 ) {
            if ( ( ( saveScreenMode != SAVEMODE_START && saveScreenMode != SAVEMODE_LOAD )
                   || cardCursor != 0
                   || cardSaves[saveCard][saveSlot].state != 0 )
                 && cardSaves[saveCard][saveSlot].state >= 0 ) {
                Snd_Play( 1 );
                cardScreenState = CARDSTATE_ASK;
                cardPick = saveScreenMode == SAVEMODE_SAVE;
            } else {
                Snd_Play( 3 );
            }
            return;
        }
        if ( pad & 0x80000 ) {
            Snd_Play( 2 );
            cardScreenState = CARDSTATE_MENU;
            Gfx_StoreImage( saveBlock, 0x382, 0x108, 8, 32 );
            Gfx_LoadImage( saveBlock, 0x182, 0x108, 8, 32 );
            panelStyles[1].clut = getClut( 0x3D0, 0x100 );
        }
    } else if ( cardScreenState == CARDSTATE_ASK ) {
        if ( pad & 0x10000 ) {
            if ( --cardPick < 0 ) {
                cardPick = 0;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++cardPick >= 2 ) {
                cardPick = 1;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            Snd_Play( 1 );
            cardScreenState = ( cardPick == 0 ) ? 4 : 2;
            cardStep = 0;
            if ( saveScreenMode != SAVEMODE_SAVE && cardScreenState == CARDSTATE_RUN
                 && cardSaves[saveCard][saveSlot].state == 0 ) {
                cardScreenState = CARDSTATE_START_CHAR;
                startChoice = CARDSTATE_ASK;       // where cancelling state 5 returns to
            }
            if ( cardScreenState == CARDSTATE_RUN ) {
                if ( saveScreenMode == SAVEMODE_SAVE ) {
                    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_SAVING], 0xC0, 500, 15, 0,
                                   textColour | 0x300 );
                } else {
                    Menu_DrawText( (u8 *)cardTexts[CARDTEXT_LOADING], 0xC0, 500, 17, 0,
                                   textColour | 0x300 );
                }
            }
            return;
        }
        if ( pad & 0x80000 ) {
            Snd_Play( 2 );
            cardScreenState = CARDSTATE_PICK;
        }
    } else if ( cardScreenState == CARDSTATE_RUN ) {
        if ( cardStep < 101 ) {
            switch ( saveScreenMode ) {
            case SAVEMODE_SAVE:
                Card_Save();
                return;
            case SAVEMODE_START:
            case SAVEMODE_LOAD:
                Card_Load();
                return;
            }
        } else if ( pad & 0x200000 ) {
            cardScreenState = CARDSTATE_READ;
            cardStep = 0;
            cardsToCheck = 3;
            return;
        }
    } else if ( cardScreenState == CARDSTATE_START_CHAR ) {
        if ( pad & 0x4000 ) {
            if ( --startChar < 0 ) {
                startChar = 0;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ++startChar >= 3 ) {
                startChar = 2;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            Snd_Play( 1 );
            startChoice = START_NEW;
            Menu_LeaveScreen();
            return;
        }
        if ( ( pad & 0x80000 ) && !( demoMode & 2 ) ) {
            Snd_Play( 2 );
            cardScreenState = startChoice;
        }
    } else if ( cardScreenState == CARD_STEP_DONE ) {
        if ( saveScreenMode != SAVEMODE_SAVE ) {
            startChoice = START_LOAD;
        }
        Menu_LeaveScreen();
        return;
    }
    pulseFrame++;
}

/* ===== The save picked ===== */

/*
================
Card_ShowSave

Shows the place of the save saveSlot of card saveCard and its frame style, or the game's own style
================
*/
void Card_ShowSave( void )
{
    s32 x;
    s32 y;

    if ( cardSaves[saveCard][saveSlot].state == 1 ) {
        Menu_DrawText( (u8 *)placeNames[cardSaves[saveCard][saveSlot].place], 0x180, 0x128,
                       17, 0, textColour | 0x300 );
        x = 0x140 + saveSlot % 8 * 8;
        y = 0x180 + saveCard * 64 + saveSlot / 8 * 32;
        // RULE-EXCEPTION: R25, no prototype in scope (game_save.h): retail passes the computed
        // x and y unextended into the s16 parameters
        Gfx_StoreImage( saveBlock, x, y, 8, 32 );
        // RULE-EXCEPTION: R16, the CLUT of column 0x180 + card * 16: retail has no '& 0x3f', so
        // getClut (and setClut) adds an andi (40 of 97 words differ)
        panelStyles[1].clut = ( ( 0x180 + saveCard * 16 ) >> 4 )
                            | ( ( 0x1E6 + saveSlot ) << 6 );
    } else {
        Gfx_StoreImage( saveBlock, 0x382, 0x108, 8, 32 );
        panelStyles[1].clut = getClut( 0x3D0, 0x100 );
    }
    Gfx_LoadImage( saveBlock, 0x182, 0x108, 8, 32 );
}

/*
================
Card_PickFirstSave

Picks the card and save of the menu: the first save of the first ready card, or the other card
when this one is not ready; 0 when no card is ready
================
*/
s32 Card_PickFirstSave( void )
{
    s32 i;

    if ( cardStatus[0] != CARD_READY && cardStatus[1] != CARD_READY ) {
        return 0;
    }
    if ( saveScreenMode == SAVEMODE_START ) {
        saveSlot = 0;
        saveCard = 0;
        if ( cardStatus[0] != CARD_READY ) {
            saveCard = 1;
        }
        for ( i = 0; i < CARD_FILES; i++ ) {
            if ( cardSaves[saveCard][i].state == 1 ) {
                saveSlot = i;
                break;
            }
        }
    } else if ( cardStatus[saveCard] != CARD_READY ) {
        saveCard = ( saveCard + 1 ) & 1;
        saveSlot = 0;
    }
    Card_ShowSave();
    return 1;
}

/* ===== A number in a title ===== */

/*
================
Card_PutSjisNumber

Writes n as two full-width digits (Shift-JIS) at p; with oneBased, n + 1 and a full-width space
for a leading zero
================
*/
void Card_PutSjisNumber( u_char *p, s16 n, s16 oneBased )
{
    s16 tens;

    if ( oneBased == 1 ) {
        n++;
    }
    tens = n / 10;
    if ( tens == 0 && oneBased == 1 ) {
        *p++ = 0x81;
        *p++ = 0x40;
    } else {
        *p++ = 0x82;
        *p++ = tens + 0x4F;
    }
    *p++ = 0x82;
    *p = n % 10 + 0x4F;
}
