#ifndef PLAYER_STATS_H
#define PLAYER_STATS_H

#include <raylib.h>

#define STAT_NAME_LIMIT 48
#define STAT_DATA_PATH "data/player_records.bin"

typedef struct
{
    char player_name[STAT_NAME_LIMIT];
    int total_games;
    int total_wins;
    int total_losses;
    int current_streak;
    int best_streak;
} StatRecord;

extern StatRecord active_stats;
extern Font title;
extern int stat_saved;

void stats_begin_session(const char *player_name, int is_guest);
void stats_commit_match(int is_victory);
float stats_compute_win_rate(const StatRecord *rec);
void render_stats_view(Vector2 click_pos, int screen_w, int screen_h, Color card_bg, Color accent, int *back_clicked);
static void reset_record(StatRecord*, const char*);
static int read_record_from_disk(const char*, StatRecord*);
static void write_record_to_disk(const StatRecord*);


#endif