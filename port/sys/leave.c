// leave.c -- the player goes away without ending the game, as one does with an app: another one comes in front, the screen goes dark
//
// Android then tells the app, and may end it at any time after that without a word, when it wants the memory. Whoever comes back is to be where they were, whether
// that has happened or not. So the game goes on for the moment that it takes to come to a place where a save state can be made (state.c), mostly none; makes one;
// and stands still (clock.c). When it is seen again that state is thrown away. If there is one when the program starts, the last run was ended while
// nobody saw it: the state is taken up by itself, and two words on the screen say so.
//
// It is no save of the player's: it is in a file of its own, on no page, and none of theirs is touched. The one that was taken up last stays as resumed.wastate until the
// next: a state with which the program ends would else be taken up again and again, and one that cannot be taken up is not lost.
//
// None is made in a film, on the title, in the game's own screens for memory cards, and where the game is in the middle of something for longer than PATIENCE: then it
// goes on where it was as long as Android has not ended it, and else begins at the beginning. A save that is on its way to a card is waited for.
//
// Only Android and the tests (deck.py window_away) say that nobody sees the game. On a computer the window can be hidden, and the game plays on.
#include <pthread.h>
#include "port.h"
#include "state.h"
#include "statefile.h"

#define PATIENCE        90                      // vertical blanks that the game goes on unseen at most, for a moment that suits
#define CARD_PATIENCE   600                     // the same while a save is on its way to a card

int                     leaveNoResume;          // --no-resume

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static enum { HERE, GOES, IS_AWAY } player;     // GOES: the state is to be made
static int              wentAt;                 // Clock_HostVBlanks
static volatile int     isKeeping;
static int              isKept;                 // there is a file that has to go when the player is back
static int              isTaking;               // the state of the last run is on its way into the game
static stateBody_t      body;

// On the window's thread.
void Leave_Seen( int is )
{
    pthread_mutex_lock( &lock );
    player = is ? HERE : GOES;
    wentAt = Clock_HostVBlanks();
    Clock_StandStill( !is, PATIENCE );
    pthread_mutex_unlock( &lock );
    if ( !is ) {
        Settings_Save();
    }
}

int Leave_IsAway( void )
{
    return player != HERE;
}

// The end of the program waits for it, but not for ever.
void Leave_Finish( void )
{
    int i;

    for ( i = 0; i < 900 && isKeeping; i++ ) {
        Clock_Pause();
    }
}

static void StandStill( void )
{
    pthread_mutex_lock( &lock );
    if ( player == GOES ) {                     // and is not back meanwhile
        player = IS_AWAY;
        Clock_StandStill( 1, 0 );
    }
    pthread_mutex_unlock( &lock );
}

static void Keep( void )
{
    static const unsigned char  noPicture[3];
    const char                  *wrong;

    isKeeping = 1;
    State_KeepIn( &body );
    wrong = StateFile_Write( STATE_RESUME, &body, noPicture, 1, 1 );
    isKeeping = 0;
    isKept = !wrong;
    Log_Always( "leave: %s%s", wrong ? "where the game is cannot be kept: " : "where the game is has been kept", wrong ? wrong : "" );
}

static void Go( void )
{
    const char *wrong;

    if ( isTaking ) {                           // the last run's is not in the game yet, so that is still where the player was
        isKept = !StateFile_Move( STATE_RESUMED, STATE_RESUME );
        StandStill();
        return;
    }
    if ( Card_IsBusy() && Clock_HostVBlanks() - wentAt < CARD_PATIENCE ) {
        pthread_mutex_lock( &lock );
        if ( player == GOES ) {
            Clock_StandStill( 1, PATIENCE );
        }
        pthread_mutex_unlock( &lock );
        return;
    }
    wrong = !*StateFiles_Folder() ? "there is no folder for it" : State_CannotKeep();
    if ( !wrong ) {
        Keep();
    } else if ( *StateFiles_Folder() && Program_IsPlayed() && Clock_HostVBlanks() - wentAt < PATIENCE - 1 ) {
        return;
    } else {
        Log_Always( "leave: where the game is is not kept: %s", wrong );
    }
    StandStill();
}

static void Taken( const char *wrong )
{
    isTaking = 0;
    if ( wrong ) {
        Log_Always( "leave: not back where the game was: %s", wrong );
        QuickSave_Say( "Not back where you were", "" );
    } else {
        QuickSave_Say( "Back where you were", "" );
    }
}

// Once, at the first picture of the program.
static void TakeUp( void )
{
    const char *wrong;

    if ( leaveNoResume || !*StateFiles_Folder() || StateFile_Move( STATE_RESUME, STATE_RESUMED ) ) {
        return;
    }
    Log_Always( "leave: the last run was ended while nobody saw it; the game goes on from there" );
    wrong = StateFile_Read( STATE_RESUMED, &body );
    if ( wrong ) {
        Taken( wrong );
        return;
    }
    isTaking = 1;
    State_AskTake( &body, Taken );
}

static void Frame( void )
{
    static int hasLooked;

    if ( !hasLooked ) {
        hasLooked = 1;
        TakeUp();
    }
    if ( player == GOES ) {
        Go();
    } else if ( player == HERE && isKept ) {
        isKept = 0;
        StateFile_Remove( STATE_RESUME );
    }
}

void Leave_Frame( void )
{
    Port_Apart( Frame );
}
