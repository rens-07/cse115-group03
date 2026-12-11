#ifndef AUTH_H
#define AUTH_H

#define MAX_USERNAME 50
#define MAX_PASSWORD 50

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    int wins;
    int losses;
} User;

void show_login_banner(void);
int handle_login_interface(User *logged_in_user);
void save_user_stats(const User *user);

#endif
