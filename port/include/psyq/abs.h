// abs.h -- a number without its sign, as a macro and as a function
#ifndef PORT_ABS_H
#define PORT_ABS_H

#define ABS( x )    ( ( x ) >= 0 ? ( x ) : -( x ) )

int     abs( int x );

#endif
