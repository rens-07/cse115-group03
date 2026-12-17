#ifndef INTERFACE_H
#define INTERFACE_H




#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900

typedef enum
{
    WELCOME_WINDOW,
    LOGIN,
    REGISTRATION,
    HOME,
    GAME_INTERFACE,
    STATS_PAGE,
    DIFFICULTY_PAGE,
    THEME

}PAGE;

extern PAGE PAGE_WINDOW;
extern Font text;
extern Font title, title_2;
extern Vector2 mouse_location;

void page_selector(void);
void welcome_window_page(void);
void login_page(void);
void registration_page(void);
void home_page(void);
void stats_page(void);
void difficulty_page(void);
void game_interface(void);
void draw_text_box(Rectangle);
void draw_button(Rectangle, const char*, int, Font);
void draw_button_ex(Rectangle, Color, const char*, int, Font, Color);
void mask_password(Rectangle, int*);
void retro_text_box(Rectangle);
void theme_page(void);
static void clear_auth_inputs(void);
static void read_text_input(char*, int);
static void draw_input_box(Rectangle, const char*, const char*, int, int*);
static void reset_game(void);
static void process_letter(char);
static void draw_hangman_box(Rectangle, int);

void game_menu_ui_01(void);

#endif
