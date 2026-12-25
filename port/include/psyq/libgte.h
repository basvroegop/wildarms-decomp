// libgte.h -- vectors, matrices and angles: port/psyq/libgte.c on port/psyq/gte.c
//
// A turn is 4096, and so is the number 1 in a matrix and in what rsin and rcos give.
#ifndef PORT_LIBGTE_H
#define PORT_LIBGTE_H

#define ONE         4096

typedef struct {
    short   m[3][3];        // the rotation, a row for each coordinate that comes out
    long    t[3];           // what is added
} MATRIX;

typedef struct {
    long    vx, vy, vz, pad;
} VECTOR;

typedef struct {
    short   vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    short   vx, vy;
} DVECTOR;

typedef struct {
    u_char  r, g, b, cd;    // cd: a primitive's code
} CVECTOR;

void    InitGeom( void );
void    SetGeomOffset( long ofx, long ofy );
void    SetGeomScreen( long h );

// what the geometry unit goes on with
void    SetRotMatrix( MATRIX *m );
void    SetTransMatrix( MATRIX *m );
void    SetLightMatrix( MATRIX *m );
void    SetColorMatrix( MATRIX *m );
void    SetBackColor( long rbk, long gbk, long bbk );
void    PushMatrix( void );
void    PopMatrix( void );

MATRIX  *RotMatrix( SVECTOR *r, MATRIX *m );
MATRIX  *RotMatrixYXZ( SVECTOR *r, MATRIX *m );
MATRIX  *TransMatrix( MATRIX *m, VECTOR *v );
MATRIX  *ScaleMatrix( MATRIX *m, VECTOR *v );
MATRIX  *MulMatrix0( MATRIX *m0, MATRIX *m1, MATRIX *m2 );      // m2 = m0 m1
MATRIX  *MulMatrix( MATRIX *m0, MATRIX *m1 );                   // m0 = m0 m1
MATRIX  *MulMatrix2( MATRIX *m0, MATRIX *m1 );                  // m1 = m0 m1
MATRIX  *CompMatrix( MATRIX *m0, MATRIX *m1, MATRIX *m2 );      // with what they add
VECTOR  *ApplyRotMatrix( SVECTOR *v0, VECTOR *v1 );

long    RotTransPers( SVECTOR *v0, long *sxy, long *p, long *flag );
long    RotTransPers4( SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1, long *sxy2, long *sxy3, long *p, long *flag );

int     rsin( int a );
int     rcos( int a );
long    ratan2( long y, long x );
int     catan( int a );
long    SquareRoot0( long a );
int     csqrt( int a );
long    VectorNormal( VECTOR *v0, VECTOR *v1 );

#endif
