#include <stdio.h>
#include <string.h>
#include "player_stats.h"
#include "interface.h"


int stat_saved = 1;

StatRecord active_stats = {"GUEST", 0, 0, 0, 0, 0};
static int guest_session = 1;

static void reset_record(StatRecord *rec, const char *name)
{
    memset(rec, 0, sizeof(StatRecord));
    strncpy(rec->player_name, name, STAT_NAME_LIMIT - 1);
    rec->player_name[STAT_NAME_LIMIT - 1] = '\0';
}

static int read_record_from_disk(const char *name, StatRecord *out_rec)
{
    FILE *bin = fopen(STAT_DATA_PATH, "rb");
    if (bin == NULL)
    {
        return 0;
    }

    StatRecord buf;
    int found = 0;
    while (fread(&buf, sizeof(StatRecord), 1, bin) == 1)
    {
        if (strcmp(buf.player_name, name) == 0)
        {
            *out_rec = buf;
            found = 1;
            break;
        }
    }

    fclose(bin);
    return found;
}

static void write_record_to_disk(const StatRecord *rec)
{
    FILE *bin = fopen(STAT_DATA_PATH, "rb+");
    
    stat_saved = 1;
    if (bin == NULL)
    {
        bin = fopen(STAT_DATA_PATH, "wb");
        if (bin == NULL)
        {
            stat_saved = 0;
            return;
        }
        if (fwrite(rec, sizeof(StatRecord), 1, bin) == 0)
            stat_saved = 0;
        fclose(bin);
        return;
    }
    StatRecord buf;
    int updated = 0;
    while (fread(&buf, sizeof(StatRecord), 1, bin) == 1)
    {
        if (strcmp(buf.player_name, rec->player_name) == 0)
        {
            fseek(bin, -(long)sizeof(StatRecord), SEEK_CUR);
            if (fwrite(rec, sizeof(StatRecord), 1, bin) == 0)
                stat_saved = 0;
            updated = 1;
            break;
        }
    }

    if (!updated)
    {
        fseek(bin, 0, SEEK_END);
        if (fwrite(rec, sizeof(StatRecord), 1, bin) == 0)
            stat_saved = 0;
    }

    fclose(bin);
}

void stats_begin_session(const char *player_name, int is_guest)
{
    stat_saved = 1;
    guest_session = is_guest;
    if (is_guest || player_name == NULL || player_name[0] == '\0')
    {
        reset_record(&active_stats, "GUEST");
        return;
    }

    if (!read_record_from_disk(player_name, &active_stats))
    {
        reset_record(&active_stats, player_name);
    }
}

void stats_commit_match(int is_victory)
{
    active_stats.total_games++;
    if (is_victory)
    {
        active_stats.total_wins++;
        active_stats.current_streak++;
        if (active_stats.current_streak > active_stats.best_streak)
        {
            active_stats.best_streak = active_stats.current_streak;
        }
    }
    else
    {
        active_stats.total_losses++;
        active_stats.current_streak = 0;
    }

    if (!guest_session)
    {
        write_record_to_disk(&active_stats);
    }
}

float stats_compute_win_rate(const StatRecord *rec)
{
    if (rec->total_games <= 0)
    {
        return 0.0f;
    }
    return ((float)rec->total_wins * 100.0f) / (float)rec->total_games;
}

void render_stats_view(Vector2 click_pos, int screen_w, int screen_h, Color card_bg, Color accent, int *back_clicked)
{
    int container_w = 760;
    int container_h = 480;
    int start_x = (screen_w - container_w) / 2;
    int start_y = (screen_h - container_h) / 2;

    Rectangle header_bar = {(float)start_x, (float)start_y, (float)container_w, 80.0f};
    DrawRectangleRounded(header_bar, 0.25f, 16, accent);
    DrawTextEx(title, TextFormat("STATS : %s", active_stats.player_name), 
        (Vector2){start_x + 30, start_y + 24},
        32, 1, WHITE);

    int card_w = 365;
    int card_h = 115;
    int gap = 30;
    int row1_y = start_y + 105;
    int row2_y = row1_y + card_h + 25;

    Rectangle cards[4] = {
        {(float)start_x, (float)row1_y, (float)card_w, (float)card_h},
        {(float)(start_x + card_w + gap), (float)row1_y, (float)card_w, (float)card_h},
        {(float)start_x, (float)row2_y, (float)card_w, (float)card_h},
        {(float)(start_x + card_w + gap), (float)row2_y, (float)card_w, (float)card_h}
    };

    const char *labels[4] = {"MATCHES PLAYED", "WINS / LOSSES", "WIN RATE", "BEST STREAK"};
    const char *values[4] = {
        TextFormat("%d", active_stats.total_games),
        TextFormat("%d W / %d L", active_stats.total_wins, active_stats.total_losses),
        TextFormat("%.1f%%", stats_compute_win_rate(&active_stats)),
        TextFormat("%d (Now: %d)", active_stats.best_streak, active_stats.current_streak)
    };

    for (int i = 0; i < 4; i++)
    {
        DrawRectangleRounded(cards[i], 0.2f, 16, card_bg);
        DrawTextEx(title, labels[i],
            (Vector2){cards[i].x + 24, (int)cards[i].y + 20},
            20, 1, LIGHTGRAY);
        DrawTextEx(title, values[i],
            (Vector2){cards[i].x + 24, (int)cards[i].y + 56},
            32, 1, WHITE);
    }

    Rectangle home_btn = {30, 800, 160, 60};
    Color home_btn_clr = (Color){235, 239, 243, 255};
    draw_button_ex(home_btn, home_btn_clr, "HOME", 36, title, BLACK);

    if (back_clicked != NULL)
    {
        *back_clicked = CheckCollisionPointRec(click_pos, home_btn) ? 1 : 0;
    }

    if (stat_saved == 0)
    {
        char* warning = "WARNING: Your stats could not be saved!";
        Vector2 text_width = MeasureTextEx(title, warning, 30, 2);
        DrawTextEx(title, warning, 
            (Vector2){(SCREEN_WIDTH - text_width.x) / 2, 100},
            30, 2, RED);
    }
}