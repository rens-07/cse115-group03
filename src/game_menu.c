#include <raylib.h>
#include "interface.h"




void game_menu_ui_01(void)
{
    DrawLineEx(
        (Vector2){1000, 100},
        (Vector2){1000, 800}, 
        7.0, RAYWHITE
    );
    DrawLineEx(
        (Vector2){1000, 100},
        (Vector2){1500, 100},
        7.0, RAYWHITE
    );
    DrawLineEx(
        (Vector2){1500, 100},
        (Vector2){1500, 170},
        7.0, RAYWHITE
    );

    DrawRing(
        (Vector2){1200, 240},
        105, 110, 0, 360, 10000,
        (Color){55, 205, 185, 255}
    );
    Color yellow = {255, 196, 87, 255};
    DrawRing(
        (Vector2){1300, 390},
        42, 47, 0, 360, 10000,
        yellow
    );
    DrawRing(
        (Vector2){1070, 530},
        32, 37, 0, 360, 10000,
        yellow
    );
}