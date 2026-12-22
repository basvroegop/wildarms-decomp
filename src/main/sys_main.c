// sys_main.c -- the main loop (main), the frame callbacks, the view, the start-up and the map
// change
// Starts at file offset 0x10770 of WILDARMS.EXE, formerly 10770.c; the file name is invented (R7).

#include "common.h"
#include <libapi.h>
#include <setjmp.h>
#include <rand.h>
#include "main/main.h"

// .sdata, in retail order (boot's boot_main has the same layout). main reaches bootSettings through
// $gp. The strings are named arrays: the .data (still assembly) points at them. D_800D2550 and
// emptyString have no users found yet
u8              *lzRing = (u8 *)0x80010000;
bootSettings_t  *bootSettings = (bootSettings_t *)0x80011018;
RECT            noTexWindow = { 0, 0, 0, 0 };
s32             D_800D2550 = 0;
textSpacing_t   textSpacing = { 8, 10 };
s32             textColour = 1;
s32             dimTextColour = 6;
char            emptyString[] = "";
char            *emptyText = emptyString;
char            binExt[] = ".BIN";
char            adrExt[] = ".ADR";
char            ovrExt[] = ".OVR";

s16 mapChange;                      /* .sbss commons: this unit reaches them through $gp */
s32 runFlags;
u8  sysFlags;
u8  attractMode;
s32 viewZoom;
s32 saverIdle;
u8  worldMode;
s16 worldRegion;
s16 currentRect;
u8  sndFlags;
u8  cdAudio;
u8  debugFlags;
u8  showEnding;
u8  demoMode;
u8  startState;
u8  reloadMap;
s16 levelCap;
u8  mapChangeFlags;
u8  newGame;
u32 otMask;
u32 padHeld;
s16 viewW;
s16 scaleX;
s32 leaderScreenX;
volatile s32 vsyncMode;           // volatile: see gfx_screen.h (decision H)
volatile u32 frameStep;           // volatile: two loads in one argument list (Menu_RunMainMenu)

/* ===== The frame callbacks ===== */

/*
================
Sys_SetVSyncCallback

Installs Sys_VSyncCallback
================
*/
void Sys_SetVSyncCallback( void )
{
    VSyncCallback( Sys_VSyncCallback );
}

/*
================
Sys_ClearVSyncCallback

Removes the VSync callback
================
*/
void Sys_ClearVSyncCallback( void )
{
    VSyncCallback( NULL );
}

/*
================
Sys_VSyncCallback

The VSync callback: takes the horizontal-sync count and counts the VSync, runs the sound timers
(Snd_Tick), counts the play time and, with the settings' screenSaver on, saverIdle up to saverDelay;
unless padBlock.flags has MOUSEF_OFF, puts the mouse at its place (MOUSEF_PLACE) and reads the mouse
of each port whose controller is one (type 0x12), setting MOUSEF_READ
================
*/
void Sys_VSyncCallback( void )
{
    s32 i;

    frameTimer.vsyncLine = GetRCnt( RCntCNT1 );
    frameTimer.vsyncs++;
    frameTimer.frameVsyncs++;
    Snd_Tick();
    if ( mapChange == 0 && !( runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) )
         && gameState.playTime <= 0x14996FE ) {
        gameState.playTime++;
    }
    if ( mapChange == 0 && !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) && gameSettings.screenSaver
         && saverIdle < saverDelay ) {
        saverIdle++;
    }
    if ( padBlock.flags & MOUSEF_OFF ) {
        return;
    }
    if ( padBlock.flags & MOUSEF_PLACE ) {
        SetMouse( 1, padBlock.mouse.x, padBlock.mouse.y );
    }
    padBlock.flags &= ~MOUSEF_READ;
    for ( i = 0; i < 2; i++ ) {
        if ( padBlock.bufs[i][0] == 0 && padBlock.bufs[i][1] == 0x12 ) {
            padBlock.flags |= MOUSEF_READ;
            MouseRead( i, &padBlock.mouse );
        }
    }
}

/*
================
Sys_SetDrawSyncCallback

Installs Sys_DrawSyncCallback
================
*/
void Sys_SetDrawSyncCallback( void )
{
    DrawSyncCallback( Sys_DrawSyncCallback );
}

/*
================
Sys_MarkWorkEnd

Takes the horizontal-sync count at the end of the frame's work, for the debug meter
================
*/
void Sys_MarkWorkEnd( void )
{
    frameTimer.workLine = GetRCnt( RCntCNT1 );
}

/*
================
Sys_DrawSyncCallback

The DrawSync callback: takes the horizontal-sync count at the first DrawSync of a frame
================
*/
void Sys_DrawSyncCallback( void )
{
    if ( frameTimer.drawn == 0 ) {
        frameTimer.drawLine = GetRCnt( RCntCNT1 );
    }
}

/* ===== The view ===== */

/*
================
Gfx_SetView

Sets the GTE rotation and translation from view, nearer by viewZoom; its scale is flightScale while
the leader flies (WORLDF_FLYING)
================
*/
void Gfx_SetView( view_t *view )
{
    VECTOR  trans;

    if ( runFlags & RUNF_BATTLE ) {
        return;
    }
    view->heading = ( view->rot.vz % 4096 ) / 170;
    if ( view->heading < 0 ) {
        view->heading += 24;
    }
    trans.vx = view->trans.vx;
    trans.vy = view->trans.vy;
    trans.vz = view->trans.vz - viewZoom;
    RotMatrix( &view->rot, &view->matrix );
    if ( worldMode & WORLDF_FLYING ) {
        ScaleMatrix( &view->matrix, &flightScale );
    } else {
        ScaleMatrix( &view->matrix, &view->scale );
    }
    TransMatrix( &view->matrix, &trans );
    SetRotMatrix( &view->matrix );
    SetTransMatrix( &view->matrix );
}

/*
================
Gfx_SetViewOwnScale

Gfx_SetView with the view's own scale also in flight (no flightScale)
================
*/
void Gfx_SetViewOwnScale( view_t *view )
{
    VECTOR  trans;

    if ( runFlags & RUNF_BATTLE ) {
        return;
    }
    view->heading = ( view->rot.vz % 4096 ) / 170;
    if ( view->heading < 0 ) {
        view->heading += 24;
    }
    trans.vx = view->trans.vx;
    trans.vy = view->trans.vy;
    trans.vz = view->trans.vz - viewZoom;
    RotMatrix( &view->rot, &view->matrix );
    ScaleMatrix( &view->matrix, &view->scale );
    TransMatrix( &view->matrix, &trans );
    SetRotMatrix( &view->matrix );
    SetTransMatrix( &view->matrix );
}

/* ===== Starting up ===== */

/*
================
Sys_StartUp

Starts the libraries, the screen, the mouse and the frame callbacks
================
*/
void Sys_StartUp( void )
{
    Sys_Init( 0, attractMode );
    ResetGraph( 0 );
    Gfx_InitScreen();
    Sys_InitMouse();
    Sys_SetVSyncCallback();
    Sys_SetDrawSyncCallback();
    Sys_SetFontPage( 960, 256 );
}

/*
================
Sys_LoadCommonFiles

Loads what stays in memory for the whole game: the common files, their images and their sounds
================
*/
void Sys_LoadCommonFiles( void )
{
    Cd_InitFiles();
    Sys_LoadSyBin();
    Sys_LoadSyImages();
    Sys_LoadPcBin();
    Sys_LoadPcImages();
    Snd_OpenVabs();
    Fld_ResetLeaderImage();
    Snd_InitTables();
    Sys_InitMeter();
}

/*
================
Game_Init

Sets the game up from nothing, at the start and after each Game_Restart: the windows, the menus, the
battle, the new game
================
*/
void Game_Init( void )
{
    Fld_InitQuadLists();
    Menu_InitPanelPrims();
    Menu_InitPrimPools();
    Menu_InitTextBox();
    Menu_ClearWindows();
    Menu_ClearSprites();
    Menu_InitMainMenu();
    Btl_InitMenu();
    Menu_InitScreens();
    Btl_Init();
    Fld_ResetWindows();
    Game_InitNewGame();
    Fld_SetupScriptTextBox();
    Gfx_InitFade();
}

/* ===== The map change ===== */

/*
================
Fld_StepMapChange

Steps the change to the map gameState.map (mapChange), one state per frame: below 0 it waits and
starts the fade out, 1..4 read the map from the CD (only with MAPCHGF_LOAD) once the screen is
dark, and 5 sets the field up, takes the save or the new game over and fades in
================
*/
void Fld_StepMapChange( void )
{
    s32 result;

    if ( mapChange < 0 ) {
        if ( ++mapChange == 0 ) {
            mapChange = 1;
            if ( ( screenFade.mode & 0x7F ) != 1 ) {
                Gfx_StartFade( 0 );
            }
        }
        return;
    }
    switch ( mapChange ) {
    case 1:
        if ( mapChangeFlags & MAPCHGF_LOAD ) {
            Fld_SeekMap();
        }
        frameTimer.frameVsyncs = 0;
        mapChange++;
        // fall through
    case 2:
        if ( mapChangeFlags & MAPCHGF_LOAD ) {
            result = Cd_Poll();
        } else {
            result = 0;
        }
        if ( result < 0 ) {
            mapChange = 1;
        } else if ( result == 0 ) {
            mapChange++;
        }
        break;
    case 3:
        if ( Gfx_IsFading() == 0 ) {
            mapChange++;
        }
        break;
    case 4:
        if ( mapChangeFlags & MAPCHGF_LOAD ) {
            Snd_PlayMusic( 0x10000 );
            Fld_ReadMap();
            do {
                result = Cd_SectorsLeft();
            } while ( result > 0 );
        } else {
            result = 0;
        }
        if ( result < 0 ) {
            mapChange = 1;
        } else if ( result == 0 ) {
            mapChange++;
        }
        // fall through
    case 5:
        if ( mapChangeFlags & MAPCHGF_LOAD ) {
            Snd_PlayMusic( 0x20000 );
            Snd_CloseMapVabs();
            Fld_MoveMap();
            Fld_StartMap();
            Fld_LoadMapImages( 0 );
            Fld_ResetLayerCounts();
            Fld_ResetMapProgram();
        }
        Fld_Init( 0 );
        switch ( startChoice ) {
        case START_LOAD:
            Game_RestoreSave();
            startChoice = 0;
            Game_SetFlag( 0x1FE );
            break;
        case START_NEW:
            startChoice = 0;
            break;
        }
        if ( sysFlags & 1 ) {
            Game_SetFlag( 0x1FF );
        } else {
            Game_ClearFlag( 0x1FF );
        }
        if ( demoMode & DEMOF_DEMO ) {
            Game_SetFlag( 0x1FD );
        } else {
            Game_ClearFlag( 0x1FD );
        }
        if ( demoMode & DEMOF_DISC ) {
            Game_SetFlag( 0x1FC );
        } else {
            Game_ClearFlag( 0x1FC );
        }
        if ( demoMode != 0 ) {
            levelCap = 9;
        } else {
            levelCap = 98;
        }
        Sys_ResetSaver();
        Fld_Init( 1 );
        Fld_ResetTools();
        if ( mapChangeFlags & MAPCHGF_LOAD ) {
            Fld_RequestReload();
            Fld_ReloadMap();
        }
        Fld_InitLayers();
        Fld_PlaceActors();
        Fld_ClearEffects( 0 );
        Fld_InitTileAnims();
        Gfx_ClearClutAnims();
        Fld_StartClutAnims();
        Fld_ResetEncounter();
        Fld_ShowLayers( 1 );
        if ( screenFade.mode <= 256 ) {
            Gfx_StartFade( 1 );
        }
        frameTimer.frameVsyncs = 0;
        mapChange = 0;
        startState = 0;
        mapChangeFlags = 0;
        newGame = 0;
        Snd_PlayMusic( 0x2000 );
        Fld_StartActorScript( 0, -1, (fldActor_t *)-1 );
        break;
    }
}

/*
================
Game_Restart

Starts again from main's setjmp, at the memory card's screen (SYSF_CARD_SCREEN)
================
*/
void Game_Restart( void )
{
    sysFlags |= SYSF_CARD_SCREEN;
    longjmp( mainJmpBuf, 0 );
}

/* ===== The main loop ===== */

/*
================
main

Copies the setting bytes, sets the system up, then runs one frame per pass until the controllers
return -1 (the reset): clears the OTs of this buffer, runs the field (or the battle), draws into
the OTs, links them into the root OT ot[4] and draws it after the VSync. On the reset, shuts down
and starts MAINMENU (demo build) or OPENING.EXE
================
*/
void main( void )
{
    u_long  *ot[5];                 // guess: 5 (decision F, sys_main.h)
    u_long  *root;
    s32     pad;
    s32     state;
    s32     i;

    sysFlags = bootSettings->sysFlags;
    gameState.map = bootSettings->map;
    sndFlags = bootSettings->sndFlags;
    attractMode = bootSettings->attract;
    cdAudio = bootSettings->cdAudio;
    debugFlags = bootSettings->debug;
    showEnding = bootSettings->ending;
    demoMode = bootSettings->demo;
    if ( attractMode ) {
        gameState.map = 76;
    }
    Sys_StartUp();
    Sys_LoadCommonFiles();
    setjmp( mainJmpBuf );
    Game_Init();
    runFlags = 0;
    mapChange = 0;
    startState = 1;
    reloadMap = 0;
    mapChangeFlags = 0;
    newGame = 1;
    while ( ( pad = Sys_ReadPads() ) != -1 ) {
        if ( mapChange != 0 ) {
            pad = 0;
        }
        if ( pad != 0 || ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_SCRIPT ) ) ) {
            saverIdle = 0;
        }
        if ( !( runFlags & RUNF_DEBUG_VIEW ) ) {
            displayState.buffer ^= 1;
        }
        otMask = nextOtMask;
        pad = Sys_DebugKeys( pad );
        Fld_RunEncounter();
        if ( runFlags & RUNF_BATTLE ) {
            ot[0] = bigOts[0][displayState.buffer];
            ClearOTagR( ot[0], 0x800 );
            ot[1] = smallOts[0][displayState.buffer];
            ClearOTagR( ot[1], 0x200 );
            ot[2] = bigOts[1][displayState.buffer];
            ClearOTagR( ot[2], 0x800 );
            ot[3] = smallOts[1][displayState.buffer];
            ClearOTagR( ot[3], 0x200 );
        } else {
            for ( i = 0; i < 4; i += 2 ) {
                if ( otMask & ( 1 << i ) ) {
                    ot[i] = bigOts[i / 2][displayState.buffer];
                    ClearOTagR( ot[i], 0x200 );
                }
            }
            for ( i = 1; i < 4; i += 2 ) {
                if ( otMask & ( 1 << i ) ) {
                    ot[i] = smallOts[i / 2][displayState.buffer];
                    ClearOTagR( ot[i], 0x200 );
                }
            }
        }
        root = rootOts[displayState.buffer];
        ot[4] = root;
        ClearOTagR( root, 10 );
        Fld_StepMapChange();
        Snd_StepXaTracks();
        Gfx_UpdateDrawArea( displayState.buffer );
        Gfx_ClearVramQueue();
        Menu_ClearPanelPrims();
        Menu_BeginFrame();
        Fld_ClearQuadLists();
        Gfx_SetView( &fldView );
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) && saverIdle >= saverDelay ) {
            Menu_EnterScreen( MSCREEN_SAVER, 0, 0 );
        }
        if ( !( runFlags & RUNF_DEBUG_VIEW ) ) {
            if ( runFlags & RUNF_WIPE ) {
                Btl_Frame( pad );
                Btl_Draw( ot, displayState.buffer );
                Btl_DrawWipe( root, displayState.buffer );
            } else {
                Menu_StepCursorPattern();
                state = startState;
                if ( state != 0 ) {
                    if ( state == 1 ) {
                        if ( attractMode == 0 ) {
                            if ( ( padHeld & 0x40 ) || ( sysFlags & SYSF_CARD_SCREEN ) ) {
                                Menu_EnterOverlayScreen( MSCREEN_CARD_SAVE, SAVEMODE_START, 0 );
                            }
                            sysFlags &= ~SYSF_CARD_SCREEN;
                        }
                        startState++;
                    } else if ( state == 2 ) {
                        rand();
                        if ( !( runFlags & RUNF_SCREEN ) ) {
                            if ( startChoice == START_LOAD ) {
                                gameState.map = Game_GetSavedMap();
                            }
                            if ( startChoice == START_NEW ) {
                                newGame = 1;
                                gameState.map = charStarts[startChar * 4];
                            }
                            if ( startChoice == START_NONE ) {
                                startState = 0;
                            } else {
                                Fld_ShowLayers( 0 );
                                mapChange = 1;
                                mapChangeFlags = MAPCHGF_SET | MAPCHGF_LOAD;
                                startState++;
                            }
                        }
                    }
                } else if ( mapChange < 4 ) {
                    if ( worldMode ) {
                        leaderScreenX = ( ( ( gameState.leader->body.x
                                           - gameState.player->layer->scrollX ) & FLD_WORLD_MASK )
                                       - viewW / 2 ) * scaleX;
                    } else {
                        leaderScreenX = ( gameState.leader->body.x
                                       - gameState.player->layer->scrollX
                                       - viewW / 2 ) * scaleX;
                    }
                    Fld_StepTileAnims();
                    Gfx_StepClutAnims();
                    pad = Fld_RunScript( pad );
                    pad = Menu_RunMainMenu( pad );
                    pad = Menu_RunPartyMenu( pad );
                    Btl_RunMenu( pad );
                    Gfx_UpdateDrawArea( displayState.buffer );
                    pad = Fld_PlayerFrame( pad );
                    encountersOn = Fld_GetRect( currentRect )->encounters;
                    pad = Fld_UpdateLayers( pad );
                    pad = Fld_RunActors( pad );
                    pad = Btl_Frame( pad );
                    Fld_AddLayers( ot, displayState.buffer );
                    Fld_RunDrawActors( ot[1], displayState.buffer );
                    Fld_Frame( ot, displayState.buffer );
                    Btl_Draw( ot, displayState.buffer );
                    Fld_RunMapProgram( ot, displayState.buffer );
                }
                Menu_SortWindows();
                Menu_TypeText();
                Menu_StepSprites();
                Menu_ScreenInput( pad );
                Menu_StepPanels();
                Gfx_AddMouseCursor( root + 1, displayState.buffer );
                Menu_DrawScreen( ot, displayState.buffer );
                Menu_DrawTextBoxes( root + 1, displayState.buffer );
                Menu_DrawSprites( root + 1, displayState.buffer );
                Menu_DrawWindows( root + 1, displayState.buffer );
                Fld_AddQuadLists( ot, displayState.buffer );
                func_80066BB4( root + 1, displayState.buffer );
                Fld_DrawPlaceName( root + 1, displayState.buffer );
            }
        }
        Gfx_RunFades( root + 1, displayState.buffer );
        Gfx_AddScreenArea( root + 3, displayState.buffer );
        Gfx_AddDrawArea( root + 8, displayState.buffer );
        if ( runFlags & RUNF_BATTLE ) {
            AddPrims( root + 7, ot[0] + 0x7FF, ot[0] );
            AddPrims( root + 6, ot[1] + 0x1FF, ot[1] );
            AddPrims( root + 5, ot[2] + 0x7FF, ot[2] );
            AddPrims( root + 4, ot[3] + 0x1FF, ot[3] );
        } else {
            for ( i = 0; i < 4; i++ ) {
                if ( otMask & ( 1 << i ) ) {
                    AddPrims( root + 6 - i, ot[i] + 0x1FF, ot[i] );
                }
            }
        }
        Sys_DrawDebugLine( root, debugPrims[displayState.buffer] );
        Sys_MarkWorkEnd();
        DrawSync( 0 );
        frameTimer.drawn = 1;
        Sys_LzStepStream();
        Gfx_RunVramQueue();
        VSync( vsyncMode );
        Sys_DrawMeter( root, displayState.buffer );
        Sys_ResetMeter();
        Gfx_PutEnvs( root + 9, displayState.buffer );
        Fld_StepViewMotion();
        frameStep = frameTimer.frameVsyncs ? frameTimer.frameVsyncs : 1;
        frameTimer.frameVsyncs = 0;
        frameTimer.drawn = 0;
        DrawOTag( root + 9 );
    }
    Snd_CloseVabs();
    Sys_ClearVSyncCallback();
    if ( demoMode & DEMOF_DISC ) {
        ResetGraph( 3 );
        Sys_Quit( 0, attractMode );
        _96_init();
        LoadExec( "cdrom:\\MAINMENU.;1", 0x801FFFF0, 0 );
    } else {
        Sys_ExecOpening();
    }
}

/*
================
Sys_DrawDebugLine

With SYSF_DEBUG: prints the debug line (the rectangle or region, the leader's place, the actor the
leader touches) over the whole screen, then the overlays of Btl_PrintCamera and Menu_PrintDebug
================
*/
void Sys_DrawDebugLine( u_long *ot, void *prim )
{
    fldPlace_t          *pos;
    gameState_t         *game;
    u8                  id;
    RECT                rect;

    game = &gameState;
    pos = game->leader;
    if ( sysFlags & SYSF_DEBUG ) {
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) ) {
            id = 0;
            if ( pos->touched != 0 ) {
                id = Fld_GetActor( pos->touched - 1 )->def->kind;
            }
            prim = Sys_Print( 0, 12, ot, prim, "%2d (%04X,%04X)%2d %3d(%3d)\n",
                                  worldMode ? worldRegion : currentRect, pos->body.x, pos->body.z,
                                  game->player->dir, pos->touched, id );
            setRECT( &rect, 0, displayState.buffer * gameSettings.screenH, gameSettings.screenW,
                     gameSettings.screenH );
            SetDrawArea( prim, &rect );
            AddPrim( ot, prim );
        }
        prim = Btl_PrintCamera( ot, prim );
        Menu_PrintDebug( ot, prim );
    }
}
