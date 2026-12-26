// modfiles.h -- the files of a mod, whether it is a folder or a .zip (modfiles.c)
//
// A path may lead into a zip as into a folder: "mods/Thing.zip/music/town.ogg". Everything that reads a mod goes through here.
#ifndef SYS_MODFILES_H
#define SYS_MODFILES_H

#include <limits.h>
#include <stdio.h>
#include "layer.h"
#include "zipfile.h"

typedef struct { char path[PATH_MAX]; char name[256]; int isFolder; } found_t;

enum { PATH_NOTHING, PATH_FILE, PATH_FOLDER, PATH_ZIP };        // PATH_ZIP: the zip itself, which is a folder too

int  ModPath_Is( const char *path );
const char *ModPath_Wrong( const char *path );          // of a zip, or of a path into one: why it cannot be used, or NULL
void ModPath_Root( const char *path, char *to );        // where a mod begins: some have a folder around everything. to: PATH_MAX
int  ModPath_In( const char *root, const char *way, char *to );         // a way from there, in large or small letters: what is there (PATH_...). to: PATH_MAX
int  Folder_List( const char *path, found_t **list );   // by their names, without hidden ones; -1 when it cannot be read. To be freed

// One file. What is packed in a zip is in memory, all else is read at its place.
typedef struct {
    FILE            *file;                      // NULL: it is in "bytes"
    unsigned char   *bytes;
    unsigned        from, size;                 // the first byte in "file"
    char            why[100];
} modFile_t;

int  ModFile_Open( const char *path, unsigned most, modFile_t *to );    // most: bytes of memory that it may take. 0, and why
void ModFile_Close( modFile_t *of );
zip_t *ModFile_OpenZip( const char *path, const zipEntry_t **entry );  // the one that this file is in, for who reads it bit by bit. NULL: it is in none
unsigned ModFile_Size( const char *path );              // 0: it is not there, or too large
int  ModFile_Head( const char *path, unsigned char *to, int size );     // its first bytes: how many
char *ModFile_Text( const char *path, unsigned most );                  // with a 0 behind it, without the mark that some editors write; NULL: it cannot be read
unsigned ModFile_Stamp( const char *path, unsigned sum, int depth );    // of a file, or of all in a folder: another number when one of them is another

// The same as a store of a layer (layer.h). ModFile_Why: after -1.
int  ModFile_AddTo( layer_t *to, const char *path, unsigned most );
const char *ModFile_Why( void );

#endif
