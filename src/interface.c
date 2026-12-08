#include <raylib.h>
#include "interface.h"




PAGE PAGE_WINDOW = HOME;
int hovered;

// Color button_color = (Color) {230, 166, 50,  255};  // golden amber
// Color button_color = (Color) {90,  190, 170, 255};  // mutated teal
// Color button_color = (Color) {97, 115, 130, 255};       // mutated blue
// Color background   = (Color) {24, 32,  42,  255};       // blue black

Color button_color  = (Color){36,  50,  73,  255};
Color insert_txt    = (Color){166, 184, 203, 255};
Color hovered_color = (Color){230, 166, 50,  255};
Color background    = (Color){16,  24,  42,  255};  

Color top_left      = (Color){83,  100, 123, 255};
Color bottom_right  = (Color){220, 227, 237, 255}; 

void page_selector(Vector2 mouse, Font heading)
{
    ClearBackground(background);

    switch (PAGE_WINDOW)
    {
        case HOME:
            home_page(mouse, heading); 
            break;
        case LOGIN:
            login_page(mouse, heading);
            break; 
        case REGISTRATION:
            registration_page(mouse, heading);
            break; 
        case MAIN_MENU:
            main_menu(mouse, heading);
            break;
        case GAME_INTERFACE:
            game_interface(mouse, heading);
            break;
    }
}

void home_page(Vector2 mouse, Font heading)
{
    int x = (SCREEN_WIDTH  - 470) / 2;
    int y = (SCREEN_HEIGHT - 320) / 2;

    Rectangle login         = {x, y,       470, 130};
    Rectangle registration  = {x, y + 170, 470, 130};

    draw_button(login, "LOGIN", 99, heading);
    draw_button(registration, "REGISTRATION", 60, heading);

    if (CheckCollisionPointRec(mouse, login))   
        PAGE_WINDOW = LOGIN;
    if (CheckCollisionPointRec(mouse, registration))
        PAGE_WINDOW = REGISTRATION;
    
}

void login_page(Vector2 mouse, Font heading)
{
    int x = (SCREEN_WIDTH  - 700) / 2;
    int y = (SCREEN_HEIGHT - 250) / 2;

    Rectangle user_name = {x,       y,       700, 70};
    Rectangle password  = {x,       y + 90,  700, 70};
    Rectangle enter     = {x + 500, y + 180, 200, 70};
    Rectangle back      = {x,       y + 180, 200, 70};

    Color back_button   = (Color){235, 239, 243, 255};
    Color enter_button  = (Color){85,  185, 169, 255};

    DrawTextEx(heading, "Login",
        (Vector2){310, 110},
        108, 3, RAYWHITE);

    DrawRectangleRounded(
        user_name, 0.7f, 73, button_color
    );
    DrawRectangleRounded(
        password,  0.7f, 73, button_color
    );

    draw_button_ex(enter, enter_button, "ENTER", 48, heading, RAYWHITE);
    draw_button_ex(back, back_button, "BACK", 48, heading, BLACK);

    if (CheckCollisionPointRec(mouse, enter))
        PAGE_WINDOW = MAIN_MENU;
    if (CheckCollisionPointRec(mouse, back))
        PAGE_WINDOW = HOME;
}

void registration_page(Vector2 mouse, Font heading)
{
    
    int x = (SCREEN_WIDTH  - 700) / 2;
    int y = (SCREEN_HEIGHT - 250) / 2;

    Rectangle user_name         = {x,       y,       700, 70};
    Rectangle password          = {x,       y + 90,  700, 70};
    Rectangle confirm_password  = {x,       y + 180, 700, 70};
    Rectangle enter             = {x + 500, y + 270, 200, 70};
    Rectangle back              = {x,       y + 270, 200, 70};
    
    Color back_button   = (Color){235, 239, 243, 255};
    Color enter_button  = (Color){85, 185, 169, 255};

    DrawTextEx(heading, "Registration",
        (Vector2){110, 110},
        108, 3, RAYWHITE);

    DrawRectangleRounded(
        user_name,        0.1f, 2, top_left
    );

    DrawRectangleRounded(
        password,         0.7f, 73, button_color
    );
    DrawRectangleRounded(
        confirm_password, 0.7f, 73, button_color
    );

    draw_button_ex(enter, enter_button, "ENTER", 48, heading, RAYWHITE);
    draw_button_ex(back, back_button, "BACK", 48, heading, BLACK);

    if (CheckCollisionPointRec(mouse, enter))
        PAGE_WINDOW = LOGIN;
    if (CheckCollisionPointRec(mouse, back))
        PAGE_WINDOW = HOME;
}

void main_menu(Vector2 mouse, Font heading)
{
    
    ClearBackground(background);

    int x = (SCREEN_WIDTH  - 1300) / 2;
    int y = (SCREEN_HEIGHT - 250)  / 2;

    Rectangle play   = {x,  y,    250, 130};
    Rectangle logout = {30, 800,  160, 60};
    
    Color logout_button = (Color){235, 239, 243, 255};

    DrawTextEx(heading, "HANGMAN",
        (Vector2){100, 77},
        160, 17, RAYWHITE);
    
    game_menu_ui_01();

    draw_button(play, "PLAY", 80, heading);
    draw_button_ex(logout, logout_button, "LOGOUT", 36, heading, BLACK);

    if (CheckCollisionPointRec(mouse, play))   
        PAGE_WINDOW = GAME_INTERFACE;
    if (CheckCollisionPointRec(mouse, logout))  // can add logout confirmattion page
        PAGE_WINDOW = HOME;
}

void game_interface(Vector2 mouse, Font heading)
{
    ClearBackground(background);

    int x = (SCREEN_WIDTH  - 1500) / 2;
    int y = (SCREEN_HEIGHT - 600)  / 2;

    Rectangle drawing_hangman   = {x,       y,       540, 540};
    Rectangle text              = {x + 700, y + 180, 700, 160};
    Rectangle back              = {30,      800,     160, 60};

    Color back_button   = (Color){235, 239, 243, 255};

    DrawRectangleRoundedLines(
        drawing_hangman, 0.3f, 73, WHITE
    );
    DrawRectangleRoundedLines(
        text,            0.3f, 73, WHITE
    );

    draw_button_ex(back, back_button, "BACK", 48, heading, BLACK);

    if (CheckCollisionPointRec(mouse, back))  // can add confirmattion message
        PAGE_WINDOW = MAIN_MENU;
}

void draw_button(Rectangle button, const char* label, int font_size, Font font)
{
    Vector2 text_size, mouse;
    Color btn_color;

    text_size = MeasureTextEx(font, label, font_size, 1);
    mouse = GetMousePosition();
    btn_color = CheckCollisionPointRec(mouse, button)
                ? hovered_color
                : button_color;

    DrawRectangleRounded(button, 0.7f, 73, btn_color);
    DrawTextEx(font, label, 
        (Vector2){
            button.x + (button.width - text_size.x) / 2,
            button.y + (button.height - text_size.y) / 2},
        font_size, 1, RAYWHITE);
}

void draw_button_ex(Rectangle button, Color btn_color, const char* label, 
    int font_size, Font font, Color font_color)
{
    Vector2 text_size, mouse;

    text_size = MeasureTextEx(font, label, font_size, 1);
    mouse = GetMousePosition();
    btn_color = CheckCollisionPointRec(mouse, button)
                ? hovered_color
                : btn_color;

    DrawRectangleRounded(button, 0.7f, 73, btn_color);
    DrawTextEx(font, label, 
        (Vector2){
            button.x + (button.width - text_size.x) / 2,
            button.y + (button.height - text_size.y) / 2},
        font_size, 1, font_color);
}

// retro-style text box
void insert_text_box(Rectangle box)
{
    DrawRectangleRounded(box, 0.0f, 2, bottom_right);
    DrawRectangleRounded(
        (Rectangle){box.x, box.y,
        box.width - 5, box.height - 5},
        0.1f, 2, insert_txt
    );

    int i, x, y, n = 7;
    Vector2 start_pos, end_pos;
    double k = 5.0 / n;
    for (i = 0; i <= n; ++i)    
    {
        x = box.x, y = box.y + i;
        start_pos = (Vector2){x, y};
        end_pos   = (Vector2){x + box.width - k * i, y};
        DrawLineEx(start_pos, end_pos, 1, top_left); 
    }
    for (i = 0; i <= n; ++i)    
    {
        x = box.x + i, y = box.y;
        start_pos = (Vector2){x, y};
        end_pos   = (Vector2){x, y + box.height - k * i};
        DrawLineEx(start_pos, end_pos, 1, top_left); 
    }
    Color line = (Color){143, 160, 190, 255};
    DrawLineEx(
        (Vector2){box.x + n, box.y + box.height - 5}, 
        (Vector2){box.x + box.width - 5, box.y + box.height - 5},
        3.0f, line);
    DrawLineEx(
        (Vector2){box.x + box.width - 5, box.y + n}, 
        (Vector2){box.x + box.width - 5, box.y + box.height - 5},
        3.0f, line);
}