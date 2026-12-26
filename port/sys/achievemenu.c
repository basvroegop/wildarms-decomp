// achievemenu.c -- two pages about achievements (achieve.c): "Achievements", the list and nothing else, which the main menu's icon opens too,
//                  and "RetroAchievements" in the settings: on and off, and who is logged in
//
// Nothing here waits for the server: a question goes on its way, and the page shows what has come of it.
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "port.h"
#include "../include/controller.h"
#include "setmenu.h"
#include "achieve.h"
#include "net.h"
#include "typing.h"

#define VISIBLE         8                       // of the first window, as on the other pages
#define HELP_Y          ( LIST_Y + VISIBLE * ROW_H + 16 + 4 )
#define TEXT_LETTERS    37                      // of a line
#define VALUE_X         152

typedef enum { ROW_SWITCH, ROW_LOG_IN, ROW_LOG_OUT, ROW_BACK, ROWS } rowKind_t;

static enum { MAIN, NAME, PASSWORD, LIST } view;
static rowKind_t    rows[ROWS];
static int          rowCount, row;
static int          sure;                       // "Log out" has been picked once

static char         name[40], password[130];

static const achieveOne_t   *list;
static int                  listCount, listRow, listTop;

/* ===== "RetroAchievements" ===== */

static void MakeRows( void )
{
    rowKind_t       at = rowCount ? rows[row] : ROW_SWITCH;
    achieveLook_t   look;
    int             i;

    Achieve_Look( &look );
    rowCount = 0;
    rows[rowCount++] = ROW_SWITCH;
    if ( achievements && look.state == ACHIEVE_OUT ) {
        rows[rowCount++] = ROW_LOG_IN;
    }
    if ( achievements && *look.name ) {
        rows[rowCount++] = ROW_LOG_OUT;
    }
    rows[rowCount++] = ROW_BACK;
    for ( i = row = 0; i < rowCount; i++ ) {
        row = rows[i] == at ? i : row;
    }
}

static int SettingNumber( void )
{
    int i;

    for ( i = 0; Settings_Get( i )->value != &achievements; i++ ) {
    }
    return i;
}

void AchieveMenu_Open( int isList )
{
    view = isList ? LIST : MAIN;
    rowCount = sure = 0;
    listCount = listRow = listTop = 0;
    if ( isList ) {
        listCount = Achieve_List( &list );
    } else {
        MakeRows();
    }
}

static int PressMain( unsigned pressed )
{
    int by = pressed & BUTTON_UP ? -1 : pressed & BUTTON_DOWN ? 1 : 0;

    MakeRows();
    if ( pressed & BUTTON_CIRCLE || ( pressed & BUTTON_CROSS && rows[row] == ROW_BACK ) ) {
        return STATES_BACK;
    }
    if ( by ) {
        row = ( row + by + rowCount ) % rowCount;
        sure = 0;
        Sound_Blip( TONE_MOVE );
        return STATES_STAY;
    }
    if ( rows[row] == ROW_SWITCH && pressed & ( BUTTON_LEFT | BUTTON_RIGHT | BUTTON_CROSS ) ) {
        Settings_Set( SettingNumber(), !achievements );
        Sound_Blip( TONE_CHANGE );
        return STATES_STAY;
    }
    if ( !( pressed & BUTTON_CROSS ) ) {
        return STATES_STAY;
    }
    Sound_Blip( TONE_CHANGE );
    if ( rows[row] == ROW_LOG_IN ) {
        view = NAME;
        Typing_Open( "Your name at RetroAchievements", name, sizeof( name ), 0, "Next" );
    } else if ( rows[row] == ROW_LOG_OUT ) {
        if ( sure ) {
            Achieve_LogOut();
        }
        sure = !sure;
    }
    return STATES_STAY;
}

static void PressTyping( unsigned pressed )
{
    int does = Typing_Press( pressed );

    if ( does == TYPING_GOES_ON ) {
        return;
    }
    Typing_Close();
    if ( view == NAME && does == TYPING_DONE ) {
        view = PASSWORD;
        Typing_Open( "The password. It is not kept.", password, sizeof( password ), 1, "Log in" );
        return;
    }
    if ( view == PASSWORD && does == TYPING_DONE ) {
        Achieve_LogIn( name, password );
    }
    if ( view == PASSWORD && does == TYPING_BACK ) {
        view = NAME;
        Typing_Open( "Your name at RetroAchievements", name, sizeof( name ), 0, "Next" );
    } else {
        view = MAIN;
    }
    Net_Wipe( password, sizeof( password ) );
}

/* ===== "Achievements" ===== */

#define LIST_ROWS       6
#define DETAILS_Y       ( LIST_Y + LIST_ROWS * ROW_H + 16 + 4 )
#define DETAIL_LINES    4

static int PressList( unsigned pressed )
{
    int to = listRow;

    if ( pressed & BUTTON_CIRCLE ) {
        return STATES_BACK;
    }
    if ( !listCount ) {                         // the server may have answered since
        listCount = Achieve_List( &list );
        return STATES_STAY;
    }
    if ( pressed & ( BUTTON_UP | BUTTON_DOWN ) ) {
        to = ( to + ( pressed & BUTTON_UP ? -1 : 1 ) + listCount ) % listCount;
    } else if ( pressed & ( BUTTON_LEFT | BUTTON_RIGHT | BUTTON_L1 | BUTTON_R1 ) ) {
        to = SetMenu_PageJump( to, pressed & ( BUTTON_LEFT | BUTTON_L1 ) ? -1 : 1, listCount, LIST_ROWS );
    } else {
        return STATES_STAY;
    }
    listRow = to;
    listTop = listRow < listTop ? listRow : listRow >= listTop + LIST_ROWS ? listRow - LIST_ROWS + 1 : listTop;
    Sound_Blip( TONE_MOVE );
    return STATES_STAY;
}

// STATES_STAY or STATES_BACK, as the page of the save states.
int AchieveMenu_Press( unsigned pressed )
{
    if ( view == MAIN ) {
        return PressMain( pressed );
    }
    if ( view == LIST ) {
        return PressList( pressed );
    }
    PressTyping( pressed );
    return STATES_STAY;
}

// The menu closes, maybe in the middle of a line.
void AchieveMenu_Close( void )
{
    if ( view == NAME || view == PASSWORD ) {
        Typing_Close();
    }
    Net_Wipe( password, sizeof( password ) );
    view = MAIN;
}

/* ===== Drawing ===== */

static void WriteState( const achieveLook_t *look, char *text, int size )
{
    switch ( look->state ) {
    case ACHIEVE_OUT:
        snprintf( text, size, "%s", look->problem ? look->problem : "Nobody is logged in." );
        break;
    case ACHIEVE_ASKS:
        snprintf( text, size, "The server is asked." );
        break;
    case ACHIEVE_AWAY:
        snprintf( text, size, "The server cannot be reached now. It is asked again by itself." );
        break;
    case ACHIEVE_UNKNOWN:
        snprintf( text, size, "The server does not know this disc." );
        break;
    case ACHIEVE_IN:
        snprintf( text, size, "%d of %d earned, %d of %d points", look->earned, look->count, look->pointsEarned, look->points );
        break;
    }
}

static void DrawState( const achieveLook_t *look )
{
    char    text[100] = "", more[40];
    int     y = LIST_Y + 11 + 5 * ROW_H - 4;

    if ( !achievements ) {
        return;
    }
    WriteState( look, text, sizeof( text ) );
    if ( *look->name ) {
        snprintf( more, sizeof( more ), "Logged in as %.20s", look->name );
        SetMenu_DrawText( LIST_X + 14, y, WHITE, more );
        y += 13;
    }
    SetMenu_DrawLines( LIST_X + 14, y, 2, TEXT_LETTERS, text );
    if ( look->waits ) {
        SetMenu_DrawText( LIST_X + 14, y + 13, WHITE, "Not everything has been sent yet." );
    }
}

static void DrawMain( int frame )
{
    static const char *const names[ROWS] = { "RetroAchievements", "Log in", "Log out", "Back" };
    static const char *const help[ROWS][2] = {
        { "What you achieve counts for your", "account at retroachievements.org." },
        { "With the name and the password that", "you have there." },
        { "This computer forgets your name. What", "has not been sent is lost." },
        { "Back to where you came from.", "" }
    };
    static const char *const givenHelp[2] = { "The command line sets this. A change", "here lasts until the next start." };
    const char *const   *lines;
    achieveLook_t       look;
    int                 i;

    MakeRows();
    Achieve_Look( &look );
    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, VISIBLE * ROW_H + 16 );
    SetMenu_DrawCursor( LIST_X + 8, LIST_Y + 10 + row * ROW_H, LIST_W - 16, frame );
    for ( i = 0; i < rowCount; i++ ) {
        int y = LIST_Y + 11 + i * ROW_H;

        SetMenu_DrawText( LIST_X + 14, y, WHITE, names[rows[i]] );
        if ( rows[i] == ROW_SWITCH ) {
            const char *value = achievements ? "On" : "Off";

            SetMenu_DrawText( LIST_X + VALUE_X, y, WHITE, value );
            if ( i == row ) {
                SetMenu_DrawText( LIST_X + VALUE_X - 10, y, WHITE, "<" );
                SetMenu_DrawText( LIST_X + VALUE_X + strlen( value ) * MENU_LETTER_STEP + 3, y, WHITE, ">" );
            }
        } else if ( i == row && sure ) {
            SetMenu_DrawText( LIST_X + VALUE_X, y, WHITE, "Press again" );
        }
    }
    DrawState( &look );
    lines = rows[row] == ROW_SWITCH && Settings_IsGiven( SettingNumber() ) ? givenHelp : help[rows[row]];
    SetMenu_DrawWindow( LIST_X, HELP_Y, LIST_W, 40 );
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 8, WHITE, lines[0] );
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 21, WHITE, lines[1] );
}

static void DrawTyping( int frame )
{
    Typing_Draw( frame );
    SetMenu_DrawWindow( LIST_X, HELP_Y, LIST_W, 40 );
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 8, WHITE, "Pick the letters, or type them on a" );
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 21, WHITE, Actions_Number( SYMBOL_START ) ? "keyboard. START goes on." : "keyboard." );
}

// Why there is no list, and where to go for one.
static void DrawNoList( void )
{
    achieveLook_t   look;
    char            text[100] = "";
    int             isOut;

    Achieve_Look( &look );
    isOut = !achievements || look.state == ACHIEVE_OUT;
    if ( !achievements ) {
        snprintf( text, sizeof( text ), "RetroAchievements are switched off." );
    } else {
        WriteState( &look, text, sizeof( text ) );
    }
    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, LIST_ROWS * ROW_H + 16 );
    SetMenu_DrawLines( LIST_X + 14, LIST_Y + 11, 3, TEXT_LETTERS, text );
    if ( isOut ) {
        SetMenu_DrawLines( LIST_X + 14, LIST_Y + 11 + 3 * 13, 3, TEXT_LETTERS,
                           "You switch them on and log in at \"RetroAchievements\", in the settings (Options, Settings)." );
    }
}

static void DrawList( int frame )
{
    const achieveOne_t  *one = &list[listRow];
    char                text[60];
    time_t              at;
    int                 earned = 0, i;

    if ( !listCount ) {
        DrawNoList();
        return;
    }
    at = one->earnedAt;
    for ( i = 0; i < listCount; i++ ) {
        earned += list[i].isEarned != 0;
    }
    snprintf( text, sizeof( text ), "%d of %d earned", earned, listCount );
    SetMenu_DrawText( LIST_X + LIST_W - 14 - strlen( text ) * MENU_LETTER_STEP, 12, WHITE, text );
    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, LIST_ROWS * ROW_H + 16 );
    SetMenu_DrawCursor( LIST_X + 8, LIST_Y + 10 + ( listRow - listTop ) * ROW_H, LIST_W - 16, frame );
    for ( i = listTop; i < listCount && i < listTop + LIST_ROWS; i++ ) {
        int y = LIST_Y + 11 + ( i - listTop ) * ROW_H;

        snprintf( text, sizeof( text ), strlen( list[i].title ) > 33 ? "%.31s.." : "%s", list[i].title );
        SetMenu_DrawText( LIST_X + 14, y, list[i].isEarned ? HEADING_COLOUR : list[i].isUnsupported ? GREY : WHITE, text );
        snprintf( text, sizeof( text ), "%d", list[i].points );
        SetMenu_DrawText( LIST_X + LIST_W - 14 - strlen( text ) * MENU_LETTER_STEP, y, WHITE, text );
    }
    if ( listTop > 0 ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + 3, 1 );
    }
    if ( listTop + LIST_ROWS < listCount ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + LIST_ROWS * ROW_H + 9, 0 );
    }
    SetMenu_DrawWindow( LIST_X, DETAILS_Y, LIST_W, DETAIL_LINES * 13 + 18 );
    i = snprintf( text, sizeof( text ), "(%d)", one->points );
    if ( one->isEarned && at ) {
        strftime( text + i, sizeof( text ) - i, " Earned %d %b %Y", localtime( &at ) );
    } else if ( one->isEarned || one->isUnsupported || *one->progress ) {
        snprintf( text + i, sizeof( text ) - i, " %s", one->isEarned ? "Earned" : one->isUnsupported ? "Not possible here" : one->progress );
    }
    SetMenu_DrawText( LIST_X + 10, DETAILS_Y + 8, HEADING_COLOUR, text );
    SetMenu_DrawLines( LIST_X + 10, DETAILS_Y + 21, DETAIL_LINES - 1, TEXT_LETTERS, one->text );
}

void AchieveMenu_Draw( int frame )
{
    if ( view == LIST ) {
        DrawList( frame );
    } else if ( view == MAIN ) {
        DrawMain( frame );
    } else {
        DrawTyping( frame );
    }
}
