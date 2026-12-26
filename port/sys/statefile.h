// statefile.h -- the files of the save states (statefile.c)
#ifndef SYS_STATEFILE_H
#define SYS_STATEFILE_H

#include <stddef.h>
#include "state.h"
#include "../include/moment.h"

#define STATE_FILES     40                      // numbers 1 to this
#define STATE_QUICK     ( STATE_FILES + 1 )     // the quick save (quicksave.c), apart from those
#define STATE_RESUME    ( STATE_FILES + 2 )     // where the player went away from the game (leave.c), on no page
#define STATE_RESUMED   ( STATE_FILES + 3 )     // the one of those that was taken up last
#define PICTURE_MOST_W  1024
#define PICTURE_MOST_H  1024

typedef struct {
    int             number;                     // 0: there is none
    const char      *wrong;                     // why it cannot be taken up, or NULL
    int             otherMods;                  // it was made with other ones than those in force, or with none, or now there are none
    unsigned        keptAt;                     // seconds since 1970
    moment_t        moment;
    unsigned char   *picture;                   // red, green, blue; or NULL
    int             pictureW, pictureH;
} stateFile_t;

int  StateFiles_Choose( const char *folder );   // --states
void StateFiles_Init( int playerFile );         // playerFile: the run may use the player's own folder
const char *StateFiles_Folder( void );          // "" when there is none for this run
int  StateFiles_Free( void );                   // the first number that has no file, or 0

int  StateFile_IsThere( int number );          // whatever is in it
void StateFile_Look( int number, stateFile_t *to );         // without the state itself; what was in "to" is freed
int  StateFile_ReadParty( int number, momentMember_t to[3] );       // this does unpack it: for one at a time. 0 when it cannot be read

// The rest say what is wrong, or NULL.
const char *StateFile_Read( int number, stateBody_t *to );
const char *StateFile_Write( int number, const stateBody_t *body, const unsigned char *picture, int w, int h );
const char *StateFile_Remove( int number );
const char *StateFile_Move( int from, int to );             // over what was there

// Writing in two steps: the first on the game's thread, the second, which takes long, on any. The body has to stay as it is until that is done.
typedef struct stateOrder_s stateOrder_t;

stateOrder_t *StateFile_Order( int number, const stateBody_t *body, const unsigned char *picture, int w, int h );
const char *StateFile_Carry( stateOrder_t *order );                 // frees it

#endif
