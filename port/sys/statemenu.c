// statemenu.c -- the page "Save states" of the settings menu: keeping the game as it is, and going on from there
//
// The first line keeps a new one. Below it are those that are there, the newest first, each with a picture and what a player wants to know of it.
// One that is picked can be gone on from, written over or thrown away; the last two ask once more. A state is made here while the menu is
// open: the game stands still at the very moment that it was opened. Going on from one closes the menu, and the game's loop takes it up
// (state.c), from the title as well.
//
// The memory cards have no part in this: their saves are as they were, whatever is kept or taken up here.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "port.h"
#include "setmenu.h"
#include "statefile.h"

#define VISIBLE         8
#define NAMES_W         172                     // of the window with the names
#define LOOK_X          ( LIST_X + NAMES_W + 2 )
#define LOOK_W          ( LIST_W - NAMES_W - 2 )
#define PICTURE_W       98                      // as it is drawn; the file has it twice as fine
#define PICTURE_H       73
#define HELP_Y          ( LIST_Y + VISIBLE * ROW_H + 16 + 4 )

static stateFile_t  files[STATE_FILES];         // the newest first
static int          count;

static int          row, top;                   // 0 is "New state", and then come the files
static int          isPicked;                   // the file under the cursor is, and "choice" is in the list for it
static enum { GO_ON, WRITE_OVER, THROW_AWAY, BACK, CHOICES } choice;
static int          sure;                       // it has been asked once
static const char   *cannot;                    // why there can be no state of now
static stateFile_t  ofNow;                      // what the file of one would show
static unsigned char pictureNow[PICTURE_W * 2 * PICTURE_H * 2 * 3];
static const char   *said[2];                   // instead of the line of help, until the next press

static stateBody_t  body;                       // the one that is taken up

static int IsNewer( const void *a, const void *b )
{
    const stateFile_t *one = a, *other = b;

    if ( one->number && other->number && one->keptAt != other->keptAt ) {
        return one->keptAt < other->keptAt ? 1 : -1;
    }
    return !one->number - !other->number ? !one->number - !other->number : other->number - one->number;
}

static void LookAtFiles( void )
{
    int i;

    for ( i = count = 0; i < STATE_FILES; i++ ) {
        StateFile_Look( i + 1, &files[i] );
        count += files[i].number != 0;
    }
    qsort( files, STATE_FILES, sizeof( *files ), IsNewer );
}

static void GoTo( int to )
{
    row = to;
    top = row < top ? row : row >= top + VISIBLE ? row - VISIBLE + 1 : top;
    top = top > count + 1 - VISIBLE ? count + 1 - VISIBLE : top;
    top = top < 0 ? 0 : top;
}

void StateMenu_Open( void )
{
    LookAtFiles();
    cannot = !*StateFiles_Folder() ? "There is no folder for them." : State_CannotKeep();
    top = isPicked = sure = 0;
    row = cannot && count > 0;                  // on the title a player wants to go on from the last one
    said[0] = NULL;
    memset( &ofNow, 0, sizeof( ofNow ) );
    if ( !cannot ) {
        ofNow.keptAt = time( NULL );
        Moment_Read( &ofNow.moment );
        SetMenu_ReadPicture( pictureNow, PICTURE_W * 2, PICTURE_H * 2 );
        ofNow.picture = pictureNow;
        ofNow.pictureW = PICTURE_W * 2;
        ofNow.pictureH = PICTURE_H * 2;
    }
}

static void Say( const char *one, const char *two )
{
    said[0] = one;
    said[1] = two ? two : "";
    if ( two ) {
        Log_Always( "states: %s %s", one, two );
    }
}

static void Write( int number )
{
    const char  *wrong;
    int         i;

    State_KeepIn( &body );
    wrong = StateFile_Write( number, &body, pictureNow, PICTURE_W * 2, PICTURE_H * 2 );
    LookAtFiles();
    isPicked = 0;
    if ( wrong ) {
        Say( "It cannot be kept:", wrong );
        GoTo( row );
        return;
    }
    for ( i = 0; i < count && files[i].number != number; i++ ) {
    }
    GoTo( i < count ? i + 1 : 0 );
    Say( "Kept. The saves on the memory card are", NULL );
    said[1] = "as they were.";
}

static void Done( const char *wrong )
{
    if ( wrong ) {
        Log_Always( "states: not taken up: %s", wrong );
    }
}

/* ===== What a press does ===== */

static int CanDo( int what )
{
    const char *wrong = files[row - 1].wrong;

    return what == GO_ON ? !wrong : what == WRITE_OVER ? !cannot : 1;
}

static int PressChoice( void )
{
    const stateFile_t   *file = &files[row - 1];
    const char          *wrong;

    if ( !CanDo( choice ) ) {
        Sound_Blip( TONE_NO );
        return STATES_STAY;
    }
    Sound_Blip( TONE_CHANGE );
    if ( choice == BACK ) {
        isPicked = 0;
        return STATES_STAY;
    }
    if ( choice == GO_ON && ( sure || !file->otherMods ) ) {
        wrong = StateFile_Read( file->number, &body );
        if ( wrong ) {
            Say( "It cannot be taken up:", wrong );
            return STATES_STAY;
        }
        Log_Always( "states: state %d is taken up", file->number );
        State_AskTake( &body, Done );
        return STATES_DONE;
    }
    sure = !sure;
    if ( sure ) {                               // the question comes, or it has been answered
        return STATES_STAY;
    }
    if ( choice == WRITE_OVER ) {
        Write( file->number );
        return STATES_STAY;
    }
    wrong = StateFile_Remove( file->number );
    LookAtFiles();
    isPicked = 0;
    GoTo( row > count ? count : row );
    if ( wrong ) {
        Say( "It cannot be thrown away:", wrong );
    }
    return STATES_STAY;
}

int StateMenu_Press( unsigned pressed )
{
    int by = pressed & BUTTON_UP ? -1 : pressed & BUTTON_DOWN ? 1 : 0;

    if ( pressed ) {
        said[0] = NULL;
    }
    if ( pressed & BUTTON_CIRCLE ) {
        if ( !isPicked ) {
            return STATES_BACK;
        }
        isPicked = sure = 0;
        Sound_Blip( TONE_CHANGE );
    } else if ( by && isPicked ) {
        choice = ( choice + by + CHOICES ) % CHOICES;
        sure = 0;
        Sound_Blip( TONE_MOVE );
    } else if ( by ) {
        GoTo( ( row + by + count + 1 ) % ( count + 1 ) );
        Sound_Blip( TONE_MOVE );
    } else if ( pressed & BUTTON_CROSS && isPicked ) {
        return PressChoice();
    } else if ( pressed & BUTTON_CROSS && row > 0 ) {
        isPicked = 1;
        sure = 0;
        choice = files[row - 1].wrong ? THROW_AWAY : GO_ON;
        Sound_Blip( TONE_CHANGE );
    } else if ( pressed & BUTTON_CROSS ) {
        int number = cannot ? 0 : StateFiles_Free();

        Sound_Blip( number ? TONE_CHANGE : TONE_NO );
        if ( number ) {
            Write( number );
        }
    }
    return STATES_STAY;
}

/* ===== Drawing ===== */

static const char *NameOf( const stateFile_t *file )
{
    static char name[32];

    if ( file->moment.place[0] ) {
        return file->moment.place;
    }
    snprintf( name, sizeof( name ), "State %d", file->number );
    return name;
}

static void DrawFile( const stateFile_t *file )
{
    const moment_t  *moment = &file->moment;
    int             x = LOOK_X + 8, y = LIST_Y + 8 + PICTURE_H + 4, i, at;
    time_t          keptAt = file->keptAt;
    char            text[40];

    if ( !file->picture || !file->pictureW || !file->pictureH ) {
        return;
    }
    SetMenu_DrawPicture( x, LIST_Y + 8, PICTURE_W, PICTURE_H, file->picture, file->pictureW, file->pictureH );
    snprintf( text, sizeof( text ), "Played %d:%02d", moment->seconds / 3600, moment->seconds / 60 % 60 );
    SetMenu_DrawText( x, y, WHITE, text );
    at = snprintf( text, sizeof( text ), "Level" );
    for ( i = 0; i < 3; i++ ) {
        if ( moment->levels[i] ) {
            at += snprintf( text + at, sizeof( text ) - at, " %d", moment->levels[i] );
        }
    }
    SetMenu_DrawText( x, y + 13, WHITE, text );
    snprintf( text, sizeof( text ), "%d Gella", moment->gella );
    SetMenu_DrawText( x, y + 26, WHITE, moment->inBattle ? "In a battle" : text );
    strftime( text, sizeof( text ), "%d %b %H:%M", localtime( &keptAt ) );
    SetMenu_DrawText( x, y + 39, WHITE, text );
}

static void DrawHelp( void )
{
    static const char *const    choices[CHOICES][2] = {
        [GO_ON] = { "The game goes on from there. What you", "have not kept is lost." },
        [WRITE_OVER] = { "The game as it is now takes the place", "of this state." },
        [THROW_AWAY] = { "This state is gone then.", "" },
        [BACK] = { "Back to the list.", "" }
    };
    const char                  *one = "Keeps the game as it is at this moment.", *two = "You can go back to it at any time.";

    if ( said[0] ) {
        one = said[0];
        two = said[1];
    } else if ( isPicked && choice == GO_ON && files[row - 1].otherMods && CanDo( GO_ON ) ) {
        one = "Other mods were on then. Some of the";
        two = "game stays as it was with those.";
    } else if ( isPicked ) {
        one = choices[choice][0];
        two = choices[choice][1];
        if ( !CanDo( choice ) ) {
            one = choice == GO_ON ? "It cannot be taken up:" : "There can be no state now:";
            two = choice == GO_ON ? files[row - 1].wrong : cannot;
        }
    } else if ( row > 0 ) {
        one = files[row - 1].wrong ? files[row - 1].wrong : "To go on from it, write over it or";
        two = files[row - 1].wrong ? "You can throw it away." : "throw it away.";
    } else if ( cannot ) {
        one = "There can be no state now:";
        two = cannot;
    } else if ( count == STATE_FILES ) {
        one = "There is no room for another. Write";
        two = "over one, or throw one away.";
    }
    SetMenu_DrawWindow( LIST_X, HELP_Y, LIST_W, 40 );
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 8, WHITE, one );
    SetMenu_DrawText( LIST_X + 10, HELP_Y + 21, WHITE, two );
}

void StateMenu_Draw( int frame )
{
    static const char *const    choices[CHOICES] = { "Go on from here", "Write over it", "Throw it away", "Back" };
    char                        text[32];
    int                         i;

    snprintf( text, sizeof( text ), "%d of %d", count, STATE_FILES );
    SetMenu_DrawText( LIST_X + LIST_W - 14 - strlen( text ) * MENU_LETTER_STEP, 12, WHITE, text );
    SetMenu_DrawWindow( LIST_X, LIST_Y, NAMES_W, VISIBLE * ROW_H + 16 );
    SetMenu_DrawWindow( LOOK_X, LIST_Y, LOOK_W, VISIBLE * ROW_H + 16 );
    if ( isPicked ) {
        SetMenu_DrawText( LIST_X + 14, LIST_Y + 11, HEADING_COLOUR, NameOf( &files[row - 1] ) );
        SetMenu_DrawCursor( LIST_X + 8, LIST_Y + 10 + ( choice + 2 ) * ROW_H, NAMES_W - 16, frame );
        for ( i = 0; i < CHOICES; i++ ) {
            SetMenu_DrawText( LIST_X + 14, LIST_Y + 11 + ( i + 2 ) * ROW_H, CanDo( i ) ? WHITE : GREY,
                              i == choice && sure ? "Press again" : choices[i] );
        }
    } else {
        SetMenu_DrawCursor( LIST_X + 8, LIST_Y + 10 + ( row - top ) * ROW_H, NAMES_W - 16, frame );
        for ( i = top; i <= count && i < top + VISIBLE; i++ ) {
            int isGood = i ? !files[i - 1].wrong : !cannot && count < STATE_FILES;

            SetMenu_DrawText( LIST_X + 14, LIST_Y + 11 + ( i - top ) * ROW_H, isGood ? WHITE : GREY, i ? NameOf( &files[i - 1] ) : "New state" );
        }
        if ( top > 0 ) {
            SetMenu_DrawArrow( LIST_X + NAMES_W / 2, LIST_Y + 3, 1 );
        }
        if ( top + VISIBLE <= count ) {
            SetMenu_DrawArrow( LIST_X + NAMES_W / 2, LIST_Y + VISIBLE * ROW_H + 9, 0 );
        }
    }
    DrawFile( row > 0 ? &files[row - 1] : &ofNow );
    DrawHelp();
}
