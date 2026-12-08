#include <stdio.h>
#include <string.h>
#include <raylib.h>
#include "interface.h"
#include "word.h"
#include "player_stats.h"

PAGE PAGE_WINDOW = HOME;
int hovered;

Color button_color  = (Color){36,  50,  73,  255};
Color insert_txt    = (Color){166, 184, 203, 255};
Color hovered_color = (Color){230, 166, 50,  255};
Color background    = (Color){16,  24,  42,  255};  
Color text_box      = (Color){83,  100, 123, 255};
Color top_left      = (Color){83,  100, 123, 255};
Color bottom_right  = (Color){220, 227, 237, 255}; 

static char gui_target_word[128] = "";
static char gui_display_word[128] = "";
static int gui_guessed[26] = {0};
static int gui_strikes = 0;
static int gui_correct = 0;
static int gui_word_len = 0;
static int gui_active = 0;
static int gui_status = 0;      // 0: playing, 1: win, -1: lose
static int gui_stats_saved = 0;
static char gui_notice[128] = "Type A-Z on your keyboard to guess a letter.";

static void gui_reset_game(void)
{
    word_selector();

    memset(gui_target_word, 0, sizeof(gui_target_word));
    memset(gui_display_word, 0, sizeof(gui_display_word));
    memset(gui_guessed, 0, sizeof(gui_guessed));

    strncpy(gui_target_word, selected_entry.word, sizeof(gui_target_word) - 1);
    gui_target_word[sizeof(gui_target_word) - 1] = '\0';

    gui_word_len = 0;
    while (gui_target_word[gui_word_len] != '\0')
    {
        if (gui_target_word[gui_word_len] >= 'a' && gui_target_word[gui_word_len] <= 'z')
        {
            gui_target_word[gui_word_len] = (char)(gui_target_word[gui_word_len] - ('a' - 'A'));
        }
        gui_display_word[gui_word_len] = '_';
        gui_word_len++;
    }
    gui_display_word[gui_word_len] = '\0';

    gui_strikes = 0;
    gui_correct = 0;
    gui_status = 0;
    gui_stats_saved = 0;
    snprintf(gui_notice, sizeof(gui_notice), "Type A-Z on your keyboard to guess a letter.");
    gui_active = 1;
}

static void gui_process_letter(char ch)
{
    if (gui_status != 0)
        return;

    if (ch >= 'a' && ch <= 'z')
        ch = (char)(ch - ('a' - 'A'));

    if (ch < 'A' || ch > 'Z')
        return;

    int idx = ch - 'A';
    if (gui_guessed[idx])
    {
        snprintf(gui_notice, sizeof(gui_notice), "Letter '%c' already guessed!", ch);
        return;
    }

    gui_guessed[idx] = 1;

    int found = 0;
    for (int i = 0; i < gui_word_len; i++)
    {
        if (gui_target_word[i] == ch && gui_display_word[i] == '_')
        {
            gui_display_word[i] = ch;
            gui_correct++;
            found = 1;
        }
    }

    if (!found)
    {
        gui_strikes++;
        snprintf(gui_notice, sizeof(gui_notice), "Wrong guess: '%c' (%d/6 strikes)", ch, gui_strikes);
    }
    else
    {
        snprintf(gui_notice, sizeof(gui_notice), "Nice! '%c' is in the word.", ch);
    }

    if (gui_correct == gui_word_len && gui_word_len > 0)
    {
        gui_status = 1;
        snprintf(gui_notice, sizeof(gui_notice), "You Won! Word: %s", gui_target_word);
        if (!gui_stats_saved)
        {
            stats_commit_match(1);
            gui_stats_saved = 1;
        }
    }
    else if (gui_strikes >= 6)
    {
        gui_status = -1;
        snprintf(gui_notice, sizeof(gui_notice), "You Failed! Word: %s", gui_target_word);
        if (!gui_stats_saved)
        {
            stats_commit_match(0);
            gui_stats_saved = 1;
        }
    }
}

static void draw_hangman_box(Rectangle box, int strikes)
{
    float base_x = box.x + 110.0f;
    float base_y = box.y + box.height - 70.0f;
    float pole_top_y = box.y + 70.0f;
    float beam_end_x = base_x + 210.0f;
    float rope_end_y = pole_top_y + 65.0f;

    DrawLineEx((Vector2){base_x - 50.0f, base_y}, (Vector2){base_x + 70.0f, base_y}, 6.0f, RAYWHITE);
    DrawLineEx((Vector2){base_x, base_y}, (Vector2){base_x, pole_top_y}, 6.0f, RAYWHITE);
    DrawLineEx((Vector2){base_x, pole_top_y}, (Vector2){beam_end_x, pole_top_y}, 6.0f, RAYWHITE);
    DrawLineEx((Vector2){beam_end_x, pole_top_y}, (Vector2){beam_end_x, rope_end_y}, 4.0f, RAYWHITE);

    float head_r = 34.0f;
    float head_cy = rope_end_y + head_r;
    float body_top_y = head_cy + head_r;
    float body_bot_y = body_top_y + 105.0f;
    float arm_y = body_top_y + 30.0f;

    if (strikes >= 1)
        DrawCircleLines((int)beam_end_x, (int)head_cy, head_r, RAYWHITE);
    if (strikes >= 2)
        DrawLineEx((Vector2){beam_end_x, body_top_y}, (Vector2){beam_end_x, body_bot_y}, 5.0f, RAYWHITE);
    if (strikes >= 3)
        DrawLineEx((Vector2){beam_end_x, arm_y}, (Vector2){beam_end_x - 55.0f, arm_y + 45.0f}, 5.0f, RAYWHITE);
    if (strikes >= 4)
        DrawLineEx((Vector2){beam_end_x, arm_y}, (Vector2){beam_end_x + 55.0f, arm_y + 45.0f}, 5.0f, RAYWHITE);
    if (strikes >= 5)
        DrawLineEx((Vector2){beam_end_x, body_bot_y}, (Vector2){beam_end_x - 50.0f, body_bot_y + 65.0f}, 5.0f, RAYWHITE);
    if (strikes >= 6)
        DrawLineEx((Vector2){beam_end_x, body_bot_y}, (Vector2){beam_end_x + 50.0f, body_bot_y + 65.0f}, 5.0f, RED);
}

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
    if (CheckCollisionPointRec(mouse_location, logout))
        PAGE_WINDOW = HOME;
}

void game_interface(void)
{
    ClearBackground(background);

    if (!gui_active)
    {
        gui_reset_game();
    }

    if (gui_status == 0)
    {
        int ch = GetCharPressed();
        while (ch > 0)
        {
            gui_process_letter((char)ch);
            ch = GetCharPressed();
        }
    }

    int x = (SCREEN_WIDTH  - 1500) / 2;
    int y = (SCREEN_HEIGHT - 600)  / 2;

    Rectangle drawing_hangman   = {x,       y,       540, 540};
    Rectangle text_box_rect     = {x + 700, y + 180, 700, 160};
    Rectangle play_again_btn    = {x + 700, y + 450, 260, 65};
    Rectangle back              = {30,      800,     160, 60};

    Color back_button   = (Color){235, 239, 243, 255};
    Color replay_color  = (Color){85,  185, 169, 255};

    DrawRectangleRoundedLines(drawing_hangman, 0.3f, 73, WHITE);
    draw_hangman_box(drawing_hangman, gui_strikes);

    DrawRectangleRoundedLines(text_box_rect, 0.3f, 73, WHITE);

    char spaced_word[260] = "";
    int pos = 0;
    for (int i = 0; i < gui_word_len && pos < (int)sizeof(spaced_word) - 3; i++)
    {
        char show_ch = (gui_status == -1) ? gui_target_word[i] : gui_display_word[i];
        spaced_word[pos++] = show_ch;
        if (i < gui_word_len - 1)
        {
            spaced_word[pos++] = ' ';
        }
    }
    spaced_word[pos] = '\0';

    DrawTextEx(text, spaced_word,
        (Vector2){text_box_rect.x + 30, text_box_rect.y + 52},
        48, 4, RAYWHITE);

    DrawTextEx(text,
        TextFormat("Attempts Left: %d | Guessed: %d/%d", 6 - gui_strikes, gui_correct, gui_word_len),
        (Vector2){(float)(x + 700), (float)(y + 115)},
        32, 2, RAYWHITE);

    DrawTextEx(text, gui_notice,
        (Vector2){(float)(x + 700), (float)(y + 370)},
        28, 2, (gui_status == -1) ? RED : ((gui_status == 1) ? GREEN : insert_txt));

    if (gui_status != 0)
    {
        draw_button_ex(play_again_btn, replay_color, "PLAY AGAIN", 36, title, RAYWHITE);
        if (CheckCollisionPointRec(mouse_location, play_again_btn))
        {
            gui_reset_game();
        }
    }

    draw_button_ex(back, back_button, "BACK", 48, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, back))
    {
        gui_active = 0;
        PAGE_WINDOW = MAIN_MENU;
    }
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
