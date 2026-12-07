#ifndef THEME_H
#define THEME_H

#include <raylib.h>

#define THEME_COUNT 6
#define THEME_CONFIG_FILE "theme_config.bin"

typedef enum
{
    THEME_MIDNIGHT = 0,
    THEME_AMBER = 1,
    THEME_TEAL = 2,
    THEME_FOREST = 3,
    THEME_CRIMSON = 4,
    THEME_DAYLIGHT = 5
} ThemeId;

typedef struct
{
    char name[32];
    Color bg_primary;
    Color bg_secondary;
    Color btn_normal;
    Color btn_hover;
    Color btn_accent;
    Color btn_danger;
    Color text_primary;
    Color text_muted;
    Color hangman_stroke;
    Color border_color;
} ThemePalette;

extern int active_theme_index;

void theme_init_system(void);
void theme_load_preference(void);
void theme_save_preference(void);
void theme_select_by_index(int index);
void theme_cycle_next(void);
void theme_reset_default(void);
int theme_get_active_index(void);
const ThemePalette *theme_active(void);
const ThemePalette *theme_get_at(int index);
void theme_draw_button(Rectangle bounds, const char *label, int font_size, Vector2 hover_pos, int is_accent);
void theme_draw_danger_button(Rectangle bounds, const char *label, int font_size, Vector2 hover_pos);
void theme_draw_panel(Rectangle bounds, const char *heading, int heading_size);
int theme_render_selector(Vector2 click_pos, Vector2 hover_pos, int screen_w, int screen_h);

#endif