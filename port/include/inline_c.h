// inline_c.h -- the SDK's GTE macros the game uses, on port/psyq/gte.c instead of MIPS assembly
//
// Only the macros the game's source names are here; another one gives a compile or link error.
#ifndef PORT_INLINE_C_H
#define PORT_INLINE_C_H

#include "gte.h"

#define PORT_WORD( p )              ( *(int *)( p ) )
#define PORT_HALF( p, ofs )         ( *(short *)( (char *)( p ) + ( ofs ) ) )

// loading
#define gte_ldv0( r0 )              Gte_LoadVector( 0, r0 )
#define gte_ldv3( r0, r1, r2 )      ( Gte_LoadVector( 0, r0 ), Gte_LoadVector( 1, r1 ), Gte_LoadVector( 2, r2 ) )
#define gte_ldclmv( r0 )            Gte_LoadColumn( r0 )
#define gte_SetRotMatrix( r0 )      Gte_LoadMatrix( gte.rot, r0 )
#define gte_SetTransMatrix( r0 )    Gte_LoadTrans( gte.trans, r0 )

// the operations
#define gte_rtps()                  Gte_Rtps( 0, 1 )
#define gte_rtpt()                  Gte_Rtpt()
#define gte_rtv0()                  Gte_MvmvaVector( GTE_ROT, 0, GTE_NONE, 12, 0 )
#define gte_rtir()                  Gte_Mvmva( GTE_ROT, gte.ir, GTE_NONE, 12, 0 )
#define gte_nclip()                 Gte_Nclip()
#define gte_avsz3()                 Gte_Avsz3()

// storing
#define gte_stsxy( r0 )             ( PORT_WORD( r0 ) = PORT_WORD( gte.sxy[2] ) )
#define gte_stsxy3( r0, r1, r2 )    ( PORT_WORD( r0 ) = PORT_WORD( gte.sxy[0] ), \
                                      PORT_WORD( r1 ) = PORT_WORD( gte.sxy[1] ), \
                                      PORT_WORD( r2 ) = PORT_WORD( gte.sxy[2] ) )
#define gte_stsxy3_ft4( r0 )        gte_stsxy3( (char *)( r0 ) + 8, (char *)( r0 ) + 16, (char *)( r0 ) + 24 )
#define gte_stszotz( r0 )           ( PORT_WORD( r0 ) = gte.sz[3] >> 2 )
#define gte_stotz( r0 )             ( PORT_WORD( r0 ) = gte.otz )
#define gte_stopz( r0 )             ( PORT_WORD( r0 ) = gte.mac0 )
#define gte_stflg( r0 )             ( PORT_WORD( r0 ) = gte.flag )
#define gte_stclmv( r0 )            ( PORT_HALF( r0, 0 ) = gte.ir[0], PORT_HALF( r0, 6 ) = gte.ir[1], \
                                      PORT_HALF( r0, 12 ) = gte.ir[2] )
#define gte_stlvnl( r0 )            ( ( (int *)( r0 ) )[0] = gte.mac[0], ( (int *)( r0 ) )[1] = gte.mac[1], \
                                      ( (int *)( r0 ) )[2] = gte.mac[2] )

// a column of a matrix: the halfwords 6 bytes apart
void Gte_LoadColumn( const void *m );

#endif
