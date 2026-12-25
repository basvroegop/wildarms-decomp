// achievemenu.c -- the page "Achievements" of the settings menu: RetroAchievements on and off, who is logged in, and the list of them (achieve.c)
//
// Nothing here waits for the server: a question goes on its way, and the page shows what has come of it.
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "port.h"
#include "setmenu.h"
#include "achieve.h"
#include "net.h"
#include "typing.h"

#define VISIBLE         8                       // of the first window, as on the other pages
#define HELP_Y          ( LIST_Y + VISIBLE * ROW_H + 16 + 4 )
#define TEXT_LETTERS    37                      // of a line
#define VALUE_X         152

typedef enum { ROW_SWITCH, ROW_LOG_IN, ROW_LIST, ROW_LOG_OUT, ROW_BACK, ROWS } rowKind_t;

static enum { MAIN, NAME, PASSWORD, LIST } view;
static rowKind_t    rows[ROWS];
static int          rowCount, row;
static int          sure;                       // "Log out" has been picked once
static int          isLoggingIn;                // from here: the cursor goes to the list when it has worked

static char         name[40], password[130];

static const achieveOne_t   *list;
static int                  listCount, listRow, listTop;

/* ===== The first view ===== */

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
    if ( achievements && look.state == ACHIEVE_IN ) {
        rows[rowCount++] = ROW_LIST;
        at = isLoggingIn ? ROW_LIST : at;
    }
    if ( look.state != ACHIEVE_ASKS ) {
        isLoggingIn = 0;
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

void AchieveMenu_Open( void )
{
    view = MAIN;
    rowCount = sure = 0;
    MakeRows();
}

static void OpenList( void )
{
    listCount = Achieve_List( &list );
    listRow = listTop = 0;
    if ( listCount ) {
        view = LIST;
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
    } else if ( rows[row] == ROW_LIST ) {
        OpenList();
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
        isLoggingIn = 1;
    }
    if ( view == PASSWORD && does == TYPING_BACK ) {
        view = NAME;
        Typing_Open( "Your name at RetroAchievements", name, sizeof( name ), 0, "Next" );
    } else {
        view = MAIN;
    }
    Net_Wipe( password, sizeof( password ) );
}

/* ===== The list ===== */

#define LIST_ROWS       6
#define DETAILS_Y       ( LIST_Y + LIST_ROWS * ROW_H + 16 + 4 )
#define DETAIL_LINES    4

static void PressList( unsigned pressed )
{
    int to = listRow;

    if ( pressed & BUTTON_CIRCLE ) {
        view = MAIN;
        Sound_Blip( TONE_CHANGE );
        return;
    }
    if ( pressed & ( BUTTON_UP | BUTTON_DOWN ) ) {
        to = ( to + ( pressed & BUTTON_UP ? -1 : 1 ) + listCount ) % listCount;
    } else if ( pressed & BUTTON_L1 ) {
        to = to < LIST_ROWS ? 0 : to - LIST_ROWS;
    } else if ( pressed & BUTTON_R1 ) {
        to = to + LIST_ROWS >= listCount ? listCount - 1 : to + LIST_ROWS;
    } else {
        return;
    }
    listRow = to;
    listTop = listRow < listTop ? listRow : listRow >= listTop + LIST_ROWS ? listRow - LIST_ROWS + 1 : listTop;
    Sound_Blip( TONE_MOVE );
}

// STATES_STAY or STATES_BACK, as the page of the save states.
int AchieveMenu_Press( unsigned pressed )
{
    if ( view == MAIN ) {
        return PressMain( pressed );
    }
    if ( view == LIST ) {
        PressList( pressed );
    } else {
        PressTyping( pressed );
    }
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

// Lines of a text, broken between its words; what does not fit ends in dots.
static void DrawLines( int x, int y, int lines, const char *text )
{
    char part[TEXT_LETTERS + 1];

    for ( ; lines && *text; lines--, y += 13 ) {
        int length = strlen( text ), all = length;

        if ( length > TEXT_LETTERS ) {
            for ( length = TEXT_LETTERS; length > 0 && text[length] != ' '; length-- ) {
            }
            length = length ? length : TEXT_LETTERS;
        }
        memcpy( part, text, length );
        part[length] = 0;
        if ( lines == 1 && length < all ) {
            strcpy( &part[length > TEXT_LETTERS - 2 ? TEXT_LETTERS - 2 : length], ".." );
        }
        SetMenu_DrawText( x, y, WHITE, part );
        text += length;
        text += *text == ' ';
    }
}

static void DrawState( const achieveLook_t *look )
{
    char    text[100] = "", more[40];
    int     y = LIST_Y + 11 + 5 * ROW_H - 4;

    if ( !achievements ) {
        return;
    }
    switch ( look->state ) {
    case ACHIEVE_OUT:
        snprintf( text, sizeof( text ), "%s", look->problem ? look->problem : "Nobody is logged in." );
        break;
    case ACHIEVE_ASKS:
        snprintf( text, sizeof( text ), "The server is asked." );
        break;
    case ACHIEVE_AWAY:
        snprintf( text, sizeof( text ), "The server cannot be reached now. It is asked again by itself." );
        break;
    case ACHIEVE_UNKNOWN:
        snprintf( text, sizeof( text ), "The server does not know this disc." );
        break;
    case ACHIEVE_IN:
        snprintf( text, sizeof( text ), "%d of %d earned, %d of %d points", look->earned, look->count, look->pointsEarned, look->points );
        break;
    }
    if ( *look->name ) {
        snprintf( more, sizeof( more ), "Logged in as %.20s", look->name );
        SetMenu_DrawText( LIST_X + 14, y, WHITE, more );
        y += 13;
    }
    DrawLines( LIST_X + 14, y, 2, text );
    if ( look->waits ) {
        SetMenu_DrawText( LIST_X + 14, y + 13, WHITE, "Not everything has been sent yet." );
    }
}

static void DrawMain( int frame )
{
    static const char *const names[ROWS] = { "RetroAchievements", "Log in", "List of achievements", "Log out", "Back" };
    static const char *const help[ROWS][2] = {
        { "What you achieve counts for your", "account at retroachievements.org." },
        { "With the name and the password that", "you have there." },
        { "What there is to earn, and what you", "have earned." },
        { "This computer forgets your name. What", "has not been sent is lost." },
        { "Back to the other settings.", "" }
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
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 8, WHITE, "START goes on, circle goes back," );
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 21, WHITE, "square erases. Or use a keyboard." );
}

static void DrawList( int frame )
{
    const achieveOne_t  *one = &list[listRow];
    char                text[60];
    time_t              at = one->earnedAt;
    int                 i;

    snprintf( text, sizeof( text ), "%d of %d", listRow + 1, listCount );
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
    i = snprintf( text, sizeof( text ), "%d point%s", one->points, one->points == 1 ? "" : "s" );
    if ( one->isEarned && at ) {
        strftime( text + i, sizeof( text ) - i, ", earned %d %b %Y", localtime( &at ) );
    } else if ( one->isEarned || one->isUnsupported || *one->progress ) {
        snprintf( text + i, sizeof( text ) - i, ", %s", one->isEarned ? "earned" : one->isUnsupported ? "not possible here" : one->progress );
    }
    SetMenu_DrawText( LIST_X + 10, DETAILS_Y + 8, HEADING_COLOUR, text );
    DrawLines( LIST_X + 10, DETAILS_Y + 21, DETAIL_LINES - 1, one->text );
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
