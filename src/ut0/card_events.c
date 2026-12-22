// card_events.c -- UT0.OVR: the memory card's events and the drawing of the file screen. Its
// strings are the first names of the spells and the characters and the save files' names
// ("bu%02X:BASCUS-94608WILDARM%X").
// Unit boundaries and evidence: reports/overlays.md.
// Starts at file offset 0x9AC of UT0.OVR, formerly 9AC.c; the file name is invented (R7).

#include "common.h"
#include "ut0/ut0.h"

/* ===== Erasing, and the events pending ===== */

/*
================
Card_Erase

Erases the file at path, up to 31 tries: 1 once it is erased, 2 when the tries are used up, 0
while it should be tried again; retry 0 only resets the count
================
*/
s32 Card_Erase( char *path, s32 retry )
{
    if ( !retry ) {
        eraseTries = 0;
    } else {
        if ( erase( path ) == 1 ) {
            return 1;
        }
        if ( ++eraseTries >= 31 ) {
            return 2;
        }
    }
    return 0;
}

/*
================
Card_ClearEvents

Takes back the memory card events still pending (the sample's _clear_event, with
UnDeliverEvent)
================
*/
void Card_ClearEvents( void )
{
    UnDeliverEvent( SwCARD, EvSpIOE );
    UnDeliverEvent( SwCARD, EvSpERROR );
    UnDeliverEvent( SwCARD, EvSpTIMOUT );
    UnDeliverEvent( SwCARD, EvSpNEW );
    cardEvent = 0;
}

/*
================
Card_PulseBright

The cursor's brightness, 0x70 +- 0x30, pulsing with the frame counter
================
*/
s32 Card_PulseBright( void )
{
    return rcos( ( pulseFrame & 0x1F ) << 7 ) * 0x30 / ONE + 0x70;
}

/*
================
Card_ForgetEvents

Marks the events as closed, without closing them. No caller
================
*/
void Card_ForgetEvents( void )
{
    cardEventsOpen = 0;
}

/* ===== Drawing the file screen ===== */

INCLUDE_RODATA("asm/ut0/nonmatchings/card_events", D_801B0000);

INCLUDE_ASM("asm/ut0/nonmatchings/card_events", Card_DrawFileScreen);
// NON_MATCHING: 3 words off, the outline width ( blocks - 1 ) * 2 + blocks * 16: retail has
// (blocks - 1) * 2 in $v1 and blocks * 16 in $v0 (the sum in $v0); every spelling tried swaps them
// (also 2 * ( .. ) + 16 * blocks, << for either term, 16U: 3 off; blocks * 16 first: 16 off)
// Lane 42: no saved register: local-alloc ties the sum to its first operand; retail ties it to
// blocks * 16 but computes it second. Also tried 2 * ( blocks - 1 ) last, - 2 + blocks * 2: 16 off
// Lane 45: blocks * 18 - 2, ( blocks * 9 - 1 ) * 2, a gap local before the rsin calls or in a comma:
// worse; permuter temps + control (27 min): nothing. A (s16) on blocks * 16 gives retail's
// registers for the operands, but the sum then follows the other one
// Lane 93: EU under cdk computes it exactly as US (v1 = (b-1)*2, v0 = b*16, addu v0,v0,v1) and
// ours@cdk swaps them too, so it is source. Our RTL is (plus (b-1)*2 b*16), tied to its first
// operand; retail needs b*16 as the first operand yet computed second (expand_binop only swaps when
// the first is not a REG). Also tried: b*16 first in any spelling (+ << 0x10 2*): 16 off (the tie is
// right, b*16 is born first and loses $v0); blocks * 2 - 2 (fold moves the -2), + 0, ( blocks - 0 )
#ifdef NON_MATCHING
/*
================
Card_DrawFileScreen

Draws the file screen: the question of cardMode with its two answers, or the text of a failure;
the frame around the picked file, or around all of the card's (its colour pulsing); each card's
file icons, one per block; the menu, the card labels and the colour square behind
================
*/
void Card_DrawFileScreen( u_long *ot, s32 buf )
{
    // RULE-EXCEPTION: R30, i is the index of the block counts, the card and the buttons' index:
    // retail keeps all of them in $s3; with a card of its own the icon loops' registers move
    s32 i;
    // RULE-EXCEPTION: R30, j is the panel buttons' index, the blocks before the file and the file:
    // retail keeps all three in $s5 (the same test as i)
    s32 j;
    s32 n;          // icons drawn on the card
    s32 blocks;     // the file's blocks (or the card's), then the block being drawn
    s32 u;
    s32 v;
    s32 r;
    s32 g;
    s32 b;
    s16 red;        // the colour square's red, on one diagonal
    s16 red2;       // and on the other
    s16 blue;
    POLY_G4 *poly;

    Menu_SetDrawTarget( ot, &cardAskPanel );
    if ( cardMode >= CARDMODE_FORMAT && cardMode <= 9 && fileOpStep < 10 ) {
        for ( j = 0; j < 2; j++ ) {
            if ( cardPick == j ) {
                cardAskPanel.bright = 0x80;
            } else {
                cardAskPanel.bright = 0x40;
            }
            Menu_DrawSprt( j * 0x40 + 0x38, 0x34, 0x20, 0xC, 0, j * 12 + 0xD0, 0x1A0, 0x1E6 );
        }
        cardAskPanel.bright = 0x80;
        switch ( cardMode ) {
        case CARDMODE_FORMAT:
            Menu_DrawSprt( 0x88, 0x10, 8, 0x10, curCard * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x38, 0x10, cardAskTitles[5].w, cardAskTitles[5].h, 0x30, 0xB0, 0x1A0,
                           0x1E6 );
            break;
        case CARDMODE_COPY:
            Menu_DrawSprt( 0x28, 0x10, 0x10, 0x10,
                           cardDirs[chosenCard][chosenFile].slot * 16,
                           ( chosenCard * 3
                             + cardCounter / 12
                               % cardDirs[chosenCard][chosenFile].iconFrames ) * 16,
                           chosenCard * 16 + 0x180,
                           cardDirs[chosenCard][chosenFile].slot + 0x1F0 );
            Menu_DrawSprt( 0x90, 0x10, 8, 0x10, ( ( chosenCard + 1 ) & 1 ) * 8 + 0x40, 0xC0, 0x1A0,
                           0x1E6 );
            Menu_DrawSprt( 0x38, 0x10, cardAskTitles[cardMode / 2 - 1].w,
                           cardAskTitles[cardMode / 2 - 1].h, 0x30,
                           ( cardMode / 2 - 1 ) * 16 + 0x60, 0x1A0, 0x1E6 );
            break;
        case CARDMODE_DELETE:
            Menu_DrawSprt( 0x20, 0x10, 0x10, 0x10,
                           cardDirs[chosenCard][chosenFile].slot * 16,
                           ( chosenCard * 3
                             + cardCounter / 12
                               % cardDirs[chosenCard][chosenFile].iconFrames ) * 16,
                           chosenCard * 16 + 0x180,
                           cardDirs[chosenCard][chosenFile].slot + 0x1F0 );
            Menu_DrawSprt( 0xA0, 0x10, 8, 0x10, chosenCard * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x30, 0x10, cardAskTitles[cardMode / 2 - 1].w,
                           cardAskTitles[cardMode / 2 - 1].h, 0x30,
                           ( cardMode / 2 - 1 ) * 16 + 0x60, 0x1A0, 0x1E6 );
            break;
        case CARDMODE_COPY_ALL:
            Menu_DrawSprt( 0x80, 8, 8, 0x10, chosenCard * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x10, 8, cardAskTitles[2].w, cardAskTitles[2].h, 0x30, 0x80, 0x1A0,
                           0x1E6 );
            Menu_DrawSprt( 0xB0, 0x18, 8, 0x10, ( ( chosenCard + 1 ) & 1 ) * 8 + 0x40, 0xC0, 0x1A0,
                           0x1E6 );
            Menu_DrawSprt( 0x10, 0x18, cardAskTitles[3].w, cardAskTitles[3].h, 0x30, 0x90, 0x1A0,
                           0x1E6 );
            break;
        case CARDMODE_DELETE_ALL:
            Menu_DrawSprt( 0xAC, 0x10, 8, 0x10, chosenCard * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x14, 0x10, cardAskTitles[4].w, cardAskTitles[4].h, 0x30, 0xA0, 0x1A0,
                           0x1E6 );
            break;
        }
        Menu_SetTPage( 0x180, 0x100 );
        Menu_DrawPanel( &cardAskPanel, ot, buf, 0 );
    }

    if ( cardMode >= CARDMODE_COPY && cardMode <= CARDMODE_DELETE_ALL && fileOpStep == 101 ) {
        if ( cardMode == CARDMODE_COPY || cardMode == CARDMODE_COPY_ALL ) {
            Menu_DrawSprt( ( cardAskRect.w - 0x60 ) / 2, 0x10, 0x60, 0xC, 0, 0xF4, 0x3C0, 0x10F );
        } else {
            Menu_DrawSprt( ( cardAskRect.w - 0x70 ) / 2, 0x10, 0x70, 0xC, 0, 0xF4, 0x3C0, 0x10F );
        }
        Menu_SetTPage( 0x100, 0x1F4 );
        cardAskPanel.bright = 0x80;
        Menu_DrawSprt( 0x58, 0x34, 0x20, 0xC, 0, 0xD0, 0x1A0, 0x1E6 );
        Menu_SetTPage( 0x180, 0x100 );
        Menu_DrawPanel( &cardAskPanel, ot, buf, 0 );
    }

    if ( cardScreenState == CARDSTATE_READ && cardStep == 111 ) {
        textSpacing.advance = -7;
        Menu_Printf( 8, 0x10, textColour, 0, cardTexts[CARDTEXT_UNDELETE] );
        Menu_SetTPage( 0x3C0, 0x100 );
        Menu_DrawSprt( 0x43, 0x10, 0x54, 0xC, 0xC, 0xF4, 0x3C0, 0x10F );
        Menu_SetTPage( 0x100, 0x1F4 );
        cardAskPanel.bright = 0x80;
        Menu_DrawSprt( 0x58, 0x34, 0x20, 0xC, 0, 0xD0, 0x1A0, 0x1E6 );
        Menu_SetTPage( 0x180, 0x100 );
        Menu_DrawPanel( &cardAskPanel, ot, buf, 0 );
    }

    if ( cardMode >= CARDMODE_COPY ) {
        j = 0;
        switch ( cardMode ) {
        case CARDMODE_COPY:
        case CARDMODE_DELETE:
        case CARDMODE_PICK_COPY:
        case CARDMODE_PICK_DELETE:
            for ( i = 0; i < chosenFile; i++ ) {
                j += cardDirs[chosenCard][i].blocks;
            }
            blocks = cardDirs[chosenCard][chosenFile].blocks;
            break;
        case CARDMODE_COPY_ALL:
        case CARDMODE_DELETE_ALL:
        case CARDMODE_PICK_COPY_ALL:
        case CARDMODE_PICK_DELETE_ALL:
            blocks = 0;
            for ( i = 0; i < cardFileCounts[chosenCard]; i++ ) {
                blocks += cardDirs[chosenCard][i].blocks;
            }
            break;
        }
        r = rsin( framePulseR ) * 79 / ONE + 0xB0;
        g = rsin( framePulseG ) * 79 / ONE + 0xB0;
        b = rsin( framePulseB ) * 79 / ONE + 0xB0;
        Card_DrawFrame( cardFrames[buf], ot, &cardOnePanel, j * 18 + 0x12, chosenCard * 0x38 + 0x10,
                       ( blocks - 1 ) * 2 + blocks * 16, 0x10, r, g, b );
        framePulseR = ( framePulseR + 0x30 ) & 0xFFF;
        framePulseG = ( framePulseG + 0x30 ) & 0xFFF;
        framePulseB = ( framePulseB + 0x30 ) & 0xFFF;
    }

    Menu_SetDrawTarget( ot, &cardIconsPanel );
    for ( i = 0; i < 2; i++ ) {
        n = 0;
        if ( cardStatus[i] == CARD_READY ) {
            if ( cardFileCounts[i] != 0 ) {
                for ( j = 0; j < CARD_FILES; j++ ) {
                    if ( j >= cardFileCounts[i] ) {
                        break;
                    }
                    for ( blocks = 0; blocks < cardDirs[i][j].blocks; blocks++, n++ ) {
                        u = cardDirs[i][j].slot * 16;
                        if ( cardScreenState == CARDSTATE_READ ) {
                            v = i * 3 * 16;
                        } else {
                            v = cardCounter / 12 % cardDirs[i][j].iconFrames * 16 + i * 48;
                        }
                        cardIconsPanel.bright = 0x40;
                        if ( cardMode == CARDMODE_MENU ) {
                            if ( cardCursorRow == i + 1 && cardCursor == j ) {
                                cardIconsPanel.bright = Card_PulseBright();
                            }
                        } else if ( chosenCard == i ) {
                            cardIconsPanel.bright = 0x80;
                        }
                        Menu_DrawSprt( n * 18 + 0x1A, i * 0x38 + 0x50, 0x10, 0x10, u, v,
                                       i * 16 + 0x180, cardDirs[i][j].slot + 0x1F0 );
                    }
                }
            }
            cardIconsPanel.bright = 0x80;
            for ( ; n < CARD_FILES; n++ ) {
                Menu_DrawSprt( n * 18 + 0x1A, i * 0x38 + 0x50, 0x10, 0x10, 0xF0, 0, 0x1A0, 0x1E6 );
            }
        }
    }
    cardCounter++;

    for ( i = 0; i < 6; i++ ) {
        if ( cardCursorRow == 0 && cardCursor == i ) {
            if ( cardMode == CARDMODE_MENU && cardScreenState != CARDSTATE_READ ) {
                cardIconsPanel.bright = Card_PulseBright();
            } else {
                cardIconsPanel.bright = 0x80;
            }
        } else {
            cardIconsPanel.bright = 0x40;
        }
        Menu_DrawSprt( i * 0x30 + 0x10, 0x28, 0x30, 0x10, 0, i * 16 + 0x60, 0x1A0, 0x1E6 );
    }
    for ( i = 0; i < 2; i++ ) {
        cardIconsPanel.bright = ( cardStatus[i] == CARD_NONE ) ? 0x20 : 0x80;
        Menu_DrawSprt( 0x10, i * 0x38 + 0x3F, 0x20, 0xC, i * 32, 0xC0, 0x1A0, 0x1E6 );
    }
    cardIconsPanel.bright = 0x80;
    Menu_DrawSprt( 0x70, 0x14, 0x60, 0xC, 0x20, 0xD0, 0x1A0, 0x1E6 );
    Menu_SetTPage( 0x180, 0x100 );

    if ( cardMode >= CARDMODE_COPY && chosenCard == 0 ) {
        cardOnePanel.bright = 0x80;
    } else {
        cardOnePanel.bright = 0x40;
    }
    if ( cardMode >= CARDMODE_COPY && chosenCard == 1 ) {
        cardTwoPanel.bright = 0x80;
    } else {
        cardTwoPanel.bright = 0x40;
    }
    Menu_DrawPanel( &cardOnePanel, ot, buf, 0 );
    Menu_DrawPanel( &cardTwoPanel, ot, buf, 0 );

    blue = rcos( backdropPulseB ) * 100 / ONE;
    red = rcos( backdropPulseR ) * 45 / ONE;
    red2 = rcos( backdropPulseR2 ) * 45 / ONE;
    poly = &cardBackdrops[buf];
    setRGB0( poly, red + 45, 0, blue + 100 );
    setRGB1( poly, 45 - red2, 0, 100 - blue );
    setRGB2( poly, red2 + 45, 0, 100 - blue );
    setRGB3( poly, 45 - red, 0, blue + 100 );
    backdropPulseB = ( backdropPulseB + 0x10 ) & 0xFFF;
    backdropPulseR = ( backdropPulseR + 0x18 ) & 0xFFF;
    backdropPulseR2 = ( backdropPulseR2 + 0x18 ) & 0xFFF;
    setXY4( poly, gameSettings.screenX, gameSettings.screenY,
            gameSettings.screenX + 320, gameSettings.screenY,
            gameSettings.screenX, gameSettings.screenY + 240,
            gameSettings.screenX + 320, gameSettings.screenY + 240 );
    AddPrim( ot + 1, poly );
    SetDrawMode( &cardBackdropModes[buf], 1, 1, GetTPage( 0, 1, 0x180, 0x100 ), &noTexWindow );
    AddPrim( ot + 1, &cardBackdropModes[buf] );
    pulseFrame++;
}
#endif

/* ===== Opening the events ===== */

/*
================
Card_OpenEvents

Opens and enables the memory card events, SwCARD and HwCARD (as the sample's main does)
================
*/
void Card_OpenEvents( void )
{
    EnterCriticalSection();
    swCardIoe = OpenEvent( SwCARD, EvSpIOE, EvMdNOINTR, NULL );
    swCardTimeout = OpenEvent( SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL );
    swCardNew = OpenEvent( SwCARD, EvSpNEW, EvMdNOINTR, NULL );
    swCardError = OpenEvent( SwCARD, EvSpERROR, EvMdNOINTR, NULL );
    hwCardIoe = OpenEvent( HwCARD, EvSpIOE, EvMdNOINTR, NULL );
    hwCardTimeout = OpenEvent( HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL );
    hwCardNew = OpenEvent( HwCARD, EvSpNEW, EvMdNOINTR, NULL );
    hwCardError = OpenEvent( HwCARD, EvSpERROR, EvMdNOINTR, NULL );
    EnableEvent( swCardIoe );
    EnableEvent( swCardTimeout );
    EnableEvent( swCardNew );
    EnableEvent( swCardError );
    EnableEvent( hwCardIoe );
    EnableEvent( hwCardTimeout );
    EnableEvent( hwCardNew );
    EnableEvent( hwCardError );
    ExitCriticalSection();
    cardEventsOpen = 1;
}

/*
================
Card_CloseEvents

Disables and closes the memory card events
================
*/
void Card_CloseEvents( void )
{
    Card_ClearEvents();
    EnterCriticalSection();
    DisableEvent( swCardIoe );
    DisableEvent( swCardTimeout );
    DisableEvent( swCardNew );
    DisableEvent( swCardError );
    DisableEvent( hwCardIoe );
    DisableEvent( hwCardTimeout );
    DisableEvent( hwCardNew );
    DisableEvent( hwCardError );
    CloseEvent( swCardIoe );
    CloseEvent( swCardTimeout );
    CloseEvent( swCardNew );
    CloseEvent( swCardError );
    CloseEvent( hwCardIoe );
    CloseEvent( hwCardTimeout );
    CloseEvent( hwCardNew );
    CloseEvent( hwCardError );
    ExitCriticalSection();
    cardEventsOpen = 0;
}
