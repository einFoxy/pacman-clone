#define NCURSES_WIDECHAR 1
#include <ncursesw/ncurses.h>

#ifndef _MAP_
#define _MAP_

#define YMAX 19
#define XMAX 38
#define GOST_COUNT 4
#define DOT_COUNT (174)

#define LOCATION(map, y, x) (map[(y) * XMAX + (x) ])
#undef Entity

typedef struct  {
    int y;
    int x;
}Koordinate;

typedef struct {
    wchar_t arena[YMAX*XMAX];
    wchar_t item[YMAX*XMAX];
}Map;

typedef struct {
    Koordinate pos;
    int color;
    wchar_t symbl;
}Entity;

extern Map map;

extern Entity pacman_entity;
extern Entity gosts_entity[GOST_COUNT];

#endif //_MAP_
