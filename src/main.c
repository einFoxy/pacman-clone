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

#define DOT_COUNT (174)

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
    if(sy < (YMAX + 2) || sx < (XMAX + 2)){ //+5 to also accord for some padding and ui elements beside the map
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
    WINDOW *game_win = newwin(YMAX, XMAX, sy/2 - YMAX/2, sx/2 - XMAX/2);

    //check if terminal supports color
    if (has_colors() == FALSE) {
        clear();
        addwstr(L"Your terminal does not support color\n");
        refresh();
        while(getch() == ERR);
        ret_val = -1;
        goto cleanup;
    }
    //init colors
    start_color();
    init_pair(PACMAN_COLOR,     COLOR_YELLOW,   COLOR_BLACK);
    init_pair(BLINKY_GOST_COLOR, COLOR_RED,     COLOR_BLACK);
    init_pair(PINKY_GOST_COLOR,  COLOR_MAGENTA, COLOR_BLACK);
    init_pair(INKY_GOST_COLOR,   COLOR_CYAN,    COLOR_BLACK);
    init_pair(CLYDE_GOST_COLOR,  COLOR_GREEN,   COLOR_BLACK);
              
    wattron(game_win, COLOR_PAIR(PACMAN_COLOR));

    //draw map once and wait for user to press a button
    for(int i = 0; i < 4; i++){
        draw_gost(map.entity, gostpos[i], false);   
    }
    draw_pacman(map.entity, pacpos);
    draw_map(game_win,map);
    
    clock_t t_now = clock();
    clock_t t_last_pac_move = 0, t_last_redraw = 0, t_last_input_sampe = 0;
    bool game_running = true;
    DIR pac_dir = NO_DIR;
    int dot_count = 0;
    while(handl_player_input(&pac_dir, &game_running)); //wait for user input

    while(game_running){
        t_now = clock();

        if(IS_UPDATE_TIME(t_now, t_last_input_sampe, SAMPELE_INPUT_DELAY)){
            handl_player_input(&pac_dir, &game_running);
            t_last_input_sampe = t_now;
        }
        
        if(IS_UPDATE_TIME(t_now, t_last_pac_move, MOVE_PACMAN_DELAY)){
            move_pacman(&map, &pacpos, pac_dir);
            clear_dot(&map, pacpos, &dot_count);
            t_last_pac_move = t_now;
            
            if(dot_count == DOT_COUNT) game_running = 0;
        }

        if(IS_UPDATE_TIME(t_now, t_last_redraw, DRAW_MAP_RATE)){

            draw_map(game_win,map);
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

//#define X 0
//#define Y 1
//#define MAXHEALTH 3
//
//#define MOVE_PER_MS 100
//#define HITCOOLDONW 5000        //ms
//#define GOSTRESPAWN 5000        //ms
//
//#define UP 0
//#define RIGHT 1
//#define DOWN 2
//#define LEFT 3
//
//#define gostyellow 0
//#define gostgreen 1
//#define gostpink 2
//#define gostblue 3
//
//
//void move(char input);
//
//void checkdots(int *dots);
//
//void tpcheck();
//
//void wincheck(bool *run, int dots);
//
//void endgame();
//
//void endProgram();
//
//void hitcheck(bool *run, short *health);
//
//void checkpowerup(short *gostrunning);
//
//void gostmove(short gost, long long *gostrunning, int *gostdirecion);
//
//int main() {
//
//
//    initConsole();
//    setCursorType(0);
//
//    printMap();
//    srand(time(0));
//    //Input var
//    char input;
//
//    //text befor game
//    textcolor(WHITE);
//    while (!kbhit()) {
//        gotoxy(3, XYMAX + 3);
//        printf("Willkommen bei Pacaman!\n");
//        gotoxy(3, XYMAX + 4);
//        printf("Verwende WASD um dich zu bewegen!");
//        delay(500);
//        gotoxy(0, XYMAX + 3);
//        for (int i = 0; i < 2; ++i) {
//            for (int j = 0; j < XMAX; ++j) {
//                printf(" ");
//            }
//            printf("\n");
//        }
//        gotoxy(0, 0);
//
//        delay(50);
//
//    }
//    input = getch();
//    if(input == ESC){
//        endProgram();
//        return 0;
//    }
//
//    short health = MAXHEALTH;
//    bool powerup = false;
//    drawHealth(health);
//    //Gost vars
//    long long gostrunnig[GOSTCOUNT] = 
//    {
//        clock(),
//        GOSTRESPAWN + clock(),
//        GOSTRESPAWN * 2 + clock(),
//        GOSTRESPAWN * 3 + clock()
//    };
//    int gostdirection[GOSTCOUNT] = {0};
//    gostset(powerup);
//    //player var
//
//    //gamestart
//    long long lastmove = clock();
//    long long lasthit = clock();
//    int dots = 1;
//    bool running = 1;
//
//    while (running) { //Game
//
//        //Keybord inputregistry
//        if (kbhit()){
//            input = getch();
//            if(input == ESC){
//                endProgram();
//                return 0;
//            }
//
//        }
//        //moving / renderning player
//        if (lastmove + MOVE_PER_MS < clock()) {
//            move(input);
//
//            if (lasthit + HITCOOLDONW < clock()) {
//                hitcheck(&running, &health);
//                if (health == 0) {
//                    endgame();
//                    running = 0;
//                }
//            }
//
//            for (int i = 0; i < GOSTCOUNT; i++) {
//                gostmove(i, gostrunnig, gostdirection);
//            }
//            gostset(powerup);
//
//            checkdots(&dots);
//            lastmove = clock();
//            if (lasthit + HITCOOLDONW < clock()) {
//                hitcheck(&running, &health);
//                if (health == 0) {
//                    endgame();
//                    running = 0;
//                }
//            }
//            wincheck(&running, dots);
//        }
//
//
//    }
//    getch();
//    while(1);
//    return 0;
//}
//
//
//
//void move(char input){
//    switch(input) {
//        case 'w':
//            if (map[pacpos[Y] - 1][pacpos[X]] != 2 && pacpos[Y] > 0) {
//                gotoxy(pacpos[X] * 2, pacpos[Y]);
//                printf("  ");
//                --pacpos[Y];
//            }
//            break;
//
//        case 's':
//            if (map[pacpos[Y] + 1][pacpos[X]] != 2 && pacpos[Y] < XYMAX - 1) {
//                gotoxy(pacpos[X] * 2, pacpos[Y]);
//                printf("  ");
//                ++pacpos[Y];
//            }
//            break;
//        case 'd':
//            if (map[pacpos[Y]][pacpos[X] + 1] != 2 && pacpos[X] < XYMAX - 1) {
//                gotoxy(pacpos[X] * 2, pacpos[Y]);
//                printf("  ");
//                ++pacpos[X];
//            }
//            break;
//        case 'a':
//            if (map[pacpos[Y]][pacpos[X] - 1] != 2 && pacpos[X] > 0) {
//                gotoxy(pacpos[X] * 2, pacpos[Y]);
//                printf("  ");
//                --pacpos[X];
//                break;
//            }
//
//    }
//    pacmanSet();
//    tpcheck();
//
//}
//
//
//void gostset(bool powerup){
//
//    for (int i = 0; i < GOSTCOUNT; ++i) {
//        gotoxy(gostpos[i][X] * 2, gostpos[i][Y]);
//        if(powerup == true)
//            textcolor(BLUE);
//        else {
//            if (i == 1)
//                textcolor(GREEN);
//            else
//                textcolor(i + 3); // collor Definitions are Number, defined in console.h
//        }
//        printf(" %c", 1);
//    }
//}
//
//void checkdots(int *dots){
//    if(map[pacpos[Y]][pacpos[X]] == 1){
//        map[pacpos[Y]][pacpos[X]] = 0;
//        *dots += 1;
//    }
//}
//
//void tpcheck(){
//    if(pacpos[X] == 0 && pacpos[Y] == 9){
//        gotoxy(pacpos[X]*2, pacpos[Y]);
//        textcolor(BLUE);
//        printf(" T");
//        pacpos[X] = XYMAX - 2;}
//    else if(pacpos[X] == XYMAX - 1  && pacpos[Y] == 9){
//        gotoxy(pacpos[X]*2, pacpos[Y]);
//        textcolor(BLUE);
//        printf(" T");
//        pacpos[X] = 1;
//    }
//    pacmanset();
//}
//
//void wincheck(bool *run, int dots){
//    if(dots == MAXDOTS){
//        textcolor(WHITE);
//        int minwamimationtime = clock() + 10000;
//        while(!kbhit() || minwamimationtime > clock()){
//            gotoxy(3, XYMAX + 3);
//            printf("YOU WIN!");
//            delay(500);
//            gotoxy(3, XYMAX + 3);
//            for (int i = 0; i < XMAX; ++i)
//                printf(" ");
//            delay(50);
//        }
//        *run = 0;
//    }
//}
//
//void endgame(){
//    textcolor(WHITE);
//    while(!kbhit()){
//        gotoxy(3, XYMAX + 3);
//        printf("YOU LOSE!");
//        delay(500);
//        gotoxy(3, XYMAX + 3);
//        for (int i = 0; i < XMAX; ++i)
//            printf(" ");
//        delay(50);
//    }
//}
//
//void hitcheck(bool *run, short *health){
//    for(int i = 0; i < GOSTCOUNT; i++)
//    {
//        if(pacpos[X] == gostpos[i][X] && pacpos[Y] == gostpos[i][Y]) {
//            --(*health);
//            drawHealth(*health);
//        }
//    }
//}
//
//void drawHealth(short health){
//    gotoxy(XYMAX*2+3, 2);
//    textcolor(RED);
//    for (int i = 0; i < health; ++i) {
//        printf("<3 ");
//    }
//    for (int j = 0; j < (MAXHEALTH - health); ++j) {
//        printf("   ");
//    }
//
//}
//
//void gostmove(short gost, long long *gostrunning, int *gostdirecion){
//    if(gostrunning[gost] < clock()) {
//
//        //debug
//        /*
//           gotoxy(YMAX-1,YMAX-1);
//           printf("time: %d", clock());
//
//           for (int i = 0; i < GOSTCOUNT; ++i) {
//           gotoxy(YMAX-1,YMAX-(5-i));
//           printf("gost %d: %d\n", i, *(gostdirecion+i));
//           }
//           */
//
//
//        //randomices movment
//        int zz = rand()%100;
//        gotoxy(YMAX-10, YMAX-1);
//        printf("%d", zz);
//        if(zz < 5) { //UP
//            *(gostdirecion+gost) = UP;
//        }
//        else if(zz < 10){ // RIGHT
//            *(gostdirecion+gost) = RIGHT;
//        }
//        else if(zz < 15){ // DOWN
//            *(gostdirecion+gost) = DOWN;
//        }
//        else if(zz < 20){ // LEFT
//            *(gostdirecion+gost)=LEFT;
//        }
//        //else => direction stays teh same. It is intendet that so that it is more likly to not switch the direction
//
//        //execute movment
//        if(map[gostpos[gost][Y]][gostpos[gost][X]] == 4){
//            gotoxy(gostpos[gost][X]*2, gostpos[gost][Y]);
//            printf("  ");
//            gostpos[gost][X] = 9;
//            gostpos[gost][Y] = 7;
//        }
//        switch (gostdirecion[gost]) {
//            case UP:
//                if(map[gostpos[gost][Y]-1][gostpos[gost][X]] == 2 || map[gostpos[gost][Y]-1][gostpos[gost][X]] == 3 )
//                    gostmove(gost, gostrunning, gostdirecion);
//                else{
//                    gotoxy(gostpos[gost][X]*2, gostpos[gost][Y]);
//                    if(map[gostpos[gost][Y]][gostpos[gost][X]] == 1)
//                        printf(" .");
//                    else
//                        printf("  ");
//                    gostpos[gost][Y]--;
//                }
//                break;
//
//            case RIGHT:
//                if(map[gostpos[gost][Y]][gostpos[gost][X]+1] == 2 || map[gostpos[gost][Y]][gostpos[gost][X]+1] == 3 )
//                    gostmove(gost, gostrunning, gostdirecion);
//                else{
//                    gotoxy(gostpos[gost][X]*2, gostpos[gost][Y]);
//                    if(map[gostpos[gost][Y]][gostpos[gost][X]] == 1)
//                        printf(" .");
//                    else
//                        printf("  ");
//                    gostpos[gost][X]++;
//                }
//                break;
//            case DOWN:
//                if(map[gostpos[gost][Y]+1][gostpos[gost][X]] == 2 || map[gostpos[gost][Y]+1][gostpos[gost][X]] == 3 )
//                    gostmove(gost, gostrunning, gostdirecion);
//                else{
//                    gotoxy(gostpos[gost][X]*2, gostpos[gost][Y]);
//                    if(map[gostpos[gost][Y]][gostpos[gost][X]] == 1)
//                        printf(" .");
//                    else
//                        printf("  ");
//                    gostpos[gost][Y]++;
//                }
//                break;
//            case LEFT:
//                if(map[gostpos[gost][Y]][gostpos[gost][X]-1] == 2 || map[gostpos[gost][Y]][gostpos[gost][X]-1] == 3 )
//                    gostmove(gost, gostrunning, gostdirecion);
//                else{
//                    gotoxy(gostpos[gost][X]*2, gostpos[gost][Y]);
//                    if(map[gostpos[gost][Y]][gostpos[gost][X]] == 1)
//                        printf(" .");
//                    else
//                        printf("  ");
//                    gostpos[gost][X]--;
//                }
//                break;
//            default:  break;
//        }
//    }
//}
//
//void endProgram(){
//    clrscr();
//    closeConsole();
//    printf("good by :)");
//}
