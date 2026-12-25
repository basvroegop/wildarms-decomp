// libpress.h -- the picture decoder: port/psyq/libpress.c
#ifndef PORT_LIBPRESS_H
#define PORT_LIBPRESS_H

int     DecDCTvlc( u_long *bs, u_long *buf );
void    DecDCTReset( int mode );
void    DecDCTin( u_long *buf, int mode );
void    DecDCTout( u_long *buf, int size );
int     DecDCToutCallback( void (*func)() );

#endif
