#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raylib.h>
#include <time.h>
#include <ctype.h>
#include "game.h"
#include "interface.h"
#include "word.h"

extern WORDS selected_entry;
extern PAGE PAGE_WINDOW;
Font text;
Font title, title_2;
Vector2 mouse_location;

int main(void)
{
    srand((unsigned int)time(NULL));
    word_selector();

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "HANGMAN");
    SetTargetFPS(60);

    title = LoadFontEx("Assets/AtkinsonHyperlegibleNext-SemiBold.ttf", 72, NULL, 0);
    if (!IsFontValid(title))    
    {
        printf("Loading Font - title: Failed\n");
        CloseWindow();
        return 1;
    }
    title_2 = LoadFontEx("Assets/AtkinsonHyperlegibleNext-SemiBold.ttf", 160, NULL, 0);
    
    
    text = LoadFontEx("Assets/AtkinsonHyperlegibleNext-Regular.ttf", 48, NULL, 0);
    if (!IsFontValid(title_2))
    {
        printf("Loading Font - title_02: Failed\n");
        UnloadFont(title);
        CloseWindow();
        return 1;
    }

    if (!IsFontValid(text))
    {
        printf("Loading Font - text: Failed\n");
        UnloadFont(title);
        UnloadFont(title_2);
        CloseWindow();
        return 1;
    }

    while (!WindowShouldClose())
    {
        mouse_location = (Vector2){-1, -1};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            mouse_location = GetMousePosition();

        BeginDrawing();

        page_selector();

        EndDrawing();
    }

    UnloadFont(title);
    UnloadFont(title_2);
    UnloadFont(text);
    CloseWindow();

    return 0;
}
