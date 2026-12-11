#include "keyboard_input.h"
#include "keybindings.h"
#include "logic.h"
#define NCURSES_WIDECHAR 1
#include <ncursesw/ncurses.h>
#include <stdio.h>
#include <stdlib.h>

int handl_player_input(DIR *pacdir, bool *is_running){

    wchar_t input = getch();
    flushinp();

    if(input == ERR)
        return 0;

    int availbale_actions = sizeof(keybinds) / sizeof(Keybind);
    for(int i = 0; i < availbale_actions; i++){
        if(keybinds[i].key == input){
            switch(keybinds[i].action){
                case ACTION_MOVE_UP:
                    *pacdir = UP_DIR;
                    break;
                case ACTION_MOVE_DOWN:
                    *pacdir = DOWN_DIR;
                    break;
                case ACTION_MOVE_LEFT:
                    *pacdir = LEFT_DIR;
                    break;
                case ACTION_MOVE_RIGHT:
                    *pacdir = RIGHT_DIR;
                    break;
                case ACTION_QUIT:
                    *is_running = 0;
                    break;
                default: //key with no keymap pressed
                    return 0;
            }
            break;
        }
    }
    return 1;
}
