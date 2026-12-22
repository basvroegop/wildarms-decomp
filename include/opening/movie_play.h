// movie_play.h -- what opening's movie_play.c defines (OPENING.EXE, the opening program): the movies
// (invented names, R7) and their player (the SDK sample's names)

#ifndef OPENING_MOVIE_PLAY_H
#define OPENING_MOVIE_PLAY_H

#include "common.h"
#include <libcd.h>
#include <libpress.h>

/* ===== The movies ===== */

// The movies, by their file in \STR\: indexes of streamLocs and movieEnds
#define MOVIE_OPENING           0           // WAOP
#define MOVIE_DEMO              1           // WAPROMO
#define MOVIE_ENDING            2           // WAEND

extern u32              movieEnd;           // the last frame of the one playing

void Movie_Open( CdlLOC *loc, u32 endframe, s32 id );
void Movie_DecodeNext( void );
void Movie_Close( void );
s32  Movie_StepFrame( void );
void Movie_SetDispEnv( DISPENV *disp, DRAWENV *draw );

/* ===== The movie player: the SDK sample's ===== */

// The movie player is the PsyQ movie sample's (psyq/addons/cd/MOVIE/TUTO0.C), function for
// function: its 24-bit mode, its buffers and its time-out. The names of its functions and globals
// are the sample's too
#define WAIT_TIME               0x800000    // the sample's time-out, in loop passes
#define PPW                     3 / 2       // pixels per 16-bit word: 24-bit colour
#define DCT_MODE                3           // DecDCTin: 24-bit decoding
#define RING_SIZE               32          // the stream ring buffer, in sectors

// The decoding state: the movie sample's DECENV, with its member names
typedef struct {
    u_long  *vlcbuf[2];             // the VLC-decoded frames (double)
    int     vlcid;                  // the one being decoded
    u_short *imgbuf[2];             // the MDEC output slices (double)
    int     imgid;                  // the one in use
    RECT    rect[2];                // the two frame positions in VRAM
    int     rectid;                 // the one being transferred
    RECT    slice;                  // the slice one DecDCTout() takes
    int     isdone;                 // the whole frame is decoded
} decEnv_t;

// libcd's flag that the stream library sets when it defers its CD interrupt; no SDK header
// declares it. The movie sample declares it the same way, an int (TUTO0.C, strCallback)
// RULE-EXCEPTION: R6, a PsyQ object that libcd.h does not declare
extern int              StCdIntrFlag;

extern s32              StrWidth;           // .sdata: the movie's width and height, in pixels
extern s32              StrHeight;
// .sbss (still assembly; 0x10 bytes, of which only this word has a user): the movie reached its
// last frame. A static in the sample
extern s32              Rewind_Switch;

extern decEnv_t         dec;
extern u_long           vlcbuf0[];
extern u_long           vlcbuf1[];
extern u_short          imgbuf0[];
extern u_short          imgbuf1[];
extern u_long           Ring_Buff[RING_SIZE * 512];

void strSetDefDecEnv( decEnv_t *dec, s32 x0, s32 y0, s32 x1, s32 y1 );
void strKickCD( CdlLOC *loc );
void strInit( CdlLOC *loc, u_long endframe, void (*callback)() );
void strCallback( void );
void strNextVlc( decEnv_t *dec );
u_long *strNext( decEnv_t *dec );
void strSync( decEnv_t *dec, s32 mode );
void func_8014596C( void );

#endif /* OPENING_MOVIE_PLAY_H */
