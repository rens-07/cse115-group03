#include <stdio.h>
#include "theme.h"

int active_theme_index = THEME_MIDNIGHT;

static const ThemePalette THEME_PRESETS[THEME_COUNT] = {
    {
        "Midnight Slate",
        (Color){24, 32, 42, 255},
        (Color){16, 24, 42, 255},
        (Color){97, 115, 130, 255},
        (Color){120, 142, 160, 255},
        (Color){85, 185, 169, 255},
        (Color){210, 75, 85, 255},
        (Color){245, 247, 250, 255},
        (Color){170, 182, 195, 255},
        (Color){245, 247, 250, 255},
        (Color){200, 212, 224, 255}
    },
    {
        "Golden Amber",
        (Color){34, 26, 20, 255},
        (Color){24, 18, 14, 255},
        (Color){185, 130, 42, 255},
        (Color){225, 162, 55, 255},
        (Color){242, 185, 65, 255},
        (Color){195, 72, 62, 255},
        (Color){255, 248, 235, 255},
        (Color){215, 192, 160, 255},
        (Color){255, 215, 130, 255},
        (Color){240, 190, 95, 255}
    },
    {
        "Ocean Teal",
        (Color){16, 38, 44, 255},
        (Color){11, 28, 34, 255},
        (Color){52, 135, 130, 255},
        (Color){75, 168, 160, 255},
        (Color){90, 205, 182, 255},
        (Color){215, 85, 92, 255},
        (Color){238, 252, 250, 255},
        (Color){160, 205, 200, 255},
        (Color){180, 245, 235, 255},
        (Color){110, 215, 200, 255}
    },
    {
        "Emerald Forest",
        (Color){20, 36, 26, 255},
        (Color){14, 26, 18, 255},
        (Color){58, 118, 76, 255},
        (Color){78, 148, 98, 255},
        (Color){95, 188, 118, 255},
        (Color){205, 78, 72, 255},
        (Color){242, 252, 244, 255},
        (Color){168, 202, 176, 255},
        (Color){220, 248, 224, 255},
        (Color){130, 205, 148, 255}
    },
    {
        "Crimson Night",
        (Color){36, 18, 26, 255},
        (Color){26, 12, 18, 255},
        (Color){132, 52, 72, 255},
        (Color){165, 68, 92, 255},
        (Color){215, 82, 108, 255},
        (Color){180, 48, 58, 255},
        (Color){255, 242, 245, 255},
        (Color){210, 165, 178, 255},
        (Color){255, 205, 215, 255},
        (Color){235, 125, 148, 255}
    },
    {
        "Daylight Paper",
        (Color){236, 240, 245, 255},
        (Color){222, 228, 236, 255},
        (Color){72, 105, 142, 255},
        (Color){52, 84, 122, 255},
        (Color){45, 152, 138, 255},
        (Color){198, 65, 72, 255},
        (Color){28, 36, 48, 255},
        (Color){92, 104, 120, 255},
        (Color){32, 40, 52, 255},
        (Color){145, 158, 175, 255}
    }
};

void theme_init_system(void)
{
    active_theme_index = THEME_MIDNIGHT;
    theme_load_preference();
}

void theme_load_preference(void)
{
    FILE *fp = fopen(THEME_CONFIG_FILE, "rb");
    if (fp == NULL)
    {
        return;
    }

    int saved_idx = THEME_MIDNIGHT;
    if (fread(&saved_idx, sizeof(int), 1, fp) == 1)
    {
        if (saved_idx >= 0 && saved_idx < THEME_COUNT)
        {
            active_theme_index = saved_idx;
        }
    }
    fclose(fp);
}

void theme_save_preference(void)
{
    FILE *fp = fopen(THEME_CONFIG_FILE, "wb");
    if (fp == NULL)
    {
        return;
    }
    fwrite(&active_theme_index, sizeof(int), 1, fp);
    fclose(fp);
}

void theme_select_by_index(int index)
{
    if (index < 0 || index >= THEME_COUNT)
    {
        return;
    }
    active_theme_index = index;
    theme_save_preference();
}

void theme_cycle_next(void)
{
    active_theme_index = (active_theme_index + 1) % THEME_COUNT;
    theme_save_preference();
}

void theme_reset_default(void)
{
    active_theme_index = THEME_MIDNIGHT;
    theme_save_preference();
}

int theme_get_active_index(void)
{
    return active_theme_index;
}

const ThemePalette *theme_active(void)
{
    return &THEME_PRESETS[active_theme_index];
}

const ThemePalette *theme_get_at(int index)
{
    if (index < 0 || index >= THEME_COUNT)
    {
        return &THEME_PRESETS[THEME_MIDNIGHT];
    }
    return &THEME_PRESETS[index];
}

void theme_draw_button(Rectangle bounds, const char *label, int font_size, Vector2 hover_pos, int is_accent)
{
    const ThemePalette *t = theme_active();
    int hovered = CheckCollisionPointRec(hover_pos, bounds);
    Color fill = is_accent ? t->btn_accent : (hovered ? t->btn_hover : t->btn_normal);

    DrawRectangleRounded(bounds, 0.45f, 24, fill);
    if (hovered)
    {
        DrawRectangleRoundedLines(bounds, 0.45f, 24, t->border_color);
    }

    int tw = MeasureText(label, font_size);
    int tx = (int)(bounds.x + (bounds.width - (float)tw) / 2.0f);
    int ty = (int)(bounds.y + (bounds.height - (float)font_size) / 2.0f);
    DrawText(label, tx, ty, font_size, WHITE);
}

void theme_draw_danger_button(Rectangle bounds, const char *label, int font_size, Vector2 hover_pos)
{
    const ThemePalette *t = theme_active();
    int hovered = CheckCollisionPointRec(hover_pos, bounds);
    Color fill = t->btn_danger;

    DrawRectangleRounded(bounds, 0.45f, 24, fill);
    if (hovered)
    {
        DrawRectangleRoundedLines(bounds, 0.45f, 24, t->border_color);
    }

    int tw = MeasureText(label, font_size);
    int tx = (int)(bounds.x + (bounds.width - (float)tw) / 2.0f);
    int ty = (int)(bounds.y + (bounds.height - (float)font_size) / 2.0f);
    DrawText(label, tx, ty, font_size, WHITE);
}

void theme_draw_panel(Rectangle bounds, const char *heading, int heading_size)
{
    const ThemePalette *t = theme_active();
    DrawRectangleRounded(bounds, 0.15f, 24, t->bg_secondary);
    DrawRectangleRoundedLines(bounds, 0.15f, 24, t->border_color);

    if (heading != NULL && heading[0] != '\0')
    {
        int tw = MeasureText(heading, heading_size);
        int tx = (int)(bounds.x + (bounds.width - (float)tw) / 2.0f);
        DrawText(heading, tx, (int)bounds.y + 24, heading_size, t->text_primary);
    }
}

int theme_render_selector(Vector2 click_pos, Vector2 hover_pos, int screen_w, int screen_h)
{
    const ThemePalette *active = theme_active();
    ClearBackground(active->bg_primary);

    int panel_w = 880;
    int panel_h = 540;
    int px = (screen_w - panel_w) / 2;
    int py = (screen_h - panel_h) / 2;

    Rectangle container = {(float)px, (float)py, (float)panel_w, (float)panel_h};
    theme_draw_panel(container, "THEME CUSTOMIZATION", 34);

    const char *sub = TextFormat("Active Theme: %s", active->name);
    int sub_w = MeasureText(sub, 22);
    DrawText(sub, px + (panel_w - sub_w) / 2, py + 70, 22, active->text_muted);

    int card_w = 250;
    int card_h = 135;
    int gap_x = 30;
    int gap_y = 25;
    int grid_x = px + (panel_w - (card_w * 3 + gap_x * 2)) / 2;
    int grid_y = py + 115;

    for (int i = 0; i < THEME_COUNT; i++)
    {
        int col = i % 3;
        int row = i / 3;
        int cx = grid_x + col * (card_w + gap_x);
        int cy = grid_y + row * (card_h + gap_y);

        Rectangle card = {(float)cx, (float)cy, (float)card_w, (float)card_h};
        const ThemePalette *preset = theme_get_at(i);
        int is_selected = (i == active_theme_index);
        int is_hovered = CheckCollisionPointRec(hover_pos, card);

        DrawRectangleRounded(card, 0.2f, 20, preset->bg_secondary);
        if (is_selected)
        {
            DrawRectangleRoundedLines(card, 0.2f, 20, preset->btn_accent);
        }
        else if (is_hovered)
        {
            DrawRectangleRoundedLines(card, 0.2f, 20, active->border_color);
        }

        DrawText(preset->name, cx + 18, cy + 16, 20, preset->text_primary);

        Color swatches[4] = {
            preset->bg_primary,
            preset->btn_normal,
            preset->btn_accent,
            preset->btn_danger
        };
        for (int s = 0; s < 4; s++)
        {
            Rectangle sw = {(float)(cx + 18 + s * 46), (float)(cy + 52), 36.0f, 28.0f};
            DrawRectangleRounded(sw, 0.3f, 8, swatches[s]);
            DrawRectangleRoundedLines(sw, 0.3f, 8, preset->border_color);
        }

        if (is_selected)
        {
            DrawText("ACTIVE", cx + 18, cy + 96, 18, preset->btn_accent);
        }
        else
        {
            DrawText("Click to Apply", cx + 18, cy + 96, 16, preset->text_muted);
        }

        if (CheckCollisionPointRec(click_pos, card))
        {
            theme_select_by_index(i);
        }
    }

    int btn_y = py + panel_h - 80;
    Rectangle back_btn = {(float)(px + 35), (float)btn_y, 160.0f, 52.0f};
    Rectangle next_btn = {(float)(px + panel_w - 395), (float)btn_y, 175.0f, 52.0f};
    Rectangle reset_btn = {(float)(px + panel_w - 200), (float)btn_y, 165.0f, 52.0f};

    theme_draw_button(back_btn, "BACK", 22, hover_pos, 0);
    theme_draw_button(next_btn, "NEXT THEME", 20, hover_pos, 1);
    theme_draw_danger_button(reset_btn, "RESET", 22, hover_pos);

    if (CheckCollisionPointRec(click_pos, next_btn))
    {
        theme_cycle_next();
    }
    if (CheckCollisionPointRec(click_pos, reset_btn))
    {
        theme_reset_default();
    }
    if (CheckCollisionPointRec(click_pos, back_btn))
    {
        return 1;
    }

    return 0;
}