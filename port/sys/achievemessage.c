// achievemessage.c -- what the achievements have to say (achieve.c): a heading and some words, for some seconds over the picture on its way to
// the screen, as fast forward's sign is. The game knows nothing of it.
//
// They come one after another. The time of one begins with the first picture that has it, so nothing is missed behind the settings menu or in
// the dark before a battle.
//
// Its place is one where nothing else is. In a battle that is below the line with the names of the skills; while the battle's menu is open
// its windows are everywhere, and the message rests until the turn begins. Elsewhere it is at the top, beside the small map and
// fast forward's sign, which have the corners.
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "../include/moment.h"
#include "achieve.h"

#define MOST            6                               // that wait
#define LINES           4                               // the heading and three
#define LINE_LETTERS    27                              // so that it fits beside the small map
#define BLANKS          300                             // that one stays

#define EDGE            5
#define LINE_STEP       12
#define BOX_W           ( LINE_LETTERS * MENU_LETTER_STEP + 2 * EDGE )
#define BOX_H           ( LINES * LINE_STEP + 2 * EDGE )
#define TOP             18                              // of 240 lines, below the edge that a television hides
#define TOP_IN_BATTLE   62
#define SIDE            24                              // room for the sign

#define GROUND          0x181828
#define FRAME           0xA0A0A0

static char     lines[MOST][LINES][LINE_LETTERS + 1];
static int      first, count;
static int      left, last;                             // the first one: how long it stays, 0: it has not been drawn; the blank at the last look
static int      wasShown;                               // in the last picture

static unsigned box[BOX_H * BOX_W];                     // the first one, drawn
static int      boxW, boxH;

// The words of a text over the lines below the heading.
static void Break( char to[LINES][LINE_LETTERS + 1], const char *text )
{
    int i;

    for ( i = 1; i < LINES; i++ ) {
        int length = strlen( text ), all = length;

        if ( length > LINE_LETTERS ) {
            for ( length = LINE_LETTERS; length > 0 && text[length] != ' '; length-- ) {
            }
            length = length ? length : LINE_LETTERS;
        }
        memcpy( to[i], text, length );
        to[i][length] = 0;
        if ( i == LINES - 1 && length < all ) {
            strcpy( &to[i][length > LINE_LETTERS - 2 ? LINE_LETTERS - 2 : length], ".." );
        }
        text += length;
        text += *text == ' ';
    }
}

void AchieveMessage_Say( const char *heading, const char *text )
{
    int at;

    if ( count == MOST ) {
        count--;                                        // the last one gives way
    }
    at = ( first + count++ ) % MOST;
    snprintf( lines[at][0], sizeof( lines[at][0] ), "%s", heading );
    Break( lines[at], text );
}

void AchieveMessage_Forget( void )
{
    count = left = 0;
}

static void MakeBox( void )
{
    int i, x, y, longest = 0, used = 0;

    for ( i = 0; i < LINES; i++ ) {
        int length = strlen( lines[first][i] );

        longest = length > longest ? length : longest;
        used = length ? i + 1 : used;
    }
    boxW = longest * MENU_LETTER_STEP + 2 * EDGE;
    boxH = used * LINE_STEP + 2 * EDGE;
    for ( y = 0; y < boxH; y++ ) {
        for ( x = 0; x < boxW; x++ ) {
            box[y * BOX_W + x] = x == 0 || y == 0 || x == boxW - 1 || y == boxH - 1 ? FRAME : GROUND;
        }
    }
    for ( i = 0; i < used; i++ ) {
        SetMenu_WriteIn( box, BOX_W, BOX_H, ( boxW - (int)strlen( lines[first][i] ) * MENU_LETTER_STEP ) / 2, EDGE + i * LINE_STEP, 1,
                         i == 0 ? LETTERS_DONE : LETTERS_WHITE, lines[first][i] );
    }
}

static int IsShown( void )
{
    return count > 0 && !Screen_ShowsFilm() && Program_IsPlayed() && Moment_MessageRoom() != ROOM_NONE;
}

// Lets the time go by. Whether the next one has its turn.
static int Step( void )
{
    int now = Clock_HostVBlanks(), passed = now - last;

    last = now;
    if ( !left || !IsShown() ) {
        return 0;
    }
    left -= passed;
    if ( left > 0 ) {
        return 0;
    }
    left = 0;
    first = ( first + 1 ) % MOST;
    count--;
    return 1;
}

int AchieveMessage_HasChanged( void )
{
    int was = wasShown, isNext = Step();

    wasShown = IsShown();
    return wasShown != was || isNext;
}

// The rows come from the top down.
void AchieveMessage_Draw( unsigned *dots, int row, int w, int h, int more, int by )
{
    int across = by * ( w - more > 320 ? 2 : 1 ), down = by * ( h > 256 ? 2 : 1 ), wide = w * by / across, inBattle, x, y, at;

    if ( row == 0 ) {
        Step();
    }
    if ( !IsShown() ) {
        return;
    }
    if ( !left ) {
        MakeBox();
        left = BLANKS;
    }
    inBattle = Moment_MessageRoom() == ROOM_IN_BATTLE;
    y = row / down - ( ( inBattle ? TOP_IN_BATTLE : TOP ) - ( 240 - h * by / down ) / 2 );
    if ( y < 0 || y >= boxH ) {
        return;
    }
    at = inBattle ? ( wide - boxW ) / 2 : smallMap == SMALLMAP_UPPER_LEFT ? wide - SIDE - boxW
       : smallMap == SMALLMAP_UPPER_RIGHT ? SIDE : ( wide - boxW ) / 2;
    for ( x = 0; x < boxW * across; x++ ) {
        dots[at * across + x] = box[y * BOX_W + x / across];
    }
}
