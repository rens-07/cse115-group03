#ifndef AUTH_H
#define AUTH_H

#include <stddef.h>

#define MAX_USERNAME 50
#define MAX_PASSWORD 50

#define MIN_USERNAME_LEN 3
#define MAX_USERNAME_LEN 20
#define MIN_PASSWORD_LEN 4

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
} User;

typedef enum {
    AUTH_OK = 0,
    AUTH_EMPTY_FIELDS,
    AUTH_BAD_USERNAME,
    AUTH_SHORT_PASSWORD,
    AUTH_PASSWORD_MISMATCH,
    AUTH_USER_EXISTS,
    AUTH_USER_NOT_FOUND,
    AUTH_WRONG_PASSWORD,
    AUTH_FILE_ERROR
} AuthResult;

/* GUI-friendly functions: no printf/scanf, they only return a result code. */
AuthResult auth_login(const char *username, const char *password, User *out_user);
AuthResult auth_register(const char *username, const char *password,
                         const char *confirm_password, User *out_user);
const char *auth_result_message(AuthResult result);

/* Terminal version (kept for the console game). */
void show_login_banner(void);
int handle_login_interface(User *logged_in_user);
void save_user_stats(const User *user);
void encrypt_password(char pass[]);
static int is_valid_username(const char* username);
static int user_exists(const char* username, User* found_user);

#endif
