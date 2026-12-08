#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raylib.h>
#include <time.h>
#include "game.h"
#include "interface.h"
#include "word.h"

extern WORDS selected_entry;
extern PAGE PAGE_WINDOW;
Font text;
Font title;
Vector2 mouse_location;

int main(void)
{
    srand((unsigned int)time(NULL));
    // word_selector();

    
    // if (!start_game_with_login()) {
    //     return 0;
    // }

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "HANGMAN");

    title = LoadFontEx("Assets/AtkinsonHyperlegibleNext-Semibold.ttf", 160, NULL, 0);
    text = LoadFontEx("Assets/AtkinsonHyperlegibleNext-Regular.ttf", 48, NULL, 0);

    while (!WindowShouldClose())
    {
        mouse_location = (Vector2){-1, -1};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            mouse_location = GetMousePosition();

        BeginDrawing();

        page_selector();
        
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
