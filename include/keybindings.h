#ifndef _KEYBINDS_
#define _KEYBINDS_

#include "logic.h"
#include <stddef.h>

#define ESC_KEY         27
#define ARROW_UP_KEY    65
#define ARROW_LEFT_KEY  68
#define ARROW_RIGHT_KEY 67
#define ARROW_DOWN_KEY  66

typedef enum {
    ACTION_MOVE_UP,
    ACTION_MOVE_DOWN,
    ACTION_MOVE_LEFT,
    ACTION_MOVE_RIGHT,
    ACTION_QUIT,
} Action;

typedef struct {
    wchar_t key;
    Action action;
} Keybind;

static const Keybind keybinds[] = {
    { L'w', ACTION_MOVE_UP    },
    { L'a', ACTION_MOVE_LEFT  },
    { L's', ACTION_MOVE_DOWN  },
    { L'd', ACTION_MOVE_RIGHT },

    { ARROW_UP_KEY   , ACTION_MOVE_UP    },
    { ARROW_LEFT_KEY , ACTION_MOVE_LEFT  },
    { ARROW_RIGHT_KEY, ACTION_MOVE_DOWN  },
    { ARROW_DOWN_KEY , ACTION_MOVE_RIGHT },

    { ESC_KEY, ACTION_QUIT },
    { L'q', ACTION_QUIT },
};




#endif //_KEYBINDS_
