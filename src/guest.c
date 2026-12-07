#include <stdio.#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "guest_mode.h"

GuestWorkspace guest_box;

static void drain_line(void)
{
    int key;
    while ((key = getchar()) != '\n' && key != EOF)
    {
    }
}

static int read_int_choice(int low, int high)
{
    int val;
    if (scanf("%d", &val) != 1)
    {
        drain_line();
        return -1;
    }
    drain_line();
    if (val < low || val > high)
    {
        return -1;
    }
    return val;
}

static void filter_alias(char *out, const char *raw, size_t cap)
{
    size_t idx = 0;
    for (size_t i = 0; raw[i] != '\0' && idx < cap - 1; i++)
    {
        unsigned char uc = (unsigned char)raw[i];
        if (isalnum(uc) || uc == '_' || uc == '-')
        {
            out[idx++] = (char)uc;
        }
    }
    out[idx] = '\0';
}

static void assign_random_handle(char *dest, size_t cap)
{
    int tag = 1000 + (rand() % 9000);
    snprintf(dest, cap, "%s%d", VISITOR_PREFIX, tag);
}

void guest_clear_workspace(void)
{
    memset(&guest_box, 0, sizeof(GuestWorkspace));
    guest_box.session_active = 0;
    guest_box.fastest_win_sec = -1.0;
    guest_box.settings.difficulty = DIFF_STANDARD;
    guest_box.settings.allow_hints = 1;
    guest_box.settings.max_allowed_strikes = 6;
}

int guest_start_quick(User *target_user)
{
    if (target_user == NULL)
    {
        return 0;
    }

    guest_clear_workspace();
    memset(target_user, 0, sizeof(User));
    assign_random_handle(target_user->username, MAX_USERNAME);
    target_user->wins = 0;
    target_user->losses = 0;

    guest_box.temp_user = *target_user;
    guest_box.session_active = 1;
    guest_box.session_opened_at = time(NULL);

    printf("\n[+] Guest session ready: %s\n", target_user->username);
    printf("[i] Mode: %s | Max Strikes: %d | Hints: %s\n",
           guest_get_difficulty_label(guest_box.settings.difficulty),
           guest_box.settings.max_allowed_strikes,
           guest_box.settings.allow_hints ? "ON" : "OFF");
    return 1;
}

int guest_start_custom(User *target_user, const char *alias)
{
    if (target_user == NULL)
    {
        return 0;
    }

    char cleaned[MAX_USERNAME];
    if (alias == NULL)
    {
        cleaned[0] = '\0';
    }
    else
    {
        filter_alias(cleaned, alias, MAX_USERNAME);
    }

    if (cleaned[0] == '\0')
    {
        return guest_start_quick(target_user);
    }

    guest_clear_workspace();
    memset(target_user, 0, sizeof(User));
    snprintf(target_user->username, MAX_USERNAME, "%s%s", VISITOR_PREFIX, cleaned);
    target_user->wins = 0;
    target_user->losses = 0;

    guest_box.temp_user = *target_user;
    guest_box.session_active = 1;
    guest_box.session_opened_at = time(NULL);

    printf("\n[+] Custom guest session ready: %s\n", target_user->username);
    return 1;
}

int guest_check_status(const User *target_user)
{
    if (guest_box.session_active)
    {
        return 1;
    }
    if (target_user == NULL)
    {
        return 0;
    }
    return strncmp(target_user->username, VISITOR_PREFIX, strlen(VISITOR_PREFIX)) == 0;
}

void guest_configure_settings(GuestDifficulty level, int hints_enabled)
{
    guest_box.settings.difficulty = level;
    guest_box.settings.allow_hints = hints_enabled ? 1 : 0;

    if (level == DIFF_CASUAL)
    {
        guest_box.settings.max_allowed_strikes = 8;
    }
    else if (level == DIFF_CHALLENGE)
    {
        guest_box.settings.max_allowed_strikes = 4;
    }
    else
    {
        guest_box.settings.max_allowed_strikes = 6;
    }
}

int guest_compute_round_points(int word_len, int strikes_used, int did_win, double duration_sec)
{
    if (!did_win)
    {
        return 0;
    }

    int base = word_len * 15;
    int penalty = strikes_used * 10;
    int speed_bonus = 0;
    if (duration_sec > 0.0 && duration_sec < 20.0)
    {
        speed_bonus = 40;
    }
    else if (duration_sec >= 20.0 && duration_sec < 45.0)
    {
        speed_bonus = 20;
    }

    int multiplier = (int)guest_box.settings.difficulty;
    int score = (base - penalty + speed_bonus) * multiplier;
    return score > 10 ? score : 10;
}

void guest_record_round(int word_len, int strikes_used, int did_win, double duration_sec)
{
    if (!guest_box.session_active)
    {
        return;
    }

    int pts = guest_compute_round_points(word_len, strikes_used, did_win, duration_sec);
    guest_box.total_rounds++;
    guest_box.total_score += pts;

    if (pts > guest_box.highest_round_score)
    {
        guest_box.highest_round_score = pts;
    }

    if (did_win)
    {
        guest_box.rounds_won++;
        guest_box.temp_user.wins++;
        guest_box.streak_now++;
        if (guest_box.streak_now > guest_box.streak_peak)
        {
            guest_box.streak_peak = guest_box.streak_now;
        }
        if (guest_box.fastest_win_sec < 0.0 || duration_sec < guest_box.fastest_win_sec)
        {
            guest_box.fastest_win_sec = duration_sec;
        }
    }
    else
    {
        guest_box.rounds_lost++;
        guest_box.temp_user.losses++;
        guest_box.streak_now = 0;
    }

    if (guest_box.total_rounds <= MAX_GUEST_ROUNDS)
    {
        GuestRoundEntry *slot = &guest_box.history[guest_box.total_rounds - 1];
        slot->round_no = guest_box.total_rounds;
        slot->word_len = word_len;
        slot->strikes_taken = strikes_used;
        slot->won = did_win ? 1 : 0;
        slot->points_earned = pts;
        slot->seconds_taken = duration_sec;
    }
}

const char *guest_get_rank_title(void)
{
    if (guest_box.total_score >= 1000)
    {
        return "Grandmaster";
    }
    if (guest_box.total_score >= 500)
    {
        return "Wordsmith";
    }
    if (guest_box.total_score >= 200)
    {
        return "Challenger";
    }
    return "Rookie";
}

const char *guest_get_difficulty_label(GuestDifficulty level)
{
    if (level == DIFF_CASUAL)
    {
        return "Casual";
    }
    if (level == DIFF_CHALLENGE)
    {
        return "Challenge";
    }
    return "Standard";
}

float guest_get_accuracy_pct(void)
{
    if (guest_box.total_rounds <= 0)
    {
        return 0.0f;
    }
    return ((float)guest_box.rounds_won * 100.0f) / (float)guest_box.total_rounds;
}

double guest_get_average_strikes(void)
{
    int limit = guest_box.total_rounds < MAX_GUEST_ROUNDS ? guest_box.total_rounds : MAX_GUEST_ROUNDS;
    if (limit <= 0)
    {
        return 0.0;
    }
    int sum = 0;
    for (int i = 0; i < limit; i++)
    {
        sum += guest_box.history[i].strikes_taken;
    }
    return (double)sum / (double)limit;
}

void guest_display_dashboard(void)
{
    double active_sec = difftime(time(NULL), guest_box.session_opened_at);
    int mins = (int)(active_sec / 60.0);
    int secs = (int)active_sec % 60;

    printf("\n+------------------------------------------+\n");
    printf("|         GUEST SESSION DASHBOARD          |\n");
    printf("+------------------------------------------+\n");
    printf(" Visitor Tag    : %s\n", guest_box.temp_user.username);
    printf(" Rank           : %s\n", guest_get_rank_title());
    printf(" Difficulty     : %s\n", guest_get_difficulty_label(guest_box.settings.difficulty));
    printf(" Rounds Played  : %d\n", guest_box.total_rounds);
    printf(" Won / Lost     : %d / %d\n", guest_box.rounds_won, guest_box.rounds_lost);
    printf(" Win Rate       : %.1f%%\n", guest_get_accuracy_pct());
    printf(" Total Score    : %d (Best: %d)\n", guest_box.total_score, guest_box.highest_round_score);
    printf(" Streak         : %d (Peak: %d)\n", guest_box.streak_now, guest_box.streak_peak);
    printf(" Avg Strikes    : %.2f\n", guest_get_average_strikes());
    if (guest_box.fastest_win_sec >= 0.0)
    {
        printf(" Fastest Win    : %.1f sec\n", guest_box.fastest_win_sec);
    }
    else
    {
        printf(" Fastest Win    : N/A\n");
    }
    printf(" Session Time   : %dm %ds\n", mins, secs);
    printf("+------------------------------------------+\n");
}

void guest_display_round_history(void)
{
    int limit = guest_box.total_rounds < MAX_GUEST_ROUNDS ? guest_box.total_rounds : MAX_GUEST_ROUNDS;
    if (limit <= 0)
    {
        printf("\n[i] Ekhono kono guest round khela hoyni.\n");
        return;
    }

    printf("\n----------------------------------------------------------------\n");
    printf(" Round | Word Len | Strikes | Result | Score | Time (s)\n");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < limit; i++)
    {
        GuestRoundEntry e = guest_box.history[i];
        printf("  %2d   |    %2d    |   %2d    |  %s  |  %4d |  %5.1f\n",
               e.round_no,
               e.word_len,
               e.strikes_taken,
               e.won ? "WIN " : "LOSS",
               e.points_earned,
               e.seconds_taken);
    }
    printf("----------------------------------------------------------------\n");
}

void guest_settings_prompt(void)
{
    printf("\n--- GUEST SETTINGS ---\n");
    printf("Difficulty: 1. Casual (8 strikes)  2. Standard (6 strikes)  3. Challenge (4 strikes)\n");
    printf("Select Difficulty (1-3): ");
    int d = read_int_choice(1, 3);
    if (d == -1)
    {
        d = (int)guest_box.settings.difficulty;
    }

    printf("Allow Hints? (1 = Yes, 0 = No): ");
    int h = read_int_choice(0, 1);
    if (h == -1)
    {
        h = guest_box.settings.allow_hints;
    }

    guest_configure_settings((GuestDifficulty)d, h);
    printf("\n[+] Settings updated: %s | Hints: %s\n",
           guest_get_difficulty_label(guest_box.settings.difficulty),
           guest_box.settings.allow_hints ? "ON" : "OFF");
}

int guest_after_round_prompt(User *target_user)
{
    while (1)
    {
        printf("\n--- GUEST OPTIONS ---\n");
        printf("1. Next Round\n");
        printf("2. View Dashboard\n");
        printf("3. View Round History\n");
        printf("4. Change Difficulty / Hint Settings\n");
        printf("5. Switch to Permanent Account (Login/Register)\n");
        printf("6. Quit Guest Session\n");
        printf("Choose (1-6): ");

        int c = read_int_choice(1, 6);
        if (c == -1)
        {
            printf("\n[!] 1 theke 6-er moddhe number dao.\n");
            continue;
        }

        if (c == 1)
        {
            return 1;
        }
        else if (c == 2)
        {
            guest_display_dashboard();
        }
        else if (c == 3)
        {
            guest_display_round_history();
        }
        else if (c == 4)
        {
            guest_settings_prompt();
        }
        else if (c == 5)
        {
            guest_display_dashboard();
            guest_clear_workspace();
            return handle_login_interface(target_user);
        }
        else if (c == 6)
        {
            guest_display_dashboard();
            guest_clear_workspace();
            return 0;
        }
    }
}

int guest_entry_hub(User *target_user)
{
    char alias[MAX_USERNAME];
    while (1)
    {
        printf("\n+======================================+\n");
        printf("|         HANGMAN GAME LAUNCHER        |\n");
        printf("+======================================+\n");
        printf("| 1. Login / Register Account          |\n");
        printf("| 2. Quick Play as Guest               |\n");
        printf("| 3. Play as Guest with Custom Alias   |\n");
        printf("| 4. Guest Difficulty & Hint Settings  |\n");
        printf("| 5. Exit Game                         |\n");
        printf("+======================================+\n");
        printf("Select (1-5): ");

        int pick = read_int_choice(1, 5);
        if (pick == -1)
        {
            printf("\n[!] Invalid choice! 1 theke 5 select koro.\n");
            continue;
        }

        if (pick == 1)
        {
            guest_clear_workspace();
            return handle_login_interface(target_user);
        }
        else if (pick == 2)
        {
            return guest_start_quick(target_user);
        }
        else if (pick == 3)
        {
            printf("Enter Alias: ");
            if (scanf("%35s", alias) != 1)
            {
                drain_line();
                continue;
            }
            drain_line();
            return guest_start_custom(target_user, alias);
        }
        else if (pick == 4)
        {
            guest_settings_prompt();
        }
        else if (pick == 5)
        {
            return 0;