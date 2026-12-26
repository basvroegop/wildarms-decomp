// seqplay.h -- a tune as notes and instruments in the later form of Sony's library (othermusic.c finds it on a disc), for who plays it (seqplay.c)
#ifndef SYS_SEQPLAY_H
#define SYS_SEQPLAY_H

#include "othermusic.h"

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
    part_t  tune;                               // its notes ("SSsq"), not packed
    part_t  bank;                               // the instruments ("SShd")...
    part_t  samples;                            // ...and what they are made of, in the console's packing
    int     echoKind, echoDepth;                // as in otherPiece_t
} notes_t;

// 0: it could not be made, and why.
int SeqPlay_Make( const notes_t *notes, const volatile int *stop, otherSound_t *to, char *why, int size );

#endif
