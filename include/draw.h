#include <stddef.h>
#include "map.h"
#include "logic.h"

#ifndef _SYMBOLES_
#define _SYMBOLES_

#define INVISIBLE 0
#define VISIBLE 1

//color at index 0 is reserved and may not be used
#define PACMAN_COLOR      1
#define BLINKY_GOST_COLOR 2
#define PINKY_GOST_COLOR  3
#define INKY_GOST_COLOR   4
#define CLYDE_GOST_COLOR  5
#define MAP_COLOR         6
#define ITEM_COLOR        7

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

static constexpr Symboles c_symbl = {
    .pacman = {
        .closed = L'⭘',
        .up = L'ᗢ',
        .down = L'ᗣ',
        .left = L'ᗤ',
        .right = L'ᗧ',
    },
    .gost = {
        //.normal = L'ᗩ',
        //.eatable = L'ᗨ',
        .normal = L'󰊠',
        .eatable = L'ᗢ',
    },
    .powerup = L'⚡',

};


//print the emtpy game map 
void draw_map(WINDOW * win, const Map *map, const Entity *pacman, const Entity gosts[4]);
void draw_scores(WINDOW * win, int score);

int move_pacman(Map *map, Entity *pacman, const DIR dir);

void clear_dot(Map *map, Koordinate pos, int *dot_counter, int *score);

#endif //_SYMBOLES_
