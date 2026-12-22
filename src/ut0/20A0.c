// 20A0.c -- UT0.OVR, the memory-card file layer (strings "bu%02X:*.*", "bu%02X:%s", "bad ASCII code
// 0x%x"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

/*
================
Card_OpenFileScreen

Opens the memory card events and the panels, and resets the state
================
*/
void Card_OpenFileScreen( void )
{
    Card_OpenEvents();
    D_801BE49C = 0x555;
    D_801BE4A0 = 0xAAA;
    D_801BE4AC = 0x400;
    D_801BF3E8 = D_801BF3F8 = 5;
    D_801BE498 = 0;
    D_801BE4A4 = 0;
    D_801BE4A8 = 0;
    D_801BFA02 = 0;
    D_801BFA1C = 0;
    D_801BFA1E = 0;
    D_801BF3E4 = 0;
    pulseFrame = 0;
    D_801BF3FC = 0;
    D_801BF3EC = 0;
    D_801BE4B0 = 0;
    D_801BFA16 = 0;
    D_801BE4B8 = 3;
    Menu_OpenPanel( &textBox.panel, &D_801BE388, PANELF_NO_SHADOW | PANELF_INSTANT );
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
================
*/
void Card_ResetFileCursor( void )
{
    D_801BF400 = 0;
    D_801BF3F0 = 0;
    D_801BF404 = 0;
    D_801BF3F4 = 0;
    if ( D_801BFA08[0] != CARD_READY || cardFileCounts[0] == 0 ) {
        D_801BF3F4 = 1;
    }
    Card_ShowMessage( 6, D_801BF3F0, D_801BF3F4 );
}

/*
================
Card_ShowMessage

Shows message id in the text box; message 6 gets the title of the card's file first
================
*/
void Card_ShowMessage( s16 id, s16 file, s16 card )
{
    if ( *cardMessages[id] == 1 ) {
        Snd_Play( 3 );
    }
    if ( id == 6 ) {
        memcpy( cardMessages[6] + 1, cardDirs[card][file].title, sizeof( cardDirs[0][0].title ) );
        memcpy( cardMessages[6] + 0x22, cardDirs[card][file].title2,
                sizeof( cardDirs[0][0].title2 ) );
        Menu_OpenTextBox( &textBox, cardMessages[6] + 1, NULL, textColour | 0x380 );
    } else {
        Menu_OpenTextBox( &textBox, cardMessages[id] + 1, NULL, textColour | 0x300 );
    }
}

/*
================
Card_FindFreeSlot

The first free slot of the card's D_801BF2E4, -1 when all 15 are used
================
*/
s32 Card_FindFreeSlot( s32 card )
{
    s32 i;

    for ( i = 0; i < CARD_FILES; i++ ) {
        if ( D_801BF2E4[card][i] == 0 ) {
            return i;
        }
    }
    return -1;
}

/*
================
Card_FindBlockFile

The file of the card's directory that holds block, -1 past the last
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

/*
================
Card_WatchCards

Watches both cards for a change, one step per call (D_801BFA1C, from 0x3C): the card info of
card curCard, then its event. A new card restarts the screen at it; a card that was ready
and is gone is emptied (inMenu: and the empty icon shown instead of the message)
================
*/
void Card_WatchCards( s32 inMenu )
{
    u32 ev;
    s32 i;

    switch ( D_801BFA1C ) {
    case 0x3C:
        curCard = 0;
        D_801BFA1C++;
        break;
    case 0x3D:
        while ( _card_info( curCard * 16 ) != 1 ) {
        }
        infoWaits = 0;
        D_801BFA1C++;
        break;
    case 0x3E:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_NEW ) {
                D_801BFA02 = 0;
                D_801BFA1E = 0;
                D_801BFA1C = 0;
                pulseFrame = 0;
                D_801BE4B8 = curCard + 1;
                if ( !inMenu ) {
                    D_801BF3E4 = 0;
                    D_801BF3E8 = 5;
                    D_801BF3EC = 0;
                    D_801BE4B0 = 0;
                } else {
                    // RULE-EXCEPTION: R25, no prototype in scope (966F8.h); the arguments are
                    // constants, so the bytes are the same either way
                    Gfx_StoreImage( saveBlock, 0x382, 0x108, 8, 32 );
                    Gfx_LoadImage( saveBlock, 0x182, 0x108, 8, 32 );
                    panelStyles[1].clut = getClut( 0x3D0, 0x100 );
                }
                break;
            }
            if ( ( ev & CARDEV_TIMEOUT ) && D_801BFA08[curCard] == CARD_READY ) {
                D_801BFA08[curCard] = CARD_NONE;
                cardFileCounts[curCard] = 0;
                pulseFrame = 0;
                if ( !inMenu ) {
                    for ( i = 14; i >= 0; i-- ) {
                        D_801BF2E4[curCard][i] = 0;
                    }
                    D_801BF3E8 = 5;
                    D_801BF3EC = 0;
                    D_801BE4B0 = 0;
                    erasedCount = 0;
                    Card_ShowMessage( 5, 0, 0 );
                } else {
                    D_801BFA02 = 1;
                    // RULE-EXCEPTION: R25, no prototype in scope (966F8.h); the arguments are
                    // constants, so the bytes are the same either way
                    Gfx_StoreImage( saveBlock, 0x382, 0x108, 8, 32 );
                    Gfx_LoadImage( saveBlock, 0x182, 0x108, 8, 32 );
                    panelStyles[1].clut = getClut( 0x3D0, 0x100 );
                }
            }
            D_801BFA1C++;
        } else if ( ++infoWaits >= 181 ) {
            D_801BFA1C++;
        }
        break;
    case 0x3F:
        D_801BFA1C = 0x3D;
        if ( ++curCard >= 2 ) {
            D_801BFA1C = 0;
        }
        break;
    default:
        D_801BFA1C++;
        break;
    }
}

INCLUDE_RODATA("asm/ut0/nonmatchings/20A0", D_801B0354);

INCLUDE_RODATA("asm/ut0/nonmatchings/20A0", D_801B035C);

INCLUDE_RODATA("asm/ut0/nonmatchings/20A0", D_801B0368);

/*
================
Card_FileScreenFrame

The file screen's (copy and erase) update for pad: D_801BFA02 1 is the screen (the menu
D_801BF3E8 of window D_801BF3EC, or a file list in the modes D_801BE4B0 10..13; the copies and
erasures of modes 2..5 run through Card_CopyFiles/Card_EraseFiles under D_801BFA16), 0 reads both
cards under D_801BFA1E (formats an unformatted one on request, lists the files and reads their
headers); 100.. restores the files erased when the screen is left (undelete)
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

    if ( D_801BE4B0 >= 1 && D_801BE4B0 <= 9 && D_801BFA16 < 2 ) {
        if ( ( pad & 0x20000 ) && D_801BE4B4 == 0 ) {
            D_801BE4B4++;
            Snd_Play( 0 );
        }
        if ( ( pad & 0x10000 ) && D_801BE4B4 == 1 ) {
            D_801BE4B4--;
            Snd_Play( 0 );
        }
        if ( pad & 0x300000 ) {
            D_801BE4BC = 1;
            Snd_Play( 1 );
        }
        if ( pad & 0x80000 ) {
            D_801BE4BC = 1;
            D_801BE4B4 = 1;
            Snd_Play( 2 );
        }
    }

    if ( D_801BFA02 == 1 ) {
        if ( D_801BFA16 < 2 ) {
            Card_WatchCards( 0 );
        }
        changed = 0;
        if ( pad & 0x20000 ) {
            switch ( D_801BE4B0 ) {
            case 0:
                switch ( D_801BF3EC ) {
                case 0:
                    if ( D_801BF3E8 < 5 ) {
                        D_801BF3E8++;
                        changed = 1;
                    }
                    break;
                case 1:
                case 2:
                    if ( D_801BF3E8 + 1 < cardFileCounts[D_801BF3EC - 1] ) {
                        D_801BF3E8++;
                        changed = 1;
                    }
                    break;
                }
                break;
            case 10:
            case 12:
                if ( D_801BF3F0 + 1 < cardFileCounts[D_801BF3F4] ) {
                    D_801BF3F0++;
                    changed = 1;
                }
                break;
            }
        }
        if ( pad & 0x10000 ) {
            switch ( D_801BE4B0 ) {
            case 0:
                if ( D_801BF3E8 > 0 ) {
                    D_801BF3E8--;
                    changed = 1;
                }
                break;
            case 10:
            case 12:
                if ( D_801BF3F0 > 0 ) {
                    D_801BF3F0--;
                    changed = 1;
                }
                break;
            }
        }
        if ( pad & 0x4000 ) {
            switch ( D_801BE4B0 ) {
            case 0:
                if ( D_801BF3EC > 0 ) {
                    if ( D_801BF3EC == 2
                         && ( D_801BFA08[0] != CARD_READY || cardFileCounts[0] == 0 ) ) {
                        D_801BF3EC--;
                    }
                    D_801BF3E8 = 0;
                    D_801BF3EC--;
                    changed = 1;
                }
                break;
            case 10:
            case 11:
            case 12:
            case 13:
                if ( D_801BF3F4 == 1 && D_801BFA08[0] == CARD_READY && cardFileCounts[0] != 0 ) {
                    D_801BF3F4--;
                    D_801BF3F0 = 0;
                    if ( D_801BE4B0 == 10 || D_801BE4B0 == 12 ) {
                        changed = 1;
                    }
                }
                break;
            }
        }
        if ( pad & 0x8000 ) {
            switch ( D_801BE4B0 ) {
            case 0:
                if ( D_801BF3EC < 2 ) {
                    if ( D_801BFA08[D_801BF3EC] == CARD_READY && cardFileCounts[D_801BF3EC] != 0 ) {
                        D_801BF3EC++;
                        D_801BF3E8 = 0;
                        changed = 1;
                    } else if ( D_801BF3EC == 0 && D_801BFA08[1] == CARD_READY
                                && cardFileCounts[1] != 0 ) {
                        D_801BF3EC = 2;
                        D_801BF3E8 = 0;
                        changed = 1;
                    }
                }
                break;
            case 10:
            case 11:
            case 12:
            case 13:
                if ( D_801BF3F4 == 0 && D_801BFA08[1] == CARD_READY && cardFileCounts[1] != 0 ) {
                    D_801BF3F4++;
                    D_801BF3F0 = 0;
                    if ( D_801BE4B0 == 10 || D_801BE4B0 == 12 ) {
                        changed = 1;
                    }
                }
                break;
            }
        }
        if ( changed == 1 ) {
            Snd_Play( 0 );
            if ( D_801BE4B0 == 0 ) {
                if ( D_801BF3EC == 0 ) {
                    Card_ShowMessage( D_801BF3E8, 0, 0 );
                } else {
                    Card_ShowMessage( 6, D_801BF3E8, D_801BF3EC - 1 );
                }
            } else {
                Card_ShowMessage( 6, D_801BF3F0, D_801BF3F4 );
            }
            pulseFrame = 0;
        }
        if ( pad & 0x200000 ) {
            switch ( D_801BE4B0 ) {
            case 0:
                if ( D_801BF3EC == 0 ) {
                    switch ( D_801BF3E8 ) {
                    case 0:
                    case 1:
                        D_801BE4B0 = D_801BF3E8 + 10;
                        if ( D_801BFA08[0] != CARD_READY || D_801BFA08[1] != CARD_READY ) {
                            Card_ShowMessage( 8, 0, 0 );
                            D_801BE4B0 = 0;
                        } else if ( cardFileCounts[0] == 0 && cardFileCounts[1] == 0 ) {
                            Card_ShowMessage( 9, 0, 0 );
                            D_801BE4B0 = 0;
                        } else {
                            Snd_Play( 1 );
                            Card_ResetFileCursor();
                            if ( D_801BF3E8 == 1 ) {
                                Card_ShowMessage( 15, 0, 0 );
                            }
                        }
                        break;
                    case 2:
                    case 3:
                        D_801BE4B0 = D_801BF3E8 + 10;
                        if ( D_801BFA08[0] != CARD_READY && D_801BFA08[1] != CARD_READY ) {
                            Card_ShowMessage( 12, 0, 0 );
                            D_801BE4B0 = 0;
                        } else if ( D_801BFA08[0] != CARD_READY && D_801BFA08[1] == CARD_READY
                                    && cardFileCounts[1] == 0 ) {
                            Card_ShowMessage( 13, 0, 0 );
                            D_801BE4B0 = 0;
                        } else if ( D_801BFA08[1] != CARD_READY && D_801BFA08[0] == CARD_READY
                                    && cardFileCounts[0] == 0 ) {
                            Card_ShowMessage( 13, 0, 0 );
                            D_801BE4B0 = 0;
                        } else if ( D_801BFA08[0] == CARD_READY && cardFileCounts[0] == 0
                                    && D_801BFA08[1] == CARD_READY && cardFileCounts[1] == 0 ) {
                            Card_ShowMessage( 13, 0, 0 );
                            D_801BE4B0 = 0;
                        } else {
                            Snd_Play( 1 );
                            Card_ResetFileCursor();
                            if ( D_801BF3E8 == 3 ) {
                                Card_ShowMessage( 17, 0, 0 );
                            }
                        }
                        break;
                    case 4:
                        if ( erasedCount != 0 ) {
                            Snd_Play( 1 );
                            D_801BFA02 = 0;
                            D_801BFA1E = 100;
                        } else {
                            Card_ShowMessage( 14, 0, 0 );
                            D_801BE4B0 = 0;
                        }
                        break;
                    case 5:
                        Snd_Play( 1 );
                        Menu_LeaveScreen();
                        return;
                    }
                }
                break;
            case 10:
                j = 0;
                for ( i = 0; i < cardFileCounts[( D_801BF3F4 + 1 ) & 1]; i++ ) {
                    j += cardDirs[( D_801BF3F4 + 1 ) & 1][i].blocks;
                }
                if ( j + cardDirs[D_801BF3F4][D_801BF3F0].blocks < 16 ) {
                    Snd_Play( 1 );
                    D_801BE4BC = 0;
                    D_801BE4B0 = 2;
                    D_801BE4B4 = 0;
                    D_801BFA16 = 0;
                } else {
                    Card_ShowMessage( 10, 0, 0 );
                    D_801BE4B0 = 0;
                }
                break;
            case 11:
                j = 0;
                for ( i = 0; i < cardFileCounts[( D_801BF3F4 + 1 ) & 1]; i++ ) {
                    j += cardDirs[( D_801BF3F4 + 1 ) & 1][i].blocks;
                }
                own = 0;
                for ( i = 0; i < cardFileCounts[D_801BF3F4]; i++ ) {
                    own += cardDirs[D_801BF3F4][i].blocks;
                }
                if ( j + own >= 16 ) {
                    Card_ShowMessage( 10, 0, 0 );
                    D_801BE4B0 = 0;
                } else {
                    Snd_Play( 1 );
                    D_801BE4BC = 0;
                    D_801BE4B0 = 3;
                    D_801BE4B4 = 0;
                    D_801BFA16 = 0;
                }
                break;
            case 12:
                Snd_Play( 1 );
                D_801BE4B0 = 4;
                D_801BE4BC = 0;
                D_801BE4B4 = 1;
                D_801BFA16 = 0;
                break;
            case 13:
                Snd_Play( 1 );
                D_801BE4B0 = 5;
                D_801BE4BC = 0;
                D_801BE4B4 = 1;
                D_801BFA16 = 0;
                break;
            }
        }
        if ( ( pad & 0x80000 ) && D_801BE4B0 >= 10 ) {
            Snd_Play( 2 );
            D_801BE4B0 = 0;
            Card_ShowMessage( D_801BF3E8, 0, 0 );
            pulseFrame = 0;
        }
        if ( D_801BE4B0 >= 2 && D_801BE4B0 <= 5 ) {
            switch ( D_801BFA16 ) {
            case 0:
                if ( D_801BE4BC == 1 ) {
                    D_801BFA16++;
                }
                break;
            case 1:
                D_801BFA16++;
                if ( D_801BE4B4 != 0 ) {
                    D_801BFA16 = 0x62;
                }
                break;
            case 2:
                erasedCount = 0;
                D_801BFA1C = 0;
                if ( D_801BE4B0 == 2 || D_801BE4B0 == 3 ) {
                    Card_ShowMessage( 11, 0, 0 );
                } else {
                    Card_ShowMessage( 16, 0, 0 );
                }
                if ( D_801BE4B0 == 2 || D_801BE4B0 == 4 ) {
                    D_801BFA08[3] = 1;
                    D_801BFA08[2] = D_801BF3F0;
                } else {
                    D_801BFA08[2] = 0;
                    D_801BFA08[3] = cardFileCounts[D_801BF3F4];
                }
                D_801BFA16 = 10;
                break;
            case 0x62:
                D_801BE4B0 += 8;
                D_801BFA16 = 0;
                break;
            case CARD_STEP_DONE:
                D_801BFA1C = 0;
                D_801BE4B0 = 0;
                D_801BFA16 = 0;
                Card_ShowMessage( D_801BF3E8, 0, 0 );
                break;
            default:
                if ( D_801BE4B0 == 2 || D_801BE4B0 == 3 ) {
                    Card_CopyFiles();
                } else {
                    Card_EraseFiles();
                }
                break;
            case 0x64:
                if ( D_801BE4B0 == 2 || D_801BE4B0 == 3 ) {
                    Menu_DrawText( cardTexts[16], 0x100, 500, 17, 0, textColour | 0x300 );
                } else {
                    Menu_DrawText( cardTexts[17], 0x100, 500, 15, 0, textColour | 0x300 );
                }
                D_801BFA16++;
                break;
            case 0x65:
                if ( pad & 0x200000 ) {
                    D_801BFA02 = 0;
                    D_801BFA1E = 0;
                    D_801BE4B8 = 3;
                    D_801BE4B0 = 0;
                    D_801BFA16 = 0;
                }
                break;
            }
        }
    }

    if ( D_801BFA02 == 0 ) {
        switch ( D_801BFA1E ) {
        case 0:
            erasedCount = 0;
            Card_ShowMessage( 18, 0, 0 );
            for ( i = 0; i < 2; i++ ) {
                for ( j = 0; j < CARD_FILES; j++ ) {
                    D_801BF2E4[i][j] = 0;
                }
                cardFileCounts[i] = 0;
                cardFilesFound[i] = 0;
            }
            if ( D_801BE4B8 & 1 ) {
                D_801BFA08[0] = 0;
            }
            if ( D_801BE4B8 & 2 ) {
                D_801BFA08[1] = 0;
            }
            D_801BFA08[2] = 0;
            D_801BFA08[3] = 0;
            curCard = 0;
            D_801BFA1C = 0;
            D_801BFA1E++;
            break;
        case 1:
            if ( D_801BE4B8 & ( curCard + 1 ) ) {
                if ( Card_CheckCard( curCard ) == 1 ) {
                    D_801BFA1E = 3;
                    D_801BE4B8 -= curCard + 1;
                }
            } else {
                D_801BFA1E = 3;
            }
            break;
        case 3:
            if ( D_801BFA08[curCard] == CARD_UNFORMATTED ) {
                D_801BE4B0 = 1;
                D_801BE4B4 = 1;
                D_801BE4BC = 0;
                D_801BFA16 = 0;
                scriptBlock.vars[0].n = curCard + 1;
                D_801BFA1E++;
                Card_ShowMessage( 19, 0, 0 );
            } else {
                D_801BFA1E = 9;
            }
            break;
        case 4:
            if ( D_801BE4BC == 1 ) {
                D_801BE4B0 = 0;
                D_801BFA1E++;
                if ( D_801BE4B4 != 0 ) {
                    D_801BFA1E = 9;
                    D_801BFA08[curCard] = CARD_NONE;
                    Card_ShowMessage( 18, 0, 0 );
                }
            }
            break;
        case 5:
            while ( _card_info( curCard * 16 ) != 1 ) {
            }
            D_801BFA1E++;
            break;
        case 6:
            ev = Card_GetEvent();
            if ( ev ) {
                if ( ev & CARDEV_IOE ) {
                    D_801BE4B4 = 0;
                    D_801BFA1E++;
                    scriptBlock.vars[0].n = curCard + 1;
                    Card_ShowMessage( 7, 0, 0 );
                } else {
                    D_801BFA1E = 9;
                }
            }
            break;
        case 7:
            if ( ++D_801BE4B4 >= 25 ) {
                D_801BFA1E++;
                D_801BE4B8 += curCard + 1;
                D_801BFA08[curCard] = 0;
            }
            break;
        case 8:
            sprintf( cardPath, D_801B0354, CARD_PORT( curCard ) );
            format( cardPath );
            Card_ShowMessage( 18, 0, 0 );
            D_801BFA1E++;
            break;
        case 9:
            D_801BFA1E = 1;
            if ( ++curCard >= 2 ) {
                if ( D_801BE4B8 != 0 ) {
                    D_801BFA1E = 1;
                } else {
                    D_801BFA1E = 10;
                }
                curCard = 0;
            }
            break;
        case 10:
            D_801BF3AC = 0;
            D_801BFA1E++;
            if ( D_801BFA08[curCard] != CARD_READY ) {
                D_801BFA1E = 12;
            }
            break;
        case 11:
            sprintf( cardPath, tmpFileName, CARD_PORT( curCard ) );
            erase( cardPath );
            sprintf( cardPath, D_801B035C, CARD_PORT( curCard ) );
            if ( firstfile( cardPath, &cardDirEntry ) != NULL ) {
                cardDirs[curCard][0].blocks = cardDirEntry.size / CARD_BLOCK_SIZE;
                strcpy( cardDirs[curCard][0].name, cardDirEntry.name );
                D_801BF3AC++;
                while ( nextfile( &cardDirEntry ) != NULL ) {
                    cardDirs[curCard][D_801BF3AC].blocks = cardDirEntry.size / CARD_BLOCK_SIZE;
                    strcpy( cardDirs[curCard][D_801BF3AC].name, cardDirEntry.name );
                    D_801BF3AC++;
                }
            }
            D_801BFA1E++;
            break;
        case 12:
            D_801BFA1E = 10;
            cardFilesFound[curCard] = D_801BF3AC;
            if ( ++curCard >= 2 ) {
                D_801BFA1E = 14;
            }
            break;
        case 14:
            D_801BF3AC = 0;
            D_801BFA1E++;
            break;
        case 15:
            if ( D_801BF3AC >= cardFilesFound[0] ) {
                D_801BFA08[2] = -1;
            }
            D_801BFA1E++;
            break;
        case 16:
            if ( D_801BF3AC >= cardFilesFound[1] ) {
                D_801BFA08[3] = -1;
            }
            D_801BFA1E++;
            break;
        case 17:
            if ( D_801BFA08[2] == -1 && D_801BFA08[3] == -1 ) {
                D_801BFA1E = CARD_STEP_DONE;
            } else {
                curCard = 0;
                D_801BFA1E++;
            }
            break;
        case 18:
            if ( D_801BFA08[2 + curCard] == -1 ) {
                D_801BFA1E = 31;
            } else {
                D_801BFA1E++;
            }
            break;
        case 19:
            sprintf( savePath, D_801B0368, CARD_PORT( curCard ),
                     cardDirs[curCard][D_801BF3AC].name );
            cardFd = open( savePath, O_RDONLY | O_NOWAIT );
            if ( cardFd != -1 ) {
                eraseTries = 0;
                D_801BFA1E++;
            } else {
                D_801BFA1E = 31;
            }
            break;
        case 20:
            lseek( cardFd, 0, SEEK_SET );
            while ( read( cardFd, &saveHeader, sizeof( saveHeader ) ) != 0 ) {
            }
            D_801BFA1E++;
            break;
        case 21:
            ev = Card_GetEvent();
            if ( ev ) {
                if ( ev & CARDEV_IOE ) {
                    Card_TextToSjis( cardDirs[curCard][D_801BF3AC].title, saveHeader.title );
                    cardDirs[curCard][D_801BF3AC].iconFrames = saveHeader.type & 0xF;
                    Gfx_LoadImage( saveHeader.icon, D_801BF3AC * 4 + 0x180,
                                   curCard * 0x30 + 0x100, 4, 0x30 );
                    Gfx_LoadImage( saveHeader.clut, curCard * 16 + 0x180,
                                   D_801BF3AC + 0x1F0, 16, 1 );
                    D_801BFA1E = 30;
                    cardDirs[curCard][D_801BF3AC].slot = D_801BF3AC;
                    D_801BF2E4[curCard][D_801BF3AC] = 1;
                } else if ( ( ev & CARDEV_ERROR ) && ++eraseTries < 30 ) {
                    D_801BFA1E = 20;
                } else {
                    close( cardFd );
                    D_801BFA02 = 0;
                    D_801BFA1E = 0;
                    D_801BE4B8 = 3;
                }
            }
            break;
        case 30:
            close( cardFd );
            D_801BFA1E++;
            break;
        case 31:
            D_801BFA1E = 18;
            if ( ++curCard >= 2 ) {
                D_801BF3AC++;
                D_801BFA1E = 15;
                if ( D_801BFA08[2] != -1 ) {
                    cardFileCounts[0]++;
                }
                if ( D_801BFA08[3] != -1 ) {
                    cardFileCounts[1]++;
                }
            }
            break;
        case CARD_STEP_DONE:
            D_801BFA02 = 1;
            Card_ShowMessage( 5, 0, 0 );
            break;
        case 100:
            D_801BF3AC = 0;
            D_801BFA00 = 0;
            D_801BFA1E++;
            break;
        case 101:
            sprintf( savePath, D_801B0368, CARD_PORT( erasedCard ), erasedNames[D_801BF3AC] );
            eraseTries = 0;
            D_801BFA1E++;
            break;
        case 102:
            result = undelete( savePath );
            eraseTries++;
            if ( result == 1 ) {
                D_801BFA1E++;
            } else if ( ++eraseTries >= 31 ) {
                D_801BFA00 = 1;
                D_801BFA1E++;
            }
            break;
        case 103:
            D_801BFA1E = 101;
            if ( ++D_801BF3AC >= erasedCount ) {
                if ( D_801BFA00 == 1 ) {
                    D_801BFA1E = 110;
                } else {
                    D_801BFA1E = 0;
                    D_801BF3E4 = 0;
                    D_801BFA1C = 0;
                    D_801BE4B0 = 0;
                    D_801BFA16 = 0;
                    D_801BF3E8 = 5;
                    D_801BE4B8 = erasedCard + 1;
                }
            }
            break;
        case 110:
            Menu_DrawText( cardTexts[19], 0x100, 500, 12, 0, textColour | 0x300 );
            D_801BFA1E++;
            break;
        case 111:
            if ( pad & 0x200000 ) {
                D_801BE4B8 = 3;
                D_801BFA1E = 0;
                D_801BF3E4 = 0;
                D_801BFA1C = 0;
                D_801BE4B0 = 0;
                D_801BFA16 = 0;
                D_801BF3E8 = 5;
            }
            break;
        }
    }
}

/*
================
Card_CopyFiles

Copies the D_801BFA08[3] files after D_801BFA08[2] of card D_801BF3F4 to the other card, one step
per call (D_801BFA16, from 10): per file, unless the other card has it already, create the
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

    switch ( D_801BFA16 ) {
    case 10:
        Card_ClearEvents();
        copyBuf = workBuffer;
        D_801BF3AC = D_801BFA08[2];
        D_801BFA16++;
        break;
    case 11:
        sprintf( cardPath, tmpFileName, ( ( D_801BF3F4 + 1 ) & 1 ) * 16 );
        sprintf( copyPath, D_801B0368, ( ( D_801BF3F4 + 1 ) & 1 ) * 16,
                 cardDirs[D_801BF3F4][D_801BF3AC].name );
        if ( firstfile( copyPath, &cardDirEntry ) == NULL ) {
            copyFd = open( cardPath,
                               ( cardDirs[D_801BF3F4][D_801BF3AC].blocks << 16 ) | O_CREAT );
            if ( copyFd != -1 ) {
                close( copyFd );
                D_801BFA16++;
            } else {
                D_801BFA16 = CARD_STEP_ERROR;
            }
        } else {
            D_801BFA16 = 27;
        }
        break;
    case 12:
        sprintf( savePath, D_801B0368, CARD_PORT( D_801BF3F4 ),
                 cardDirs[D_801BF3F4][D_801BF3AC].name );
        cardFd = open( savePath, O_RDONLY | O_NOWAIT );
        if ( cardFd != -1 ) {
            D_801BFA16++;
        } else {
            D_801BFA16 = 26;
        }
        break;
    case 13:
        copyFd = open( cardPath, O_WRONLY | O_NOWAIT );
        if ( copyFd != -1 ) {
            copyOffset = 0;
            eraseTries = 0;
            D_801BFA16++;
        } else {
            D_801BFA16 = 26;
        }
        break;
    case 14:
        lseek( cardFd, copyOffset, SEEK_SET );
        while ( read( cardFd, copyBuf, 0x1000 ) != 0 ) {
        }
        D_801BFA16++;
        break;
    case 15:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                eraseTries = 0;
                D_801BFA16++;
            } else if ( ( ev & CARDEV_ERROR ) && ++eraseTries < 30 ) {
                D_801BFA16 = 14;
            } else {
                close( cardFd );
                close( copyFd );
                D_801BFA16 = CARD_STEP_ERROR;
            }
        }
        break;
    case 16:
        lseek( copyFd, copyOffset, SEEK_SET );
        while ( write( copyFd, copyBuf, 0x1000 ) != 0 ) {
        }
        D_801BFA16++;
        break;
    case 17:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                D_801BFA16++;
                copyOffset += 0x1000;
            } else if ( ( ev & CARDEV_ERROR ) && ++eraseTries < 30 ) {
                D_801BFA16 = 16;
            } else {
                close( cardFd );
                close( copyFd );
                D_801BFA16 = CARD_STEP_ERROR;
            }
        }
        break;
    case 18:
        D_801BFA16 = 14;
        if ( copyOffset >= cardDirs[D_801BF3F4][D_801BF3AC].blocks * 0x2000 ) {
            D_801BFA16 = 19;
        }
        break;
    case 19:
        close( cardFd );
        close( copyFd );
        eraseTries = 0;
        D_801BFA16++;
        break;
    case 20:
        i = rename( cardPath, copyPath );
        if ( i == 1 ) {
            D_801BFA16++;
        } else if ( ++eraseTries > 30 ) {
            D_801BFA16 = CARD_STEP_ERROR;
        }
        break;
    case 21:
        cardDirs[( D_801BF3F4 + 1 ) & 1][cardFileCounts[( D_801BF3F4 + 1 ) & 1]]
            = cardDirs[D_801BF3F4][D_801BF3AC];
        i = Card_FindFreeSlot( ( D_801BF3F4 + 1 ) & 1 );
        erasedCard = i;
        D_801BFA16++;
        cardDirs[( D_801BF3F4 + 1 ) & 1][cardFileCounts[( D_801BF3F4 + 1 ) & 1]].slot = i;
        D_801BF2E4[( D_801BF3F4 + 1 ) & 1][i] = 1;
        break;
    case 22:
        Gfx_StoreImage( saveHeader.clut, D_801BF3F4 * 16 + 0x180,
                       cardDirs[D_801BF3F4][D_801BF3AC].slot + 0x1F0, 16, 1 );
        D_801BFA16++;
        break;
    case 23:
        Gfx_StoreImage( saveHeader.icon, cardDirs[D_801BF3F4][D_801BF3AC].slot * 4 + 0x180,
                       D_801BF3F4 * 0x30 + 0x100, 4, 0x30 );
        D_801BFA16++;
        break;
    case 24:
        Gfx_LoadImage( saveHeader.clut, ( ( D_801BF3F4 + 1 ) & 1 ) * 16 + 0x180,
                       erasedCard + 0x1F0, 16, 1 );
        D_801BFA16++;
        break;
    case 25:
        Gfx_LoadImage( saveHeader.icon, erasedCard * 4 + 0x180,
                       ( ( D_801BF3F4 + 1 ) & 1 ) * 0x30 + 0x100, 4, 0x30 );
        D_801BFA16++;
        break;
    case 26:
        cardFileCounts[( D_801BF3F4 + 1 ) & 1]++;
        D_801BFA16++;
        break;
    case 27:
        D_801BFA16 = 11;
        if ( ++D_801BF3AC >= D_801BFA08[2] + D_801BFA08[3] ) {
            D_801BFA16 = CARD_STEP_DONE;
        }
        break;
    }
}

/*
================
Card_EraseFiles

Erases the D_801BFA08[3] files after D_801BFA08[2] of card D_801BF3F4, last first, one step per call
(D_801BFA16, from 10): a wait of 20 frames, then per file erase it (Card_Erase), note its name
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

    switch ( D_801BFA16 ) {
    case 10:
        D_801BF3AC = 20;
        D_801BFA16++;
        break;
    case 11:
        if ( --D_801BF3AC <= 0 ) {
            D_801BFA16++;
        }
        break;
    case 12:
        erasedCount = 0;
        erasedCard = D_801BF3F4;
        D_801BF3AC = D_801BFA08[2] + D_801BFA08[3];
        D_801BFA16++;
        break;
    case 13:
        sprintf( savePath, D_801B0368, CARD_PORT( D_801BF3F4 ),
                 cardDirs[D_801BF3F4][--D_801BF3AC].name );
        Card_Erase( savePath, 0 );
        D_801BFA16++;
        break;
    case 14:
        i = Card_Erase( savePath, 1 );
        if ( i == 1 ) {
            D_801BFA16++;
        } else if ( i == 2 ) {
            D_801BFA16 = CARD_STEP_ERROR;
        }
        break;
    case 15:
        strcpy( erasedNames[erasedCount], cardDirs[D_801BF3F4][D_801BF3AC].name );
        i = cardDirs[D_801BF3F4][D_801BF3AC].slot;
        erasedCount++;
        D_801BF2E4[D_801BF3F4][i] = 0;
        for ( i = D_801BF3AC; i < cardFileCounts[D_801BF3F4] - 1; i++ ) {
            cardDirs[D_801BF3F4][i] = cardDirs[D_801BF3F4][i + 1];
        }
        cardFileCounts[D_801BF3F4]--;
        D_801BFA16++;
        break;
    case 16:
        D_801BFA16 = 13;
        if ( D_801BF3AC <= D_801BFA08[2] ) {
            D_801BFA16 = CARD_STEP_DONE;
        }
        break;
    }
}

/*
================
Card_CheckCard

Checks the card in port card, one step per call (D_801BFA08[card]): its info (a new card is
cleared), then its file system. Returns 1 once the state is final: 100 ready, 50 unformatted,
-1 no card or too many errors (30)
================
*/
s32 Card_CheckCard( s32 card )
{
    s32 done;
    u32 ev;

    done = 0;
    switch ( D_801BFA08[card] ) {
    case 0:
        eraseTries = 0;
        D_801BFA08[card]++;
        break;
    case 1:
        while ( _card_info( card * 16 ) != 1 ) {
        }
        D_801BFA08[card]++;
        break;
    case 2:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                D_801BFA08[card] = 10;
            } else if ( ev & CARDEV_NEW ) {
                D_801BFA08[card]++;
            } else if ( ev & CARDEV_TIMEOUT ) {
                D_801BFA08[card] = CARD_NONE;
                done = 1;
            } else if ( ++eraseTries < 30 ) {
                D_801BFA08[card] = 1;
            } else {
                D_801BFA08[card] = CARD_NONE;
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
                D_801BFA08[card] = 10;
            } else if ( ++eraseTries < 30 ) {
                D_801BFA08[card] = 1;
            } else {
                D_801BFA08[card] = CARD_NONE;
                done = 1;
            }
        }
        break;
    case 10:
        while ( _card_load( card * 16 ) != 1 ) {
        }
        D_801BFA08[card]++;
        break;
    case 11:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                D_801BFA08[card] = CARD_READY;
                done = 1;
            } else if ( ev & CARDEV_NEW ) {
                D_801BFA08[card] = CARD_UNFORMATTED;
                done = 1;
            } else if ( ++eraseTries < 30 ) {
                D_801BFA08[card] = 1;
            } else {
                D_801BFA08[card] = CARD_NONE;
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

The last memory card event (Card_PollEvents), kept in D_801BFA18 when there is one
================
*/
u32 Card_GetEvent( void )
{
    if ( cardEvent ) {
        D_801BFA18 = cardEvent;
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

/*
================
Card_CopyNames

Copies the overlay's character and item names over the game's
================
*/
void Card_CopyNames( void )
{
    s32 i;

    for ( i = 0; i < 4; i++ ) {
        strcpy( charNames[i], D_801BE33C[i] );
    }
    for ( i = 0; i < 64; i++ ) {
        strcpy( spellNames[i] + 1, D_801BE23C[i] );
    }
}

void func_801B5A40(void) {
}
