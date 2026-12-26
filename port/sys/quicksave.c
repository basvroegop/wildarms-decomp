// quicksave.c -- quick save and quick load: one save state more, that a button writes and a button takes up again, without a menu
//
// It is a state as the 40 of the page "Save states" (state.c, statefile.c), in a file of its own, and stands first on that page. A new one takes
// the place of the old one without a question; the file is there until the new one is whole.
//
// The buttons are two rows of "Controller Config." (port/game/controller.c), and only these two may have the same one. Such a button saves when it
// is let go at once, and loads when it is held, which a bar shows meanwhile. When it is let go while the bar fills, nothing happens: whoever
// wanted to load and thinks better of it must not lose the quick save that is there. A button in one row alone does its work at the press, a
// stick when it is let go, as everywhere (Press_Counts in forward.c): both sticks together open the settings menu.
//
// Both do what the page does, under the same conditions (state.c), but ask nothing. So a state that was made with other mods, or that this port
// cannot take up, is not loaded from here: the page tells what there is to know, and the word on the screen sends the player there. When the
// moment is not good, the wish waits a little (PATIENCE), for it may be a change of map or the hidden way into a battle.
//
// The game stands still for the copy, 1 to 2 ms. Packing and writing it takes ten times as long, or much longer on a slow disk: that is another
// thread's, and "Quick saved" is said when the file is there.
//
// The bar and the words lie over the picture on its way to the screen, in the lower right corner: the achievements have the upper left one, and the
// signs of the speed are above too. When the small map has this corner they go to the left. No state and no picture in one has them.
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "setmenu.h"
#include "statefile.h"
#include "../include/controller.h"

int             quickSaveButtons[2] = { NUMBER_L3, NUMBER_F5 };
int             quickLoadButtons[2] = { NUMBER_L3, NUMBER_F9 };

/* ===== What it says ===== */

#define LINES           2
#define LINE_LETTERS    30

static char     said[LINES][LINE_LETTERS + 1];
static int      words;                                  // goes up with each word; the last one is still there while isSaying
static int      isSaying;
static int      saidUntil;                              // a vertical blank; 0: no picture has had it yet

void QuickSave_Say( const char *line, const char *second )
{
    snprintf( said[0], sizeof( said[0] ), "%s", line );
    snprintf( said[1], sizeof( said[1] ), "%s", second );
    words++;
    isSaying = 1;
    saidUntil = 0;
    Log_Print( LOG_SYS, "quick: %s%s%s", line, *second ? " " : "", second );
}

/* ===== The file is written on a thread of its own ===== */

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   isOrdered = PTHREAD_COND_INITIALIZER;
static stateOrder_t     *order;                         // that thread's, until it is NULL again
static int              isWritten;                      // and this is how it went:
static char             wrongWith[LINE_LETTERS + 1];
static int              hasThread;

static void Carry( void )
{
    const char *wrong = StateFile_Carry( order );

    pthread_mutex_lock( &lock );
    snprintf( wrongWith, sizeof( wrongWith ), "%s", wrong ? wrong : "" );
    order = NULL;
    isWritten = 1;
    pthread_mutex_unlock( &lock );
}

static void *WriteThem( void *unused )
{
    for ( ;; ) {
        pthread_mutex_lock( &lock );
        while ( !order ) {
            pthread_cond_wait( &isOrdered, &lock );
        }
        pthread_mutex_unlock( &lock );
        Carry();
    }
    return NULL;
}

static void Write( stateOrder_t *what )
{
    pthread_t thread;

    pthread_mutex_lock( &lock );
    order = what;
    pthread_cond_signal( &isOrdered );
    pthread_mutex_unlock( &lock );
    hasThread = hasThread || !pthread_create( &thread, NULL, WriteThem, NULL );
    if ( !hasThread ) {
        Carry();
    }
}

static int IsWriting( void )
{
    int is;

    pthread_mutex_lock( &lock );
    is = order != NULL;
    pthread_mutex_unlock( &lock );
    return is;
}

#define DISK_AT_MOST    20000                           // milliseconds. A disk that has gone away must not keep the program from ending

void QuickSave_Finish( void )
{
    int i;

    for ( i = 0; i < DISK_AT_MOST && IsWriting(); i++ ) {
        Clock_Pause();
    }
}

static int isKnown;                                     // whether there is a quick save

int QuickSave_IsThere( void )
{
    static int is;

    if ( !isKnown ) {
        is = StateFile_IsThere( STATE_QUICK );
    }
    isKnown = !setMenuOpen;                             // on its pages it can be deleted
    return is;
}

static void TellHowItWent( void )
{
    int isNew;

    if ( clockFast ) {
        QuickSave_Finish();                             // (--fast: no real time passes, and a run has to be the same each time)
    }
    pthread_mutex_lock( &lock );
    isNew = isWritten;
    isWritten = 0;
    pthread_mutex_unlock( &lock );
    if ( isNew ) {
        isKnown = 0;
        QuickSave_Say( *wrongWith ? "Not saved:" : "Quick saved", wrongWith );
    }
}

/* ===== The buttons ===== */

#define SHORT           20                              // vertical blanks: longer than this is no press to save, and the bar comes
#define HELD            60                              // and now it loads

static enum { NOTHING, SAVE, LOAD } asked;
static int      askedAt;
static unsigned before;                                 // held at the last look
static unsigned pressed;                                // the button that is held now and has not done its work yet, or 0
static int      isBoth;                                 // it saves and loads
static int      pressedAt;

static void Want( int what )
{
    if ( !asked && !State_IsAsked() ) {
        asked = what;
        askedAt = Clock_HostVBlanks();
    }
}

// The buttons on the second screen (lowerbar.c), which ask for a second tap themselves.
void QuickSave_Ask( int isLoad )
{
    Want( isLoad ? LOAD : SAVE );
}

static unsigned ButtonsOf( const int numbers[2] )
{
    return Input_ButtonOf( numbers[0] ) | Input_ButtonOf( numbers[1] );
}

// Without those that the maps or the speed have too, by an older settings.txt, and those that the game cannot do without. Outside of the game itself,
// as on the title, all that the game knows are the game's.
static unsigned Mine( void )
{
    unsigned others = MiniMap_Buttons() | ButtonsOf( speedButtons );
    unsigned mine = ( ButtonsOf( quickSaveButtons ) | ButtonsOf( quickLoadButtons ) ) & ~others;

    return mine & ~( Program_IsPlayed() ? Controller_Needs( ( mine | others ) & GAME_BUTTONS ) : GAME_BUTTONS );
}

unsigned QuickSave_Look( unsigned held )
{
    unsigned    mine = 0, saves, loads, isNew;
    int         now = Clock_HostVBlanks();

    if ( !setMenuOpen && !controllerOpen && ( held & TO_TITLE ) != TO_TITLE ) {
        mine = Mine();
    }
    saves = ButtonsOf( quickSaveButtons ) & mine;
    loads = ButtonsOf( quickLoadButtons ) & mine;
    isNew = held & ~before & mine;
    before = held;
    if ( isNew ) {
        pressed = isNew & -isNew;
        pressedAt = now;
        isBoth = ( pressed & saves & loads ) != 0;
        if ( !isBoth && !( pressed & BOTH_STICKS ) ) {
            Want( pressed & saves ? SAVE : LOAD );
            pressed = 0;
        }
    }
    if ( !( pressed & mine ) || ( pressed & BOTH_STICKS && ( held & BOTH_STICKS ) == BOTH_STICKS ) ) {
        pressed = 0;
    } else if ( isBoth && held & pressed ) {
        if ( now - pressedAt >= HELD ) {
            Want( LOAD );
            pressed = 0;
        }
    } else if ( !( held & pressed ) ) {
        if ( !isBoth || now - pressedAt < SHORT ) {
            Want( pressed & saves ? SAVE : LOAD );
        }
        pressed = 0;
    }
    return mine;
}

/* ===== Saving and loading ===== */

#define PATIENCE        90                              // vertical blanks that a save waits for a good moment
#define PICTURE_W       196                             // as the page makes them
#define PICTURE_H       146
#define ROOM            0x480000                        // for a state of 3.8 MB; it can grow

static stateBody_t      body;                           // the writer's while there is an order; then that of a state to be taken up

static void Save( void )
{
    static unsigned         dots[ROUGH_H][ROUGH_W];
    static unsigned char    picture[PICTURE_W * PICTURE_H * 3];
    unsigned                began = Clock_Microseconds();
    int                     w, h;

    State_KeepIn( &body );
    Screen_ReadRough( dots, &w, &h );
    SetMenu_Shrink( picture, PICTURE_W, PICTURE_H, dots[0], ROUGH_W, w, h );
    Write( StateFile_Order( STATE_QUICK, &body, picture, PICTURE_W, PICTURE_H ) );
    Log_Print( LOG_SYS, "quick: kept, %u us", Clock_Microseconds() - began );
}

static void NotNow( const char *why )
{
    Log_Always( "quick: not now: %s", why );
    QuickSave_Say( "Not now", "" );
}

static void Taken( const char *wrong )
{
    if ( wrong ) {
        NotNow( wrong );
    } else {
        QuickSave_Say( "Quick loaded", "" );
    }
}

static void Load( void )
{
    static stateFile_t  file;
    const char          *wrong;

    StateFile_Look( STATE_QUICK, &file );
    if ( !file.number ) {
        QuickSave_Say( "No quick save", "" );
        return;
    }
    wrong = file.wrong ? file.wrong : file.otherMods ? "other mods" : StateFile_Read( STATE_QUICK, &body );
    if ( wrong ) {
        Log_Always( "quick: not loaded: %s", wrong );
        QuickSave_Say( "Look at the page", "Save states" );
        return;
    }
    State_AskTake( &body, Taken );
}

#define LONG_AGO        300                             // the game had no such moment for so long: nobody waits for it any more

static int isInFilm;

static void DoWhatIsAsked( void )
{
    int         waited = Clock_HostVBlanks() - askedAt, isOver = !Program_IsPlayed() || waited > PATIENCE;
    const char  *wrong = isInFilm || Screen_ShowsFilm() ? "a film" : !*StateFiles_Folder() ? "there is no folder for them"
                       : waited > LONG_AGO ? "that was long ago" : NULL;

    TellHowItWent();
    if ( !asked || State_IsAsked() ) {
        return;
    }
    if ( IsWriting() ) {
        askedAt = Clock_HostVBlanks();                  // the one before comes first
        return;
    }
    if ( !wrong && asked == SAVE ) {
        wrong = State_CannotKeep();
        if ( wrong && !isOver ) {
            return;
        }
    }
    if ( wrong ) {
        NotNow( wrong );
    } else if ( asked == SAVE ) {
        Save();
    } else {
        Load();
    }
    asked = NOTHING;
}

// Memory that is new costs more than the copy. So it is taken when the game begins, and not in the middle of a battle.
static void TakeMemory( void )
{
    body.data = malloc( ROOM );
    if ( body.data ) {
        body.room = ROOM;
        memset( body.data, 1, ROOM );                   // (not 0: that would be a promise of memory only)
    }
}

void QuickSave_Frame( int isFilm )
{
    if ( !body.room && *StateFiles_Folder() ) {
        TakeMemory();
    }
    isInFilm = isFilm;
    Port_Apart( DoWhatIsAsked );
}

/* ===== The bar and the words ===== */

#define STAYS           90                              // vertical blanks
#define EDGE            4
#define LINE_STEP       12
#define BAR_W           ( 10 * MENU_LETTER_STEP )       // as wide as "Quick load"
#define BAR_H           4
#define BOX_W           ( LINE_LETTERS * MENU_LETTER_STEP + 2 * EDGE )
#define BOX_H           ( LINES * LINE_STEP + 2 * EDGE )
#define SIDE            12
#define BOTTOM          206                             // of 240 lines: above the names and HP of the party in a battle, and the lines of startline.c

#define GROUND          0x181828
#define FRAME           0xA0A0A0
#define BAR_EMPTY       0x404058
#define BAR_FULL        0xF8F8F8

static unsigned box[BOX_H * BOX_W];
static int      boxW, boxH;

// A number for what there is to see: 0 nothing, up to BAR_W the bar with so much of it full, else a word.
static int Shows( void )
{
    int now = Clock_HostVBlanks(), held = now - pressedAt;

    if ( pressed && isBoth && held >= SHORT ) {
        held = ( held - SHORT ) * BAR_W / ( HELD - SHORT );
        return held < 1 ? 1 : held > BAR_W ? BAR_W : held;
    }
    if ( isSaying && saidUntil && now - saidUntil >= 0 ) {
        isSaying = 0;
    }
    return isSaying ? BAR_W + words : 0;
}

int QuickSave_HasChanged( void )
{
    static int  shown;
    int         was = shown;

    shown = Shows();
    return shown != was;
}

static void MakeBox( int what )
{
    int isBar = what <= BAR_W, x, y, i, letters = isBar ? 10 : strlen( said[0] );

    if ( !isBar && strlen( said[1] ) > letters ) {
        letters = strlen( said[1] );
    }
    boxW = letters * MENU_LETTER_STEP + 2 * EDGE;
    boxH = 2 * EDGE + ( isBar ? LINE_STEP + 2 + BAR_H : *said[1] ? 2 * LINE_STEP : LINE_STEP );
    for ( y = 0; y < boxH; y++ ) {
        for ( x = 0; x < boxW; x++ ) {
            box[y * BOX_W + x] = x == 0 || y == 0 || x == boxW - 1 || y == boxH - 1 ? FRAME : GROUND;
        }
    }
    for ( i = 0; i < ( isBar ? 1 : LINES ); i++ ) {
        const char *text = isBar ? "Quick load" : said[i];

        SetMenu_Write( box, BOX_W, BOX_H, ( boxW - (int)strlen( text ) * MENU_LETTER_STEP ) / 2, EDGE + i * LINE_STEP, 1, text );
    }
    for ( y = boxH - EDGE - BAR_H; isBar && y < boxH - EDGE; y++ ) {
        for ( x = 0; x < BAR_W; x++ ) {
            box[y * BOX_W + EDGE + x] = x < what ? BAR_FULL : BAR_EMPTY;
        }
    }
}

// The rows come from the top down.
void QuickSave_Draw( unsigned *dots, int row, int w, int h, int more, int by )
{
    static int  drawn, inBox;
    int         across = by * ( w - more > 320 ? 2 : 1 ), down = by * ( h > 256 ? 2 : 1 ), x, y, left;

    if ( row == 0 ) {
        drawn = Shows();
        if ( drawn > BAR_W && !saidUntil ) {
            saidUntil = Clock_HostVBlanks() + STAYS;
        }
        if ( drawn && drawn != inBox ) {
            MakeBox( drawn );
            inBox = drawn;
        }
    }
    y = row / down - ( BOTTOM - ( 240 - h * by / down ) / 2 - boxH );
    if ( !drawn || y < 0 || y >= boxH ) {
        return;
    }
    left = smallMap == SMALLMAP_LOWER_RIGHT && !BattleSpeed_InBattle() ? SIDE : w * by / across - SIDE - boxW;
    for ( x = 0; x < boxW * across; x++ ) {
        dots[left * across + x] = box[y * BOX_W + x / across];
    }
}
