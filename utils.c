#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include "utils.h"

void clear_screen() {
    system("cls");
}

void pause_screen() {
    printf("\nPress any key to continue...");
    _getch();
}

void print_header(const char *title) {
    clear_screen();
    printf("\n====================================================\n");
    printf("                  SECURE VAULT                      \n");
    printf("====================================================\n");
    printf("  %s\n", title);
    printf("====================================================\n\n");
}

void print_success(const char *msg) {
    printf("\033[1;32m[+] SUCCESS: %s\033[0m\n", msg);
}

void print_error(const char *msg) {
    printf("\033[1;31m[-] ERROR: %s\033[0m\n", msg);
}

void print_warning(const char *msg) {
    printf("\033[1;33m[!] WARNING: %s\033[0m\n", msg);
}

void get_string_input(char *buffer, int max_length) {
    if (fgets(buffer, max_length, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
    }
}

void get_password_input(char *password, int max_length) {
    int i = 0;
    int ch;
    while (1) {
        ch = _getch();
        if (ch == 13) { // Enter key
            password[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8) { // Backspace
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < max_length - 1 && ch >= 32 && ch <= 126) {
            password[i++] = (char)ch;
            printf("*");
        }
    }
}

void show_progress(int percentage) {
    printf("\r[");
    int pos = percentage / 10;
    for (int i = 0; i < 10; ++i) {
        if (i < pos) printf("#");
        else printf(" ");
    }
    printf("] %d%%", percentage);
    fflush(stdout);
}

void sleep_ms(int milliseconds) {
    Sleep(milliseconds);
}
