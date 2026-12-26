// statemenu.c -- the page "Save states" of the settings menu: saving the game as it is, and loading that
//
// The first line saves a new one. Below it are those that are there: the quick save (quicksave.c), and then the others, the newest first. Each has
// a picture and what a player wants to know of it.
// One that is picked can be loaded, overwritten or deleted; the last two ask once more. A state is made here while the menu is
// open: the game stands still at the very moment that it was opened. Loading one closes the menu, and the game's loop takes it up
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

#define VISIBLE         6
#define NAMES_W         146                     // of the window with the names
#define LOOK_X          ( LIST_X + NAMES_W + 2 )
#define LOOK_W          ( LIST_W - NAMES_W - 2 )
#define PICTURE_W       98                      // as it is drawn; the file has it twice as fine
#define PICTURE_H       73
#define LOOK_H          188                     // down to where the help ends
#define HELP_Y          ( LIST_Y + VISIBLE * ROW_H + 16 + 4 )
#define HELP_LINES      4
#define HELP_LETTERS    18                      // of a line
#define MEMBER_H        18                      // of the party: as much of their picture as that
#define LINE_H          13

static stateFile_t  files[STATE_QUICK];         // the quick save if there is one, then the newest first
static int          count, hasQuick;

static int          row, top;                   // 0 is "Save new state", and then come the files
static int          isPicked;                   // the file under the cursor is, and "choice" is in the list for it
static enum { LOAD, OVERWRITE, DELETE, BACK, CHOICES } choice;
static int          sure;                       // it has been asked once
static const char   *cannot;                    // why there can be no state of now
static stateFile_t  ofNow;                      // what the file of one would show
static unsigned char pictureNow[PICTURE_W * 2 * PICTURE_H * 2 * 3];
static char         said[100];                  // instead of the help, until the next press

static struct {
    int             of;                         // the row; -1: none
    int             isKnown;
    momentMember_t  members[3];
} party;                                        // of the state under the cursor

static stateBody_t  body;                       // the one that is taken up

static int IsNewer( const void *a, const void *b )
{
    const stateFile_t *one = a, *other = b;

    if ( ( one->number == STATE_QUICK ) != ( other->number == STATE_QUICK ) ) {
        return one->number == STATE_QUICK ? -1 : 1;
    }
    if ( one->number && other->number && one->keptAt != other->keptAt ) {
        return one->keptAt < other->keptAt ? 1 : -1;
    }
    return !one->number - !other->number ? !one->number - !other->number : other->number - one->number;
}

static void LookAtFiles( void )
{
    int i;

    for ( i = count = 0; i < STATE_QUICK; i++ ) {
        StateFile_Look( i + 1, &files[i] );
        count += files[i].number != 0;
    }
    qsort( files, STATE_QUICK, sizeof( *files ), IsNewer );
    hasQuick = files[0].number == STATE_QUICK;
    party.of = -1;
}

// It is in the state itself, which takes some milliseconds to unpack: only for the one that is looked at.
static void ReadParty( void )
{
    if ( party.of == row ) {
        return;
    }
    party.of = row;
    party.isKnown = 0;
    if ( row > 0 ) {
        party.isKnown = !files[row - 1].wrong && StateFile_ReadParty( files[row - 1].number, party.members );
    } else if ( !cannot ) {
        Moment_ReadParty( (const unsigned char *)0x80000000, party.members );
        party.isKnown = 1;
    }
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
    QuickSave_Finish();
    LookAtFiles();
    cannot = !*StateFiles_Folder() ? "There is no folder for them." : State_CannotKeep();
    top = isPicked = sure = 0;
    row = cannot && count > 0;                  // on the title a player wants to load the last one
    row += row && hasQuick && count > 1 && files[1].keptAt > files[0].keptAt;
    *said = 0;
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

static void SayWrong( const char *what, const char *why )
{
    snprintf( said, sizeof( said ), "%s %s", what, why );
    Log_Always( "states: %s", said );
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
        SayWrong( "It cannot be saved:", wrong );
        GoTo( row );
        return;
    }
    for ( i = 0; i < count && files[i].number != number; i++ ) {
    }
    GoTo( i < count ? i + 1 : 0 );
    snprintf( said, sizeof( said ), "Saved. The memory card is as it was." );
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

    return what == LOAD ? !wrong : what == OVERWRITE ? !cannot : 1;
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
    if ( choice == LOAD && ( sure || !file->otherMods ) ) {
        wrong = StateFile_Read( file->number, &body );
        if ( wrong ) {
            SayWrong( "It cannot be loaded:", wrong );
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
    if ( choice == OVERWRITE ) {
        Write( file->number );
        return STATES_STAY;
    }
    wrong = StateFile_Remove( file->number );
    LookAtFiles();
    isPicked = 0;
    GoTo( row > count ? count : row );
    if ( wrong ) {
        SayWrong( "It cannot be deleted:", wrong );
    }
    return STATES_STAY;
}

int StateMenu_Press( unsigned pressed )
{
    int by = pressed & BUTTON_UP ? -1 : pressed & BUTTON_DOWN ? 1 : 0;

    if ( pressed ) {
        *said = 0;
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
    } else if ( pressed & ( BUTTON_LEFT | BUTTON_RIGHT | BUTTON_L1 | BUTTON_R1 ) && !isPicked ) {
        GoTo( SetMenu_PageJump( row, pressed & ( BUTTON_LEFT | BUTTON_L1 ) ? -1 : 1, count + 1, VISIBLE ) );
        Sound_Blip( TONE_MOVE );
    } else if ( pressed & BUTTON_CROSS && isPicked ) {
        return PressChoice();
    } else if ( pressed & BUTTON_CROSS && row > 0 ) {
        isPicked = 1;
        sure = 0;
        choice = files[row - 1].wrong ? DELETE : LOAD;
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

    if ( file->number == STATE_QUICK ) {
        return "Quick save";
    }
    if ( file->moment.place[0] ) {
        return file->moment.place;
    }
    snprintf( name, sizeof( name ), "State %d", file->number );
    return name;
}

// The party as on the game's save screen: each with a picture, the name the player gave and the level. How far down it went.
static int DrawParty( const moment_t *moment, int x, int y )
{
    char    text[16];
    int     i;

    ReadParty();
    for ( i = 0; i < 3; i++ ) {
        int level = party.isKnown ? party.members[i].level : moment->levels[i];

        if ( !level ) {
            continue;
        }
        if ( party.isKnown ) {
            SetMenu_DrawFace( x, y, party.members[i].look, MEMBER_H - 1 );
            SetMenu_DrawText( x + FACE_W + 4, y + 4, WHITE, party.members[i].name );
        }
        snprintf( text, sizeof( text ), "LV%2d", level );
        SetMenu_DrawText( LOOK_X + LOOK_W - 8 - strlen( text ) * MENU_LETTER_STEP, y + 4, WHITE, text );
        y += MEMBER_H;
    }
    return y;
}

static void DrawFile( const stateFile_t *file )
{
    const moment_t  *moment = &file->moment;
    int             x = LOOK_X + 8, y = LIST_Y + 8;
    time_t          keptAt = file->keptAt;
    char            text[40];

    if ( !file->picture || !file->pictureW || !file->pictureH ) {
        return;
    }
    SetMenu_DrawPicture( LOOK_X + ( LOOK_W - PICTURE_W ) / 2, y, PICTURE_W, PICTURE_H, file->picture, file->pictureW, file->pictureH );
    y = DrawParty( moment, x, y + PICTURE_H + 3 ) + 2;
    snprintf( text, sizeof( text ), "Played %d:%02d", moment->seconds / 3600, moment->seconds / 60 % 60 );
    SetMenu_DrawText( x, y, WHITE, text );
    snprintf( text, sizeof( text ), "%d Gella", moment->gella );
    SetMenu_DrawText( x, y + LINE_H, WHITE, moment->inBattle ? "In a battle" : text );
    strftime( text, sizeof( text ), "%d %b %H:%M", localtime( &keptAt ) );
    SetMenu_DrawText( x, y + 2 * LINE_H, WHITE, text );
}

static void DrawHelp( void )
{
    static const char *const    choices[CHOICES] = {
        [LOAD] = "The game goes on from there. What you have not saved is lost.",
        [OVERWRITE] = "The game as it is now takes the place of this state.",
        [DELETE] = "This state is gone then.",
        [BACK] = "Back to the list."
    };
    const char                  *wrong = isPicked || row > 0 ? files[row - 1].wrong : NULL;
    char                        text[100];
    int                         x;

    if ( *said ) {
        snprintf( text, sizeof( text ), "%s", said );
    } else if ( isPicked && !CanDo( choice ) ) {
        snprintf( text, sizeof( text ), "%s %s", choice == LOAD ? "It cannot be loaded:" : "There can be no state now:", choice == LOAD ? wrong : cannot );
    } else if ( isPicked && choice == LOAD && files[row - 1].otherMods ) {
        snprintf( text, sizeof( text ), "Other mods were on then. Some of the game stays as it was with those." );
    } else if ( isPicked ) {
        snprintf( text, sizeof( text ), "%s", choices[choice] );
    } else if ( wrong ) {
        snprintf( text, sizeof( text ), "%s%s You can delete it.", wrong, wrong[strlen( wrong ) - 1] == '.' ? "" : "." );
    } else if ( cannot && !row ) {
        snprintf( text, sizeof( text ), "There can be no state now: %s", cannot );
    } else if ( row > 0 ) {                     // the two symbols stand in a line of their own
        SetMenu_DrawWindow( LIST_X, HELP_Y, NAMES_W, LIST_Y + LOOK_H - HELP_Y );
        x = LIST_X + 12 + SetMenu_DrawSymbol( LIST_X + 10, HELP_Y + 8, SYMBOL_CROSS );
        SetMenu_DrawText( x, HELP_Y + 8, WHITE, x > LIST_X + 28 ? "Load it," : "Load this one," );       // a wide one leaves less room
        x = LIST_X + 28;
        SetMenu_DrawText( x, HELP_Y + 8 + LINE_H, WHITE, "overwrite it" );
        SetMenu_DrawText( x, HELP_Y + 8 + 2 * LINE_H, WHITE, "or delete it." );
        return;
    } else if ( count - hasQuick == STATE_FILES ) {
        snprintf( text, sizeof( text ), "There is no room for another. Overwrite one, or delete one." );
    } else {
        snprintf( text, sizeof( text ), "Saves the game as it is now. You can load it at any time." );
    }
    SetMenu_DrawWindow( LIST_X, HELP_Y, NAMES_W, LIST_Y + LOOK_H - HELP_Y );
    SetMenu_DrawLines( LIST_X + 10, HELP_Y + 8, HELP_LINES, HELP_LETTERS, text );
}

void StateMenu_Draw( int frame )
{
    static const char *const    choices[CHOICES] = { "Load", "Overwrite", "Delete", "Back" };
    char                        text[32];
    int                         i;

    snprintf( text, sizeof( text ), "%d of %d", count - hasQuick, STATE_FILES );
    SetMenu_DrawText( LIST_X + LIST_W - 14 - strlen( text ) * MENU_LETTER_STEP, 12, WHITE, text );
    SetMenu_DrawWindow( LIST_X, LIST_Y, NAMES_W, VISIBLE * ROW_H + 16 );
    SetMenu_DrawWindow( LOOK_X, LIST_Y, LOOK_W, LOOK_H );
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
            int isGood = i ? !files[i - 1].wrong : !cannot && count - hasQuick < STATE_FILES;

            SetMenu_DrawText( LIST_X + 14, LIST_Y + 11 + ( i - top ) * ROW_H, isGood ? WHITE : GREY, i ? NameOf( &files[i - 1] ) : "Save new state" );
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
