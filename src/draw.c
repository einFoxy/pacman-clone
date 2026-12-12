#include <string.h>
#include <stddef.h>
#include "draw.h"
#include "map.h"
#define NCURSES_WIDECHAR 1
#include <ncursesw/ncurses.h>

void draw_char(wchar_t * map, Koordinate pos, wchar_t symbl){
    wchar_t * _char = &(map[pos.y*XMAX + pos.x]);
    *_char = symbl;
}

void reset_koordinate(wchar_t * map, Koordinate pos){
    draw_char(map, pos, L' ');
}

void clear_dot(Map *map, Koordinate pos, int *dot_counter, int *score){
    if(LOCATION(map->item, pos.y, pos.x) == L'·'){
        (*dot_counter)++;
        *score +=10;
        reset_koordinate(map->item, pos);
    }
    else if(LOCATION(map->item, pos.y, pos.x) == L'●'){
        (*dot_counter)++;
        *score +=50;
        reset_koordinate(map->item, pos);
        //powerup collecd -> start it
    }
}

void draw_map(WINDOW * win, const Map *map, const Entity *pacman, const Entity gosts[4]){
    werase(win);  // clear previous frame
                  
    int i = 0; //conter of all items in mase
    int n = 0; //conut of items to print
    bool printing_wall = true;
    while(i < YMAX * XMAX){
        if(printing_wall){
            //coppy arena zone
            if(map->arena[i] == L' '){
                if(n > 0) { 
                    wattron(win, COLOR_PAIR(MAP_COLOR));
                    waddnwstr(win,&map->arena[i-n], n);
                    wattroff(win, COLOR_PAIR(MAP_COLOR));
                }
                n = 0;
                printing_wall = false;
            }
            else{
                i++; n++;
            }
        }
        else
        {
            //for the void in arena fill with the item map
            if(map->arena[i] != L' '){
                if(n > 0) {
                    wattron(win, COLOR_PAIR(ITEM_COLOR));
                    waddnwstr(win,&map->item[i-n], n);
                    wattroff(win, COLOR_PAIR(ITEM_COLOR));
                }
                n = 0;
                printing_wall = true;
            }
            else{
                i++; n++;
            }
        }
    }
    //print the last of the charakters
    wattron(win, COLOR_PAIR(MAP_COLOR));
    waddnwstr(win,&map->arena[i-n], n);
    wattroff(win, COLOR_PAIR(MAP_COLOR));


    //add entitiys
    //render pacman
    wattron(win, COLOR_PAIR(pacman->color));
    mvwaddnwstr(win, pacman->pos.y, pacman->pos.x, &pacman->symbl, 1);
    wattroff(win, COLOR_PAIR(pacman->color));

   //render gosts
    for(int i = 0; i < GOST_COUNT; i++){
        wattron(win, COLOR_PAIR(gosts[i].color));
         mvwaddnwstr(win, gosts[i].pos.y, gosts[i].pos.x, &gosts[i].symbl, 1);
        wattroff(win, COLOR_PAIR(gosts[i].color));
    }

    wrefresh(win);
}

int move_pacman(Map *map, Entity *pacman, const DIR dir){
    static bool closed_mouth = 0; 
    Koordinate new_delta = {.x=0, .y=0};
    static Koordinate current_delta = {.x=0, .y=0};
    wchar_t *_symbl = &(pacman->symbl);
    Koordinate *pos = &(pacman->pos);

    switch(dir){
        case NO_DIR:
            new_delta.x =0;
            new_delta.y =0;
            break;
        case UP_DIR:
            new_delta.y -=1;
            break;
        case DOWN_DIR:
            new_delta.y +=1;
            break;
        case LEFT_DIR:
            new_delta.x -=2;
            break;
        case RIGHT_DIR:
            new_delta.x +=2;
            break;
        default: 
            return -1;
            break;
    }

    //check if new location is a walking space
    if(LOCATION(map->arena, pos->y + new_delta.y, pos->x + new_delta.x) == L' '){
        //not changing delta before applying it 
        current_delta = new_delta;
        pos->x += current_delta.x; 
        pos->y += current_delta.y; 
    }
    else if(LOCATION(map->arena, pos->y + current_delta.y, pos->x + current_delta.x) == L' '){
        //new and old locations are not walkalbe --> stop pacman
        pos->x += current_delta.x; 
        pos->y += current_delta.y; 
    }
    //if pacnam is on teleporter
    else if (LOCATION(map->arena, pos->y + new_delta.y, pos->x + new_delta.x) == L'◀'){
        pos->x = 0 + 2; //tp packamn to the left of the telepoter
        return 0;
    }
    else if (LOCATION(map->arena, pos->y + new_delta.y, pos->x + new_delta.x) == L'▶'){
        pos->x = XMAX - 4; //tp packamn to the right of the telepoter
        return 0;
    } 
    //if new location is impossible check if old location is walkable

    closed_mouth = !closed_mouth;
    if(closed_mouth){
        *_symbl=c_symbl.pacman.closed;
    }
    else if(current_delta.y < 0){
        *_symbl=c_symbl.pacman.up;
    }
    else if(current_delta.y > 0){
        *_symbl=c_symbl.pacman.down;
    }
    else if(current_delta.x < 0){
        *_symbl=c_symbl.pacman.left;
    }
    else{ //if(current_delta.x > 0){ //use it as a defualt
        *_symbl=c_symbl.pacman.right;
    }

    return 0;
}


void draw_scores(WINDOW * win, int score){
    wchar_t buf[15] = {0};
    swprintf(buf, sizeof(buf) / sizeof(buf[0]), L"score%9d", score);

    werase(win);  // clear previous frame
    wattron(win, COLOR_PAIR(ITEM_COLOR));
    waddnwstr(win, buf, 15);
    wattroff(win, COLOR_PAIR(ITEM_COLOR));
    wrefresh(win);
}
