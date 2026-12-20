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
unk800D2554_t   D_800D2554 = { 8, 10 };
s32             D_800D2558 = 1;
s32             D_800D255C = 6;
char            D_800D2560[] = "";
char            *D_800D2564 = D_800D2560;
char            D_800D2568[] = ".BIN";
char            D_800D2570[] = ".ADR";
char            D_800D2578[] = ".OVR";

s16 D_800D2C38;                     /* .sbss commons: this unit reaches them through $gp */
s32 D_800D2C50;
u8  D_800D2C4E;
u8  D_800D2C4F;
s32 D_800D2EE8;
s32 D_800D2F58;
u8  D_800D2FB4;
s16 D_800D2FB6;
s16 D_800D2FC0;
u8  D_800D2C7A;
u8  D_800D2C7B;
u8  D_800D2C5C;
u8  D_800D2CAB;
u8  D_800D2C86;
u8  D_800D2C7C;
u8  D_800D2C68;
s16 D_800D2D50;
u8  D_800D2DD0;
u8  D_800D2DE0;
u32 D_800D3010;
u32 D_800D3018;
s16 D_800D3064;
s16 D_800D2C48;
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
(func_80063804), counts the play time and, with the settings' unk_3, D_800D2F58 up to D_800D2F5C;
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
    func_80063804();
    if ( D_800D2C38 == 0 && !( D_800D2C50 & 0x80000004 ) && D_80133DD8.unk_0 <= 0x14996FE ) {
        D_80133DD8.unk_0++;
    }
    if ( D_800D2C38 == 0 && !( D_800D2C50 & 0x60000000 ) && D_80134268.unk_3
         && D_800D2F58 < D_800D2F5C ) {
        D_800D2F58++;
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

Sets the GTE rotation and translation from view; its scale is D_800C7640 while D_800D2FB4 bit 0x80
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
    if ( D_800D2FB4 & WORLDF_FLYING ) {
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
    func_800227EC( 0, D_800D2C4F );
    ResetGraph( 0 );
    func_8002298C();
    func_800255C0();
    func_80021390();
    func_800215B0();
    func_800646E0( 960, 256 );
}

/*
================
func_800218A4
================
*/
void func_800218A4( void )
{
    func_80023220();
    func_80023754();
    func_80023A28();
    func_80023C3C();
    func_80023FA8();
    func_80062924();
    func_8002423C();
    func_80062EF8();
    func_80066330();
}

/*
================
func_80021904
================
*/
void func_80021904( void )
{
    func_8002B510();
    Menu_InitPanelPrims();
    Menu_InitPrimPools();
    Menu_InitTextBox();
    Menu_ClearWindows();
    Menu_ClearSprites();
    Menu_InitMainMenu();
    func_80090A9C();
    func_800A6548();
    func_80067698();
    func_80026938();
    func_80030058();
    func_8004BF6C();
    func_8002DAC4();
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
            if ( ( D_8012D0B0.unk_0 & 0x7F ) != 1 ) {
                func_8002DB64( 0 );
            }
        }
        return;
    }
    switch ( D_800D2C38 ) {
    case 1:
        if ( D_800D2DD0 & 2 ) {
            func_8002425C();
        }
        D_801322B8.unk_8 = 0;
        D_800D2C38++;
        // fall through
    case 2:
        if ( D_800D2DD0 & 2 ) {
            result = func_80023314();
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
        if ( func_8002DCCC() == 0 ) {
            D_800D2C38++;
        }
        break;
    case 4:
        if ( D_800D2DD0 & 2 ) {
            func_80063B00( 0x10000 );
            func_800242AC();
            do {
                result = func_8002338C();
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
            func_80063B00( 0x20000 );
            func_80062E5C();
            func_800246CC();
            func_8004BD4C();
            func_800247AC( 0 );
            func_8002B670();
            func_8002FAA8();
        }
        Fld_Init( 0 );
        switch ( D_800D2C5E ) {
        case 1:
            func_800A73A0();
            D_800D2C5E = 0;
            func_80050DC0( 0x1FE );
            break;
        case 2:
            D_800D2C5E = 0;
            break;
        }
        if ( D_800D2C4E & 1 ) {
            func_80050DC0( 0x1FF );
        } else {
            func_80050E04( 0x1FF );
        }
        if ( D_800D2C86 & 1 ) {
            func_80050DC0( 0x1FD );
        } else {
            func_80050E04( 0x1FD );
        }
        if ( D_800D2C86 & 2 ) {
            func_80050DC0( 0x1FC );
        } else {
            func_80050E04( 0x1FC );
        }
        if ( D_800D2C86 != 0 ) {
            D_800D2D50 = 9;
        } else {
            D_800D2D50 = 98;
        }
        func_8003000C();
        Fld_Init( 1 );
        func_8004A9F8();
        if ( D_800D2DD0 & 2 ) {
            func_800248B8();
            func_800248CC();
        }
        Fld_InitLayers();
        Fld_PlaceActors();
        func_8003E324( 0 );
        func_8002F250();
        func_8002F8F4();
        func_8002F878();
        func_800652D4();
        Fld_ShowLayers( 1 );
        if ( D_8012D0B0.unk_0 <= 256 ) {
            func_8002DB64( 1 );
        }
        D_801322B8.unk_8 = 0;
        D_800D2C38 = 0;
        D_800D2C7C = 0;
        D_800D2DD0 = 0;
        D_800D2DE0 = 0;
        func_80063B00( 0x2000 );
        func_800500F4( 0, -1, (UnkActor_8003ADE8 *)-1 );
        break;
    }
}

/*
================
func_80021D14

Sets D_800D2C4E bit 0x10 and returns to the setjmp in main
================
*/
void func_80021D14( void )
{
    D_800D2C4E |= 0x10;
    longjmp( D_8012CBE8, 0 );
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

    D_800D2C4E = D_800D2544->unk_0;
    D_80133DD8.unk_6 = D_800D2544->unk_1;
    D_800D2C7A = D_800D2544->unk_2;
    D_800D2C4F = D_800D2544->unk_3;
    D_800D2C7B = D_800D2544->unk_4;
    D_800D2C5C = D_800D2544->unk_5;
    D_800D2CAB = D_800D2544->unk_6;
    D_800D2C86 = D_800D2544->unk_7;
    if ( D_800D2C4F ) {
        D_80133DD8.unk_6 = 76;
    }
    func_8002184C();
    func_800218A4();
    setjmp( D_8012CBE8 );
    func_80021904();
    D_800D2C50 = 0;
    D_800D2C38 = 0;
    D_800D2C7C = 1;
    D_800D2C68 = 0;
    D_800D2DD0 = 0;
    D_800D2DE0 = 1;
    while ( ( pad = func_800258F4() ) != -1 ) {
        if ( D_800D2C38 != 0 ) {
            pad = 0;
        }
        if ( pad != 0 || ( D_800D2C50 & 0x60000002 ) ) {
            D_800D2F58 = 0;
        }
        if ( !( D_800D2C50 & 0x80000000 ) ) {
            D_80104F00.unk_8 ^= 1;
        }
        D_800D3010 = D_800D3014;
        pad = func_80066800( pad );
        func_800653E0();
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
        func_80063A84();
        func_80022E0C( D_80104F00.unk_8 );
        func_8002EF2C();
        func_80054A9C();
        Menu_BeginFrame();
        func_8002B7AC();
        Gfx_SetView( &D_8012CD38 );
        if ( !( D_800D2C50 & 0x60000000 ) && D_800D2F58 >= D_800D2F5C ) {
            func_800A67B0( 13, 0, 0 );
        }
        if ( !( D_800D2C50 & 0x80000000 ) ) {
            if ( D_800D2C50 & 0x4000000 ) {
                func_80068F20( pad );
                func_80069128( ot, D_80104F00.unk_8 );
                func_80065B20( root, D_80104F00.unk_8 );
            } else {
                func_8002F388();
                state = D_800D2C7C;
                if ( state != 0 ) {
                    if ( state == 1 ) {
                        if ( D_800D2C4F == 0 ) {
                            if ( ( D_800D3018 & 0x40 ) || ( D_800D2C4E & 0x10 ) ) {
                                func_80025130( 9, 0, 0 );
                            }
                            D_800D2C4E &= ~0x10;
                        }
                        D_800D2C7C++;
                    } else if ( state == 2 ) {
                        rand();
                        if ( !( D_800D2C50 & 0x20000000 ) ) {
                            if ( D_800D2C5E == 1 ) {
                                D_80133DD8.unk_6 = func_800A7910();
                            }
                            if ( D_800D2C5E == 2 ) {
                                D_800D2DE0 = 1;
                                D_80133DD8.unk_6 = D_80011A94[D_800D2CA8].unk_0;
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
                    if ( D_800D2FB4 ) {
                        D_800D2FD8 = ( ( ( D_80133DD8.unk_408->unk_0.unk_4
                                           - D_80133DD8.unk_410->unk_24->scrollX ) & FLD_WORLD_MASK )
                                       - D_800D3064 / 2 ) * D_800D2C48;
                    } else {
                        D_800D2FD8 = ( D_80133DD8.unk_408->unk_0.unk_4
                                       - D_80133DD8.unk_410->unk_24->scrollX
                                       - D_800D3064 / 2 ) * D_800D2C48;
                    }
                    func_8002F42C();
                    func_8002F934();
                    pad = func_80050464( pad );
                    pad = Menu_RunMainMenu( pad );
                    pad = func_80059A3C( pad );
                    func_80090C0C( pad );
                    func_80022E0C( D_80104F00.unk_8 );
                    pad = func_80038778( pad );
                    D_800D2C94 = Fld_GetRect( D_800D2FC0 )->unk_19;
                    pad = Fld_UpdateLayers( pad );
                    pad = Fld_RunActors( pad );
                    pad = func_80068F20( pad );
                    Fld_AddLayers( ot, D_80104F00.unk_8 );
                    Fld_RunDrawActors( ot[1], D_80104F00.unk_8 );
                    Fld_Frame( ot, D_80104F00.unk_8 );
                    func_80069128( ot, D_80104F00.unk_8 );
                    func_8002FD50( ot, D_80104F00.unk_8 );
                }
                Menu_SortWindows();
                Menu_TypeText();
                Menu_StepSprites();
                func_800A6FB0( pad );
                Menu_StepPanels();
                func_80026538( root + 1, D_80104F00.unk_8 );
                func_800A7128( ot, D_80104F00.unk_8 );
                Menu_DrawTextBoxes( root + 1, D_80104F00.unk_8 );
                Menu_DrawSprites( root + 1, D_80104F00.unk_8 );
                Menu_DrawWindows( root + 1, D_80104F00.unk_8 );
                func_8002D518( ot, D_80104F00.unk_8 );
                func_80066BB4( root + 1, D_80104F00.unk_8 );
                func_8002EC48( root + 1, D_80104F00.unk_8 );
            }
        }
        func_8002DCFC( root + 1, D_80104F00.unk_8 );
        func_8002EBBC( root + 3, D_80104F00.unk_8 );
        func_8002E9D8( root + 8, D_80104F00.unk_8 );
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
        func_80065010();
        func_8002EFC0();
        VSync( D_800D3024 );
        func_8006656C( root, D_80104F00.unk_8 );
        func_800667CC();
        func_80022EE0( root + 9, D_80104F00.unk_8 );
        Fld_StepViewMotion();
        D_800D300C = D_801322B8.unk_8 ? D_801322B8.unk_8 : 1;
        D_801322B8.unk_8 = 0;
        D_801322B8.unk_24 = 0;
        DrawOTag( root + 9 );
    }
    func_80062FE4();
    func_800213B8();
    if ( D_800D2C86 & 0x2 ) {
        ResetGraph( 3 );
        func_80022878( 0, D_800D2C4F );
        _96_init();
        LoadExec( "cdrom:\\MAINMENU.;1", 0x801FFFF0, 0 );
    } else {
        func_80024F48();
    }
}

/*
================
func_80022684

While D_800D2C4E has 0x22: prints the debug line (the position at D_80133DD8.unk_408, the
actor's id) over the whole screen, then the overlays of func_8006BE7C and func_800A72C0
================
*/
void func_80022684( u_long *ot, void *prim )
{
    unk80133EBC_t       *pos;
    unkGame_t           *game;
    u8                  id;
    RECT                rect;

    game = &D_80133DD8;
    pos = game->unk_408;
    if ( D_800D2C4E & 0x22 ) {
        if ( !( D_800D2C50 & 0x60000000 ) ) {
            id = 0;
            if ( pos->unk_28 != 0 ) {
                id = Fld_GetActor( pos->unk_28 - 1 )->unk_4->unk_A;
            }
            prim = func_800647A0( 0, 12, ot, prim, "%2d (%04X,%04X)%2d %3d(%3d)\n",
                                  D_800D2FB4 ? D_800D2FB6 : D_800D2FC0, pos->unk_0.unk_4, pos->unk_0.unk_8,
                                  game->unk_410->unk_0, pos->unk_28, id );
            setRECT( &rect, 0, D_80104F00.unk_8 * D_80134268.screenH, D_80134268.screenW, D_80134268.screenH );
            SetDrawArea( prim, &rect );
            AddPrim( ot, prim );
        }
        prim = func_8006BE7C( ot, prim );
        func_800A72C0( ot, prim );
    }
}
