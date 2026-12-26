// wa2music.h -- a piece of Wild Arms 2 as its disc has it (wa2disc.c), for who plays it (wa2play.c)
#ifndef SYS_WA2MUSIC_H
#define SYS_WA2MUSIC_H

#include "makemusic.h"

// Bytes of the disc. They are read through these only: what is not there is 0.
typedef struct { const unsigned char *data; int size; } part_t;

static inline int Part_Byte( part_t of, int at )
{
    return at >= 0 && at < of.size ? of.data[at] : 0;
}

static inline int Part_Half( part_t of, int at )
{
    return Part_Byte( of, at ) | Part_Byte( of, at + 1 ) << 8;
}

static inline int Part_Word( part_t of, int at )
{
    return (int)( Part_Half( of, at ) | (unsigned)Part_Half( of, at + 2 ) << 16 );
}

static inline part_t Part_From( part_t of, int at, int size )
{
    part_t none = { 0 }, part = { of.data + at, size };

    return at < 0 || size < 0 || at > of.size || size > of.size - at ? none : part;
}

typedef struct {
    part_t  tune;                               // its notes ("SSsq"), unpacked
    part_t  bank;                               // the instruments ("SShd")...
    part_t  samples;                            // ...and what they are made of, in the console's packing
    // four tables of that game's program
    part_t  pitches;                            // 16 a semitone
    part_t  pans;                               // two of them put together: 32 by 32
    part_t  sides;                              // how loud a pan is left and right
    part_t  echoes;                             // the kinds of echo: 33 halfwords each, where its memory begins and its registers
} wa2Music_t;

int Wa2_Play( const wa2Music_t *music, madePiece_t *to, char *why, int size );      // 0, and why

#endif
