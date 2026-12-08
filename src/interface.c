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
Color text_box      = (Color){83,  100, 123, 255};
Color top_left      = (Color){83,  100, 123, 255};

Color bottom_right  = (Color){220, 227, 237, 255}; 

void page_selector(void)
{
    ClearBackground(background);

    switch (PAGE_WINDOW)
    {
        case HOME:
            home_page(); 
            break;
        case LOGIN:
            login_page();
            break; 
        case REGISTRATION:
            registration_page();
            break; 
        case MAIN_MENU:
            main_menu();
            break;
        case GAME_INTERFACE:
            game_interface();
            break;
    }
}

void home_page(void)
{
    int x = (SCREEN_WIDTH  - 470) / 2;
    int y = (SCREEN_HEIGHT - 320) / 2;

    Rectangle login         = {x, y,       470, 130};
    Rectangle registration  = {x, y + 170, 470, 130};

    draw_button(login, "LOGIN", 99, title);
    draw_button(registration, "REGISTRATION", 60, title);

    if (CheckCollisionPointRec(mouse_location, login))   
        PAGE_WINDOW = LOGIN;
    if (CheckCollisionPointRec(mouse_location, registration))
        PAGE_WINDOW = REGISTRATION;
    
}

void login_page(void)
{
    int x = (SCREEN_WIDTH  - 700) / 2;
    int y = (SCREEN_HEIGHT - 250) / 2;

    Rectangle user_name = {x,       y,       700, 70};
    Rectangle password  = {x,       y + 90,  700, 70};
    Rectangle enter     = {x + 500, y + 180, 200, 70};
    Rectangle back      = {x,       y + 180, 200, 70};

    Color back_button   = (Color){235, 239, 243, 255};
    Color enter_button  = (Color){85,  185, 169, 255};

    DrawTextEx(title, "Login",
        (Vector2){310, 110},
        108, 3, RAYWHITE);

    
    draw_text_box(user_name, "ENTER USER NAME");
    draw_text_box(password, "ENTER PASSOWORD");

    draw_button_ex(enter, enter_button, "ENTER", 48, title, RAYWHITE);
    draw_button_ex(back, back_button, "BACK", 48, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, enter))
        PAGE_WINDOW = MAIN_MENU;
    if (CheckCollisionPointRec(mouse_location, back))
        PAGE_WINDOW = HOME;
}

void registration_page(void)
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

    DrawTextEx(title, "Registration",
        (Vector2){110, 110},
        108, 3, RAYWHITE);

    draw_text_box(user_name, "ENTER USER NAME");
    draw_text_box(password, "ENTER PASSWORD");
    draw_text_box(confirm_password, "CONFIRM PASSWORD");

    draw_button_ex(enter, enter_button, "ENTER", 48, title, RAYWHITE);
    draw_button_ex(back, back_button, "BACK", 48, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, enter))
        PAGE_WINDOW = LOGIN;
    if (CheckCollisionPointRec(mouse_location, back))
        PAGE_WINDOW = HOME;
}

void main_menu(void)
{
    
    ClearBackground(background);

    int x = (SCREEN_WIDTH  - 1300) / 2;
    int y = (SCREEN_HEIGHT - 250)  / 2;

    Rectangle play   = {x,  y,    250, 130};
    Rectangle logout = {30, 800,  160, 60};
    
    Color logout_button = (Color){235, 239, 243, 255};

    DrawTextEx(title, "HANGMAN",
        (Vector2){100, 77},
        160, 17, RAYWHITE);
    
    game_menu_ui_01();

    draw_button(play, "PLAY", 80, title);
    draw_button_ex(logout, logout_button, "LOGOUT", 36, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, play))   
        PAGE_WINDOW = GAME_INTERFACE;
    if (CheckCollisionPointRec(mouse_location, logout))  // can add logout confirmattion page
        PAGE_WINDOW = HOME;
}

void game_interface(void)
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

    draw_button_ex(back, back_button, "BACK", 48, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, back))  // can add confirmattion message
        PAGE_WINDOW = MAIN_MENU;
}

void draw_text_box(Rectangle box, const char* label)
{
    float font_size;

    font_size = 27.0f;

    DrawRectangleRounded(
        box, 0.27f, 73, text_box
    );
    DrawTextEx(text, label, 
        (Vector2){
            box.x + 17, 
            box.y + (box.height - font_size) / 2},
        font_size, 1, insert_txt);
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
void retro_text_box(Rectangle box)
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