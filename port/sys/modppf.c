// modppf.c -- mods as PPF files, versions 1, 2 and 3 (written from descriptions of the format)
//
// "PPF10", "PPF20" or "PPF30", the number of the version once more (0, 1, 2), and a line of 50 letters about the patch. Then
//   version 1: nothing more
//   version 2: the size of the image it was made from, and 1024 bytes of that image
//   version 3: the kind of image, whether there are such 1024 bytes, whether each change comes with what was there before, a spare byte; and
//              those 1024 bytes
// and then the changes until the end: a place in the image (4 bytes, 8 in version 3), how many (1 byte), the new bytes and, in version 3, maybe the
// old ones. Behind them there may be a longer text, between two marks.
//
// The 1024 bytes and the old ones say whether this is the disc that the patch was made for.
#include <stdlib.h>
#include <string.h>
#include "discimage.h"
#include "layer.h"

#define ABOUT_BYTES     50
#define BLOCK_BYTES     1024
#define BLOCK_AT        0x9320                  // of an image with 2352 bytes a sector
#define TEXT_BEGINS     "@BEGIN_FILE_ID.DIZ"
#define TEXT_ENDS       "@END_FILE_ID.DIZ"
#define TEXT_MOST       4096
#define OLD_LOOKED_AT   20000                   // changes; more of them say no more
#define PLACE_MOST      0x7FFFFFFF

static const char   otherDisc[] = "It was made for another disc: what it wants to change is not what is there.";
static const char   damaged[] = "The file is damaged: it ends in the middle of something.";

static int Find( const unsigned char *in, int size, const char *mark )
{
    int length = strlen( mark ), at;

    for ( at = 0; at + length <= size && memcmp( in + at, mark, length ); at++ ) {
    }
    return at + length <= size ? at : -1;
}

// The text at the end: where it begins, or the end of the file. It says more than the line, so it takes its place.
static unsigned ReadText( patch_t *to, const store_t *file )
{
    unsigned char   *end = malloc( TEXT_MOST );
    unsigned        size = file->size < TEXT_MOST ? file->size : TEXT_MOST, at = file->size;
    int             first, last;

    if ( end && Store_Read( file, file->size - size, end, size ) ) {
        first = Find( end, size, TEXT_BEGINS );
        last = Find( end, size, TEXT_ENDS );
        if ( first >= 0 && last >= first + (int)strlen( TEXT_BEGINS ) && size - last <= strlen( TEXT_ENDS ) + 4 ) {
            int from = first + strlen( TEXT_BEGINS ), length = last - from;

            length = length < (int)sizeof( to->about ) - 1 ? length : (int)sizeof( to->about ) - 1;
            memcpy( to->about, end + from, length );
            to->about[length] = 0;
            at = file->size - size + first;
        }
    }
    free( end );
    return at;
}

static int IsBlockRight( patch_t *to, reader_t *from, int *isRead )
{
    unsigned char theirs[BLOCK_BYTES], ours[BLOCK_BYTES];

    *isRead = Reader_Bytes( from, theirs, BLOCK_BYTES ) && Space_Read( &to->space, NULL, BLOCK_AT, ours, BLOCK_BYTES );
    return *isRead && !memcmp( theirs, ours, BLOCK_BYTES );
}

// Whether what was there before is what is there now. The check bytes of a sector do not count: some programs that write images make them anew.
static int IsOldRight( const patch_t *to, unsigned at, const unsigned char *was, const unsigned char *new, int size )
{
    unsigned char   now[256], kind;
    int             i;

    if ( !Space_Read( &to->space, NULL, at, now, size ) ) {
        return 0;
    }
    for ( i = 0; i < size; i++ ) {
        unsigned within = ( at + i ) % RAW_BYTES;

        if ( now[i] == was[i] || now[i] == new[i] || ( to->space.sector < 0 && within < 16 ) ) {
            continue;
        }
        if ( to->space.sector >= 0 || within < RAW_HEAD + DATA_BYTES || !Space_Read( &to->space, NULL, at + i - within + 18, &kind, 1 ) || kind & 0x20 ) {
            return 0;
        }
    }
    return 1;
}

int Ppf_Read( patch_t *to )
{
    const store_t   *file = &to->layer.stores[to->store];
    reader_t        from;
    unsigned char   head[6], new[256], was[256];
    int             version, isRead, hasOld = 0, hasBlock = 0, looked = 0;

    Reader_Start( &from, file );
    if ( !Reader_Bytes( &from, head, 6 ) || memcmp( head, "PPF", 3 ) || head[3] < '1' || head[3] > '3' || head[4] != '0' ) {
        return Patch_Refuse( to, "This is no PPF file, or of a version that is not known here." );
    }
    version = head[3] - '0';
    if ( head[5] != version - 1 ) {
        return Patch_Refuse( to, "The file is damaged: it does not agree with itself about its version." );
    }
    if ( !Reader_Bytes( &from, to->about, ABOUT_BYTES ) ) {
        return Patch_Refuse( to, damaged );
    }
    to->about[ABOUT_BYTES] = 0;
    if ( version == 2 ) {
        Reader_Skip( &from, 4 );                // the size of the image: some discs are read with some empty sectors more
        hasBlock = 1;
    } else if ( version == 3 ) {
        int kind = Reader_Byte( &from );

        hasBlock = Reader_Byte( &from );
        hasOld = Reader_Byte( &from );
        Reader_Skip( &from, 1 );
        if ( kind != 0 && to->space.sector < 0 ) {
            return Patch_Refuse( to, "It was made for another kind of image (.gi), where everything has another place." );
        }
        if ( hasBlock > 1 || hasOld > 1 ) {
            return Patch_Refuse( to, "The file is damaged: its beginning makes no sense." );
        }
    }
    if ( hasBlock && to->space.sector >= 0 ) {
        Reader_Skip( &from, BLOCK_BYTES );      // of the image, and this is for one file
    } else if ( hasBlock ) {
        if ( !IsBlockRight( to, &from, &isRead ) ) {
            return Patch_Refuse( to, "%s", isRead ? "It was made for another disc: another release of the game, or another region." : damaged );
        }
        to->knowsDisc = 1;
    }
    from.end = ReadText( to, file );
    if ( from.wrong || from.at > from.end ) {
        return Patch_Refuse( to, damaged );
    }
    while ( Reader_Left( &from ) ) {
        unsigned    at = Reader_Number( &from, 4, 0 ), high = version == 3 ? Reader_Number( &from, 4, 0 ) : 0, size = Reader_Byte( &from );
        unsigned    data = from.at;

        if ( hasOld && looked < OLD_LOOKED_AT ) {
            Reader_Bytes( &from, new, size );
            Reader_Bytes( &from, was, size );
        } else {
            Reader_Skip( &from, hasOld ? size * 2 : size );
        }
        if ( from.wrong ) {
            return Patch_Refuse( to, damaged );
        }
        if ( high || at > to->space.size || size > to->space.size - at ) {
            return Patch_Refuse( to, "It was made for another disc: it goes on behind the end of %s.", to->space.sector < 0 ? "this one" : "the file" );
        }
        if ( hasOld && looked++ < OLD_LOOKED_AT && !IsOldRight( to, at, was, new, size ) ) {
            return Patch_Refuse( to, otherDisc );
        }
        Pieces_Add( &to->layer.pieces, at, size, FROM_STORE, to->store, data );
    }
    to->knowsDisc |= hasOld && looked;
    return 1;
}
