// modmade.h -- music that a mod does not bring ready: pieces of another disc, and how loud its own files are (modmade.c)
#ifndef SYS_MODMADE_H
#define SYS_MODMADE_H

#include "modtext.h"

typedef struct made_s made_t;                   // one such thing. It stays until the program ends, and the same is only there once

made_t *Made_Piece( const modText_t *text, const modPiece_t *piece );   // NULL: the disc is not there
made_t *Made_Measure( const char *path, unsigned sum );                 // a sound file: how loud it is. sum: of the file
unsigned Made_Sum( const made_t *of );

struct musicPiece_s;

enum { MADE_NOT_YET, MADE_READY, MADE_FAILED };
int  Made_Finish( struct musicPiece_s *of );            // MADE_READY: it is an ordinary piece now, with a file and a loudness of its own
void Made_Want( made_t *of, int isUrgent );             // it is made on a thread: those that are to be heard now, and then the others
void Made_WantNone( void );                             // those that are only wanted for later are not any more
void Made_Await( made_t *of );                          // until it is done, for a run with --fast
int  Made_HasNews( void );                              // whether something was done since the last time
int  Made_Say( char *to, int size );                    // what it is doing, for the page of the mods; 0: nothing
int  Made_Why( const made_t *of, char *to, int size );  // of one that failed: why
void Made_Stop( void );                                 // before the program ends

typedef struct {
    const char  *file;                          // a WAV of 44100 frames a second
    int         frames, from, to;               // to 0: nothing repeats
    double      level;                          // LUFS
} madeSound_t;
const madeSound_t *Made_Sound( const made_t *of );      // of a piece that is ready, or NULL
int  Made_WriteWav( const char *path, const short *samples, int frames, int rate, int from, int to );       // left and right in turn. to: what repeats, or 0

#endif
