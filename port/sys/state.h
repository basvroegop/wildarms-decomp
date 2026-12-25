// state.h -- save states (state.c). What belongs to one is said in ../include/state.h
#ifndef SYS_STATE_H
#define SYS_STATE_H

struct moment;                                  // ../include/moment.h

typedef struct {
    unsigned char   *data;                      // chunks, see state.c
    unsigned        size, room;
} stateBody_t;

// What a body is a row of: one of these, and then its bytes up to a multiple of 8
#define STATE_NAME_SIZE     56

typedef struct {
    char        name[STATE_NAME_SIZE];
    unsigned    size;
    short       kind, version;                  // ../include/state.h
} stateChunk_t;

const stateChunk_t *State_NextChunk( const stateBody_t *in, unsigned *at );     // or NULL at the end; at begins with 0
const stateChunk_t *State_FindChunk( const stateBody_t *in, const char *name );

// These wait for the next moment that is good for it, and call "then" on the game's thread: NULL, or why it has not been done. One at a time.
// Taking one up goes from everywhere: where the game's main loop does not run, the game's program is started for it.
void State_AskKeep( stateBody_t *to, void (*then)( const char *wrong ) );
void State_AskTake( stateBody_t *from, void (*then)( const char *wrong ) );

const char *State_CannotKeep( void );           // why there can be no state of now, or NULL. For the menu, at a moment of State_Look
const char *State_Objection( const stateBody_t *from );     // why this one can never be taken up, or NULL
void State_ReadMoment( const stateBody_t *from, struct moment *to );
const unsigned char *State_Memory( const stateBody_t *in );         // the console's, as it was then; NULL when it is not in there

// at once, for one who is called at such a moment
const char *State_NotNow( const stateBody_t *take );        // why not, or NULL; take NULL: why one cannot be kept
void State_KeepIn( stateBody_t *to );
const char *State_TakeFrom( const stateBody_t *from );
void State_ForgetLeftovers( void );             // what the game's calls have left on its stack is gone when it goes on, as after State_TakeFrom

// statetest.c
int  StateTest_Choose( const char *argument );  // --state-test; 0 when it is wrong
int  StateTest_ChooseRecord( const char *argument );    // --state-record
int  StateTest_ChooseReplay( const char *argument );    // --state-replay
void StateTest_Frame( void );                   // the game waits for the screen: a moment for a state
void StateTest_Note( unsigned buttons );        // the game has got these
void StateTest_Play( void );                    // the turn of the scripted player
int  StateTest_IsAgain( void );                 // it goes through the same pictures a second time: the scripted player waits, and it gets
unsigned StateTest_Given( void );               // what it got the first time

#endif
