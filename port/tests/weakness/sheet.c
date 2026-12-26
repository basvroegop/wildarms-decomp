// sheet.c -- the marks as they are drawn, as text for weakness.py: for each its number, how fine it is, x, y, colour and how much it covers
#include <stdio.h>
#include "../../sys/weakmarks.c"

int main( void )
{
    int mark, by, x, y;

    WeakMarks_Make();
    for ( mark = 0; mark < MARKS; mark++ ) {
        for ( by = 1; by <= FINEST; by++ ) {
            for ( y = 0; y < MARK_SIDE * by; y++ ) {
                for ( x = 0; x < MARK_SIDE * by; x++ ) {
                    const markDot_t *dot = WeakMarks_Dot( mark, by, x, y );

                    printf( "%d %d %d %d %u %u\n", mark, by, x, y, dot->colour, dot->part );
                }
            }
        }
    }
    return 0;
}
