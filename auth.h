#ifndef AUTH_H
#define AUTH_H

#define MAX_USERNAME_LEN 50
#define MAX_PASSWORD_LEN 50

typedef struct {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
} User;

int is_strong_password(const char *password);
int username_exists(const char *username);
int register_user();
int login_user(char *logged_in_user);
int change_password(const char *username);

#endif
