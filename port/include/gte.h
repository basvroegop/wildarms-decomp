// gte.h -- the geometry unit's working set and its operations, as plain C (port/psyq/gte.c)
//
// The libgte functions and the gte_ macros of inline_c.h share this one record: a matrix set by
// SetRotMatrix is used by gte_rtps. The operations round, saturate and flag the way the chip does, because the
// game's logic reads their results (screen places, depths, back-face tests).
#ifndef PORT_GTE_H
#define PORT_GTE_H

typedef struct {
    short           v[3][3];        // the three input vectors: x, y, z
    unsigned char   rgbc[4];        // the input colour and primitive code
    int             ir0;            // the depth-cue interpolation, 0..0x1000
    int             ir[3];          // the 16-bit results, saturated
    int             mac0;
    int             mac[3];         // the 32-bit results
    short           sxy[3][2];      // the last three screen places
    int             sz[4];          // the last four depths
    unsigned char   rgb[3][4];      // the last three colours
    int             otz;

    short           rot[3][3];      // rotation
    int             trans[3];
    short           light[3][3];    // light directions
    int             back[3];        // background colour
    short           lightColor[3][3];
    int             farColor[3];
    int             ofx, ofy;       // the screen's centre, 16.16
    int             h;              // the projection distance
    int             dqa, dqb;       // depth cueing
    int             zsf3, zsf4;     // the average-z scales
    unsigned        flag;
} gteState_t;

extern gteState_t gte;

// What the port notes beside it, for what only the port draws: the game never sees it, and a save state does not have it.
typedef struct {
    unsigned short  fraction[3][2]; // what the unit rounds off of the last three screen places, in 65536ths of a dot
    const void      *from[3];       // where the three input vectors came from, and
    void            *corner[3];     // the last three screen places as corners of the scene (between.c)
} gteNotes_t;

extern gteNotes_t gteNotes;

// the matrix and translation Gte_Mvmva takes
enum { GTE_ROT, GTE_LIGHT, GTE_COLOR };
enum { GTE_TR, GTE_BK, GTE_FC, GTE_NONE };

void Gte_StorePlace( void *to, int i );             // screen place i, a word
void Gte_LoadVector( int i, const void *sv );
void Gte_LoadMatrix( short dst[3][3], const void *m );
void Gte_LoadTrans( int dst[3], const void *m );
void Gte_Rtps( int i, int last );                   // rotate, translate, project vector i
void Gte_Rtpt( void );
void Gte_Mvmva( int matrix, const int in[3], int trans, int shift, int lm );
void Gte_MvmvaVector( int matrix, int i, int trans, int shift, int lm );
void Gte_Nclip( void );
void Gte_Avsz3( void );
void Gte_Avsz4( void );
void Gte_Ncs( int i );                              // normal colour
void Gte_Nccs( int i );                             // normal colour, times the input colour
void Gte_Ncds( int i );                             // ... and depth cued
void Gte_Dpcs( void );                              // depth cue the input colour

#endif
