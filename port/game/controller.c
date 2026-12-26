// controller.c -- the game's "Controller Config." with four rows more: the buttons of the speed (fast forward, and in battles theirs), of the
// maps, and of quick save and quick load
//
// The screen is src/main/menu_controller.c's, and works as it does there. It is written again here, as the rows need room: they
// stand below "Dash", the window is that much higher and a little wider, and the places for the buttons lie further to the right.
// (The linker leads the calls here: WRAPPED in port/Makefile.)
//
// The rule for all rows is the screen's: a button has one meaning. Whoever gives it to another row takes it from the first, which gets
// the old one of the other row instead. Only "Dash" shares with the game's own five, and not with the port's; and
// "Quick save" shares with "Quick load": such a button saves when it is pressed, and loads when it is held. The port's rows
// take buttons the game does not know as well, such as the sticks pressed; the game's rows do not.
//
// The game's rows go where they always went, into its table of actions and with that into the save. The others are settings of the
// port (forward.c, minimap.c, quicksave.c).
#include "common.h"
#include "main/main.h"
#include "controller.h"
#include "state.h"

#define PORT_ROWS       4

enum {                                          // the game's first, CTRLROW_MENU to CTRLROW_DASH
    ROW_PORTS = CTRLROW_DASH + 1,
    ROW_SPEED = ROW_PORTS,
    ROW_MAP,
    ROW_SAVE,
    ROW_LOAD,
    ROW_RESET = ROW_PORTS + PORT_ROWS,
    ROW_EXIT,
    ROW_COUNT
};

#define PANEL_X         36                      // the game's: 48, 40, 224 x 160
#define PANEL_Y         10
#define PANEL_W         248
#define PANEL_H         211
#define COLUMN_X        104                     // 80
#define COLUMN_W        64
#define ROW_Y( row )    ( ( row ) * 13 + ( ( row ) >= ROW_RESET ? 39 : 32 ) )

#define COLOUR_DIM      6
#define NUMBER_GAME     12                      // the last button the game knows; L3 and R3 are among them, but it has no picture of them
#define IS_GAMES( n )   ( ( n ) <= NUMBER_GAME && ( n ) != 10 && ( n ) != 11 )

s32         controllerOpen = 0;
static s32  buttons[ROW_RESET][2];              // by number, 0 none

static const struct {
    char        *text;
    int         *buttons;                       // the two, by number
    const int   *on[2];                         // both 0: what they are for is off in the settings; NULL: it never is
} portRows[PORT_ROWS] = {
    { "Speed", speedButtons },
    { "Map", mapButtons, { &largeMap, &smallMap } },
    { "Quick save", quickSaveButtons },
    { "Quick load", quickLoadButtons },
};

/* ===== Pictures ===== */

#define MOST_TILES      1000
#define SYMBOL_H        12
#define SYMBOL_W        40

static TILE tiles[2][MOST_TILES];
static TILE lastTile[2];                        // nothing to see: what the game draws next points at it, whatever the symbols look like
static s32  tileCount;

// A button without a picture on the disc: dots beside each other of one colour are one rectangle.
static void DrawExtra( u_long *ot, s32 buf, s32 number, s32 x, s32 y )
{
    static u8   picture[SYMBOL_H][SYMBOL_W];
    STATE_OUT( "used at once", picture );
    u16         colours[16];
    s32         w, i, j, from, colour;
    TILE        *tile;

    w = Buttons_DrawExtra( number, picture );
    ButtonArt_Colours( colours );
    x += gameSettings.screenX + screenPanel.rect.x + ( 48 - w ) / 2;
    y += gameSettings.screenY + screenPanel.rect.y;
    for ( j = 0; j < SYMBOL_H; j++ ) {
        for ( from = 0; from < w; from = i ) {
            for ( i = from + 1; i < w && picture[j][i] == picture[j][from]; i++ ) {
            }
            if ( picture[j][from] == 0 || tileCount == MOST_TILES ) {
                continue;
            }
            tile = &tiles[buf][tileCount++];
            colour = colours[picture[j][from]];
            SetTile( tile );
            setRGB0( tile, ( colour & 31 ) * 8 * screenPanel.bright / 128, ( colour >> 5 & 31 ) * 8 * screenPanel.bright / 128,
                     ( colour >> 10 & 31 ) * 8 * screenPanel.bright / 128 );
            setXY0( tile, x + from, y + j );
            setWH( tile, i - from, 1 );
            AddPrim( ot, tile );
        }
    }
}

static s32 IsOff( s32 row )
{
    return portRows[row].on[0] && !*portRows[row].on[0] && !*portRows[row].on[1];
}

void __wrap_Menu_DrawController( u_long *ot, s32 buf )
{
    s32     n, i, j, x, colour;

    Menu_SetDrawTarget( ot, &screenPanel );
    textSpacing.advance = -7;
    Menu_Printf( 8, 8, textColour, 0, controllerTexts[CTRLTEXT_TITLE] );
    for ( i = 0; i < ROW_COUNT; i++ ) {
        if ( i >= ROW_RESET ) {
            Menu_Printf( COLUMN_X, ROW_Y( i ), textColour, 0, controllerTexts[CTRLTEXT_RESET + i - ROW_RESET] );
            continue;
        }
        colour = i >= ROW_PORTS && IsOff( i - ROW_PORTS ) ? COLOUR_DIM : textColour;
        Menu_Printf( 16, ROW_Y( i ), colour, 0,
                     i >= ROW_PORTS ? portRows[i - ROW_PORTS].text : controllerTexts[CTRLTEXT_ACTIONS + i] );
        for ( j = 0; j < 2; j++ ) {
            x = j * COLUMN_W + COLUMN_X;
            Menu_Printf( x, ROW_Y( i ), colour, 0, controllerTexts[CTRLTEXT_OPEN] );
            Menu_Printf( x + 56, ROW_Y( i ), colour, 0, controllerTexts[CTRLTEXT_CLOSE] );
        }
    }
    for ( j = 0; j < 2; j++ ) {
        Menu_Printf( j * COLUMN_W + COLUMN_X + 2, 20, textColour, 0, controllerTexts[CTRLTEXT_OPTIONS + j] );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    tileCount = 0;
    for ( i = 0; i < ROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            x = j * COLUMN_W + COLUMN_X + 8;
            n = buttons[i][j] - 1;
            if ( n < 0 ) {
                continue;
            }
            if ( IS_GAMES( n + 1 ) ) {
                Menu_DrawSprt( x + ( 48 - buttonGlyphs[n].w ) / 2, ROW_Y( i ), buttonGlyphs[n].w, buttonGlyphs[n].h,
                               buttonGlyphs[n].x, buttonGlyphs[n].y, 0x3D0, 0x10C );
            } else {
                DrawExtra( ot, buf, n + 1, x, ROW_Y( i ) );
            }
        }
    }
    SetTile( &lastTile[buf] );
    AddPrim( ot, &lastTile[buf] );
    Menu_SetTPage( 0x380, 0x100 );
    if ( controllerRow < ROW_COUNT ) {
        Menu_DrawCursor( COLUMN_X + controllerCol * COLUMN_W, ROW_Y( controllerRow ), controllerRow >= ROW_RESET ? 36 : 64, 12, 2 );
    }
    Menu_DrawPanel( &screenPanel, ot, buf, 0 );
}

/* ===== The screen ===== */

// Whether two rows may have the same button.
static s32 MayShare( s32 row, s32 other )
{
    return ( row == CTRLROW_DASH && other < CTRLROW_DASH ) || ( other == CTRLROW_DASH && row < CTRLROW_DASH )
           || ( row == ROW_SAVE && other == ROW_LOAD ) || ( row == ROW_LOAD && other == ROW_SAVE );
}

// Whether one of these rows has the button of another one, from the first to before the last, and may not.
static s32 IsDouble( s32 row, s32 col, s32 first, s32 last )
{
    s32     i, j;

    for ( i = first; i < last; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            if ( i != row && !MayShare( row, i ) && buttons[i][j] == buttons[row][col] ) {
                return 1;
            }
        }
    }
    return 0;
}

static void ClearDouble( s32 row, s32 first, s32 last )
{
    s32     j;

    for ( j = 0; j < 2; j++ ) {
        if ( IsDouble( row, j, first, last ) ) {
            buttons[row][j] = 0;
        }
    }
}

void __wrap_Menu_OpenController( void )
{
    s32     i, j;

    screenPanelRect.x = PANEL_X;
    screenPanelRect.y = PANEL_Y;
    screenPanelRect.w = PANEL_W;
    screenPanelRect.h = PANEL_H;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_INSTANT );
    controllerCol = 0;
    controllerRow = ROW_COUNT;                  // until the first input
    controllerOpen = 1;
    Forward_FoundButton();                      // an old one
    for ( i = 0; i < ROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            buttons[i][j] = i >= ROW_PORTS ? portRows[i - ROW_PORTS].buttons[j]
                                          : Menu_GetButtonNumber( padActionMasks[controllerActions[i]][j] );
        }
    }
    // An older settings.txt may give the map a button that the speed has by itself now, or both of them one of the later rows'. It stays theirs.
    ClearDouble( ROW_SPEED, ROW_MAP, ROW_MAP + 1 );
    ClearDouble( ROW_SAVE, ROW_SPEED, ROW_SAVE );
    ClearDouble( ROW_LOAD, ROW_SPEED, ROW_SAVE );
}

static void Give( s32 button )
{
    s32     i, j, old;

    if ( controllerRow < ROW_PORTS && !IS_GAMES( button ) ) {
        Snd_Play( 3 );
        return;
    }
    Snd_Play( 1 );
    old = buttons[controllerRow][controllerCol];
    if ( old == button ) {
        buttons[controllerRow][controllerCol] = 0;
        return;
    }
    for ( i = 0; i < ROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            if ( buttons[i][j] == button && !MayShare( controllerRow, i ) ) {
                buttons[i][j] = i >= ROW_PORTS || IS_GAMES( old ) ? old : 0;
            }
        }
    }
    buttons[controllerRow][controllerCol] = button;
    for ( i = ROW_PORTS; i < ROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            if ( controllerRow < ROW_PORTS && IsDouble( i, j, 0, ROW_PORTS ) ) {
                buttons[i][j] = 0;              // the old one is still that of "Dash", or of the action it shares with
            } else if ( i != controllerRow && buttons[i][j] == old && IsDouble( i, j, ROW_PORTS, ROW_RESET ) ) {
                buttons[i][j] = 0;              // and here of the other one of the two that share
            }
        }
    }
}

static void Reset( void )
{
    s32     i, j;

    for ( i = 0; i < ROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            buttons[i][j] = i >= ROW_PORTS ? Settings_Default( &portRows[i - ROW_PORTS].buttons[j] )
                                          : Menu_GetButtonNumber( controllerDefaults[i][j] );
        }
    }
}

// Whether every action has a button; then they are in force.
static s32 Keep( void )
{
    s32     i, j;

    for ( i = 0; i < ROW_PORTS; i++ ) {
        if ( buttons[i][0] == 0 && buttons[i][1] == 0 ) {
            return 0;
        }
    }
    for ( i = 0; i < ROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            if ( i >= ROW_PORTS ) {
                portRows[i - ROW_PORTS].buttons[j] = buttons[i][j];
            } else {
                padActionMasks[controllerActions[i]][j] = buttons[i][j] != 0 ? 1 << ( buttons[i][j] - 1 ) : 0;
            }
        }
    }
    return 1;
}

static void Move( s16 *at, s32 by, s32 last )
{
    if ( *at + by >= 0 && *at + by <= last ) {
        *at += by;
        Snd_Play( 0 );
    }
}

void __wrap_Menu_ControllerInput( s32 pad )
{
    s32     found;

    found = Forward_FoundButton();
    if ( controllerRow == ROW_COUNT ) {
        controllerRow = ROW_EXIT;
        return;
    }
    if ( pad & 0x4000 ) {
        Move( &controllerRow, -1, ROW_EXIT );
    }
    if ( pad & 0x8000 ) {
        Move( &controllerRow, 1, ROW_EXIT );
        if ( controllerRow >= ROW_RESET ) {
            controllerCol = 0;
        }
    }
    if ( pad & 0x10000 ) {
        Move( &controllerCol, -1, 1 );
    }
    if ( ( pad & 0x20000 ) && controllerRow < ROW_RESET ) {
        Move( &controllerCol, 1, 1 );
    }
    if ( controllerRow < ROW_RESET ) {
        if ( padPressed != 0 && padPressed < 0x1000 ) {
            Give( Menu_GetButtonNumber( padPressed ) );
        } else if ( found != 0 ) {
            Give( found );
        }
        return;
    }
    if ( controllerRow == ROW_RESET ) {
        if ( pad & 0x200000 ) {
            Snd_Play( 1 );
            Reset();
        }
    } else if ( pad & 0x280000 ) {
        if ( pad & 0x200000 && !Keep() ) {
            Snd_Play( 3 );
            return;
        }
        Snd_Play( pad & 0x200000 ? 1 : 2 );
        controllerOpen = 0;
        Menu_LeaveScreen();
    }
}

/* ===== For the port's rows ===== */

// The bytes of the controller's sixteen bits, which the game has the other way round.
static u32 Turned( u32 bits )
{
    return ( bits & 0xFF ) << 8 | ( bits >> 8 & 0xFF );
}

u32 Controller_Needs( u32 wanted )
{
    u32     needed, bits;
    s32     i;

    needed = 0;
    for ( i = 0; i < ROW_PORTS; i++ ) {
        bits = Turned( padActionMasks[controllerActions[i]][0] | padActionMasks[controllerActions[i]][1] );
        if ( ( bits & ~wanted ) == 0 ) {
            needed |= bits;
        }
    }
    return needed;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, controllerOpen );
STATE_PART( 4, buttons );                       // 1 had two rows for fast forward, 2 one more for the speed of battles, 3 no quick save
STATE_OUT( "primitives: made for each picture", tiles, lastTile, tileCount );
