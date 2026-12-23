// tables.h -- tables.c, for port/psyq/libgte.c and libsnd.c
#ifndef PORT_TABLES_H
#define PORT_TABLES_H

void Table_Sine( short quarter[1025] );                                         // 0..90 degrees, 4096 is 1
void Table_Roots( unsigned short root[192], unsigned short inverse[192] );      // of 1..4 in steps of 1/64
void Table_Pitches( unsigned short pitch[192] );                                // an octave, 4096 is its first note

#endif
