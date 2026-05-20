#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "auth.h"
#include "utils.h"
#include "logs.h"

#define USERS_FILE "users.dat"

int is_strong_password(const char *password) {
    int length = strlen(password);
    if (length < 8) return 0;

    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else has_special = 1;
    }

    return has_upper && has_lower && has_digit && has_special;
}

int username_exists(const char *username) {
    FILE *file = fopen(USERS_FILE, "rb");
    if (!file) return 0;

    User temp;
    while (fread(&temp, sizeof(User), 1, file)) {
        if (strcmp(temp.username, username) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

int register_user() {
    print_header("USER REGISTRATION");

    User new_user;
    printf("Enter a new username: ");
    get_string_input(new_user.username, MAX_USERNAME_LEN);

    if (strlen(new_user.username) < 3) {
        print_error("Username must be at least 3 characters.");
        pause_screen();
        return 0;
    }

    if (username_exists(new_user.username)) {
        print_error("Username already exists.");
        pause_screen();
        return 0;
    }

    char confirm_password[MAX_PASSWORD_LEN];
    printf("Enter a strong password: ");
    get_password_input(new_user.password, MAX_PASSWORD_LEN);

    if (!is_strong_password(new_user.password)) {
        print_error("Password is not strong enough!");
        printf("Must be at least 8 chars, with uppercase, lowercase, digit, and special char.\n");
        pause_screen();
        return 0;
    }

    printf("Confirm password: ");
    get_password_input(confirm_password, MAX_PASSWORD_LEN);

    if (strcmp(new_user.password, confirm_password) != 0) {
        print_error("Passwords do not match.");
        pause_screen();
        return 0;
    }

    FILE *file = fopen(USERS_FILE, "ab");
    if (!file) {
        print_error("Could not save user data.");
        pause_screen();
        return 0;
    }

    fwrite(&new_user, sizeof(User), 1, file);
    fclose(file);

    print_success("Registration successful!");
    log_activity(new_user.username, "registered successfully.");
    pause_screen();
    return 1;
}

int login_user(char *logged_in_user) {
    int attempts = 0;
    const int max_attempts = 3;
    User current_user;

    while (attempts < max_attempts) {
        print_header("USER LOGIN");
        printf("Username: ");
        get_string_input(current_user.username, MAX_USERNAME_LEN);

        printf("Password: ");
        get_password_input(current_user.password, MAX_PASSWORD_LEN);

        FILE *file = fopen(USERS_FILE, "rb");
        if (file) {
            User temp;
            int found = 0;
            while (fread(&temp, sizeof(User), 1, file)) {
                if (strcmp(temp.username, current_user.username) == 0 &&
                    strcmp(temp.password, current_user.password) == 0) {
                    found = 1;
                    break;
                }
            }
            fclose(file);

            if (found) {
                print_success("Login successful!");
                log_activity(current_user.username, "logged in.");
                strcpy(logged_in_user, current_user.username);
                pause_screen();
                return 1;
            }
        }

        attempts++;
        print_error("Invalid username or password.");
        log_activity(current_user.username, "failed login attempt.");
        printf("Attempts remaining: %d\n", max_attempts - attempts);
        pause_screen();
    }

    print_error("Maximum login attempts reached. Locking temporarily.");
    sleep_ms(3000); // 3-second lockout
    return 0;
}

int change_password(const char *username) {
    print_header("CHANGE PASSWORD");

    char old_password[MAX_PASSWORD_LEN];
    printf("Enter current password: ");
    get_password_input(old_password, MAX_PASSWORD_LEN);

    FILE *file = fopen(USERS_FILE, "r+b");
    if (!file) {
        print_error("User database not found.");
        pause_screen();
        return 0;
    }

    User temp;
    long pos;
    int found = 0;

    while (fread(&temp, sizeof(User), 1, file)) {
        if (strcmp(temp.username, username) == 0 && strcmp(temp.password, old_password) == 0) {
            found = 1;
            pos = ftell(file) - sizeof(User);
            break;
        }
    }

    if (!found) {
        print_error("Incorrect current password.");
        fclose(file);
        pause_screen();
        return 0;
    }

    char new_password[MAX_PASSWORD_LEN];
    char confirm_password[MAX_PASSWORD_LEN];

    printf("Enter new strong password: ");
    get_password_input(new_password, MAX_PASSWORD_LEN);

    if (!is_strong_password(new_password)) {
        print_error("Password is not strong enough!");
        fclose(file);
        pause_screen();
        return 0;
    }

    printf("Confirm new password: ");
    get_password_input(confirm_password, MAX_PASSWORD_LEN);

    if (strcmp(new_password, confirm_password) != 0) {
        print_error("Passwords do not match.");
        fclose(file);
        pause_screen();
        return 0;
    }

    strcpy(temp.password, new_password);
    fseek(file, pos, SEEK_SET);
    fwrite(&temp, sizeof(User), 1, file);
    fclose(file);

    print_success("Password changed successfully!");
    log_activity(username, "changed password.");
    pause_screen();
    return 1;
}
