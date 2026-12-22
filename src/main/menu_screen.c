// menu_screen.c -- the menu screens (MSCREEN_*): their panels, the screen stack
// Starts at file offset 0x958F0 of WILDARMS.EXE; split from btl_uppereffect.c (formerly 8CCB8.c)
// in lane 139. The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

// .sdata
RECT    editorTileRect = { 8, 16, 160, 208 };
RECT    editorPickRect = { 168, 16, 144, 208 };
RECT    editorFrameRect = { 192, 36, 96, 48 };
RECT    cardAskRect = { 56, 80, 208, 80 };
RECT    cardOneRect = { 8, 64, 304, 48 };
RECT    cardTwoRect = { 8, 120, 304, 48 };
RECT    cardIconsRect = { 0, 0, 32, 32 };
RECT    saveSlotsRect = { 16, 56, 288, 96 };
RECT    saveInfoRect = { 16, 152, 288, 48 };
RECT    saveAskRect = { 80, 72, 160, 64 };

s16     screenDepth;                /* .sbss commons: this unit reaches them through $gp */
s16     saveSlot;
s16     saveCard;

static s16 screenReenter;  // .sbss: set while Menu_LeaveScreen enters the screen below again

/* ===== Menu screens: the screen stack ===== */

/*
================
Menu_GetScreenImage

Entry i of the buffer Sys_GetResource keeps for -3: a table of the menu screens' images, LZSS data
(Sys_LzLoadImage) or raw (LoadImage; invented name, R7)
================
*/
void *Menu_GetScreenImage( s32 i )
{
    void **table = Sys_GetResource( -3 );

    return table[i];
}

/*
================
Menu_InitScreens

Sets up the menu screens (invented name, R7): their panels (Menu_AddPanel) and those of menu_name
and menu_shop, the file and card of the load and save screens, the colour square cardBackdrops and
the outlines cardFrames of both frames; the screen stack starts empty
================
*/
void Menu_InitScreens( void )
{
    POLY_G4     *poly;
    s32         i;
    s32         j;

    Menu_AddPanel( &cardAskPanel, 0, &cardAskRect, 0 );
    Menu_AddPanel( &cardOnePanel, 0, &cardOneRect, 0 );
    Menu_AddPanel( &cardTwoPanel, 0, &cardTwoRect, 0 );
    Menu_AddPanel( &cardIconsPanel, 0, &cardIconsRect, PANELF_NO_BODY );
    Menu_AddNamePanels();
    Menu_AddShopPanels();
    Menu_AddPanel( &editorTilePanel, 0, &editorTileRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_AddPanel( &editorPickPanel, 0, &editorPickRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_AddPanel( &editorFramePanel, 0, &editorFrameRect,
                   PANELF_NO_SHADOW | PANELF_INSTANT | PANELF_STYLE( 1 ) );
    Menu_AddPanel( &saveSlotsPanel, 0, &saveSlotsRect, PANELF_INSTANT );
    Menu_AddPanel( &saveInfoPanel, 0, &saveInfoRect, PANELF_INSTANT );
    Menu_AddPanel( &saveAskPanel, 0, &saveAskRect, PANELF_INSTANT );
    for ( i = 0; i < 3; i++ ) {
        Menu_AddPanel( &startCharPanels[i], 0, &startCharRects[i], PANELF_INSTANT );
    }
    saveSlot = 0;
    saveCard = 0;
    for ( i = 0; i < 2; i++ ) {
        poly = &cardBackdrops[i];
        SetPolyG4( poly );
        setRGB0( poly, 0xFF, 0xFF, 0xFF );
        setRGB1( poly, 0, 0, 0xFF );
        setRGB2( poly, 0, 0xFF, 0 );
        setRGB3( poly, 0xFF, 0, 0 );
        for ( j = 0; j < 2; j++ ) {
            setLineF5( &cardFrames[i][j] );
        }
    }
    Menu_AddScreenPanel();
    screenDepth = 0;
    screenReenter = 0;
}

INCLUDE_RODATA("asm/main/nonmatchings/menu_screen", D_8001EFC0);

/*
================
Menu_EnterScreen

Enters menu screen id (MSCREEN_*; invented name, R7): unless screenReenter is set (the screen
below is entered again, Menu_LeaveScreen), pushes it on the screen stack (screenStack,
screenDepth) with arg1 (screenArgs). Then runs the screen's own open function, most after the
screen is set up: the field faded (Sys_LoadUtBin, Fld_ShowLayers) and the screen's images of
Menu_GetScreenImage loaded to VRAM
================
*/
void Menu_EnterScreen( s16 id, u8 arg1, u8 arg2 )
{
    RECT rect;

    runFlags |= RUNF_SCREEN | RUNF_KEY_REPEAT;
    if ( screenReenter == 0 ) {
        screenStack[screenDepth + 1] = id;
        screenArgs[screenDepth + 1] = arg1;
        screenDepth++;
    }
    screenReenter = 0;
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 0 ) );
        DrawSync( 0 );
        Card_OpenFileScreen();
        break;
    case MSCREEN_NAME:
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 3 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 2 ) );
        DrawSync( 0 );
        Fld_Resume( RUNF_SCREEN );
        Menu_OpenNameEntry( arg1, arg2 );
        break;
    case MSCREEN_SHOP_BUY:
        Fld_ShowLayers( 1 );
        Menu_OpenShopBuy();
        break;
    case MSCREEN_SHOP_SELL:
        Fld_ShowLayers( 1 );
        Menu_OpenShopSell();
        break;
    case MSCREEN_ICON_EDITOR:
        runFlags |= RUNF_NO_WINDOWS;
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        setRECT( &rect, 0x190, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 6 ) );
        DrawSync( 0 );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenIconEditor();
        break;
    case MSCREEN_WINDOW_EDITOR:
        runFlags |= RUNF_NO_WINDOWS;
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        DrawSync( 0 );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenWindowEditor();
        break;
    case MSCREEN_ARM_UPGRADE:
        Fld_ShowLayers( 1 );
        Menu_OpenArmUpgrade();
        break;
    case MSCREEN_MAGIC_GUILD:
        Fld_ShowLayers( 1 );
        Menu_OpenMagicGuild( arg1 );
        break;
    case MSCREEN_CARD_SAVE:
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x138, 0x4, 0x30 );
        if ( demoMode == 0 ) {
            LoadImage( &rect, Menu_GetScreenImage( 7 ) );
        } else {
            LoadImage( &rect, Menu_GetScreenImage( 9 ) );
        }
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x168, 0x10, 0x1 );
        if ( demoMode == 0 ) {
            LoadImage( &rect, Menu_GetScreenImage( 8 ) );
        } else {
            LoadImage( &rect, Menu_GetScreenImage( 10 ) );
        }
        DrawSync( 0 );
        Card_OpenSaveScreen( arg1 );
        break;
    case MSCREEN_RELOAD:
        Fld_ShowLayers( 1 );
        Menu_OpenReload();
        break;
    case MSCREEN_CONTROLLER:
        Fld_ShowLayers( 1 );
        Menu_OpenController();
        break;
    case MSCREEN_MAGIC_MAP:
        Sys_LoadUtBin( RUNF_SCREEN, arg1 + 1 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x20, 0x80 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x1 );
        LoadImage( &rect, Menu_GetScreenImage( 0 ) );
        DrawSync( 0 );
        Fld_Resume( RUNF_SCREEN );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenMagicMap( arg1 );
        break;
    case MSCREEN_SAVER:
        runFlags |= RUNF_NO_WINDOWS;
        Fld_ShowLayers( 0x10 );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenSaver();
        break;
    case MSCREEN_BEST_RUNNERS:
        Fld_ShowLayers( 1 );
        Menu_OpenBestRunners();
        break;
    }
}

/*
================
Menu_LeaveScreen

Leaves the menu screen on top of the screen stack (invented name, R7): its own close function,
with the screen colour put back (Fld_SetBgColour) for the two editors, the Magic Map and the saver;
then pops it, and either clears the menu flags of runFlags when the stack is empty or enters the
screen below again (Menu_EnterScreen, with screenReenter set); the buttons read are cleared
================
*/
void Menu_LeaveScreen( void )
{
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Card_CloseFileScreen();
        break;
    case MSCREEN_NAME:
        Menu_CloseNameEntry();
        break;
    case MSCREEN_SHOP_BUY:
        Menu_CloseShopBuy();
        break;
    case MSCREEN_SHOP_SELL:
        Menu_CloseShopSell();
        break;
    case MSCREEN_ICON_EDITOR:
        Menu_CloseIconEditor();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_WINDOW_EDITOR:
        Menu_CloseWindowEditor();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_ARM_UPGRADE:
        Menu_CloseArmUpgrade();
        break;
    case MSCREEN_MAGIC_GUILD:
        Menu_CloseMagicGuild();
        break;
    case MSCREEN_CARD_SAVE:
        Card_CloseSaveScreen();
        break;
    case MSCREEN_RELOAD:
        Menu_CloseReload();
        break;
    case MSCREEN_CONTROLLER:
        Menu_CloseController();
        break;
    case MSCREEN_MAGIC_MAP:
        Menu_CloseMagicMap();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_SAVER:
        Menu_CloseSaver();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_BEST_RUNNERS:
        Menu_CloseBestRunners();
        break;
    }
    if ( --screenDepth == 0 ) {
        runFlags &= ~( RUNF_SCREEN | RUNF_KEY_REPEAT | RUNF_NO_WINDOWS );
        Fld_ShowLayers( 1 );
    } else {
        screenReenter = 1;
        Menu_EnterScreen( screenStack[screenDepth], screenArgs[screenDepth], 0 );
    }
    padHeld = 0;
    padPressed = 0;
}

/*
================
Menu_ScreenInput

The pad step of the menu screen on top of the screen stack, while RUNF_SCREEN (a screen is
open) is set (invented name, R7): each screen's own input function gets pad; after the UT0.OVR
screens (1, 5, 6, 9) bit 29 is set again if they cleared it (Fld_Resume). Returns pad
================
*/
s32 Menu_ScreenInput( s32 pad )
{
    if ( !( runFlags & RUNF_SCREEN ) ) {
        return pad;
    }
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Card_FileScreenFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_NAME:
        Menu_NameEntryInput( pad );
        return pad;
    case MSCREEN_SHOP_BUY:
        Menu_ShopBuyInput( pad );
        return pad;
    case MSCREEN_SHOP_SELL:
        Menu_ShopSellInput( pad );
        return pad;
    case MSCREEN_ICON_EDITOR:
        Menu_IconEditorFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_WINDOW_EDITOR:
        Menu_WindowEditorFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_ARM_UPGRADE:
        Menu_ArmUpgradeInput( pad );
        return pad;
    case MSCREEN_MAGIC_GUILD:
        Menu_MagicGuildInput( pad );
        return pad;
    case MSCREEN_CARD_SAVE:
        Card_SaveScreenFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_RELOAD:
        Menu_ReloadInput( pad );
        return pad;
    case MSCREEN_CONTROLLER:
        Menu_ControllerInput( pad );
        return pad;
    case MSCREEN_MAGIC_MAP:
        Menu_MagicMapInput( pad );
        return pad;
    case MSCREEN_SAVER:
        Menu_SaverInput( pad );
        return pad;
    case MSCREEN_BEST_RUNNERS:
        Menu_BestRunnersInput( pad );
        return pad;
    }
    return pad;
}

/*
================
Menu_DrawScreen

Draws the menu screen on top of the screen stack, while RUNF_SCREEN is set (invented name,
R7): each screen's own draw function into main()'s OT 4 (ot[4] + 1 for screens 1, 5, 6, 9 and
11, else ot[4] + 2) with buf
================
*/
void Menu_DrawScreen( u_long **ot, s32 buf )
{
    u_long  *menuOt;
    s32     id = screenStack[screenDepth];

    menuOt = ot[4] + ( ( id == MSCREEN_CONTROLLER || id == MSCREEN_CARD_FILES || id == MSCREEN_ICON_EDITOR
                         || id == MSCREEN_WINDOW_EDITOR || id == MSCREEN_CARD_SAVE ) ? 1 : 2 );
    if ( !( runFlags & RUNF_SCREEN ) ) {
        return;
    }
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Card_DrawFileScreen( menuOt, buf );
        break;
    case MSCREEN_NAME:
        Menu_DrawNameEntry( menuOt, buf );
        break;
    case MSCREEN_SHOP_BUY:
        Menu_DrawShopBuy( menuOt, buf );
        break;
    case MSCREEN_SHOP_SELL:
        Menu_DrawShopSell( menuOt, buf );
        break;
    case MSCREEN_ICON_EDITOR:
        Menu_DrawIconEditor( menuOt, buf );
        break;
    case MSCREEN_WINDOW_EDITOR:
        Menu_DrawWindowEditor( menuOt, buf );
        break;
    case MSCREEN_ARM_UPGRADE:
        Menu_DrawArmUpgrade( menuOt, buf );
        break;
    case MSCREEN_MAGIC_GUILD:
        Menu_DrawMagicGuild( menuOt, buf );
        break;
    case MSCREEN_CARD_SAVE:
        Card_DrawSaveScreen( menuOt, buf );
        break;
    case MSCREEN_RELOAD:
        Menu_DrawReload( menuOt, buf );
        break;
    case MSCREEN_CONTROLLER:
        Menu_DrawController( menuOt, buf );
        break;
    case MSCREEN_MAGIC_MAP:
        Menu_DrawMagicMap( menuOt, buf );
        break;
    case MSCREEN_SAVER:
        Menu_DrawSaver( menuOt, buf );
        break;
    case MSCREEN_BEST_RUNNERS:
        Menu_DrawBestRunners( menuOt );
        break;
    }
}

/*
================
Menu_PrintDebug

With RUNF_SCREEN set, prints the debug text of the menu screens at (12, 16): empty in retail. The
menu screens' side of Btl_PrintCamera (Sys_DrawDebugLine, sys_main)
================
*/
void *Menu_PrintDebug( u_long *ot, void *prim )
{
    if ( !( runFlags & RUNF_SCREEN ) ) {
        return prim;
    }
    return Sys_Print( 12, 16, ot, prim, "" );
}
