#include <stddef.h>
#include "map.h"
#include "logic.h"

#ifndef _SYMBOLES_
#define _SYMBOLES_

#define INVISIBLE 0
#define VISIBLE 1

typedef struct{
    wchar_t closed;
    wchar_t up;
    wchar_t down;
    wchar_t left;
    wchar_t right;

}Pacman_Symble;

typedef struct{
    wchar_t normal;
    wchar_t eatable;
}Gost_Symble;

typedef struct {
    Pacman_Symble pacman;
    Gost_Symble gost;
    wchar_t powerup;
}Symboles;


extern const Symboles symb;
//print the emtpy game map at the start
void draw_map(WINDOW * win, const Map map);

void reset_koordinate(wchar_t * map, Koordinate pos);

void draw_pacman(wchar_t * map, Koordinate pos);

void draw_gost(wchar_t * map, Koordinate pos, bool powerup);

int move_entity(Map * map, Koordinate *pos, const Koordinate delta, const wchar_t _char);

int move_pacman(Map *map, Koordinate *pos, const DIR dir);

void clear_dot(Map *map, Koordinate pos, int *dot_counter);
#endif //_SYMBOLES_
