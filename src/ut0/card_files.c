// card_files.c -- UT0.OVR: the file screen of the memory cards, which copies, deletes and restores
// their files, and the reading and checking of the cards under it
// Unit boundaries and evidence: reports/overlays.md.
// Starts at file offset 0x20A0 of UT0.OVR, formerly 20A0.c; the file name is invented (R7).

#include "common.h"
#include "ut0/ut0.h"

/* ===== Opening and closing the file screen ===== */

/*
================
Card_OpenFileScreen

Opens the memory card events and the panels, and resets the state
================
*/
void Card_OpenFileScreen( void )
{
    Card_OpenEvents();
    framePulseG = 0x555;
    framePulseB = 0xAAA;
    backdropPulseR2 = 0x400;
    cardCursor = D_801BF3F8 = 5;
    framePulseR = 0;
    backdropPulseB = 0;
    backdropPulseR = 0;
    cardScreenState = CARDSTATE_READ;
    watchStep = 0;
    cardStep = 0;
    cardCounter = 0;
    pulseFrame = 0;
    D_801BF3FC = 0;
    cardCursorRow = 0;
    cardMode = CARDMODE_MENU;
    fileOpStep = 0;
    cardsToCheck = 3;
    Menu_OpenPanel( &textBox.panel, &cardMessageRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_OpenTextBox( &textBox, "\x81\x40", NULL, textColour | 0x300 );
    Menu_OpenPanel( &cardAskPanel, &cardAskRect, PANELF_INSTANT );
    Menu_OpenPanel( &cardOnePanel, &cardOneRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_OpenPanel( &cardTwoPanel, &cardTwoRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_OpenPanel( &cardIconsPanel, &cardIconsRect, PANELF_NO_BODY );
}

/*
================
Card_CloseFileScreen

Closes the memory card events and the panels
================
*/
void Card_CloseFileScreen( void )
{
    Card_CloseEvents();
    Menu_ClosePanel( &textBox.panel );
    Menu_CloseTextBox( &textBox );
    Menu_ClosePanel( &cardAskPanel );
    Menu_ClosePanel( &cardOnePanel );
    Menu_ClosePanel( &cardTwoPanel );
    Menu_ClosePanel( &cardIconsPanel );
}

/*
================
Card_ResetFileCursor

Picks the first file of the first card that has one, and shows its title
================
*/
void Card_ResetFileCursor( void )
{
    D_801BF400 = 0;
    chosenFile = 0;
    D_801BF404 = 0;
    chosenCard = 0;
    if ( cardStatus[0] != CARD_READY || cardFileCounts[0] == 0 ) {
        chosenCard = 1;
    }
    Card_ShowMessage( CARDMSG_TITLE, chosenFile, chosenCard );
}

/* ===== Its messages, and finding a file ===== */

/*
================
Card_ShowMessage

Shows message id (CARDMSG_*, or the menu item's) in the text box, with a sound when it says so;
CARDMSG_TITLE gets the title of the card's file first
================
*/
void Card_ShowMessage( s16 id, s16 file, s16 card )
{
    if ( *cardMessages[id] == 1 ) {
        Snd_Play( 3 );
    }
    if ( id == CARDMSG_TITLE ) {
        memcpy( cardMessages[CARDMSG_TITLE] + 1, cardDirs[card][file].title,
                sizeof( cardDirs[0][0].title ) );
        memcpy( cardMessages[CARDMSG_TITLE] + 0x22, cardDirs[card][file].title2,
                sizeof( cardDirs[0][0].title2 ) );
        Menu_OpenTextBox( &textBox, cardMessages[CARDMSG_TITLE] + 1, NULL, textColour | 0x380 );
    } else {
        Menu_OpenTextBox( &textBox, cardMessages[id] + 1, NULL, textColour | 0x300 );
    }
}

/*
================
Card_FindFreeSlot

The first free slot of card (cardSlotsUsed), -1 when all 15 are used
================
*/
s32 Card_FindFreeSlot( s32 card )
{
    s32 i;

    for ( i = 0; i < CARD_FILES; i++ ) {
        if ( cardSlotsUsed[card][i] == 0 ) {
            return i;
        }
    }
    return -1;
}

/*
================
Card_FindBlockFile

The file of the card's directory that holds block, -1 past the last. No caller
================
*/
s32 Card_FindBlockFile( s32 card, s32 block )
{
    s32 i;
    s32 end;

    end = 0;
    for ( i = 0; i < cardFileCounts[card]; i++ ) {
        end += cardDirs[card][i].blocks;
        if ( block < end ) {
            return i;
        }
    }
    return -1;
}

/* ===== Shift-JIS titles ===== */

/*
================
Card_AsciiToSjis

The Shift-JIS code of an ASCII character: the kanji sample's ascii2sjis
(psyq/psx/sample/kanji/ASC2SJIS/ASC2SJIS.C, the version that returns an int), statement for
statement
================
*/
int Card_AsciiToSjis( u_char ascii_code )
{
    int     sjis_code = 0;
    u_char  stmp;
    u_char  stmp2 = 0;

    if ( ascii_code >= 0x20 && ascii_code <= 0x2f ) {
        stmp2 = 1;
    } else if ( ascii_code >= 0x30 && ascii_code <= 0x39 ) {
        stmp = 0;
    } else if ( ascii_code >= 0x3a && ascii_code <= 0x40 ) {
        stmp2 = 11;
    } else if ( ascii_code >= 0x41 && ascii_code <= 0x5a ) {
        stmp = 1;
    } else if ( ascii_code >= 0x5b && ascii_code <= 0x60 ) {
        stmp2 = 37;
    } else if ( ascii_code >= 0x61 && ascii_code <= 0x7a ) {
        stmp = 2;
    } else if ( ascii_code >= 0x7b && ascii_code <= 0x7e ) {
        stmp2 = 63;
    } else {
        printf( "bad ASCII code 0x%x\n", ascii_code );
        return 0;
    }

    if ( stmp2 ) {
        sjis_code = asciiKTable[ascii_code - 0x20 - ( stmp2 - 1 )];
    } else {
        sjis_code = asciiTable[stmp][0] + ascii_code - asciiTable[stmp][1];
    }

    return sjis_code;
}

/*
================
Card_TextToSjis

Converts the text src (at most 64 bytes) to Shift-JIS in the 64 bytes at dst: Shift-JIS
characters are copied, ASCII ones converted (Card_AsciiToSjis); the rest of dst is cleared
================
*/
void Card_TextToSjis( u_char *dst, u_char *src )
{
    s32 i;
    s32 n;
    int code;

    n = 0;
    i = 0;
    for ( ;; ) {
        if ( src[i] == 0 || i >= 64 ) {
            break;
        }
        if ( ( src[i] >= 0x81 && src[i] <= 0x9F ) || ( src[i] >= 0xE0 && src[i] <= 0xFC ) ) {
            dst[n] = src[i];
            dst[n + 1] = src[i + 1];
            i += 2;
            n += 2;
        } else {
            code = Card_AsciiToSjis( src[i++] );
            dst[n] = code >> 8;
            dst[n + 1] = code;
            n += 2;
        }
    }
    for ( ; n < 64; n++ ) {
        dst[n] = 0;
    }
}

/* ===== A card put in or taken out ===== */

/*
================
Card_WatchCards

Watches both cards for a change, one step per call (watchStep, from 0x3C): the card info of
card curCard, then its event. A new card makes the screen read it (CARDSTATE_READ); a card that
was ready and is gone is emptied. inMenu is set by the save screen, which shows the game's own
frame style again; the file screen starts over at its menu
================
*/
void Card_WatchCards( s32 inMenu )
{
    u32 ev;
    s32 i;

    switch ( watchStep ) {
    case 0x3C:
        curCard = 0;
        watchStep++;
        break;
    case 0x3D:
        while ( _card_info( curCard * 16 ) != 1 ) {
        }
        infoWaits = 0;
        watchStep++;
        break;
    case 0x3E:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_NEW ) {
                cardScreenState = CARDSTATE_READ;
                cardStep = 0;
                watchStep = 0;
                pulseFrame = 0;
                cardsToCheck = curCard + 1;
                if ( !inMenu ) {
                    cardCounter = 0;
                    cardCursor = CARDMENU_EXIT;
                    cardCursorRow = 0;
                    cardMode = CARDMODE_MENU;
                } else {
                    // RULE-EXCEPTION: R25, no prototype in scope (game_save.h); the arguments are
                    // constants, so the bytes are the same either way
                    Gfx_StoreImage( saveBlock, 0x382, 0x108, 8, 32 );
                    Gfx_LoadImage( saveBlock, 0x182, 0x108, 8, 32 );
                    panelStyles[1].clut = getClut( 0x3D0, 0x100 );
                }
                break;
            }
            if ( ( ev & CARDEV_TIMEOUT ) && cardStatus[curCard] == CARD_READY ) {
                cardStatus[curCard] = CARD_NONE;
                cardFileCounts[curCard] = 0;
                pulseFrame = 0;
                if ( !inMenu ) {
                    for ( i = 14; i >= 0; i-- ) {
                        cardSlotsUsed[curCard][i] = 0;
                    }
                    cardCursor = CARDMENU_EXIT;
                    cardCursorRow = 0;
                    cardMode = CARDMODE_MENU;
                    erasedCount = 0;
                    Card_ShowMessage( CARDMSG_EXIT, 0, 0 );
                } else {
                    cardScreenState = CARDSTATE_MENU;
                    // RULE-EXCEPTION: R25, no prototype in scope (game_save.h); the arguments are
                    // constants, so the bytes are the same either way
                    Gfx_StoreImage( saveBlock, 0x382, 0x108, 8, 32 );
                    Gfx_LoadImage( saveBlock, 0x182, 0x108, 8, 32 );
                    panelStyles[1].clut = getClut( 0x3D0, 0x100 );
                }
            }
            watchStep++;
        } else if ( ++infoWaits >= 181 ) {
            watchStep++;
        }
        break;
    case 0x3F:
        watchStep = 0x3D;
        if ( ++curCard >= 2 ) {
            watchStep = 0;
        }
        break;
    default:
        watchStep++;
        break;
    }
}

/* ===== The file screen each frame ===== */

INCLUDE_RODATA("asm/ut0/nonmatchings/card_files", cardDeviceFormat);

INCLUDE_RODATA("asm/ut0/nonmatchings/card_files", cardPatternFormat);

INCLUDE_RODATA("asm/ut0/nonmatchings/card_files", cardFileFormat);

/*
================
Card_FileScreenFrame

The file screen's update for pad. CARDSTATE_MENU moves the cursor (cardCursor in row cardCursorRow),
or picks the file or the card of cardMode, CARDMODE_PICK_*; the copies and erasures of
CARDMODE_COPY .. CARDMODE_DELETE_ALL then ask, and run through Card_CopyFiles and Card_EraseFiles
under fileOpStep. CARDSTATE_READ reads both cards under cardStep: it formats an unformatted one on
request, lists the files and reads their headers; from step 100 it restores the files deleted
last ("Undelete"), and reads the card again
================
*/
void Card_FileScreenFrame( s32 pad )
{
    s32 changed;
    s32 i;
    // RULE-EXCEPTION: R30, j is case 0's slot index and the other card's block count of modes 10
    // and 11 in turn: retail keeps all three in one pseudo ($a2 in each); a count local of its own
    // gets a lower allocation priority and swaps $a2/$a3 in both loops (38 to 43 words)
    s32 j;
    s32 own;
    s32 result;
    u32 ev;

    if ( cardMode >= CARDMODE_FORMAT && cardMode <= 9 && fileOpStep < 2 ) {
        if ( ( pad & 0x20000 ) && cardPick == 0 ) {
            cardPick++;
            Snd_Play( 0 );
        }
        if ( ( pad & 0x10000 ) && cardPick == 1 ) {
            cardPick--;
            Snd_Play( 0 );
        }
        if ( pad & 0x300000 ) {
            cardAnswered = 1;
            Snd_Play( 1 );
        }
        if ( pad & 0x80000 ) {
            cardAnswered = 1;
            cardPick = 1;
            Snd_Play( 2 );
        }
    }

    if ( cardScreenState == CARDSTATE_MENU ) {
        if ( fileOpStep < 2 ) {
            Card_WatchCards( 0 );
        }
        changed = 0;
        if ( pad & 0x20000 ) {
            switch ( cardMode ) {
            case CARDMODE_MENU:
                switch ( cardCursorRow ) {
                case 0:
                    if ( cardCursor < CARDMENU_EXIT ) {
                        cardCursor++;
                        changed = 1;
                    }
                    break;
                case 1:
                case 2:
                    if ( cardCursor + 1 < cardFileCounts[cardCursorRow - 1] ) {
                        cardCursor++;
                        changed = 1;
                    }
                    break;
                }
                break;
            case CARDMODE_PICK_COPY:
            case CARDMODE_PICK_DELETE:
                if ( chosenFile + 1 < cardFileCounts[chosenCard] ) {
                    chosenFile++;
                    changed = 1;
                }
                break;
            }
        }
        if ( pad & 0x10000 ) {
            switch ( cardMode ) {
            case CARDMODE_MENU:
                if ( cardCursor > 0 ) {
                    cardCursor--;
                    changed = 1;
                }
                break;
            case CARDMODE_PICK_COPY:
            case CARDMODE_PICK_DELETE:
                if ( chosenFile > 0 ) {
                    chosenFile--;
                    changed = 1;
                }
                break;
            }
        }
        if ( pad & 0x4000 ) {
            switch ( cardMode ) {
            case CARDMODE_MENU:
                if ( cardCursorRow > 0 ) {
                    if ( cardCursorRow == 2
                         && ( cardStatus[0] != CARD_READY || cardFileCounts[0] == 0 ) ) {
                        cardCursorRow--;
                    }
                    cardCursor = 0;
                    cardCursorRow--;
                    changed = 1;
                }
                break;
            case CARDMODE_PICK_COPY:
            case CARDMODE_PICK_COPY_ALL:
            case CARDMODE_PICK_DELETE:
            case CARDMODE_PICK_DELETE_ALL:
                if ( chosenCard == 1 && cardStatus[0] == CARD_READY && cardFileCounts[0] != 0 ) {
                    chosenCard--;
                    chosenFile = 0;
                    if ( cardMode == CARDMODE_PICK_COPY || cardMode == CARDMODE_PICK_DELETE ) {
                        changed = 1;
                    }
                }
                break;
            }
        }
        if ( pad & 0x8000 ) {
            switch ( cardMode ) {
            case CARDMODE_MENU:
                if ( cardCursorRow < 2 ) {
                    if ( cardStatus[cardCursorRow] == CARD_READY
                         && cardFileCounts[cardCursorRow] != 0 ) {
                        cardCursorRow++;
                        cardCursor = 0;
                        changed = 1;
                    } else if ( cardCursorRow == 0 && cardStatus[1] == CARD_READY
                                && cardFileCounts[1] != 0 ) {
                        cardCursorRow = 2;
                        cardCursor = 0;
                        changed = 1;
                    }
                }
                break;
            case CARDMODE_PICK_COPY:
            case CARDMODE_PICK_COPY_ALL:
            case CARDMODE_PICK_DELETE:
            case CARDMODE_PICK_DELETE_ALL:
                if ( chosenCard == 0 && cardStatus[1] == CARD_READY && cardFileCounts[1] != 0 ) {
                    chosenCard++;
                    chosenFile = 0;
                    if ( cardMode == CARDMODE_PICK_COPY || cardMode == CARDMODE_PICK_DELETE ) {
                        changed = 1;
                    }
                }
                break;
            }
        }
        if ( changed == 1 ) {
            Snd_Play( 0 );
            if ( cardMode == CARDMODE_MENU ) {
                if ( cardCursorRow == 0 ) {
                    Card_ShowMessage( cardCursor, 0, 0 );
                } else {
                    Card_ShowMessage( CARDMSG_TITLE, cardCursor, cardCursorRow - 1 );
                }
            } else {
                Card_ShowMessage( CARDMSG_TITLE, chosenFile, chosenCard );
            }
            pulseFrame = 0;
        }
        if ( pad & 0x200000 ) {
            switch ( cardMode ) {
            case CARDMODE_MENU:
                if ( cardCursorRow == 0 ) {
                    switch ( cardCursor ) {
                    case CARDMENU_COPY:
                    case CARDMENU_COPY_ALL:
                        cardMode = cardCursor + CARDMODE_PICK_COPY;
                        if ( cardStatus[0] != CARD_READY || cardStatus[1] != CARD_READY ) {
                            Card_ShowMessage( CARDMSG_NO_SECOND_CARD, 0, 0 );
                            cardMode = CARDMODE_MENU;
                        } else if ( cardFileCounts[0] == 0 && cardFileCounts[1] == 0 ) {
                            Card_ShowMessage( CARDMSG_NO_DATA_TO_COPY, 0, 0 );
                            cardMode = CARDMODE_MENU;
                        } else {
                            Snd_Play( 1 );
                            Card_ResetFileCursor();
                            if ( cardCursor == CARDMENU_COPY_ALL ) {
                                Card_ShowMessage( CARDMSG_PICK_COPY, 0, 0 );
                            }
                        }
                        break;
                    case CARDMENU_DELETE:
                    case CARDMENU_DELETE_ALL:
                        cardMode = cardCursor + CARDMODE_PICK_COPY;
                        if ( cardStatus[0] != CARD_READY && cardStatus[1] != CARD_READY ) {
                            Card_ShowMessage( CARDMSG_NO_CARD, 0, 0 );
                            cardMode = CARDMODE_MENU;
                        } else if ( cardStatus[0] != CARD_READY && cardStatus[1] == CARD_READY
                                    && cardFileCounts[1] == 0 ) {
                            Card_ShowMessage( CARDMSG_NO_DATA_TO_DELETE, 0, 0 );
                            cardMode = CARDMODE_MENU;
                        } else if ( cardStatus[1] != CARD_READY && cardStatus[0] == CARD_READY
                                    && cardFileCounts[0] == 0 ) {
                            Card_ShowMessage( CARDMSG_NO_DATA_TO_DELETE, 0, 0 );
                            cardMode = CARDMODE_MENU;
                        } else if ( cardStatus[0] == CARD_READY && cardFileCounts[0] == 0
                                    && cardStatus[1] == CARD_READY && cardFileCounts[1] == 0 ) {
                            Card_ShowMessage( CARDMSG_NO_DATA_TO_DELETE, 0, 0 );
                            cardMode = CARDMODE_MENU;
                        } else {
                            Snd_Play( 1 );
                            Card_ResetFileCursor();
                            if ( cardCursor == CARDMENU_DELETE_ALL ) {
                                Card_ShowMessage( CARDMSG_PICK_DELETE, 0, 0 );
                            }
                        }
                        break;
                    case CARDMENU_UNDELETE:
                        if ( erasedCount != 0 ) {
                            Snd_Play( 1 );
                            cardScreenState = CARDSTATE_READ;
                            cardStep = 100;
                        } else {
                            Card_ShowMessage( CARDMSG_NO_DATA_TO_UNDELETE, 0, 0 );
                            cardMode = CARDMODE_MENU;
                        }
                        break;
                    case CARDMENU_EXIT:
                        Snd_Play( 1 );
                        Menu_LeaveScreen();
                        return;
                    }
                }
                break;
            case CARDMODE_PICK_COPY:
                j = 0;
                for ( i = 0; i < cardFileCounts[( chosenCard + 1 ) & 1]; i++ ) {
                    j += cardDirs[( chosenCard + 1 ) & 1][i].blocks;
                }
                if ( j + cardDirs[chosenCard][chosenFile].blocks < 16 ) {
                    Snd_Play( 1 );
                    cardAnswered = 0;
                    cardMode = CARDMODE_COPY;
                    cardPick = 0;
                    fileOpStep = 0;
                } else {
                    Card_ShowMessage( CARDMSG_NO_ROOM, 0, 0 );
                    cardMode = CARDMODE_MENU;
                }
                break;
            case CARDMODE_PICK_COPY_ALL:
                j = 0;
                for ( i = 0; i < cardFileCounts[( chosenCard + 1 ) & 1]; i++ ) {
                    j += cardDirs[( chosenCard + 1 ) & 1][i].blocks;
                }
                own = 0;
                for ( i = 0; i < cardFileCounts[chosenCard]; i++ ) {
                    own += cardDirs[chosenCard][i].blocks;
                }
                if ( j + own >= 16 ) {
                    Card_ShowMessage( CARDMSG_NO_ROOM, 0, 0 );
                    cardMode = CARDMODE_MENU;
                } else {
                    Snd_Play( 1 );
                    cardAnswered = 0;
                    cardMode = CARDMODE_COPY_ALL;
                    cardPick = 0;
                    fileOpStep = 0;
                }
                break;
            case CARDMODE_PICK_DELETE:
                Snd_Play( 1 );
                cardMode = CARDMODE_DELETE;
                cardAnswered = 0;
                cardPick = 1;
                fileOpStep = 0;
                break;
            case CARDMODE_PICK_DELETE_ALL:
                Snd_Play( 1 );
                cardMode = CARDMODE_DELETE_ALL;
                cardAnswered = 0;
                cardPick = 1;
                fileOpStep = 0;
                break;
            }
        }
        if ( ( pad & 0x80000 ) && cardMode >= CARDMODE_PICK_COPY ) {
            Snd_Play( 2 );
            cardMode = CARDMODE_MENU;
            Card_ShowMessage( cardCursor, 0, 0 );
            pulseFrame = 0;
        }
        if ( cardMode >= CARDMODE_COPY && cardMode <= CARDMODE_DELETE_ALL ) {
            switch ( fileOpStep ) {
            case 0:
                if ( cardAnswered == 1 ) {
                    fileOpStep++;
                }
                break;
            case 1:
                fileOpStep++;
                if ( cardPick != 0 ) {
                    fileOpStep = 0x62;
                }
                break;
            case 2:
                erasedCount = 0;
                watchStep = 0;
                if ( cardMode == CARDMODE_COPY || cardMode == CARDMODE_COPY_ALL ) {
                    Card_ShowMessage( CARDMSG_COPYING, 0, 0 );
                } else {
                    Card_ShowMessage( CARDMSG_DELETING, 0, 0 );
                }
                if ( cardMode == CARDMODE_COPY || cardMode == CARDMODE_DELETE ) {
                    cardStatus[3] = 1;
                    cardStatus[2] = chosenFile;
                } else {
                    cardStatus[2] = 0;
                    cardStatus[3] = cardFileCounts[chosenCard];
                }
                fileOpStep = 10;
                break;
            case 0x62:
                cardMode += CARDMODE_PICK;
                fileOpStep = 0;
                break;
            case CARD_STEP_DONE:
                watchStep = 0;
                cardMode = CARDMODE_MENU;
                fileOpStep = 0;
                Card_ShowMessage( cardCursor, 0, 0 );
                break;
            default:
                if ( cardMode == CARDMODE_COPY || cardMode == CARDMODE_COPY_ALL ) {
                    Card_CopyFiles();
                } else {
                    Card_EraseFiles();
                }
                break;
            case 0x64:
                if ( cardMode == CARDMODE_COPY || cardMode == CARDMODE_COPY_ALL ) {
                    Menu_DrawText( cardTexts[CARDTEXT_COPY_FAILED], 0x100, 500, 17, 0,
                                   textColour | 0x300 );
                } else {
                    Menu_DrawText( cardTexts[CARDTEXT_DELETE_FAILED], 0x100, 500, 15, 0,
                                   textColour | 0x300 );
                }
                fileOpStep++;
                break;
            case 0x65:
                if ( pad & 0x200000 ) {
                    cardScreenState = CARDSTATE_READ;
                    cardStep = 0;
                    cardsToCheck = 3;
                    cardMode = CARDMODE_MENU;
                    fileOpStep = 0;
                }
                break;
            }
        }
    }

    if ( cardScreenState == CARDSTATE_READ ) {
        switch ( cardStep ) {
        case 0:
            erasedCount = 0;
            Card_ShowMessage( CARDMSG_READING, 0, 0 );
            for ( i = 0; i < 2; i++ ) {
                for ( j = 0; j < CARD_FILES; j++ ) {
                    cardSlotsUsed[i][j] = 0;
                }
                cardFileCounts[i] = 0;
                cardFilesFound[i] = 0;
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
                cardMode = CARDMODE_FORMAT;
                cardPick = 1;
                cardAnswered = 0;
                fileOpStep = 0;
                scriptBlock.vars[0].n = curCard + 1;
                cardStep++;
                Card_ShowMessage( CARDMSG_NOT_FORMATTED, 0, 0 );
            } else {
                cardStep = 9;
            }
            break;
        case 4:
            if ( cardAnswered == 1 ) {
                cardMode = CARDMODE_MENU;
                cardStep++;
                if ( cardPick != 0 ) {
                    cardStep = 9;
                    cardStatus[curCard] = CARD_NONE;
                    Card_ShowMessage( CARDMSG_READING, 0, 0 );
                }
            }
            break;
        case 5:
            while ( _card_info( curCard * 16 ) != 1 ) {
            }
            cardStep++;
            break;
        case 6:
            ev = Card_GetEvent();
            if ( ev ) {
                if ( ev & CARDEV_IOE ) {
                    cardPick = 0;
                    cardStep++;
                    scriptBlock.vars[0].n = curCard + 1;
                    Card_ShowMessage( CARDMSG_FORMATTING, 0, 0 );
                } else {
                    cardStep = 9;
                }
            }
            break;
        case 7:
            if ( ++cardPick >= 25 ) {
                cardStep++;
                cardsToCheck += curCard + 1;
                cardStatus[curCard] = 0;
            }
            break;
        case 8:
            sprintf( cardPath, cardDeviceFormat, CARD_PORT( curCard ) );
            format( cardPath );
            Card_ShowMessage( CARDMSG_READING, 0, 0 );
            cardStep++;
            break;
        case 9:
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
            curFile = 0;
            cardStep++;
            if ( cardStatus[curCard] != CARD_READY ) {
                cardStep = 12;
            }
            break;
        case 11:
            sprintf( cardPath, tmpFileName, CARD_PORT( curCard ) );
            erase( cardPath );
            sprintf( cardPath, cardPatternFormat, CARD_PORT( curCard ) );
            if ( firstfile( cardPath, &cardDirEntry ) != NULL ) {
                cardDirs[curCard][0].blocks = cardDirEntry.size / CARD_BLOCK_SIZE;
                strcpy( cardDirs[curCard][0].name, cardDirEntry.name );
                curFile++;
                while ( nextfile( &cardDirEntry ) != NULL ) {
                    cardDirs[curCard][curFile].blocks = cardDirEntry.size / CARD_BLOCK_SIZE;
                    strcpy( cardDirs[curCard][curFile].name, cardDirEntry.name );
                    curFile++;
                }
            }
            cardStep++;
            break;
        case 12:
            cardStep = 10;
            cardFilesFound[curCard] = curFile;
            if ( ++curCard >= 2 ) {
                cardStep = 14;
            }
            break;
        case 14:
            curFile = 0;
            cardStep++;
            break;
        case 15:
            if ( curFile >= cardFilesFound[0] ) {
                cardStatus[2] = -1;
            }
            cardStep++;
            break;
        case 16:
            if ( curFile >= cardFilesFound[1] ) {
                cardStatus[3] = -1;
            }
            cardStep++;
            break;
        case 17:
            if ( cardStatus[2] == -1 && cardStatus[3] == -1 ) {
                cardStep = CARD_STEP_DONE;
            } else {
                curCard = 0;
                cardStep++;
            }
            break;
        case 18:
            if ( cardStatus[2 + curCard] == -1 ) {
                cardStep = 31;
            } else {
                cardStep++;
            }
            break;
        case 19:
            sprintf( savePath, cardFileFormat, CARD_PORT( curCard ),
                     cardDirs[curCard][curFile].name );
            cardFd = open( savePath, O_RDONLY | O_NOWAIT );
            if ( cardFd != -1 ) {
                eraseTries = 0;
                cardStep++;
            } else {
                cardStep = 31;
            }
            break;
        case 20:
            lseek( cardFd, 0, SEEK_SET );
            while ( read( cardFd, &saveHeader, sizeof( saveHeader ) ) != 0 ) {
            }
            cardStep++;
            break;
        case 21:
            ev = Card_GetEvent();
            if ( ev ) {
                if ( ev & CARDEV_IOE ) {
                    Card_TextToSjis( cardDirs[curCard][curFile].title, saveHeader.title );
                    cardDirs[curCard][curFile].iconFrames = saveHeader.type & 0xF;
                    Gfx_LoadImage( saveHeader.icon, curFile * 4 + 0x180,
                                   curCard * 0x30 + 0x100, 4, 0x30 );
                    Gfx_LoadImage( saveHeader.clut, curCard * 16 + 0x180,
                                   curFile + 0x1F0, 16, 1 );
                    cardStep = 30;
                    cardDirs[curCard][curFile].slot = curFile;
                    cardSlotsUsed[curCard][curFile] = 1;
                } else if ( ( ev & CARDEV_ERROR ) && ++eraseTries < 30 ) {
                    cardStep = 20;
                } else {
                    close( cardFd );
                    cardScreenState = CARDSTATE_READ;
                    cardStep = 0;
                    cardsToCheck = 3;
                }
            }
            break;
        case 30:
            close( cardFd );
            cardStep++;
            break;
        case 31:
            cardStep = 18;
            if ( ++curCard >= 2 ) {
                curFile++;
                cardStep = 15;
                if ( cardStatus[2] != -1 ) {
                    cardFileCounts[0]++;
                }
                if ( cardStatus[3] != -1 ) {
                    cardFileCounts[1]++;
                }
            }
            break;
        case CARD_STEP_DONE:
            cardScreenState = CARDSTATE_MENU;
            Card_ShowMessage( CARDMSG_EXIT, 0, 0 );
            break;
        case 100:
            curFile = 0;
            undeleteFailed = 0;
            cardStep++;
            break;
        case 101:
            sprintf( savePath, cardFileFormat, CARD_PORT( erasedCard ), erasedNames[curFile] );
            eraseTries = 0;
            cardStep++;
            break;
        case 102:
            result = undelete( savePath );
            eraseTries++;
            if ( result == 1 ) {
                cardStep++;
            } else if ( ++eraseTries >= 31 ) {
                undeleteFailed = 1;
                cardStep++;
            }
            break;
        case 103:
            cardStep = 101;
            if ( ++curFile >= erasedCount ) {
                if ( undeleteFailed == 1 ) {
                    cardStep = 110;
                } else {
                    cardStep = 0;
                    cardCounter = 0;
                    watchStep = 0;
                    cardMode = CARDMODE_MENU;
                    fileOpStep = 0;
                    cardCursor = CARDMENU_EXIT;
                    cardsToCheck = erasedCard + 1;
                }
            }
            break;
        case 110:
            Menu_DrawText( cardTexts[CARDTEXT_FAILED], 0x100, 500, 12, 0, textColour | 0x300 );
            cardStep++;
            break;
        case 111:
            if ( pad & 0x200000 ) {
                cardsToCheck = 3;
                cardStep = 0;
                cardCounter = 0;
                watchStep = 0;
                cardMode = CARDMODE_MENU;
                fileOpStep = 0;
                cardCursor = CARDMENU_EXIT;
            }
            break;
        }
    }
}

/* ===== Copying and deleting ===== */

/*
================
Card_CopyFiles

Copies the cardStatus[3] files after cardStatus[2] of card chosenCard to the other card, one step
per call (fileOpStep, from 10): per file, unless the other card has it already, create the
temporary file there, copy 0x1000 bytes at a time (30 retries), rename it, add it to the other
card's directory and copy its icon and CLUT in VRAM to its new slot; CARD_STEP_DONE when done,
CARD_STEP_ERROR on an error
================
*/
void Card_CopyFiles( void )
{
    u32 ev;
    // RULE-EXCEPTION: R30, i is rename's result and the new file's slot in turn, as in
    // Card_EraseFiles: retail keeps the slot out of $v0 (in $a3, a pseudo that lives across the
    // cases); a slot local of its own stays in $v0 (39 words or more, in any store order)
    s32 i;

    switch ( fileOpStep ) {
    case 10:
        Card_ClearEvents();
        copyBuf = workBuffer;
        curFile = cardStatus[2];
        fileOpStep++;
        break;
    case 11:
        sprintf( cardPath, tmpFileName, ( ( chosenCard + 1 ) & 1 ) * 16 );
        sprintf( copyPath, cardFileFormat, ( ( chosenCard + 1 ) & 1 ) * 16,
                 cardDirs[chosenCard][curFile].name );
        if ( firstfile( copyPath, &cardDirEntry ) == NULL ) {
            copyFd = open( cardPath,
                               ( cardDirs[chosenCard][curFile].blocks << 16 ) | O_CREAT );
            if ( copyFd != -1 ) {
                close( copyFd );
                fileOpStep++;
            } else {
                fileOpStep = CARD_STEP_ERROR;
            }
        } else {
            fileOpStep = 27;
        }
        break;
    case 12:
        sprintf( savePath, cardFileFormat, CARD_PORT( chosenCard ),
                 cardDirs[chosenCard][curFile].name );
        cardFd = open( savePath, O_RDONLY | O_NOWAIT );
        if ( cardFd != -1 ) {
            fileOpStep++;
        } else {
            fileOpStep = 26;
        }
        break;
    case 13:
        copyFd = open( cardPath, O_WRONLY | O_NOWAIT );
        if ( copyFd != -1 ) {
            copyOffset = 0;
            eraseTries = 0;
            fileOpStep++;
        } else {
            fileOpStep = 26;
        }
        break;
    case 14:
        lseek( cardFd, copyOffset, SEEK_SET );
        while ( read( cardFd, copyBuf, 0x1000 ) != 0 ) {
        }
        fileOpStep++;
        break;
    case 15:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                eraseTries = 0;
                fileOpStep++;
            } else if ( ( ev & CARDEV_ERROR ) && ++eraseTries < 30 ) {
                fileOpStep = 14;
            } else {
                close( cardFd );
                close( copyFd );
                fileOpStep = CARD_STEP_ERROR;
            }
        }
        break;
    case 16:
        lseek( copyFd, copyOffset, SEEK_SET );
        while ( write( copyFd, copyBuf, 0x1000 ) != 0 ) {
        }
        fileOpStep++;
        break;
    case 17:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                fileOpStep++;
                copyOffset += 0x1000;
            } else if ( ( ev & CARDEV_ERROR ) && ++eraseTries < 30 ) {
                fileOpStep = 16;
            } else {
                close( cardFd );
                close( copyFd );
                fileOpStep = CARD_STEP_ERROR;
            }
        }
        break;
    case 18:
        fileOpStep = 14;
        if ( copyOffset >= cardDirs[chosenCard][curFile].blocks * 0x2000 ) {
            fileOpStep = 19;
        }
        break;
    case 19:
        close( cardFd );
        close( copyFd );
        eraseTries = 0;
        fileOpStep++;
        break;
    case 20:
        i = rename( cardPath, copyPath );
        if ( i == 1 ) {
            fileOpStep++;
        } else if ( ++eraseTries > 30 ) {
            fileOpStep = CARD_STEP_ERROR;
        }
        break;
    case 21:
        cardDirs[( chosenCard + 1 ) & 1][cardFileCounts[( chosenCard + 1 ) & 1]]
            = cardDirs[chosenCard][curFile];
        i = Card_FindFreeSlot( ( chosenCard + 1 ) & 1 );
        erasedCard = i;
        fileOpStep++;
        cardDirs[( chosenCard + 1 ) & 1][cardFileCounts[( chosenCard + 1 ) & 1]].slot = i;
        cardSlotsUsed[( chosenCard + 1 ) & 1][i] = 1;
        break;
    case 22:
        Gfx_StoreImage( saveHeader.clut, chosenCard * 16 + 0x180,
                       cardDirs[chosenCard][curFile].slot + 0x1F0, 16, 1 );
        fileOpStep++;
        break;
    case 23:
        Gfx_StoreImage( saveHeader.icon, cardDirs[chosenCard][curFile].slot * 4 + 0x180,
                       chosenCard * 0x30 + 0x100, 4, 0x30 );
        fileOpStep++;
        break;
    case 24:
        Gfx_LoadImage( saveHeader.clut, ( ( chosenCard + 1 ) & 1 ) * 16 + 0x180,
                       erasedCard + 0x1F0, 16, 1 );
        fileOpStep++;
        break;
    case 25:
        Gfx_LoadImage( saveHeader.icon, erasedCard * 4 + 0x180,
                       ( ( chosenCard + 1 ) & 1 ) * 0x30 + 0x100, 4, 0x30 );
        fileOpStep++;
        break;
    case 26:
        cardFileCounts[( chosenCard + 1 ) & 1]++;
        fileOpStep++;
        break;
    case 27:
        fileOpStep = 11;
        if ( ++curFile >= cardStatus[2] + cardStatus[3] ) {
            fileOpStep = CARD_STEP_DONE;
        }
        break;
    }
}

/*
================
Card_EraseFiles

Erases the cardStatus[3] files after cardStatus[2] of card chosenCard, last first, one step per call
(fileOpStep, from 10): a wait of 20 frames, then per file erase it (Card_Erase), note its name
in erasedNames, free its slot and close up the directory; CARD_STEP_DONE when done,
CARD_STEP_ERROR on an error
================
*/
void Card_EraseFiles( void )
{
    // RULE-EXCEPTION: R30, i is erase's result, the file's slot and the loop's file in turn:
    // retail keeps all three in one register ($t1, a pseudo that lives across the cases); a
    // result local of its own goes to $v1 (3 words), a slot local of its own moves the loads
    // of case 15 (36 words)
    s32 i;

    switch ( fileOpStep ) {
    case 10:
        curFile = 20;
        fileOpStep++;
        break;
    case 11:
        if ( --curFile <= 0 ) {
            fileOpStep++;
        }
        break;
    case 12:
        erasedCount = 0;
        erasedCard = chosenCard;
        curFile = cardStatus[2] + cardStatus[3];
        fileOpStep++;
        break;
    case 13:
        sprintf( savePath, cardFileFormat, CARD_PORT( chosenCard ),
                 cardDirs[chosenCard][--curFile].name );
        Card_Erase( savePath, 0 );
        fileOpStep++;
        break;
    case 14:
        i = Card_Erase( savePath, 1 );
        if ( i == 1 ) {
            fileOpStep++;
        } else if ( i == 2 ) {
            fileOpStep = CARD_STEP_ERROR;
        }
        break;
    case 15:
        strcpy( erasedNames[erasedCount], cardDirs[chosenCard][curFile].name );
        i = cardDirs[chosenCard][curFile].slot;
        erasedCount++;
        cardSlotsUsed[chosenCard][i] = 0;
        for ( i = curFile; i < cardFileCounts[chosenCard] - 1; i++ ) {
            cardDirs[chosenCard][i] = cardDirs[chosenCard][i + 1];
        }
        cardFileCounts[chosenCard]--;
        fileOpStep++;
        break;
    case 16:
        fileOpStep = 13;
        if ( curFile <= cardStatus[2] ) {
            fileOpStep = CARD_STEP_DONE;
        }
        break;
    }
}

/* ===== Checking a card, the events ===== */

/*
================
Card_CheckCard

Checks the card in port card, one step per call (cardStatus[card]): its info (a new card is
cleared), then its file system. Returns 1 once the state is final: 100 ready, 50 unformatted,
-1 no card or too many errors (30)
================
*/
s32 Card_CheckCard( s32 card )
{
    s32 done;
    u32 ev;

    done = 0;
    switch ( cardStatus[card] ) {
    case 0:
        eraseTries = 0;
        cardStatus[card]++;
        break;
    case 1:
        while ( _card_info( card * 16 ) != 1 ) {
        }
        cardStatus[card]++;
        break;
    case 2:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                cardStatus[card] = 10;
            } else if ( ev & CARDEV_NEW ) {
                cardStatus[card]++;
            } else if ( ev & CARDEV_TIMEOUT ) {
                cardStatus[card] = CARD_NONE;
                done = 1;
            } else if ( ++eraseTries < 30 ) {
                cardStatus[card] = 1;
            } else {
                cardStatus[card] = CARD_NONE;
                done = 1;
            }
        }
        break;
    case 3:
        _new_card();
        while ( _card_write( card * 16, 0x3F, NULL ) != 1 ) {
        }
        ev = Card_WaitHwEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                cardStatus[card] = 10;
            } else if ( ++eraseTries < 30 ) {
                cardStatus[card] = 1;
            } else {
                cardStatus[card] = CARD_NONE;
                done = 1;
            }
        }
        break;
    case 10:
        while ( _card_load( card * 16 ) != 1 ) {
        }
        cardStatus[card]++;
        break;
    case 11:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                cardStatus[card] = CARD_READY;
                done = 1;
            } else if ( ev & CARDEV_NEW ) {
                cardStatus[card] = CARD_UNFORMATTED;
                done = 1;
            } else if ( ++eraseTries < 30 ) {
                cardStatus[card] = 1;
            } else {
                cardStatus[card] = CARD_NONE;
                done = 1;
            }
        }
        break;
    }
    return done;
}

/*
================
Card_GetEvent

The last memory card event (Card_PollEvents), which lastCardEvent keeps, for no one
================
*/
u32 Card_GetEvent( void )
{
    if ( cardEvent ) {
        lastCardEvent = cardEvent;
    }
    return cardEvent;
}

/*
================
Card_PollEvents

Polls the SwCARD events: cardEvent gets 1 (end of i/o), 4 (new card), 2 (time out) or 8
(error); returns 1 on a time out
================
*/
s32 Card_PollEvents( void )
{
    cardEvent = 0;
    if ( !cardEventsOpen ) {
        return 0;
    }
    if ( TestEvent( swCardIoe ) ) {
        Card_ClearEvents();
        cardEvent = CARDEV_IOE;
    } else if ( TestEvent( swCardNew ) ) {
        Card_ClearEvents();
        cardEvent = CARDEV_NEW;
    } else if ( TestEvent( swCardTimeout ) ) {
        Card_ClearEvents();
        cardEvent = CARDEV_TIMEOUT;
    } else if ( TestEvent( swCardError ) ) {
        Card_ClearEvents();
        cardEvent = CARDEV_ERROR;
    }
    return ( cardEvent >> 1 ) & 1;
}

/*
================
Card_WaitHwEvent

Waits for an HwCARD event: 1 end of i/o, 2 time out, 4 new card, 8 error (the sample's
_card_event_x)
================
*/
s32 Card_WaitHwEvent( void )
{
    while ( 1 ) {
        if ( TestEvent( hwCardIoe ) ) {
            return CARDEV_IOE;
        }
        if ( TestEvent( hwCardTimeout ) ) {
            return CARDEV_TIMEOUT;
        }
        if ( TestEvent( hwCardNew ) ) {
            return CARDEV_NEW;
        }
        if ( TestEvent( hwCardError ) ) {
            return CARDEV_ERROR;
        }
    }
}

/* ===== The names of a new game ===== */

/*
================
Card_CopyNames

Gives the characters and the spells their first names, for a new game
================
*/
void Card_CopyNames( void )
{
    s32 i;

    for ( i = 0; i < 4; i++ ) {
        strcpy( charNames[i], defaultCharNames[i] );
    }
    for ( i = 0; i < 64; i++ ) {
        strcpy( spellNames[i] + 1, defaultSpellNames[i] );
    }
}

/*
================
func_801B5A40

Empty, and without a caller
================
*/
void func_801B5A40( void )
{
}
