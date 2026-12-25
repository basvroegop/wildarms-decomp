// gtemac.h -- several steps of the geometry unit in one: port/include/inline_c.h has the steps
#ifndef PORT_GTEMAC_H
#define PORT_GTEMAC_H

#include <inline_c.h>

// a point turned by the matrix that is loaded, nothing added
#define gte_ApplyRotMatrix( from, to )      { gte_ldv0( from ); gte_rtv0(); gte_stlvnl( to ); }

#endif
