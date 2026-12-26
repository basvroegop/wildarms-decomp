// build.h -- builds the game out of a download, on a machine that has no compiler: what a window or a terminal needs to know of it
//
// The building runs in a thread of its own. Whoever shows it asks now and then how far it is (Build_Look), and may stop it. Nothing here prints, and nothing asks the
// player anything: what goes wrong comes back as words that can be shown as they are. port/README.md, "Setup", has the whole of it.
#ifndef SETUP_BUILD_H
#define SETUP_BUILD_H

typedef struct {
    const char  *download;                      // the folder with parts.txt and the two archives
    const char  *game;                          // the folder that the game goes to; it is made. What else is in it stays
    const char  *work;                          // where it is built; NULL: "setup-work" in the game's folder
    const char  *disc;                          // the disc image, or its .cue; NULL: the game is not tried out
    int         copyDisc;                       // the disc image is copied to the game's folder; else the game remembers where it lies
    int         jobs;                           // programs at a time; 0: as many as the machine has processors and memory for
    int         overNewer;                      // the player knows that a newer game is there, and wants this one all the same
    int         keep;                           // the folder where it was built stays as it is, for who looks for a fault
} order_t;

typedef enum {
    STAGE_CHECK,                                // the download, the folders, the room on the disk
    STAGE_DISC,                                 // the checksum of the disc image
    STAGE_UNPACK,
    STAGE_BUILD,                                // the only one of some length
    STAGE_TEST,                                 // the game plays without a window, and its pictures are compared
    STAGE_PLACE                                 // from here on a game that is there already is touched
} stage_t;

typedef enum { BUILD_RUNS, BUILD_DONE, BUILD_FAILED, BUILD_STOPPED } result_t;

typedef struct {
    result_t    result;
    stage_t     stage;
    int         done, total;                    // of the stage: MB, steps for STAGE_BUILD, pictures for STAGE_TEST. total 0: not known, or nothing to count
    int         jobs;                           // how many programs it runs at a time
    double      seconds;                        // since the start
    char        doing[200];                     // what it began last, such as "CC main src/main/btl_turn.c"
    char        message[2000];                  // when it has failed: why, and what to do, in words for the player; several lines
    char        log[4096];                      // the path of the file with everything in it; empty when it could not be made
} progress_t;

typedef struct build build_t;

build_t     *Build_Start( const order_t *order );       // copies what it needs of the order
void        Build_Look( build_t *build, progress_t *to );
void        Build_Stop( build_t *build );               // may be called from anywhere, a signal too; it takes a moment until the result is BUILD_STOPPED
void        Build_Close( build_t *build );              // waits until it has ended

const char  *Build_StageName( stage_t stage );          // "Checking the disc image"

// Whether a file can be the right disc image, by its name and its size: at once, for a player who has just chosen it. The checksum comes with the building.
// 1, or 0 with why in "message".
int         Build_DiscLooksRight( const char *path, char *message, int size );
void        Build_FindDisc( const char *path, char *to );               // the whole path of a disc image, or of the one that a .cue is about; to: PATH_MOST

// Whether the game may go to a folder: not to one of the system's, whoever Setup is run by. 1, or 0 with why in "message".
int         Build_FolderLooksRight( const char *path, char *message, int size );
int         Build_ReadVersion( const char *download, char *to, int size );     // of the game that this download builds

#define GAME_FOLDER     "Holmcross"                                     // what the folder of the game is called where the player leaves that to Setup
#define DISC_BYTES      637163856LL

#endif
