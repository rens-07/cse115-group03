#ifndef WORD_H
#define WORD_H




#define WORD_LEN 64

typedef struct {
    char word[WORD_LEN];
    char hint[WORD_LEN];
} WORDS;

typedef enum {
    DIFF_EASY,      /* up to 5 letters */
    DIFF_MEDIUM,    /* 6-7 letters     */
    DIFF_HARD       /* 8+ letters      */
} DIFFICULTY;

extern WORDS selected_entry;

void word_selector(void);
void word_selector_by_difficulty(DIFFICULTY level);
const char *difficulty_name(DIFFICULTY level);
static int letter_count(const char*);
static int matches_difficulty(const char*, DIFFICULTY);

#endif