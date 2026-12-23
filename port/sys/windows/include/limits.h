// limits.h -- for Windows: paths as long as on Linux (Windows' own 260 letters are more bytes than that in UTF-8)
#include_next <limits.h>
#undef PATH_MAX
#define PATH_MAX        4096
