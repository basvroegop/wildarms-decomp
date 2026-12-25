// parts.h -- the parts of the building that are of use only to build.c
#ifndef SETUP_PARTS_H
#define SETUP_PARTS_H

#include "build.h"
#include "system.h"

/* ===== build.c: for all of them ===== */

int         Build_IsStopped( build_t *build );
void        Build_Count( build_t *build, int done, int total );
void        Build_Doing( build_t *build, const char *text );
void        Build_Jobs( build_t *build, int jobs );
void        Build_Log( build_t *build, const char *fmt, ... ) __attribute__(( format( printf, 2, 3 ) ));
void        Build_LogFile( build_t *build, const char *path );                          // what a program has said, and the file goes
// Each gives 0, to be handed on. Only the first message stays.
int         Build_Fail( build_t *build, const char *fmt, ... ) __attribute__(( format( printf, 2, 3 ) ));
int         Build_FailFile( build_t *build, const char *what, const char *path );       // after a function of system.h has: "what" as in "cannot be written"
char        *Build_ReadText( build_t *build, const char *path );                        // with a 0 behind it, and without returns; NULL: failed, and said

/* ===== unpack.c ===== */

// Unpacks a .tar.xz into a folder, and what it has in "game/" into another one. before, whole: MB of all archives, for the count
int         Unpack( build_t *build, const char *archive, const char *folder, const char *game, int before, int whole );

/* ===== steps.c ===== */

// Runs the steps of a list (steps.py says how it looks) in the folder "work", at most "jobs" at a time.
int         Steps_Run( build_t *build, const char *list, const char *work, int jobs );

/* ===== trial.c ===== */

int         Trial_Run( build_t *build, const char *program, const char *work, const char *disc, const char *pictures );

#endif
