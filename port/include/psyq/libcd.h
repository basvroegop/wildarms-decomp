// libcd.h -- the CD drive (port/psyq/libcd.c) and films from it (port/psyq/film.c)
#ifndef PORT_LIBCD_H
#define PORT_LIBCD_H

// a place on the disc as the drive wants it, each number in BCD: 75 sectors in a second
typedef struct {
    u_char  minute, second, sector, track;
} CdlLOC;

// which of the sounds that lie between each other on the disc
typedef struct {
    u_char  file, chan;
    u_short pad;
} CdlFILTER;

typedef struct {
    CdlLOC  pos;
    u_long  size;
    char    name[16];
} CdlFILE;

typedef void (*CdlCB)( u_char status, u_char *result );

// the drive's commands
enum {
    CdlNop = 0x01, CdlSetloc, CdlReadN = 0x06, CdlStop = 0x08, CdlPause, CdlMute = 0x0B, CdlDemute, CdlSetfilter, CdlSetmode,
    CdlGetlocP = 0x11, CdlSeekL = 0x15, CdlSeekP
};

// of CdlSetmode
#define CdlModeSF       0x08            // only the sounds that CdlSetfilter names
#define CdlModeRT       0x40            // those are played
#define CdlModeSpeed    0x80            // twice as fast
#define CdlModeStream   0x100           // for CdRead2 only: a film

// in the first byte of an answer
#define CdlStatStandby  0x02            // the disc turns
#define CdlStatRead     0x20

// what CdSync, CdReady and their callbacks say
enum { CdlNoIntr, CdlDataReady, CdlComplete, CdlDiskError = 5 };

int     CdInit( void );
void    CdFlush( void );
int     CdControl( u_char com, u_char *param, u_char *result );
int     CdControlB( u_char com, u_char *param, u_char *result );
int     CdControlF( u_char com, u_char *param );
int     CdSync( int mode, u_char *result );
CdlCB   CdReadyCallback( CdlCB func );
void    *CdDataCallback( void (*func)() );
int     CdGetSector( void *madr, int size );
int     CdRead2( long mode );
#define CdSeekL( p )            CdControl( CdlSeekL, (u_char *)( p ), 0 )
CdlFILE *CdSearchFile( CdlFILE *file, char *name );
CdlLOC  *CdIntToPos( int i, CdlLOC *p );
int     CdPosToInt( CdlLOC *p );

// what stands at the front of every sector of a film
typedef struct {
    u_short id, type;
    u_short secCount, nSectors;         // which sector of this picture, of how many
    u_long  frameCount, frameSize;
    u_short width, height;
    u_long  more[2];
} StHEADER;

extern int StCdIntrFlag;                // a sector has come while the drive's interrupt had to wait

void    StSetRing( u_long *ring_addr, u_long ring_size );
void    StSetStream( u_long mode, u_long start_frame, u_long end_frame, void (*func1)(), void (*func2)() );
u_long  StGetNext( u_long **addr, u_long **header );
u_long  StFreeRing( u_long *base );
void    StCdInterrupt( void );

#endif
