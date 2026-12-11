#include <string.h>
#include <stddef.h>
#include "draw.h"
#include "map.h"
#define NCURSES_WIDECHAR 1
#include <ncursesw/ncurses.h>

const static Koordinate tp_left_pos = {0,9};
const static Koordinate tp_right_pos = {XMAX-1, 9};

const Symboles symb = {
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
        .normal = L'ᗣ',
        .eatable = L'ᗢ',
    },
    .powerup = L'⚡',
};

void draw_char(wchar_t * map, Koordinate pos, wchar_t symb){
    wchar_t * _char = &(map[pos.y*XMAX + pos.x]);
    *_char = symb;
}

void reset_koordinate(wchar_t * map, Koordinate pos){
    draw_char(map, pos, L' ');
}
void clear_dot(Map *map, Koordinate pos, int *dot_counter){
    if(LOCATION(map->item, pos.y, pos.x) == L'·'){
        (*dot_counter)++;
        reset_koordinate(map->item, pos);
    }
}

void draw_pacman(wchar_t * map, Koordinate pos){
    draw_char(map, pos, symb.pacman.right);
}

void draw_gost(wchar_t * map, Koordinate pos, bool powerup){
    draw_char(map, pos, symb.gost.normal);
}
void draw_map(WINDOW * win, const Map map){
    wchar_t fusedmap[YMAX * XMAX];

    for(int i = 0; i < YMAX * XMAX; i++){
        if(map.entity[i] != L' ')
            fusedmap[i] = map.entity[i];
        else if(map.item[i] != L' ')
            fusedmap[i] = map.item[i];
        else 
            fusedmap[i] = map.arena[i];
    }

    werase(win);  // clear previous frame
    waddnwstr(win,fusedmap, XMAX*YMAX);
    wrefresh(win);
}

int move_entity_rel(Map * map, Koordinate *current_pos, const Koordinate delta, const wchar_t _char){
    reset_koordinate(map->entity, *current_pos);
    current_pos->x += delta.x;
    current_pos->y += delta.y;
    draw_char(map->entity, *current_pos, _char);
    return 0;
}

int move_entity_abs(Map * map, Koordinate *current_pos, const Koordinate new_pos, const wchar_t _char){
    reset_koordinate(map->entity, *current_pos);
    current_pos->x = new_pos.x;
    current_pos->y = new_pos.y;
    draw_char(map->entity, *current_pos, _char);
    return 0;
}

int move_pacman(Map *map, Koordinate *pos, const DIR dir){

    wchar_t _symb;
    Koordinate delta = {.x=0, .y=0};
    static Koordinate last_delta = {.x=0, .y=0};
    static bool closed_mouth = 0; 
    switch(dir){
        case UP_DIR:
            _symb=symb.pacman.up;
            delta.y -=1;
            break;
        case DOWN_DIR:
            _symb=symb.pacman.down;
            delta.y +=1;
            break;
        case LEFT_DIR:
            _symb=symb.pacman.left;
            delta.x -=2;
            break;
        case RIGHT_DIR:
            _symb=symb.pacman.right;
            delta.x +=2;
            break;
        default: 
            return -1;
            break;
    }
    if(closed_mouth) _symb= symb.pacman.closed;
    closed_mouth = !closed_mouth;


    //if pacnam is on teleporter
    {
        Koordinate new_pos = pacpos;
        if (LOCATION(map->arena, pos->y + delta.y, pos->x + delta.x) == L'◀'){
            new_pos.x = 0 + 2; //tp packamn to the right of the telepoter
            return move_entity_abs(map, pos, new_pos, _symb);
        }
        if (LOCATION(map->arena, pos->y + delta.y, pos->x + delta.x) == L'▶'){
            new_pos.x = XMAX - 4; //tp packamn to the left of the telepoter
            return move_entity_abs(map, pos, new_pos, _symb);
        } 
    }

    //check if new location is a walking space
    if(LOCATION(map->arena, pos->y + delta.y, pos->x + delta.x) == L' '){
        //not changing delta before applying it 

        // check if we have a new delta, if yes update the last delat value
        if((last_delta.y != delta.y) && (last_delta.x != delta.x)){
            last_delta = delta;
        }

    }
    else { //invalide move

        //check if last input is even valid, if yes we keep the old direction
        if(LOCATION(map->arena, pos->y + last_delta.y, pos->x + last_delta.x) != L' '){ 
            delta = last_delta;
        }
        //if old and now direcotion are not possilbe set delat to 0
        delta.y = 0;
        delta.x = 0;
    }

    return move_entity_rel(map, pos, delta, _symb);
}



