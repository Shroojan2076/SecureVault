#ifndef UTILS_H
#define UTILS_H

void print_header(const char *title);
void print_success(const char *msg);
void print_error(const char *msg);
void print_warning(const char *msg);
void get_string_input(char *buffer, int max_length);
void get_password_input(char *password, int max_length);
void clear_screen();
void pause_screen();
void show_progress(int percentage);
void sleep_ms(int milliseconds);

#endif
