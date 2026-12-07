/* isoextract: copy every file of a PlayStation disc image (MODE2/2352, ISO9660, Form 1 user data)
   into a directory, under its base name (the flat layout of extracted/), and write filelist.txt
   (lba size path). Usage: isoextract <image.bin> <outdir> */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static FILE *img;
static const char *outdir;
static FILE *list;

static void sector( unsigned lba, unsigned char *buf )
{
    if ( fseek( img, (long)lba * 2352 + 24, SEEK_SET ) != 0 || fread( buf, 1, 2048, img ) != 2048 ) {
        fprintf( stderr, "isoextract: cannot read sector %u\n", lba );
        exit( 1 );
    }
}

static unsigned char *readext( unsigned lba, unsigned size )
{
    unsigned n = ( size + 2047 ) / 2048, i;
    unsigned char *data = malloc( (size_t)n * 2048 + 1 );
    if ( !data ) { perror( "malloc" ); exit( 1 ); }
    for ( i = 0; i < n; i++ ) sector( lba + i, data + (size_t)i * 2048 );
    return data;
}

static unsigned le32( const unsigned char *p )
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24;
}

static void walk( unsigned lba, unsigned size, const char *path )
{
    unsigned char *data = readext( lba, size );
    unsigned i = 0;
    while ( i < size ) {
        unsigned n = data[i];
        if ( n == 0 ) { i = ( i / 2048 + 1 ) * 2048; continue; }
        unsigned char *rec = data + i;
        unsigned elba = le32( rec + 2 ), esize = le32( rec + 10 ), flags = rec[25], nl = rec[32];
        char name[256], p[1024];
        i += n;
        if ( nl == 1 && ( rec[33] == 0 || rec[33] == 1 ) ) continue;
        memcpy( name, rec + 33, nl );
        name[nl] = 0;
        char *semi = strchr( name, ';' );
        if ( semi ) *semi = 0;
        snprintf( p, sizeof p, "%s/%s", path, name );
        if ( flags & 2 ) { walk( elba, esize, p ); continue; }
        char dst[2048];
        snprintf( dst, sizeof dst, "%s/%s", outdir, name );
        unsigned char *file = readext( elba, esize );
        FILE *o = fopen( dst, "wb" );
        if ( !o || fwrite( file, 1, esize, o ) != esize ) { perror( dst ); exit( 1 ); }
        fclose( o );
        free( file );
        fprintf( list, "%7u %10u %s\n", elba, esize, p );
    }
    free( data );
}

int main( int argc, char **argv )
{
    unsigned char pvd[2048];
    char lp[2048];
    if ( argc != 3 ) { fprintf( stderr, "usage: isoextract <image.bin> <outdir>\n" ); return 2; }
    if ( !( img = fopen( argv[1], "rb" ) ) ) { perror( argv[1] ); return 1; }
    outdir = argv[2];
    mkdir( outdir, 0755 );
    sector( 16, pvd );
    if ( memcmp( pvd + 1, "CD001", 5 ) != 0 ) {
        fprintf( stderr, "isoextract: no ISO9660 volume (expects a MODE2/2352 .bin)\n" );
        return 1;
    }
    snprintf( lp, sizeof lp, "%s/filelist.txt", outdir );
    if ( !( list = fopen( lp, "w" ) ) ) { perror( lp ); return 1; }
    walk( le32( pvd + 156 + 2 ), le32( pvd + 156 + 10 ), "" );
    fclose( list );
    return 0;
}
