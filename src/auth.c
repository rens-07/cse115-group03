#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "auth.h"

#define USER_DATA_FILE "users.txt"
#define USER_TEMP_FILE "users_temp.txt"

/* ------------------------------------------------------------------ */
/* Helpers                                                             */
/* ------------------------------------------------------------------ */

static int is_valid_username(const char *username)
{
    size_t len = strlen(username);
    if (len < MIN_USERNAME_LEN || len > MAX_USERNAME_LEN)
        return 0;

    for (size_t i = 0; i < len; i++)
    {
        unsigned char c = (unsigned char)username[i];
        if (!isalnum(c) && c != '_')
            return 0;
    }
    return 1;
}

static int user_exists(const char *username, User *found_user)
{
    FILE *fp = fopen(USER_DATA_FILE, "r");
    if (!fp)
        return 0;

    User temp;
    while (fscanf(fp, "%49s %49s %d %d",
                  temp.username, temp.password, &temp.wins, &temp.losses) == 4)
    {
        if (strcmp(temp.username, username) == 0)
        {
            if (found_user != NULL)
                *found_user = temp;
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* ------------------------------------------------------------------ */
/* GUI-friendly API                                                    */
/* ------------------------------------------------------------------ */

AuthResult auth_register(const char *username, const char *password,
                         const char *confirm_password, User *out_user)
{
    if (username[0] == '\0' || password[0] == '\0')
        return AUTH_EMPTY_FIELDS;
    if (!is_valid_username(username))
        return AUTH_BAD_USERNAME;
    if (strlen(password) < MIN_PASSWORD_LEN)
        return AUTH_SHORT_PASSWORD;
    if (confirm_password != NULL && strcmp(password, confirm_password) != 0)
        return AUTH_PASSWORD_MISMATCH;
    if (user_exists(username, NULL))
        return AUTH_USER_EXISTS;

    FILE *fp = fopen(USER_DATA_FILE, "a");
    if (!fp)
        return AUTH_FILE_ERROR;

    User new_user;
    memset(&new_user, 0, sizeof(User));
    strncpy(new_user.username, username, MAX_USERNAME - 1);
    strncpy(new_user.password, password, MAX_PASSWORD - 1);

    encrypt_password(new_user.password);

    fprintf(fp, "%s %s %d %d\n",
            new_user.username, new_user.password, new_user.wins, new_user.losses);
    fclose(fp);

    if (out_user != NULL)
        *out_user = new_user;
    return AUTH_OK;
}

void encrypt_password(char pass[])
{
    unsigned int i, ch;

    for (i = 0; pass[i] != '\0'; ++i)
    {
        if (!isalnum(pass[i]))      continue;

        if (isdigit(pass[i]))
        {
            pass[i] = '0' + ((unsigned int)pass[i] - '0' + 7) % 10;
            continue;
        }
        
        ch = tolower(pass[i]);

        ch = 'a' + (ch - 'a' + 7) % 26;

        if (islower(pass[i]))   
            pass[i] = (char)ch;
        else                    
            pass[i] = (char)(ch - 32);
    }

}

AuthResult auth_login(const char *username, const char *password, User *out_user)
{
    if (username[0] == '\0' || password[0] == '\0')
        return AUTH_EMPTY_FIELDS;

    User stored;
    if (!user_exists(username, &stored))
        return AUTH_USER_NOT_FOUND;    
    
    if (strcmp(stored.password, password) != 0)
        return AUTH_WRONG_PASSWORD;

    if (out_user != NULL)
        *out_user = stored;
    return AUTH_OK;
}

const char *auth_result_message(AuthResult result)
{
    switch (result)
    {
        case AUTH_OK:                return "Success!";
        case AUTH_EMPTY_FIELDS:      return "Username and password are required.";
        case AUTH_BAD_USERNAME:      return "Username: 3-20 letters, digits or _ only.";
        case AUTH_SHORT_PASSWORD:    return "Password must be at least 4 characters.";
        case AUTH_PASSWORD_MISMATCH: return "Passwords do not match!";
        case AUTH_USER_EXISTS:       return "That username is already taken.";
        case AUTH_USER_NOT_FOUND:    return "No account with that username.";
        case AUTH_WRONG_PASSWORD:    return "Wrong password!";
        case AUTH_FILE_ERROR:        return "Could not open the user file.";
    }
    return "Unknown error.";
}

/* ------------------------------------------------------------------ */
/* Terminal version                                                    */
/* ------------------------------------------------------------------ */

static void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        /* clear remaining characters */
    }
}

void show_login_banner(void)
{
    printf("\n========================================\n");
    printf("        HANGMAN PLAYER LOGIN UI         \n");
    printf("========================================\n");
    printf("1. Login\n");
    printf("2. Create New Account (Register)\n");
    printf("3. Exit\n");
    printf("----------------------------------------\n");
}

int handle_login_interface(User *logged_in_user)
{
    int choice;
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];

    while (1)
    {
        show_login_banner();
        printf("Select an option (1-3): ");

        if (scanf("%d", &choice) != 1)
        {
            clear_input_buffer();
            printf("\n[!] Invalid input! Enter 1, 2 or 3.\n");
            continue;
        }
        clear_input_buffer();

        if (choice == 3)
        {
            printf("\nExiting. Bye!\n");
            return 0;
        }
        if (choice != 1 && choice != 2)
        {
            printf("\n[!] Wrong option! Select 1, 2 or 3.\n");
            continue;
        }

        printf("Username: ");
        if (scanf("%49s", username) != 1)
        {
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        printf("Password: ");
        if (scanf("%49s", password) != 1)
        {
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        AuthResult result = (choice == 1)
            ? auth_login(username, password, logged_in_user)
            : auth_register(username, password, NULL, logged_in_user);

        if (result == AUTH_OK)
        {
            printf("\n[+] Welcome, %s (Wins: %d | Losses: %d)\n",
                   logged_in_user->username, logged_in_user->wins, logged_in_user->losses);
            return 1;
        }
        printf("\n[!] %s\n", auth_result_message(result));
    }
}

void save_user_stats(const User *updated_user)
{
    FILE *fp = fopen(USER_DATA_FILE, "r");
    FILE *temp_fp = fopen(USER_TEMP_FILE, "w");

    if (!fp || !temp_fp)
    {
        if (fp) fclose(fp);
        if (temp_fp) fclose(temp_fp);
        return;
    }

    User temp;
    while (fscanf(fp, "%49s %49s %d %d",
                  temp.username, temp.password, &temp.wins, &temp.losses) == 4)
    {
        const User *row = (strcmp(temp.username, updated_user->username) == 0) ? updated_user : &temp;
        fprintf(temp_fp, "%s %s %d %d\n", row->username, row->password, row->wins, row->losses);
    }

    fclose(fp);
    fclose(temp_fp);

    remove(USER_DATA_FILE);
    rename(USER_TEMP_FILE, USER_DATA_FILE);
}
