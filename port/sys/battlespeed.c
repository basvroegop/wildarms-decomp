// battlespeed.c -- the option "Battle Speed": a battle at two or three times its speed, its menus and messages as fast as ever
//
// A battle goes faster in the way of fast forward (forward.c): its vertical blanks come sooner (clock.c), and the game notices nothing. So each
// battle goes as it would have gone, frame by frame. The music and the sound effects have a clock of their own and sound as always.
// What the player has to choose or to read keeps its pace; port/game/battlepace.c says when that is. When fast forward is on
// too, the faster of the two counts, in the menus as well.
//
// At twice the speed a battle has 60 pictures a second by itself, so the pictures between of the option "60 fps" are left out (middle.c) and
// come back whenever the pace is the usual one.
//
// A button goes to the next speed, in a battle only: L3, or F on the keyboard, and "Controller Config." has a row for others. It changes
// the setting, so the next battle has that speed too. L3 with R3 opens the port's menu, so a stick counts when it is let go without the
// other. What fast forward or the map has as well, is theirs: in an older settings.txt it can be L3.
//
// The sign with the speed stands where fast forward's does, in a battle, and not over a window.
#include "port.h"
#include "../include/battlepace.h"
#include "../include/controller.h"
#include "../include/enemies.h"
#include "../include/state.h"

#define SPEEDS          3
#define SIGN_STAYS      75                              // vertical blanks, after a change to the usual speed

int             battleSpeed;                            // 0: as the game was made, 1: twice, 2: three times as fast
int             battleSpeedButtons[2] = { NUMBER_L3, NUMBERS - 1 };     // F

static int      pace;                                   // BattlePace_Now, at the last vertical blank
static int      signTime;

/* ===== The button ===== */

static unsigned before;                                 // held at the last look
static unsigned sticks;                                 // pressed since both were free

static unsigned Own( void )
{
    unsigned    own = 0;
    int         i, number;

    for ( i = 0; i < 2; i++ ) {
        number = battleSpeedButtons[i];
        if ( number != forwardButtons[0][0] && number != forwardButtons[0][1] && number != forwardButtons[1][0]
             && number != forwardButtons[1][1] && number != mapButtons[0] && number != mapButtons[1] ) {
            own |= Input_ButtonOf( number );
        }
    }
    return own & ~Controller_Needs( ( own | Forward_Taken() ) & GAME_BUTTONS );
}

static void NextSpeed( void )
{
    battleSpeed = ( battleSpeed + 1 ) % SPEEDS;
    signTime = SIGN_STAYS;
    Log_Print( LOG_SYS, "battle speed: %d x", battleSpeed + 1 );
}

// The buttons now, on the game's thread; without those it keeps from the game.
unsigned BattleSpeed_Look( unsigned held )
{
    unsigned own, pressed = held & ~before;

    before = held;
    if ( pace == PACE_NONE || rushing || setMenuOpen || controllerOpen || ( held & TO_TITLE ) == TO_TITLE ) {
        sticks = 0;
        return held;
    }
    own = Own();
    if ( pressed & own & ~BOTH_STICKS ) {
        NextSpeed();
    }
    if ( pressed & BOTH_STICKS ) {
        sticks |= held & BOTH_STICKS;
    } else if ( !( held & BOTH_STICKS ) ) {
        if ( sticks != BOTH_STICKS && sticks & own ) {
            NextSpeed();
        }
        sticks = 0;
    }
    return held & ~own;
}

/* ===== The speed ===== */

// For the next vertical blank.
int BattleSpeed_Now( void )
{
    pace = Program_IsPlayed() ? BattlePace_Now() : PACE_NONE;
    signTime -= signTime > 0;
    return pace == PACE_FASTER ? battleSpeed + 1 : 1;
}

/* ===== The sign ===== */

#define DIGIT_W         5                               // of the console's dots
#define GLYPH_H         9

static const unsigned char digits[SPEEDS][GLYPH_H] = {
    { 0x04, 0x0C, 0x14, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1F },
    { 0x0E, 0x11, 0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F },
    { 0x0E, 0x11, 0x01, 0x01, 0x06, 0x01, 0x01, 0x11, 0x0E },
};
static const unsigned char times[GLYPH_H] = { 0, 0, 0, 0, 0x11, 0x0A, 0x04, 0x0A, 0x11 };

static int IsWhite( int x, int y )
{
    if ( y < 1 || y > GLYPH_H ) {
        return 0;
    }
    if ( x >= 1 && x <= DIGIT_W ) {
        return digits[battleSpeed][y - 1] >> ( DIGIT_W - x ) & 1;
    }
    return x > DIGIT_W + 1 && x <= 2 * DIGIT_W + 1 && ( times[y - 1] >> ( 2 * DIGIT_W + 1 - x ) & 1 );
}

static int coverNext, coverReady, coverShown;           // a window is in its place: in the game's picture, the one before, on the screen

static void Look( void )
{
    cover_t covers[COVERS_MOST];
    int     x, count, i;

    coverReady = coverNext;
    coverNext = 0;
    if ( ( !battleSpeed && !signTime ) || !Program_IsPlayed() || BattlePace_Now() == PACE_NONE ) {
        return;
    }
    x = Forward_SignLeft( 320 + 2 * wideBy ) - wideBy;
    count = Enemies_Covers( covers, wideBy );
    for ( i = 0; i < count; i++ ) {
        coverNext |= covers[i].x0 < x + SIGN_W && covers[i].x1 > x && covers[i].y0 < SIGN_TOP + SIGN_H && covers[i].y1 > SIGN_TOP;
    }
}

// The game waits for the screen.
void BattleSpeed_Frame( void )
{
    Port_Apart( Look );
}

// The screen gets the picture of the frame before.
void BattleSpeed_NextPicture( void )
{
    coverShown = coverReady;
}

// Into one row of a picture for the screen, as Forward_DrawSign, whose place it has when that is not there.
void BattleSpeed_DrawSign( unsigned *dots, int row, int w, int h, int more, int by )
{
    if ( pace != PACE_NONE && ( battleSpeed || signTime ) && !coverShown ) {
        Forward_DrawInCorner( IsWhite, dots, row, w, h, more, by );
    }
}

STATE_OUT( "settings", battleSpeed, battleSpeedButtons );
STATE_OUT( "of this moment, looked at again at each vertical blank", pace, signTime, coverNext, coverReady, coverShown );
STATE_OUT( "of the buttons that are held now", before, sticks );
