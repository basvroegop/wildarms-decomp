// card_save.c -- UT0.OVR: writing and reading a save file, and what the card screens and the
// editors draw with
// Unit boundaries and evidence: reports/overlays.md.
// Starts at file offset 0x8794 of UT0.OVR, formerly 8794.c; the file name is invented (R7).

#include "common.h"
#include "ut0/ut0.h"

/* ===== Saving and loading ===== */

/*
================
Card_Save

Saves the game as save saveSlot of card saveCard, one step per call (cardStep): erase the
save's old file, create the temporary file, write the header and the save data (30 tries for
each), rename it to the save's name, then copy the save's record into cardSaves and its image, the
frame style of the game, to VRAM
================
*/
void Card_Save( void )
{
    // RULE-EXCEPTION: R30, i holds erase's answer (state 1), the slot (state 6) and the image's
    // x (state 0x62), as in Card_EraseFiles: retail keeps all three in $s2; split, the answer goes
    // to $v1 and x out of $s2 (one word short each)
    s32 i;
    s32 y;
    u32 ev;

    switch ( cardStep ) {
    case 0:
        Card_ClearEvents();
        cardPick = saveSlot;
        sprintf( cardPath, tmpFileName, CARD_PORT( saveCard ) );
        if ( demoMode == 0 ) {
            sprintf( savePath, saveName, CARD_PORT( saveCard ), cardPick );
        } else {
            sprintf( savePath, demoSaveName, CARD_PORT( saveCard ), cardPick );
        }
        if ( cardSaves[saveCard][saveSlot].state == 0 ) {
            cardStep = 2;
            break;
        }
        Card_Erase( savePath, 0 );
        cardStep++;
        break;
    case 1:
        i = Card_Erase( savePath, 1 );
        if ( i == 1 ) {
            cardStep++;
        } else if ( i == 2 ) {
            cardStep = CARD_STEP_ERROR;
        }
        break;
    case 2:
        cardFd = open( cardPath, ( 1 << 16 ) | O_CREAT );
        if ( cardFd != -1 ) {
            close( cardFd );
        }
        cardStep++;
        break;
    case 3:
        cardFd = open( cardPath, O_WRONLY | O_NOWAIT );
        if ( cardFd == -1 ) {
            cardStep = CARD_STEP_ERROR;
        } else {
            eraseTries = 0;
            cardStep++;
        }
        break;
    case 4:
        memcpy( saveHeader.magic, "SC", 2 );
        saveHeader.type = 0x13;
        saveHeader.blocks = 1;
        if ( demoMode == 0 ) {
            memcpy( saveHeader.title, saveTitles[1], 0x40 );
            Card_PutSjisNumber( &saveHeader.title[0x1C], cardPick + 1, 0 );
            Card_PutSjisNumber( &saveHeader.title[0x26],
                           gameState.chars[gameState.party.ids[0]].level, 1 );
        } else {
            memcpy( saveHeader.title, saveTitles[2], 0x40 );
            Card_PutSjisNumber( &saveHeader.title[0x1C], cardPick + 1, 0 );
        }
        memset( saveHeader.reserve, 0, 0x1C );
        Gfx_StoreImage( saveHeader.clut, 0x180, 0x168, 16, 1 );
        Gfx_StoreImage( saveHeader.icon, 0x180, 0x138, 4, 0x30 );
        lseek( cardFd, 0, SEEK_SET );
        while ( write( cardFd, &saveHeader, CARD_HEADER_SIZE ) != 0 ) {
        }
        cardStep++;
        break;
    case 5:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                cardStep++;
            } else if ( ++eraseTries < 30 ) {
                cardStep = 4;
            } else {
                close( cardFd );
                cardStep = CARD_STEP_ERROR;
            }
        }
        break;
    case 6:
        saveBlock = workBuffer;
        SAVE_DATA->save.state = 1;
        SAVE_DATA->save.party[0] = gameState.party.ids[0];
        SAVE_DATA->save.party[1] = gameState.party.ids[1];
        SAVE_DATA->save.party[2] = gameState.party.ids[2];
        for ( i = 0; i < 3; i++ ) {
            if ( gameState.party.ids[i] != -1 ) {
                SAVE_DATA->save.levels[i] = gameState.chars[gameState.party.ids[i]].level;
            } else {
                SAVE_DATA->save.levels[i] = 0;
            }
        }
        SAVE_DATA->save.minutes = gameState.playTime / 3600 % 60;
        SAVE_DATA->save.hours = gameState.playTime / 216000;
        SAVE_DATA->save.place = gameState.map;
        SAVE_DATA->save.ceciliaLook = scriptBlock.vars[19].n;
        memset( SAVE_DATA->save.name, 0, 0x12 );
        memcpy( SAVE_DATA->save.name, charNames[gameState.party.ids[0]],
                strlen( charNames[gameState.party.ids[0]] ) );
        Gfx_StoreImage( SAVE_DATA->image, 0x382, 0x108, 8, 32 );
        Gfx_StoreImage( SAVE_DATA->imageClut, 0x3D0, 0x100, 16, 1 );
        for ( i = 0; i < 6; i++ ) {
            Gfx_StoreImage( SAVE_DATA->icons[i], 0x380 + i * 4, 0x128, 4, 16 );
            Gfx_StoreImage( SAVE_DATA->iconCluts[i], 0x3D0, 0x102 + i, 16, 1 );
        }
        for ( i = 6; i < 20; i++ ) {
            Gfx_StoreImage( SAVE_DATA->icons[i], 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
            Gfx_StoreImage( SAVE_DATA->iconCluts[i], 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
        }
        memcpy( SAVE_DATA->charNames, charNames, 0x44 );
        memcpy( SAVE_DATA->spellNames, spellNames[0], 0x580 );
        memcpy( SAVE_DATA->armName, armNames[7], 0x16 );
        memcpy( SAVE_DATA->game, &gameState, 0x47C );
        memcpy( SAVE_DATA->settings, &gameSettings, 0x10 );
        memcpy( SAVE_DATA->flags, gameFlags, 0xA0 );
        memcpy( SAVE_DATA->script, &scriptBlock, 0x200 );
        memcpy( SAVE_DATA->padMasks, padActionMasks, 0xA0 );
        memcpy( SAVE_DATA->runnerNames, runnerNames, 0x5A );
        memset( SAVE_DATA->rest, 0, 0x12C );
        eraseTries = 0;
        cardStep++;
        break;
    case 7:
        lseek( cardFd, CARD_HEADER_SIZE, SEEK_SET );
        while ( write( cardFd, saveBlock, CARD_BLOCK_SIZE - CARD_HEADER_SIZE ) != 0 ) {
        }
        cardStep++;
        break;
    case 8:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                cardStep = 0x61;
            } else if ( ++eraseTries < 30 ) {
                cardStep = 7;
            } else {
                close( cardFd );
                cardStep = CARD_STEP_ERROR;
            }
        }
        break;
    case 0x61:
        close( cardFd );
        eraseTries = 0;
        cardStep++;
        break;
    case 0x62:
        if ( rename( cardPath, savePath ) == 1 ) {
            cardStep++;
            // memcpy, not an assignment: retail adds the flat index (card * 15 + save) * 0x30 to
            // the base; a struct assignment adds card * 0x2D0 to it first
            memcpy( &cardSaves[saveCard][saveSlot], &SAVE_DATA->save,
                    sizeof( cardSave_t ) );
            i = 0x140 + saveSlot % 8 * 8;
            y = 0x180 + saveCard * 64 + saveSlot / 8 * 32;
            Gfx_LoadImage( SAVE_DATA->image, i, y, 8, 32 );
            Gfx_LoadImage( SAVE_DATA->imageClut, 0x180 + saveCard * 16, 0x1E6 + saveSlot, 16, 1 );
            Card_ShowSave();
        } else if ( ++eraseTries >= 31 ) {
            cardStep = CARD_STEP_ERROR;
        }
        break;
    case CARD_STEP_DONE:
        cardScreenState = CARDSTATE_PICK;
        watchStep = 0;
        break;
    case CARD_STEP_ERROR:
        Menu_DrawText( (u8 *)cardTexts[CARDTEXT_SAVE_FAILED], 0xC0, 0x1F4, 15, 0,
                       textColour | 0x300 );
        cardStep++;
        break;
    }
}

/*
================
Card_Load

Loads save saveSlot of card saveCard into saveBlock, one step per call (cardStep):
open, read after the header, wait for the end of i/o (30 tries), close
================
*/
void Card_Load( void )
{
    u32 ev;

    switch ( cardStep ) {
    case 0:
        Card_ClearEvents();
        cardPick = saveSlot;
        cardStep++;
        break;
    case 1:
        if ( demoMode == 0 ) {
            sprintf( savePath, saveName, CARD_PORT( saveCard ), cardPick );
        } else {
            sprintf( savePath, demoSaveName, CARD_PORT( saveCard ), cardPick );
        }
        cardFd = open( savePath, O_RDONLY | O_NOWAIT );
        if ( cardFd == -1 ) {
            cardStep = CARD_STEP_ERROR;
        } else {
            eraseTries = 0;
            cardStep++;
        }
        break;
    case 2:
        lseek( cardFd, CARD_HEADER_SIZE, SEEK_SET );
        while ( read( cardFd, saveBlock, CARD_BLOCK_SIZE - CARD_HEADER_SIZE ) != 0 ) {
        }
        cardStep++;
        break;
    case 3:
        ev = Card_GetEvent();
        if ( ev ) {
            if ( ev & CARDEV_IOE ) {
                cardStep = 0x62;
            } else if ( ++eraseTries < 30 ) {
                cardStep = 2;
            } else {
                close( cardFd );
                cardStep = CARD_STEP_ERROR;
            }
        }
        break;
    case 0x62:
        close( cardFd );
        cardStep = CARD_STEP_DONE;
        break;
    case CARD_STEP_DONE:
        cardScreenState = CARD_STEP_DONE;
        watchStep = 0;
        break;
    case CARD_STEP_ERROR:
        Menu_DrawText( (u8 *)cardTexts[CARDTEXT_LOAD_FAILED], 0xC0, 0x1F4, 15, 0,
                       textColour | 0x300 );
        cardStep++;
        break;
    }
}

/* ===== Drawing ===== */

/*
================
Menu_SetupEditorPrims

Sets up the primitives of the two editors (editorPrims, in the data block workBuffer)
================
*/
void Menu_SetupEditorPrims( void )
{
    POLY_FT4    *ft4;
    TILE        *tile;
    s32         i;
    s32         j;

    editorPrims = (editorPrims_t *)workBuffer;
    for ( i = 0; i < 2; i++ ) {
        ft4 = &editorPrims->canvas[i];
        SetPolyFT4( ft4 );
        SetSemiTrans( ft4, 0 );
        SetShadeTex( ft4, 1 );
        setUV4( ft4, 0x2B, 7, 0x3C, 7, 0x2B, 0x18, 0x3C, 0x18 );
        setXY4( ft4, 0x14, 0x1C, 0x9C, 0x1C, 0x14, 0xA4, 0x9C, 0xA4 );
        ft4->tpage = GetTPage( 0, 0, 0x180, 0x100 );
        ft4->clut = GetClut( 0x1A0, 0x1E6 );

        ft4 = &editorPrims->canvasCopy[i];
        SetPolyFT4( ft4 );
        SetSemiTrans( ft4, 0 );
        SetShadeTex( ft4, 1 );
        setUV4( ft4, 0x2B, 7, 0x3C, 7, 0x2B, 0x18, 0x3C, 0x18 );
        setXY4( ft4, 0x14, 0x1C, 0x9C, 0x1C, 0x14, 0xA4, 0x9C, 0xA4 );
        ft4->tpage = GetTPage( 0, 0, 0x180, 0x100 );
        ft4->clut = GetClut( 0x1A0, 0x1E6 );

        tile = &editorPrims->backdropButton[i];
        SetTile( tile );
        setRGB0( tile, 1, 1, 1 );
        setWH( tile, 0x18, 0x18 );

        tile = &editorPrims->partsBackdrop[i];
        SetTile( tile );
        setRGB0( tile, 1, 1, 1 );
        setWH( tile, 0x48, 0x48 );

        for ( j = 0; j < CARD_FILES; j++ ) {
            tile = &editorPrims->swatches[i][j];
            SetTile( tile );
            setWH( tile, 8, 16 );
        }

        tile = &editorPrims->barR[i];
        SetTile( tile );
        setRGB0( tile, 200, 0, 0 );
        setWH( tile, 0x18, 4 );

        tile = &editorPrims->barG[i];
        SetTile( tile );
        setRGB0( tile, 0, 200, 0 );
        setWH( tile, 0x18, 4 );

        tile = &editorPrims->barB[i];
        SetTile( tile );
        setRGB0( tile, 0, 0, 200 );
        setWH( tile, 0x18, 4 );

        for ( j = 0; j < 6; j++ ) {
            setLineF5( &editorPrims->frames[i][j] );
        }
    }
}

/*
================
Card_DrawFrame

Adds a double frame around the rectangle x, y, w, h of the panel to ot: the polylines line[0]
(one pixel outside it) and line[1] (two pixels), in r, g, b
================
*/
void Card_DrawFrame( lineF5_t *line, u_long *ot, menuPanel_t *panel, s32 x, s32 y, s32 w, s32 h,
                    s16 r, s16 g, s16 b )
{
    setRGB0( line, r, g, b );
    line->x0 = line->x3 = line->x4 = gameSettings.screenX + ( panel->rect.x + x ) - 1;
    line->x1 = line->x2 = gameSettings.screenX + ( panel->rect.x + x ) + w;
    line->y0 = line->y1 = line->y4 = gameSettings.screenY + ( panel->rect.y + y ) - 1;
    line->y2 = line->y3 = gameSettings.screenY + ( panel->rect.y + y ) + h;
    AddPrim( ot, line );
    line++;
    setRGB0( line, r, g, b );
    line->x0 = line->x3 = line->x4 = gameSettings.screenX + ( panel->rect.x + x ) - 2;
    line->x1 = line->x2 = gameSettings.screenX + ( panel->rect.x + x ) + w + 1;
    line->y0 = line->y1 = line->y4 = gameSettings.screenY + ( panel->rect.y + y ) - 2;
    line->y2 = line->y3 = gameSettings.screenY + ( panel->rect.y + y ) + h + 1;
    AddPrim( ot, line );
}

/*
================
func_801B9E54

Empty, and without a caller
================
*/
void func_801B9E54( void )
{
}
