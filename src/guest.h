#ifndef GUEST_MODE_H
#define GUEST_MODE_H

#include <time.h>
#include "auth.h"

#define MAX_GUEST_ROUNDS 25
#define VISITOR_PREFIX "Visitor_"

typedef enum
{
    DIFF_CASUAL = 1,
    DIFF_STANDARD = 2,
    DIFF_CHALLENGE = 3
} GuestDifficulty;

typedef struct
{
    int round_no;
    int word_len;
    int strikes_taken;
    int won;
    int points_earned;
    double seconds_taken;
} GuestRoundEntry;

typedef struct
{
    GuestDifficulty difficulty;
    int allow_hints;
    int max_allowed_strikes;
} GuestSettings;

typedef struct
{
    User temp_user;
    int session_active;
    int total_rounds;
    int rounds_won;
    int rounds_lost;
    int streak_now;
    int streak_peak;
    int total_score;
    int highest_round_score;
    double fastest_win_sec;
    time_t session_opened_at;
    GuestSettings settings;
    GuestRoundEntry history[MAX_GUEST_ROUNDS];
} GuestWorkspace;

extern GuestWorkspace guest_box;

void guest_clear_workspace(void);
int guest_start_quick(User *target_user);
int guest_start_custom(User *target_user, const char *alias);
int guest_check_status(const User *target_user);
void guest_configure_settings(GuestDifficulty level, int hints_enabled);
void guest_record_round(int word_len, int strikes_used, int did_win, double duration_sec);
int guest_compute_round_points(int word_len, int strikes_used, int did_win, double duration_sec);
const char *guest_get_rank_title(void);
const char *guest_get_difficulty_label(GuestDifficulty level);
float guest_get_accuracy_pct(void);
double guest_get_average_strikes(void);
void guest_display_dashboard(void);
void guest_display_round_history(void);
void guest_settings_prompt(void);
int guest_after_round_prompt(User *target_user);
int guest_entry_hub(User *target_user);

#endif