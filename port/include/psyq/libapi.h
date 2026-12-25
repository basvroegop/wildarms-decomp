// libapi.h -- the BIOS: events, clocks, controllers, other programs (port/psyq/libapi.c) and memory cards (port/psyq/libcard.c)
#ifndef PORT_LIBAPI_H
#define PORT_LIBAPI_H

#include <kernel.h>

long    OpenEvent( unsigned long desc, long spec, long mode, long (*func)() );
long    CloseEvent( long event );
long    EnableEvent( long event );
long    DisableEvent( long event );
long    TestEvent( long event );
void    UnDeliverEvent( unsigned long desc, unsigned long spec );

int     EnterCriticalSection( void );
void    ExitCriticalSection( void );

long    SetRCnt( unsigned long spec, unsigned short target, long mode );
long    GetRCnt( unsigned long spec );
long    ResetRCnt( unsigned long spec );
long    StartRCnt( unsigned long spec );
long    StopRCnt( unsigned long spec );

long    InitPAD( char *buffer0, long size0, char *buffer1, long size1 );
long    StartPAD( void );
void    StopPAD( void );
void    ChangeClearPAD( long value );

long    Exec( struct EXEC *exec, long argc, char **argv );
long    LoadExec( char *name, unsigned long stack, unsigned long size );
unsigned long SetSp( unsigned long sp );

long    Krom2RawAdd( unsigned long code );      // a letter of the BIOS, by its Shift JIS code

void    InitCARD( long val );
long    StartCARD( void );
long    StopCARD( void );
void    _bu_init( void );
void    _96_init( void );
void    _new_card( void );
long    _card_info( long chan );
long    _card_load( long chan );
long    _card_write( long chan, long sector, unsigned char *buf );

long    format( char *path );
long    open( char *path, unsigned long flags );
long    close( long fd );
long    lseek( long fd, long offset, long from );
long    read( long fd, void *buf, long n );
long    write( long fd, void *buf, long n );
long    erase( char *path );
long    undelete( char *path );
long    rename( char *from, char *to );
struct DIRENTRY *firstfile( char *path, struct DIRENTRY *entry );
struct DIRENTRY *nextfile( struct DIRENTRY *entry );

#endif
