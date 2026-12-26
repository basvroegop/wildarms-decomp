// zipfile.h -- a .zip: what is in it, and its files without writing them anywhere (zipfile.c)
#ifndef SYS_ZIPFILE_H
#define SYS_ZIPFILE_H

#include <stdio.h>

typedef struct {
    char        *name;                          // the way to it in the zip: "music/town.ogg"
    unsigned    head;                           // where its own head is
    unsigned    packed, size;                   // bytes, there and unpacked
    unsigned    sum;
    int         method;                         // 0: as it is, 8: packed
} zipEntry_t;

typedef struct {
    FILE        *file;
    unsigned    size;                           // of the zip
    zipEntry_t  *entries;                       // by their names; files only
    int         count;
    char        *names;
} zip_t;

zip_t *Zip_Open( const char *path, char *why, int size );       // NULL, and why it is not to be used
void Zip_Close( zip_t *of );
const zipEntry_t *Zip_Find( const zip_t *in, const char *name );        // large or small letters
int  Zip_DataAt( const zip_t *in, const zipEntry_t *of, unsigned *at );         // where its bytes begin; 0: the zip is damaged there

// A file of any size, from its beginning on. It has to come out as large as the zip says and with the right sum.
typedef struct zipStream_s zipStream_t;

zipStream_t *Zip_Begin( const zip_t *in, const zipEntry_t *of );        // NULL: it cannot be read
int  Zip_More( zipStream_t *of, unsigned char *to, int size );          // how many, 0 at the end; -1: it is damaged
void Zip_End( zipStream_t *of );

#endif
