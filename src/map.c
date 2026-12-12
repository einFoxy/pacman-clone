#include "map.h"
#include "draw.h"

Map map = {
    .arena = {
        L"╔═══════╦═════════╦═════════╦═══════╗\n"
        L"║       ║         ║         ║       ║\n"
        L"║   ■   ║   ═══   ║   ═══   ║   ■   ║\n"
        L"║                                   ║\n"
        L"╠════   ║   ══════╦══════   ║   ════╣\n"
        L"║       ║         ║         ║       ║\n"
        L"║   ■   ╚══════   ║   ══════╝   ■   ║\n"
        L"║                                   ║\n"
        L"╚════════   ╔═══════════╗   ════════╝\n"
        L"▶           ║           ║           ◀\n"
        L"╔════════   ╚═══════════╝   ════════╗\n"
        L"║                                   ║\n"
        L"║   ■   ╔══════   ║   ══════╗   ■   ║\n"
        L"║       ║         ║         ║       ║\n"
        L"╠════   ║   ══════╩══════   ║   ════╣\n"
        L"║                                   ║\n"
        L"║   ■   ║   ═══   ║   ═══   ║   ■   ║\n"
        L"║       ║         ║         ║       ║\n"
        L"╚═══════╩═════════╩═════════╩═══════╝\n"
    },
    .item = {
        L"                                     \n"
        L"  · · ·   · · · ·   · · · ·   · · ·  \n"
        L"  ·   ·   ·     ·   ·     ·   ·   ·  \n"
        L"  ● · · · · · · · · · · · · · · · ●  \n"
        L"      ·   ·               ·   ·      \n"
        L"  · · ·   · · · ·   · · · ·   · · ·  \n"
        L"  ·   ·         ·   ·         ·   ·  \n"
        L"  · · · · · · · · · · · · · · · · ·  \n"
        L"          ·               ·          \n"
        L"  · · · · ·               · · · · ·  \n"
        L"          ·               ·          \n"
        L"  · · · · · · · · · · · · · · · · ·  \n"
        L"  ·   ·         ·   ·         ·   ·  \n"
        L"  ● · ·   · · · ·   · · · ·   · · ●  \n"
        L"      ·   ·               ·   ·      \n"
        L"  · · · · · · · ·   · · · · · · · ·  \n"
        L"  ·   ·   ·     ·   ·     ·   ·   ·  \n"
        L"  · · ·   · · · ·   · · · ·   · · ·  \n"
        L"                                     \n"
    },
};

//Koordinaten
Entity pacman_entity = {
    .pos.x=18,
    .pos.y=15,
    .color=PACMAN_COLOR,
    .symbl=c_symbl.pacman.right,
};
Entity gosts_entity[GOST_COUNT] = {
    {.pos.x=14, .pos.y=9, .color=BLINKY_GOST_COLOR, .symbl=c_symbl.gost.normal},
    {.pos.x=16, .pos.y=9, .color=PINKY_GOST_COLOR,  .symbl=c_symbl.gost.normal},
    {.pos.x=20, .pos.y=9, .color=INKY_GOST_COLOR,   .symbl=c_symbl.gost.normal},
    {.pos.x=22, .pos.y=9, .color=CLYDE_GOST_COLOR,  .symbl=c_symbl.gost.normal},
};


