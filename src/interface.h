#ifndef INTERFACE_H
#define INTERFACE_H




#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900

typedef enum
{
    HOME,
    LOGIN,
    REGISTRATION,
    MAIN_MENU,
    GAME_INTERFACE

}PAGE;

extern Color background;
extern PAGE PAGE_WINDOW;
extern Font text;
extern Vector2 mouse_location;

void page_selector(Vector2, Font);
void home_page(Vector2, Font);
void login_page(Vector2, Font);
void registration_page(Vector2, Font);
void main_menu(Vector2, Font);
void game_interface(Vector2, Font);
void insert_text_box(Rectangle);
void draw_button(Rectangle, const char*, int, Font);
void draw_button_ex(Rectangle, Color, const char*, int, Font, Color);

void game_menu_ui_01(void);

#endif