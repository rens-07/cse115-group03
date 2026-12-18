#include <stdio.h>
#include <string.h>
#include <raylib.h>
#include "interface.h"
#include "word.h"
#include "player_stats.h"
#include "auth.h"
#include "theme.h"

PAGE PAGE_WINDOW = WELCOME_WINDOW;
int hovered, inserted, lshow_pass, rshow_pass, show_cpass;
int usr = -1;
int TH = 0;

Color button_color  = (Color){36,  50,  73,  255};
Color insert_txt    = (Color){166, 184, 203, 255};
Color hovered_color = (Color){230, 166, 50,  255};
Color backgrounds[8] = {(Color){16,  24,  42,  255},
                        (Color){27,  30,  38,  255},
                        (Color){18,  38,  32,  255},
                        (Color){36,  24,  43,  255},
                        (Color){15,  39,  43,  255},
                        (Color){31,  40,  52,  255},
                        (Color){45,  22,  32,  255},
                        (Color){28,  26,  56,  255}};
Color text_box      = (Color){83,  100, 123, 255};
Color top_left      = (Color){83,  100, 123, 255};
Color bottom_right  = (Color){220, 227, 237, 255};

// --- Auth & Form State ---
static char username[50] = "";
static char password[50] = "";
static char confirm_pw[50] = "";
static int active_field = 0; // 0: none, 1: username, 2: password, 3: confirm_password
static char auth_msg[128] = "";

// --- Game Interface State ---
static char target_word[128] = "";
static char display_word[128] = "";
static int guessed[26] = {0};
static int strikes = 0;
static int correct = 0;
static int word_len = 0;
static int active = 0;
static int status = 0;      // 0: playing, 1: win, -1: lose
static int stats_saved = 0;
static char notice[128] = "Type A-Z on your keyboard to guess a letter.";
static DIFFICULTY difficulty = DIFF_MEDIUM;
static int hint_used = 0;

static void clear_auth_inputs(void)
{
    memset(username, 0, sizeof(username));
    memset(password, 0, sizeof(password));
    memset(confirm_pw, 0, sizeof(confirm_pw));
    active_field = 0;
    auth_msg[0] = '\0';
}

void page_selector(void)
{
    ClearBackground(backgrounds[0]);

    switch (PAGE_WINDOW)
    {
        case WELCOME_WINDOW:
            welcome_window_page();
            break;
        case LOGIN:
            login_page();
            break;
        case REGISTRATION:
            registration_page();
            break;
        case HOME:
            home_page();
            break;
        case GAME_INTERFACE:
            game_interface();
            break;
        case STATS_PAGE:
            stats_page();
            break;
        case DIFFICULTY_PAGE:
            difficulty_page();
            break;
        case THEME:
            theme_page();
            break;
    }
}

void welcome_window_page(void)
{
    int y = 520;
    int width = 300;
    int height = 55;
    Vector2 text = MeasureTextEx(title, "Welcome to Hangman", 72, 3);

    Rectangle login        = {280,  y, width, height};
    Rectangle registration = {1020, y, width, height};
    Rectangle guest        = {650,  y,  width, height};

    DrawTextEx(title, "Welcome to Hangman", (Vector2){(SCREEN_WIDTH - text.x) / 2, 270}, 72, 3, RAYWHITE);
    draw_button(login, "LOGIN", 24, title);
    draw_button(registration, "REGISTRATION", 20, title);
    draw_button(guest, "GUEST MODE", 20, title);

    if (CheckCollisionPointRec(mouse_location, login))
    {
        clear_auth_inputs();
        PAGE_WINDOW = LOGIN;
    }
    if (CheckCollisionPointRec(mouse_location, registration))
    {
        clear_auth_inputs();
        PAGE_WINDOW = REGISTRATION;
    }
    if (CheckCollisionPointRec(mouse_location, guest))
    {
        stats_begin_session("GUEST", 1);
        PAGE_WINDOW = HOME;
    }
}

void login_page(void)
{
    int x = (SCREEN_WIDTH  - 700) / 2;
    int y = (SCREEN_HEIGHT - 250) / 2;

    Rectangle user_name     = {x,       y,       700, 70};
    Rectangle password_box  = {x,       y + 90,  700, 70};
    Rectangle enter         = {x + 500, y + 180, 200, 48};
    Rectangle cancel        = {x,       y + 180, 200, 48};

    Color cancel_button  = (Color){235, 239, 243, 255};
    Color enter_button = (Color){85,  185, 169, 255};

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 m = GetMousePosition();
        if (CheckCollisionPointRec(m, user_name)) active_field = 1;
        else if (CheckCollisionPointRec(m, password_box)) active_field = 2;
        else if (!CheckCollisionPointRec(m, enter) && !CheckCollisionPointRec(m, cancel)) active_field = 0;
    }

    if (IsKeyPressed(KEY_TAB)) active_field = (active_field % 2) + 1;

    if (active_field == 1) read_text_input(username, (int)sizeof(username));
    if (active_field == 2) read_text_input(password, (int)sizeof(password));
    
    DrawTextEx(title, "Login", (Vector2){x, 250}, 72, 3, RAYWHITE);

    draw_text_box(user_name);
    draw_text_box(password_box);

    draw_input_box(user_name, username, "ENTER USER NAME", active_field == 1, &usr);
    draw_input_box(password_box,  password,  "ENTER PASSWORD",  active_field == 2, &lshow_pass);

    if (auth_msg[0] != '\0')
    {
        DrawTextEx(text, auth_msg, (Vector2){(float)x, (float)(y + 270)}, 26, 1, RED);
    }

    draw_button_ex(enter, enter_button, "ENTER", 33, title, RAYWHITE);
    draw_button_ex(cancel, cancel_button, "CANCEL", 33, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, enter) || IsKeyPressed(KEY_ENTER))
    {
        User user;
        char copy_pass[MAX_PASSWORD];
        
        strcpy(copy_pass, password);
        encrypt_password(copy_pass);

        AuthResult result = auth_login(username, copy_pass, &user);
        if (result == AUTH_OK)
        {
            TH = load_theme(user.username);
            stats_begin_session(user.username, 0);
            clear_auth_inputs();
            PAGE_WINDOW = HOME;
            lshow_pass = 0;
        }
        else
        {
            snprintf(auth_msg, sizeof(auth_msg), "%s", auth_result_message(result));
            if (result == AUTH_WRONG_PASSWORD)
                password[0] = '\0';
        }
    }
    if (CheckCollisionPointRec(mouse_location, cancel))
    {
        clear_auth_inputs();
        PAGE_WINDOW = WELCOME_WINDOW;
        lshow_pass = 0;
    }
}

void registration_page(void)
{
    int x = (SCREEN_WIDTH  - 700) / 2;
    int y = (SCREEN_HEIGHT - 250) / 2;

    Rectangle user_name             = {x,       y,       700, 70};
    Rectangle password_box          = {x,       y + 90,  700, 70};
    Rectangle confirm_password_box  = {x,       y + 180, 700, 70};
    Rectangle create                = {x + 450, y + 270, 250, 48};
    Rectangle cancel                = {x,       y + 270, 200, 48};

    Color cancel_button  = (Color){235, 239, 243, 255};
    Color create_button = (Color){85,  185, 169, 255};

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 m = GetMousePosition();
        if (CheckCollisionPointRec(m, user_name)) active_field = 1;
        else if (CheckCollisionPointRec(m, password_box)) active_field = 2;
        else if (CheckCollisionPointRec(m, confirm_password_box)) active_field = 3;
        else if (!CheckCollisionPointRec(m, create) && !CheckCollisionPointRec(m, cancel)) active_field = 0;
    }

    if (IsKeyPressed(KEY_TAB)) active_field = (active_field % 3) + 1;

    if (active_field == 1) read_text_input(username,   (int)sizeof(username));
    if (active_field == 2) read_text_input(password,   (int)sizeof(password));
    if (active_field == 3) read_text_input(confirm_pw, (int)sizeof(confirm_pw));

    DrawTextEx(title, "Registration", (Vector2){x, 250}, 72, 3, RAYWHITE);

    draw_text_box(user_name);
    draw_text_box(password_box);
    draw_text_box(confirm_password_box);

    draw_input_box(user_name,            username,   "ENTER USER NAME",  active_field == 1, &usr);
    draw_input_box(password_box,         password,   "ENTER PASSWORD",   active_field == 2, &rshow_pass);
    draw_input_box(confirm_password_box, confirm_pw, "CONFIRM PASSWORD", active_field == 3, &show_cpass);

    if (auth_msg[0] != '\0')
    {
        DrawTextEx(text, auth_msg, (Vector2){(float)x, (float)(y + 360)}, 26, 1, RED);
    }

    draw_button_ex(create, create_button, "CREATE ACCOUNT", 26, title, RAYWHITE);
    draw_button_ex(cancel, cancel_button, "CANCEL", 33, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, create) || IsKeyPressed(KEY_ENTER))
    {
        User user;
        AuthResult result = auth_register(username, password, confirm_pw, &user);
        if (result == AUTH_OK)
        {
            stats_begin_session(user.username, 0);
            clear_auth_inputs();
            PAGE_WINDOW = WELCOME_WINDOW;
            rshow_pass = show_cpass = 0;
        }
        else
        {
            snprintf(auth_msg, sizeof(auth_msg), "%s", auth_result_message(result));
        }
    }
    if (CheckCollisionPointRec(mouse_location, cancel))
    {
        clear_auth_inputs();
        PAGE_WINDOW = WELCOME_WINDOW;
        rshow_pass = show_cpass = 0;
    }
}

void home_page(void)
{
    ClearBackground(backgrounds[TH]);

    int x = 150;
    int y = 300;

    Rectangle play   = {x,  y,       300, 100};
    Rectangle stats  = {x,  y + 125, 300, 100};
    Rectangle theme  = {x,  y + 250, 300, 100};
    Rectangle logout = {30, 800,     160, 60};

    Color logout_button = (Color){235, 239, 243, 255};

    DrawTextEx(title_2, "HANGMAN", (Vector2){100, 77}, 160, 17, RAYWHITE);

    game_menu_ui_01();

    draw_button(play, "PLAY", 48, title);
    draw_button(stats, "STATS", 48, title);
    draw_button(theme, "THEMES", 48, title);
    draw_button_ex(logout, logout_button, "LOGOUT", 32, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, play))
        PAGE_WINDOW = DIFFICULTY_PAGE;
    if (CheckCollisionPointRec(mouse_location, stats))
        PAGE_WINDOW = STATS_PAGE;
    if (CheckCollisionPointRec(mouse_location, theme))
        PAGE_WINDOW = THEME;
    if (CheckCollisionPointRec(mouse_location, logout))
    {
        clear_auth_inputs();
        active = 0;
        stats_begin_session("Guest", 1);
        TH = 0;
        PAGE_WINDOW = WELCOME_WINDOW;
    }
}

void stats_page(void)
{
    int back_clicked = 0;
    Color card_bg = (Color){36, 50, 73, 255};
    Color accent  = (Color){85, 185, 169, 255};
    
    ClearBackground(backgrounds[TH]);
    
    render_stats_view(mouse_location, SCREEN_WIDTH, SCREEN_HEIGHT, card_bg, accent, &back_clicked);

    if (back_clicked)
    {
        PAGE_WINDOW = HOME;
    }
}

void theme_page(void)
{
    ClearBackground(backgrounds[TH]);

    int x1 = 360;
    int y = 230;
    int x2 = 820;
    int x3 = x1 + 85;
    int x4 = x2 + 85;

    DrawTextEx(title, "Choose Background", 
        (Vector2){350,  80},
        64, 1, WHITE);

    Rectangle midnight_navy = {x1, y,       420, 70};
    Rectangle charcoal      = {x1, y + 90,  420, 70};
    Rectangle deep_forest   = {x1, y + 180, 420, 70};
    Rectangle deep_plum     = {x1, y + 270, 420, 70};
    Rectangle deep_teal     = {x2, y,       420, 70};
    Rectangle slate_night   = {x2, y + 90,  420, 70};
    Rectangle burgundy_night= {x2, y + 180, 420, 70};
    Rectangle indigo_night  = {x2, y + 270, 420, 70};
    Rectangle home_btn      = {x3 , y + 380, 250, 70};
    Rectangle save_btn      = {x4, y + 380, 250, 70};

    Color rtn_btn  = (Color){235, 239, 243, 255};
    Color sv_btn = (Color){85,  185, 169, 255};

    draw_button(midnight_navy, TH == 0? "Midnight Navy*": "Midnight Navy", 36, title);
    draw_button(charcoal, TH == 1? "Charcoal*": "Charcoal", 36, title);
    draw_button(deep_forest, TH == 2? "Deep Forest*": "Deep Forest", 36, title);
    draw_button(deep_plum, TH == 3? "Deep Plum*": "Deep Plum", 36, title);
    draw_button(deep_teal, TH == 4? "Deep Teal*": "Deep Teal", 36, title);
    draw_button(slate_night, TH == 5? "Slate Night* ": "Slate Night", 36, title);
    draw_button(burgundy_night, TH == 6? "Burgundy Night*": "Burgundy Night", 36, title);
    draw_button(indigo_night, TH == 7? "Indigo Night*": "Indigo Night", 36, title);
    draw_button_ex(home_btn, rtn_btn, "HOME", 36, title, BLACK);
    draw_button_ex(save_btn, sv_btn, "SAVE", 36, title, RAYWHITE);

    if (CheckCollisionPointRec(mouse_location, midnight_navy))
        TH = 0;
    if (CheckCollisionPointRec(mouse_location, charcoal))
        TH = 1;
    if (CheckCollisionPointRec(mouse_location, deep_forest))
        TH = 2;
    if (CheckCollisionPointRec(mouse_location, deep_plum))
        TH = 3;
    if (CheckCollisionPointRec(mouse_location, deep_teal))
        TH = 4;
    if (CheckCollisionPointRec(mouse_location, slate_night))
        TH = 5;
    if (CheckCollisionPointRec(mouse_location, burgundy_night))
        TH = 6;
    if (CheckCollisionPointRec(mouse_location, indigo_night))
        TH = 7;

    if (CheckCollisionPointRec(mouse_location, home_btn))
    {
        TH = load_theme(active_stats.player_name);
        PAGE_WINDOW = HOME;
    }
    if (CheckCollisionPointRec(mouse_location, save_btn))
    {
        save_theme(active_stats.player_name, TH);
        PAGE_WINDOW = HOME;
    }

}

void difficulty_page(void)
{
    ClearBackground(backgrounds[TH]);

    const char *heading = "Choose Difficulty";
    Vector2 heading_size = MeasureTextEx(title, heading, 96, 3);
    DrawTextEx(title, heading,
        (Vector2){(SCREEN_WIDTH - heading_size.x) / 2.0f, 90},
        96, 3, RAYWHITE);

    int x = (SCREEN_WIDTH - 470) / 2;
    int y = 260;

    Rectangle buttons[3] = {
        {x, y,       470, 120},
        {x, y + 150, 470, 120},
        {x, y + 300, 470, 120}
    };
    Color colors[3] = {
        (Color){85,  185, 169, 255},    /* easy: teal  */
        (Color){70,  110, 170, 255},    /* medium: blue */
        (Color){200, 80,  80,  255}     /* hard: red   */
    };
    const char *labels[3]   = {"EASY", "MEDIUM", "HARD"};
    const char *captions[3] = {"Up to 5 distinct letters", 
                                "6 - 7 distinct letters", 
                                "8 or more distinct letters"};
    DIFFICULTY levels[3]    = {DIFF_EASY, DIFF_MEDIUM, DIFF_HARD};

    for (int i = 0; i < 3; i++)
    {
        draw_button_ex(buttons[i], colors[i], labels[i], 64, title, RAYWHITE);
        DrawTextEx(text, captions[i],
            (Vector2){buttons[i].x + buttons[i].width + 30, buttons[i].y + 44},
            32, 1, insert_txt);

        if (CheckCollisionPointRec(mouse_location, buttons[i]))
        {
            difficulty = levels[i];
            active = 0;     /* start a fresh round */
            PAGE_WINDOW = GAME_INTERFACE;
        }
    }

    Rectangle home_btn = {30, 800, 160, 60};
    draw_button_ex(home_btn, (Color){235, 239, 243, 255}, "HOME", 36, title, BLACK);
    if (CheckCollisionPointRec(mouse_location, home_btn))
        PAGE_WINDOW = HOME;
}

void game_interface(void)
{
    ClearBackground(backgrounds[TH]);

    if (!active)
    {
        reset_game();
    }

    if (status == 0)
    {
        int ch = GetCharPressed();
        while (ch > 0)
        {
            process_letter((char)ch);
            ch = GetCharPressed();
        }
    }

    int x = (SCREEN_WIDTH  - 1500) / 2;
    int y = (SCREEN_HEIGHT - 600)  / 2;

    Rectangle drawing_hangman   = {x,       y,       540, 540};
    Rectangle text_box_rect     = {x + 700, y + 180, 700, 160};
    Rectangle change_diff_btn   = {x + 700, y + 450, 260, 65};
    Rectangle play_again_btn    = {x + 700, y + 530, 260, 65};
    Rectangle hint_btn          = {x + 1140, y + 450, 260, 65};
    Rectangle home_btn          = {30,      800,     160, 60};


    Color home_button   = (Color){235, 239, 243, 255};
    Color replay_color  = (Color){85,  185, 169, 255};

    DrawRectangleRoundedLines(drawing_hangman, 0.3f, 73, WHITE);
    draw_hangman_box(drawing_hangman, strikes);

    DrawRectangleRoundedLines(text_box_rect, 0.3f, 73, WHITE);

    char spaced_word[260] = "";
    int pos = 0;
    for (int i = 0; i < word_len && pos < (int)sizeof(spaced_word) - 3; i++)
    {
        char show_ch = (status == -1) ? target_word[i] : display_word[i];
        spaced_word[pos++] = show_ch;
        if (i < word_len - 1)
        {
            spaced_word[pos++] = ' ';
        }
    }
    spaced_word[pos] = '\0';

    DrawTextEx(text, spaced_word,
        (Vector2){text_box_rect.x + 30, text_box_rect.y + 52},
        48, 4, RAYWHITE);

    Color level_colors[3] = {
        (Color){85,  185, 169, 255},
        (Color){110, 150, 215, 255},
        (Color){220, 95,  95,  255}
    };
    DrawTextEx(title,
        TextFormat("Difficulty: %s", difficulty_name(difficulty)),
        (Vector2){(float)(x + 700), (float)(y + 55)},
        40, 2, level_colors[difficulty]);

    DrawTextEx(text,
        TextFormat("Attempts Left: %d | Guessed: %d/%d", 6 - strikes, correct, word_len),
        (Vector2){(float)(x + 700), (float)(y + 115)},
        32, 2, RAYWHITE);

    DrawTextEx(text, notice,
        (Vector2){(float)(x + 700), (float)(y + 370)},
        28, 2, (status == -1) ? RED : ((status == 1) ? GREEN : insert_txt));

    if (hint_used)
    {
        DrawTextEx(text, TextFormat("Hint: %s", selected_entry.hint),
            (Vector2){(float)(x + 700), (float)(y + 410)},
            28, 2, hovered_color);
    }

    if (status == 0)
    {
        /* The hint costs one attempt, but it may never use up the last one. */
        int hint_available = !hint_used && strikes < 5;

        if (hint_available)
        {
            draw_button_ex(hint_btn, (Color){230, 166, 50, 255}, "HINT (-1)", 36, title, BLACK);
            if (CheckCollisionPointRec(GetMousePosition(), hint_btn))
                draw_button(hint_btn, "HINT (-1)",36, title);
        }
        else
        {
            /* Greyed out, with no hover colour, so it is clear it can't be clicked. */
            const char *label = hint_used ? "HINT USED" : "NO HINT";
            Vector2 size = MeasureTextEx(title, label, 36, 1);
            DrawRectangleRounded(hint_btn, 0.7f, 73, (Color){70, 78, 92, 255});
            DrawTextEx(title, label,
                (Vector2){hint_btn.x + (hint_btn.width - size.x) / 2,
                          hint_btn.y + (hint_btn.height - size.y) / 2},
                36, 1, (Color){140, 148, 160, 255});
        }

        if (CheckCollisionPointRec(mouse_location, hint_btn))
        {
            if (hint_available)
            {
                hint_used = 1;
                strikes++;
                snprintf(notice, sizeof(notice), "Hint revealed! It cost you one attempt.");
            }
            else if (!hint_used)
            {
                snprintf(notice, sizeof(notice), "No hint: you only have one attempt left!");
            }
        }
    }

    if (status != 0)
    {
        draw_button_ex(change_diff_btn, replay_color, "DIFFICULTY", 36, title, RAYWHITE);
        draw_button_ex(play_again_btn, replay_color, "PLAY AGAIN", 36, title, RAYWHITE);
        if (CheckCollisionPointRec(mouse_location, play_again_btn))
        {
            reset_game();
        } else if (CheckCollisionPointRec(mouse_location, change_diff_btn))
        {
            PAGE_WINDOW = DIFFICULTY_PAGE;
        }
    }

    draw_button_ex(home_btn, home_button, "HOME", 36, title, BLACK);

    if (CheckCollisionPointRec(mouse_location, home_btn))
    {
        active = 0;
        PAGE_WINDOW = HOME;
    }
}

void mask_password(Rectangle box, int* show_password)
{
    char view[5];
    Vector2 text;
    int height = 24;

    if (!*show_password)
    {
        strcpy(view, "SHOW");
        text = MeasureTextEx(title, "SHOW", height, 1);
    } else
    {
        strcpy(view, "HIDE");
        text = MeasureTextEx(title, "HIDE", height, 1);
    }

    Rectangle view_box = {
        box.x + box.width - text.x - 17,
        box.y + (box.height - text.y) / 2, 
        text.x, 
        text.y 
    };

    if (inserted && CheckCollisionPointRec(mouse_location, view_box))
    {
        if (*show_password)
            *show_password = 0;
        else 
            *show_password = 1;    
    }

     if (inserted)
        DrawTextEx(title, view, (Vector2){view_box.x, view_box.y}, height, 1, insert_txt);
}

void draw_text_box(Rectangle box)
{
    DrawRectangleRounded(
        box, 0.27f, 73, text_box
    );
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

static void read_text_input(char *buf, int max_len)
{
    int ch = GetCharPressed();
    while (ch > 0)
    {
        if (ch >= 32 && ch <= 126 && ch != ' ')
        {
            int len = (int)strlen(buf);
            if (len < max_len - 1)
            {
                buf[len] = (char)ch;
                buf[len + 1] = '\0';
            }
        }
        ch = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        int len = (int)strlen(buf);
        if (len > 0)
        {
            buf[len - 1] = '\0';
        }
    }
}

static void draw_input_box(Rectangle box, const char *value, const char *placeholder, int is_active, int* show_letters)
{
    char shown[64] = "";

    if (value[0] == '\0')
    {
        snprintf(shown, sizeof(shown), "%s", placeholder);
        if (*show_letters != -1)    inserted = 0;
    }
    else if (!*show_letters)
    {
        int len = (int)strlen(value);
        if (len >= (int)sizeof(shown)) len = (int)sizeof(shown) - 1;
        for (int i = 0; i < len; i++) 
        {
            shown[i] = '*';
        }
        shown[len] = '\0';
        if (*show_letters != -1)   inserted = 1;
    }
    else
    {
        snprintf(shown, sizeof(shown), "%s", value);
        if (*show_letters != -1)   inserted = 1;
    }

    mask_password(box, show_letters);
    inserted = 0;

    if (is_active)
    {
        DrawRectangleRoundedLines(box, 0.27f, 73, hovered_color);
    }

    float font_size = 27.0f;
    Color txt_col = (value[0] == '\0') ? insert_txt : RAYWHITE;
    DrawTextEx(text, shown,
        (Vector2){box.x + 17, box.y + (box.height - font_size) / 2.0f},
        font_size, 1, txt_col);
}

static void reset_game(void)
{
    word_selector_by_difficulty(difficulty);

    memset(target_word, 0, sizeof(target_word));
    memset(display_word, 0, sizeof(display_word));
    memset(guessed, 0, sizeof(guessed));

    strncpy(target_word, selected_entry.word, sizeof(target_word) - 1);
    target_word[sizeof(target_word) - 1] = '\0';

    word_len = 0;
    correct = 0;
    while (target_word[word_len] != '\0')
    {
        char ch = target_word[word_len];
        if (ch >= 'a' && ch <= 'z')
        {
            ch = (char)(ch - ('a' - 'A'));
            target_word[word_len] = ch;
        }

        if (ch >= 'A' && ch <= 'Z')
        {
            display_word[word_len] = '_';
        }
        else
        {
            /* Characters like '-' can't be typed as a guess, so show them from the start. */
            display_word[word_len] = ch;
            correct++;
        }
        word_len++;
    }
    display_word[word_len] = '\0';

    strikes = 0;
    hint_used = 0;
    status = 0;
    stats_saved = 0;
    snprintf(notice, sizeof(notice), "Type A-Z on your keyboard to guess a letter.");
    active = 1;
}

static void process_letter(char ch)
{
    if (status != 0)
        return;

    if (ch >= 'a' && ch <= 'z')
        ch = (char)(ch - ('a' - 'A'));

    if (ch < 'A' || ch > 'Z')
        return;

    int idx = ch - 'A';
    if (guessed[idx])
    {
        snprintf(notice, sizeof(notice), "Letter '%c' already guessed!", ch);
        return;
    }

    guessed[idx] = 1;

    int found = 0;
    for (int i = 0; i < word_len; i++)
    {
        if (target_word[i] == ch && display_word[i] == '_')
        {
            display_word[i] = ch;
            correct++;
            found = 1;
        }
    }

    if (!found)
    {
        strikes++;
        snprintf(notice, sizeof(notice), "Wrong guess: '%c' (%d/6 strikes)", ch, strikes);
    }
    else
    {
        snprintf(notice, sizeof(notice), "Nice! '%c' is in the word.", ch);
    }

    if (correct == word_len && word_len > 0)
    {
        status = 1;
        snprintf(notice, sizeof(notice), "You Won! Word: %s", target_word);
        if (!stats_saved)
        {
            stats_commit_match(1);
            stats_saved = 1;
        }
    }
    else if (strikes >= 6)
    {
        status = -1;
        snprintf(notice, sizeof(notice), "You Failed! Word: %s", target_word);
        if (!stats_saved)
        {
            stats_commit_match(0);
            stats_saved = 1;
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
        DrawRing(
            (Vector2){(int)beam_end_x, (int)head_cy},
            head_r - 5, head_r, 0, 360, 10000, RAYWHITE);
    if (strikes >= 2)
        DrawLineEx((Vector2){beam_end_x, body_top_y}, (Vector2){beam_end_x, body_bot_y}, 5.0f, RAYWHITE);
    if (strikes >= 3)
        DrawLineEx((Vector2){beam_end_x, arm_y}, (Vector2){beam_end_x - 55.0f, arm_y + 45.0f}, 5.0f, RAYWHITE);
    if (strikes >= 4)
        DrawLineEx((Vector2){beam_end_x, arm_y}, (Vector2){beam_end_x + 55.0f, arm_y + 45.0f}, 5.0f, RAYWHITE);
    if (strikes >= 5)
        DrawLineEx((Vector2){beam_end_x, body_bot_y}, (Vector2){beam_end_x - 50.0f, body_bot_y + 65.0f}, 5.0f, RAYWHITE);
    if (strikes >= 6)
        DrawLineEx((Vector2){beam_end_x, body_bot_y}, (Vector2){beam_end_x + 50.0f, body_bot_y + 65.0f}, 5.0f, RAYWHITE);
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
