// 10770.c -- boot, the frame callbacks and the main loop (main); placeholder unit name (R7)

#include "common.h"
#include <libapi.h>
#include <setjmp.h>
#include <rand.h>
#include "main/main.h"

// .sdata, in retail order (boot's 8F70 has the same layout). main reaches D_800D2544 through $gp.
// The strings are named arrays: the .data (still assembly) points at them. D_800D2550 and
// D_800D2560 have no users found yet
u8              *D_800D2540 = (u8 *)0x80010000;
unk80011018_t   *D_800D2544 = (unk80011018_t *)0x80011018;
RECT            D_800D2548 = { 0, 0, 0, 0 };
s32             D_800D2550 = 0;
unk800D2554_t   textSpacing = { 8, 10 };
s32             textColour = 1;
s32             dimTextColour = 6;
char            D_800D2560[] = "";
char            *D_800D2564 = D_800D2560;
char            D_800D2568[] = ".BIN";
char            D_800D2570[] = ".ADR";
char            D_800D2578[] = ".OVR";

s16 D_800D2C38;                     /* .sbss commons: this unit reaches them through $gp */
s32 D_800D2C50;
u8  sysFlags;
u8  D_800D2C4F;
s32 D_800D2EE8;
s32 saverIdle;
u8  worldMode;
s16 worldRegion;
s16 currentRect;
u8  sndFlags;
u8  cdAudio;
u8  debugFlags;
u8  D_800D2CAB;
u8  demoMode;
u8  D_800D2C7C;
u8  reloadMap;
s16 levelCap;
u8  D_800D2DD0;
u8  D_800D2DE0;
u32 D_800D3010;
u32 padHeld;
s16 viewW;
s16 scaleX;
s32 D_800D2FD8;
volatile s32 D_800D3024;           // volatile: see 11D28.h (decision H)
volatile u32 D_800D300C;           // volatile: two loads in one argument list (Menu_RunMainMenu)

/*
================
func_80021390

Installs func_800213D8 as the VSync callback
================
*/
void func_80021390( void )
{
    VSyncCallback( func_800213D8 );
}

/*
================
func_800213B8

Removes the VSync callback
================
*/
void func_800213B8( void )
{
    VSyncCallback( NULL );
}

/*
================
func_800213D8

The VSync callback: takes the horizontal-sync count and counts the VSync, runs the sound timers
(Snd_Tick), counts the play time and, with the settings' screenSaver on, saverIdle up to saverDelay;
unless D_8012D228's flag 0x80 is set, puts the mouse back (flag 0x2) and reads the mouse of each
port whose controller is one (type 0x12), setting flag 0x1
================
*/
void func_800213D8( void )
{
    s32 i;

    D_801322B8.unk_10 = GetRCnt( RCntCNT1 );
    D_801322B8.unk_0++;
    D_801322B8.unk_8++;
    Snd_Tick();
    if ( D_800D2C38 == 0 && !( D_800D2C50 & 0x80000004 ) && gameState.playTime <= 0x14996FE ) {
        gameState.playTime++;
    }
    if ( D_800D2C38 == 0 && !( D_800D2C50 & 0x60000000 ) && gameSettings.screenSaver
         && saverIdle < saverDelay ) {
        saverIdle++;
    }
    if ( D_8012D228.unk_1A & 0x80 ) {
        return;
    }
    if ( D_8012D228.unk_1A & 0x2 ) {
        SetMouse( 1, D_8012D228.unk_0.x, D_8012D228.unk_0.y );
    }
    D_8012D228.unk_1A &= ~0x1;
    for ( i = 0; i < 2; i++ ) {
        if ( D_8012D228.unk_1B[i][0] == 0 && D_8012D228.unk_1B[i][1] == 0x12 ) {
            D_8012D228.unk_1A |= 0x1;
            MouseRead( i, &D_8012D228.unk_0 );
        }
    }
}

/*
================
func_800215B0

Installs func_80021604 as the DrawSync callback
================
*/
void func_800215B0( void )
{
    DrawSyncCallback( func_80021604 );
}

/*
================
func_800215D8
================
*/
void func_800215D8( void )
{
    D_801322B8.unk_18 = GetRCnt( RCntCNT1 );
}

/*
================
func_80021604

The DrawSync callback: takes the horizontal-sync count at the first DrawSync of a frame
================
*/
void func_80021604( void )
{
    if ( D_801322B8.unk_24 == 0 ) {
        D_801322B8.unk_20 = GetRCnt( RCntCNT1 );
    }
}

/*
================
Gfx_SetView

Sets the GTE rotation and translation from view; its scale is D_800C7640 while worldMode bit 0x80
is set
================
*/
void Gfx_SetView( view_t *view )
{
    VECTOR  trans;

    if ( D_800D2C50 & 0x40000000 ) {
        return;
    }
    view->heading = ( view->rot.vz % 4096 ) / 170;
    if ( view->heading < 0 ) {
        view->heading += 24;
    }
    trans.vx = view->trans.vx;
    trans.vy = view->trans.vy;
    trans.vz = view->trans.vz - D_800D2EE8;
    RotMatrix( &view->rot, &view->matrix );
    if ( worldMode & WORLDF_FLYING ) {
        ScaleMatrix( &view->matrix, &D_800C7640 );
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

Gfx_SetView with the view's own scale also on the world map (no D_800C7640)
================
*/
void Gfx_SetViewOwnScale( view_t *view )
{
    VECTOR  trans;

    if ( D_800D2C50 & 0x40000000 ) {
        return;
    }
    view->heading = ( view->rot.vz % 4096 ) / 170;
    if ( view->heading < 0 ) {
        view->heading += 24;
    }
    trans.vx = view->trans.vx;
    trans.vy = view->trans.vy;
    trans.vz = view->trans.vz - D_800D2EE8;
    RotMatrix( &view->rot, &view->matrix );
    ScaleMatrix( &view->matrix, &view->scale );
    TransMatrix( &view->matrix, &trans );
    SetRotMatrix( &view->matrix );
    SetTransMatrix( &view->matrix );
}

/*
================
func_8002184C
================
*/
void func_8002184C( void )
{
    Sys_Init( 0, D_800D2C4F );
    ResetGraph( 0 );
    func_8002298C();
    Sys_InitMouse();
    func_80021390();
    func_800215B0();
    Sys_SetFontPage( 960, 256 );
}

/*
================
func_800218A4
================
*/
void func_800218A4( void )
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
func_80021904
================
*/
void func_80021904( void )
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

/*
================
func_8002198C

Steps the map change, one state per frame: below 0 counts up to 1, then 1-5 load the map (the CD
steps only while D_800D2DD0 bit 2 is set) and 5 sets the field up and ends it at 0
================
*/
void func_8002198C( void )
{
    s32 result;

    if ( D_800D2C38 < 0 ) {
        if ( ++D_800D2C38 == 0 ) {
            D_800D2C38 = 1;
            if ( ( screenFade.mode & 0x7F ) != 1 ) {
                Gfx_StartFade( 0 );
            }
        }
        return;
    }
    switch ( D_800D2C38 ) {
    case 1:
        if ( D_800D2DD0 & 2 ) {
            Fld_SeekMap();
        }
        D_801322B8.unk_8 = 0;
        D_800D2C38++;
        // fall through
    case 2:
        if ( D_800D2DD0 & 2 ) {
            result = Cd_Poll();
        } else {
            result = 0;
        }
        if ( result < 0 ) {
            D_800D2C38 = 1;
        } else if ( result == 0 ) {
            D_800D2C38++;
        }
        break;
    case 3:
        if ( Gfx_IsFading() == 0 ) {
            D_800D2C38++;
        }
        break;
    case 4:
        if ( D_800D2DD0 & 2 ) {
            Snd_PlayMusic( 0x10000 );
            Fld_ReadMap();
            do {
                result = Cd_SectorsLeft();
            } while ( result > 0 );
        } else {
            result = 0;
        }
        if ( result < 0 ) {
            D_800D2C38 = 1;
        } else if ( result == 0 ) {
            D_800D2C38++;
        }
        // fall through
    case 5:
        if ( D_800D2DD0 & 2 ) {
            Snd_PlayMusic( 0x20000 );
            Snd_CloseMapVabs();
            Fld_MoveMap();
            Fld_StartMap();
            Fld_LoadMapImages( 0 );
            Fld_ResetLayerCounts();
            Fld_ResetMapProgram();
        }
        Fld_Init( 0 );
        switch ( D_800D2C5E ) {
        case 1:
            Game_RestoreSave();
            D_800D2C5E = 0;
            Game_SetFlag( 0x1FE );
            break;
        case 2:
            D_800D2C5E = 0;
            break;
        }
        if ( sysFlags & 1 ) {
            Game_SetFlag( 0x1FF );
        } else {
            Game_ClearFlag( 0x1FF );
        }
        if ( demoMode & 1 ) {
            Game_SetFlag( 0x1FD );
        } else {
            Game_ClearFlag( 0x1FD );
        }
        if ( demoMode & 2 ) {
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
        if ( D_800D2DD0 & 2 ) {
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
        D_801322B8.unk_8 = 0;
        D_800D2C38 = 0;
        D_800D2C7C = 0;
        D_800D2DD0 = 0;
        D_800D2DE0 = 0;
        Snd_PlayMusic( 0x2000 );
        Fld_StartActorScript( 0, -1, (fldActor_t *)-1 );
        break;
    }
}

/*
================
func_80021D14

Sets sysFlags bit 0x10 and returns to the setjmp in main
================
*/
void func_80021D14( void )
{
    sysFlags |= 0x10;
    longjmp( mainJmpBuf, 0 );
}

/*
================
main

Copies the setting bytes, sets the system up, then runs one frame per pass until the controllers
return -1 (the reset): clears the OTs of this buffer, runs the field (or the battle), draws into
the OTs, links them into the root OT ot[4] and draws it after the VSync. On the reset, shuts down
and starts MAINMENU (demo build) or resets
================
*/
void main( void )
{
    u_long  *ot[5];                 // guess: 5 (decision F, 10770.h)
    u_long  *root;
    s32     pad;
    s32     state;
    s32     i;

    sysFlags = D_800D2544->unk_0;
    gameState.map = D_800D2544->unk_1;
    sndFlags = D_800D2544->unk_2;
    D_800D2C4F = D_800D2544->unk_3;
    cdAudio = D_800D2544->unk_4;
    debugFlags = D_800D2544->unk_5;
    D_800D2CAB = D_800D2544->unk_6;
    demoMode = D_800D2544->unk_7;
    if ( D_800D2C4F ) {
        gameState.map = 76;
    }
    func_8002184C();
    func_800218A4();
    setjmp( mainJmpBuf );
    func_80021904();
    D_800D2C50 = 0;
    D_800D2C38 = 0;
    D_800D2C7C = 1;
    reloadMap = 0;
    D_800D2DD0 = 0;
    D_800D2DE0 = 1;
    while ( ( pad = Sys_ReadPads() ) != -1 ) {
        if ( D_800D2C38 != 0 ) {
            pad = 0;
        }
        if ( pad != 0 || ( D_800D2C50 & 0x60000002 ) ) {
            saverIdle = 0;
        }
        if ( !( D_800D2C50 & 0x80000000 ) ) {
            D_80104F00.unk_8 ^= 1;
        }
        D_800D3010 = D_800D3014;
        pad = Sys_DebugKeys( pad );
        Fld_RunEncounter();
        if ( D_800D2C50 & 0x40000000 ) {
            ot[0] = D_80117AA0[0][D_80104F00.unk_8];
            ClearOTagR( ot[0], 0x800 );
            ot[1] = D_80115698[0][D_80104F00.unk_8];
            ClearOTagR( ot[1], 0x200 );
            ot[2] = D_80117AA0[1][D_80104F00.unk_8];
            ClearOTagR( ot[2], 0x800 );
            ot[3] = D_80115698[1][D_80104F00.unk_8];
            ClearOTagR( ot[3], 0x200 );
        } else {
            for ( i = 0; i < 4; i += 2 ) {
                if ( D_800D3010 & ( 1 << i ) ) {
                    ot[i] = D_80117AA0[i / 2][D_80104F00.unk_8];
                    ClearOTagR( ot[i], 0x200 );
                }
            }
            for ( i = 1; i < 4; i += 2 ) {
                if ( D_800D3010 & ( 1 << i ) ) {
                    ot[i] = D_80115698[i / 2][D_80104F00.unk_8];
                    ClearOTagR( ot[i], 0x200 );
                }
            }
        }
        root = D_80117A48[D_80104F00.unk_8];
        ot[4] = root;
        ClearOTagR( root, 10 );
        func_8002198C();
        Snd_StepXaTracks();
        func_80022E0C( D_80104F00.unk_8 );
        Gfx_ClearVramQueue();
        func_80054A9C();
        Menu_BeginFrame();
        Fld_ClearQuadLists();
        Gfx_SetView( &fldView );
        if ( !( D_800D2C50 & 0x60000000 ) && saverIdle >= saverDelay ) {
            Menu_EnterScreen( 13, 0, 0 );
        }
        if ( !( D_800D2C50 & 0x80000000 ) ) {
            if ( D_800D2C50 & 0x4000000 ) {
                Btl_Frame( pad );
                Btl_Draw( ot, D_80104F00.unk_8 );
                Btl_DrawWipe( root, D_80104F00.unk_8 );
            } else {
                Menu_StepCursorPattern();
                state = D_800D2C7C;
                if ( state != 0 ) {
                    if ( state == 1 ) {
                        if ( D_800D2C4F == 0 ) {
                            if ( ( padHeld & 0x40 ) || ( sysFlags & 0x10 ) ) {
                                Menu_EnterOverlayScreen( 9, 0, 0 );
                            }
                            sysFlags &= ~0x10;
                        }
                        D_800D2C7C++;
                    } else if ( state == 2 ) {
                        rand();
                        if ( !( D_800D2C50 & 0x20000000 ) ) {
                            if ( D_800D2C5E == 1 ) {
                                gameState.map = Game_GetSavedMap();
                            }
                            if ( D_800D2C5E == 2 ) {
                                D_800D2DE0 = 1;
                                gameState.map = charStarts[D_800D2CA8].map;
                            }
                            if ( D_800D2C5E == 3 ) {
                                D_800D2C7C = 0;
                            } else {
                                Fld_ShowLayers( 0 );
                                D_800D2C38 = 1;
                                D_800D2DD0 = 3;
                                D_800D2C7C++;
                            }
                        }
                    }
                } else if ( D_800D2C38 < 4 ) {
                    if ( worldMode ) {
                        D_800D2FD8 = ( ( ( gameState.leader->body.x
                                           - gameState.player->layer->scrollX ) & FLD_WORLD_MASK )
                                       - viewW / 2 ) * scaleX;
                    } else {
                        D_800D2FD8 = ( gameState.leader->body.x
                                       - gameState.player->layer->scrollX
                                       - viewW / 2 ) * scaleX;
                    }
                    Fld_StepTileAnims();
                    Gfx_StepClutAnims();
                    pad = Fld_RunScript( pad );
                    pad = Menu_RunMainMenu( pad );
                    pad = Menu_RunPartyMenu( pad );
                    Btl_RunMenu( pad );
                    func_80022E0C( D_80104F00.unk_8 );
                    pad = Fld_PlayerFrame( pad );
                    encountersOn = Fld_GetRect( currentRect )->encounters;
                    pad = Fld_UpdateLayers( pad );
                    pad = Fld_RunActors( pad );
                    pad = Btl_Frame( pad );
                    Fld_AddLayers( ot, D_80104F00.unk_8 );
                    Fld_RunDrawActors( ot[1], D_80104F00.unk_8 );
                    Fld_Frame( ot, D_80104F00.unk_8 );
                    Btl_Draw( ot, D_80104F00.unk_8 );
                    Fld_RunMapProgram( ot, D_80104F00.unk_8 );
                }
                Menu_SortWindows();
                Menu_TypeText();
                Menu_StepSprites();
                Menu_ScreenInput( pad );
                Menu_StepPanels();
                Gfx_AddMouseCursor( root + 1, D_80104F00.unk_8 );
                Menu_DrawScreen( ot, D_80104F00.unk_8 );
                Menu_DrawTextBoxes( root + 1, D_80104F00.unk_8 );
                Menu_DrawSprites( root + 1, D_80104F00.unk_8 );
                Menu_DrawWindows( root + 1, D_80104F00.unk_8 );
                Fld_AddQuadLists( ot, D_80104F00.unk_8 );
                func_80066BB4( root + 1, D_80104F00.unk_8 );
                Fld_DrawPlaceName( root + 1, D_80104F00.unk_8 );
            }
        }
        Gfx_RunFades( root + 1, D_80104F00.unk_8 );
        Gfx_AddScreenArea( root + 3, D_80104F00.unk_8 );
        Gfx_AddDrawArea( root + 8, D_80104F00.unk_8 );
        if ( D_800D2C50 & 0x40000000 ) {
            AddPrims( root + 7, ot[0] + 0x7FF, ot[0] );
            AddPrims( root + 6, ot[1] + 0x1FF, ot[1] );
            AddPrims( root + 5, ot[2] + 0x7FF, ot[2] );
            AddPrims( root + 4, ot[3] + 0x1FF, ot[3] );
        } else {
            for ( i = 0; i < 4; i++ ) {
                if ( D_800D3010 & ( 1 << i ) ) {
                    AddPrims( root + 6 - i, ot[i] + 0x1FF, ot[i] );
                }
            }
        }
        func_80022684( root, D_80114E40[D_80104F00.unk_8] );
        func_800215D8();
        DrawSync( 0 );
        D_801322B8.unk_24 = 1;
        Sys_LzStepStream();
        Gfx_RunVramQueue();
        VSync( D_800D3024 );
        Sys_DrawMeter( root, D_80104F00.unk_8 );
        Sys_ResetMeter();
        func_80022EE0( root + 9, D_80104F00.unk_8 );
        Fld_StepViewMotion();
        D_800D300C = D_801322B8.unk_8 ? D_801322B8.unk_8 : 1;
        D_801322B8.unk_8 = 0;
        D_801322B8.unk_24 = 0;
        DrawOTag( root + 9 );
    }
    Snd_CloseVabs();
    func_800213B8();
    if ( demoMode & 0x2 ) {
        ResetGraph( 3 );
        Sys_Quit( 0, D_800D2C4F );
        _96_init();
        LoadExec( "cdrom:\\MAINMENU.;1", 0x801FFFF0, 0 );
    } else {
        Sys_ExecOpening();
    }
}

/*
================
func_80022684

While sysFlags has 0x22: prints the debug line (the position at gameState.leader, the
actor's id) over the whole screen, then the overlays of Btl_PrintCamera and func_800A72C0
================
*/
void func_80022684( u_long *ot, void *prim )
{
    fldPlace_t          *pos;
    gameState_t         *game;
    u8                  id;
    RECT                rect;

    game = &gameState;
    pos = game->leader;
    if ( sysFlags & 0x22 ) {
        if ( !( D_800D2C50 & 0x60000000 ) ) {
            id = 0;
            if ( pos->touched != 0 ) {
                id = Fld_GetActor( pos->touched - 1 )->def->kind;
            }
            prim = Sys_Print( 0, 12, ot, prim, "%2d (%04X,%04X)%2d %3d(%3d)\n",
                                  worldMode ? worldRegion : currentRect, pos->body.x, pos->body.z,
                                  game->player->dir, pos->touched, id );
            setRECT( &rect, 0, D_80104F00.unk_8 * gameSettings.screenH, gameSettings.screenW,
                     gameSettings.screenH );
            SetDrawArea( prim, &rect );
            AddPrim( ot, prim );
        }
        prim = Btl_PrintCamera( ot, prim );
        func_800A72C0( ot, prim );
    }
}
