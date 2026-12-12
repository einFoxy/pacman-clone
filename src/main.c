#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <string.h>

#define NCURSES_WIDECHAR 1
#include <ncursesw/ncurses.h>
#include "map.h"
#include "draw.h"
#include "keyboard_input.h"

#define IS_UPDATE_TIME(t_now, t_last, delay) \
    ( (double)((t_now) - (t_last))*(1000.f/CLOCKS_PER_SEC) > (double) delay)

#define SAMPELE_INPUT_DELAY (10.f) //ms
#define ANIMATE_PACMAN_DELAY (10.f) //ms
#define DRAW_MAP_RATE (20.0f) //ms
#define MOVE_PACMAN_DELAY (150.0f) //ms


int main(){
    int ret_val = 0;
    setlocale(LC_ALL, "en_US.UTF-8");
    initscr();
    noecho();
    curs_set (INVISIBLE);
    keypad(stdscr, true);
    nodelay(stdscr, true);
    refresh();

    //terminate if the terminal is to small
    int sy, sx; //window xy sizes
    getmaxyx(stdscr, sy, sx);
    if(sy < (YMAX + 5) || sx < (XMAX + 2)){ //+5 to also accord for some padding and ui elements beside the map
        clear();
        addwstr(
                L"The current Window is to small, \n"
                L"please recise it and start the game again"
               );
        refresh();
        while(getch() == ERR);
        ret_val = -1;
        goto cleanup;
    }

    //check if terminal supports color
    if (has_colors() == FALSE) {
        clear();
        addwstr(L"Your terminal does not support color\n");
        refresh();
        while(getch() == ERR);
        ret_val = -1;
        goto cleanup;
    }
    WINDOW *score_win = newwin(1, 15, sy/2 - YMAX/2 -1, sx/2 + XMAX/2 - 15);
    WINDOW *game_win = newwin(YMAX, XMAX, sy/2 - YMAX/2, sx/2 - XMAX/2);
    //init colors
    start_color();
    use_default_colors();
    init_pair(PACMAN_COLOR,     COLOR_YELLOW,   -1);
    init_pair(BLINKY_GOST_COLOR, COLOR_RED,     -1);
    init_pair(PINKY_GOST_COLOR,  COLOR_MAGENTA, -1);
    init_pair(INKY_GOST_COLOR,   COLOR_CYAN,    -1);
    init_pair(CLYDE_GOST_COLOR,  COLOR_GREEN,   -1);
    init_pair(MAP_COLOR ,        COLOR_BLUE,    -1);
    init_pair(ITEM_COLOR,        COLOR_WHITE,   -1);

    //draw map once and wait for user to press a button
    draw_map(game_win, &map, &pacman_entity, gosts_entity);
    
    clock_t t_now = clock();
    clock_t t_last_pac_move = 0, t_last_redraw = 0, t_last_input_sampe = 0;
    bool game_running = true;
    DIR pac_dir = NO_DIR;
    int dot_count = 0;
    int game_score = 0;
    while(handl_player_input(&pac_dir, &game_running)); //wait for user input

    while(game_running){
        t_now = clock();

        if(IS_UPDATE_TIME(t_now, t_last_input_sampe, SAMPELE_INPUT_DELAY)){
            handl_player_input(&pac_dir, &game_running);
            t_last_input_sampe = t_now;
        }
        
        if(IS_UPDATE_TIME(t_now, t_last_pac_move, MOVE_PACMAN_DELAY)){
            move_pacman(&map, &pacman_entity, pac_dir);
            clear_dot(&map, pacman_entity.pos, &dot_count, &game_score);
            t_last_pac_move = t_now;
            
            if(dot_count == DOT_COUNT) game_running = 0;
        }

        if(IS_UPDATE_TIME(t_now, t_last_redraw, DRAW_MAP_RATE)){
            draw_map(game_win, &map, &pacman_entity, gosts_entity);
            draw_scores(score_win, game_score);
            t_last_redraw = t_now;
        }

    }

cleanup: 
    echo();
    curs_set(VISIBLE);
    delwin(game_win);
    endwin();

    //dispaly simple win/lose message
    const wchar_t *win_msg = L"╔═════════════════════════════════╗\n"
                             L"║ you won (you colleced all dots) ║\n"
                             L"╚═════════════════════════════════╝\n";
    const wchar_t *lose_msg = L"╔══════════╗\n"
                              L"║ you lost ║\n"
                              L"╚══════════╝\n";

    //check if user has won 
    const wchar_t *output_msg = lose_msg;
    if(dot_count == DOT_COUNT) output_msg = win_msg;
    if (printf("%ls", output_msg) < 0) {
        perror("printf");
    }
    return ret_val;
}
