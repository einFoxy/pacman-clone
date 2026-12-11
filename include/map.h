#define NCURSES_WIDECHAR 1
#include <ncursesw/ncurses.h>

#ifndef _MAP_
#define _MAP_

#define YMAX 19
#define XMAX 38
#define GOSTCOUNT 4
#define MAXDOTS 164             //dots to collect to win

#define LOCATION(map, y, x) (map[(y) * XMAX + (x) ])

typedef struct  {
    int y;
    int x;
}Koordinate;

typedef struct {
    wchar_t arena[YMAX*XMAX];
    wchar_t item[YMAX*XMAX];
    wchar_t entity[YMAX*XMAX];
}Map;
extern Map map;

extern Koordinate pacpos;
extern Koordinate gostpos[GOSTCOUNT];

#endif //_MAP_
