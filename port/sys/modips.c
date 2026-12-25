// modips.c -- mods as IPS files (written from descriptions of the format)
//
// "PATCH"; then changes, each a place (3 bytes, the high one first), how many (2 bytes) and the new bytes. None at all means that two more bytes
// say how often the one after them is repeated. "EOF" ends it, and behind that there may be a new size, 3 bytes.
//
// A place of 3 bytes reaches 16 MB. Of the disc that is the beginning, which has the programs' folder at most, so what is made of this kind for a
// disc is mostly for one of its files: the patch then has the file's name (mods.c). An IPS file does not say what it was made for.
#include <string.h>
#include "layer.h"

#define PLACE_EOF       0x454F46

int Ips_Read( patch_t *to )
{
    reader_t        from;
    char            head[5];

    Reader_Start( &from, &to->layer.stores[to->store] );
    if ( !Reader_Bytes( &from, head, 5 ) || memcmp( head, "PATCH", 5 ) ) {
        return Patch_Refuse( to, "This is no IPS file." );
    }
    for ( ;; ) {
        unsigned at = Reader_Number( &from, 3, 1 ), size, data;

        if ( at == PLACE_EOF && ( Reader_Left( &from ) == 0 || Reader_Left( &from ) == 3 ) && !from.wrong ) {
            break;
        }
        size = Reader_Number( &from, 2, 1 );
        if ( size ) {
            data = from.at;
            Reader_Skip( &from, size );
            Pieces_Add( &to->layer.pieces, at, size, FROM_STORE, to->store, data );
        } else {
            size = Reader_Number( &from, 2, 1 );
            Pieces_Add( &to->layer.pieces, at, size, FROM_BYTE, 0, Reader_Byte( &from ) );
        }
        if ( from.wrong ) {
            return Patch_Refuse( to, "The file is damaged: it ends in the middle of something." );
        }
        if ( at + size > to->space.size ) {
            return Patch_Refuse( to, "It was made for something else: it goes on behind the end of %s.", to->space.sector < 0 ? "the disc" : "the file" );
        }
    }
    if ( Reader_Left( &from ) == 3 && to->space.sector >= 0 ) {
        unsigned size = Reader_Number( &from, 3, 1 );

        if ( !size || size > to->space.size ) {                 // it can only make it shorter
            return Patch_Refuse( to, "The file is damaged: the size it gives makes no sense." );
        }
        to->newSize = size;
    }
    return 1;
}
