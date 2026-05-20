#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "auth.h"
#include "encrypt.h"
#include "vault.h"
#include "logs.h"
#include "integrity.h"
#include "utils.h"

void generate_random_filename(char *buffer, const char *ext) {
    srand(time(NULL));
    int r = rand() % 10000;
    sprintf(buffer, "secure_%d.%s", r, ext);
}

void print_main_menu() {
    print_header("MAIN MENU");
    printf("1. Register\n");
    printf("2. Login\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
}

void print_user_menu(const char *username) {
    char title[100];
    sprintf(title, "DASHBOARD - Welcome %s", username);
    print_header(title);
    printf("1. Encrypt & Store File\n");
    printf("2. Decrypt File\n");
    printf("3. View Vault Files\n");
    printf("4. Verify File Integrity\n");
    printf("5. Delete Encrypted File\n");
    printf("6. Change Password\n");
    printf("7. View Activity Logs\n");
    printf("8. Logout\n");
    printf("Enter your choice: ");
}

int main() {
    int choice;
    char logged_in_user[MAX_USERNAME_LEN] = "";
    char input_buffer[10];
    
    while (1) {
        if (strlen(logged_in_user) == 0) {
            print_main_menu();
            get_string_input(input_buffer, sizeof(input_buffer));
            choice = atoi(input_buffer);
            
            switch (choice) {
                case 1:
                    register_user();
                    break;
                case 2:
                    login_user(logged_in_user);
                    break;
                case 3:
                    print_success("Exiting SecureVault. Goodbye!");
                    return 0;
                default:
                    print_error("Invalid choice. Please try again.");
                    pause_screen();
            }
        } else {
            print_user_menu(logged_in_user);
            get_string_input(input_buffer, sizeof(input_buffer));
            choice = atoi(input_buffer);
            
            switch (choice) {
                case 1: {
                    char filepath[256];
                    char key[50];
                    char enc_filename[MAX_FILENAME_LEN];
                    char enc_filepath[256];
                    
                    print_header("ENCRYPT FILE");
                    printf("Enter path of the file to encrypt: ");
                    get_string_input(filepath, sizeof(filepath));
                    
                    printf("Enter encryption key: ");
                    get_password_input(key, sizeof(key));
                    
                    generate_random_filename(enc_filename, "enc");
                    snprintf(enc_filepath, sizeof(enc_filepath), "%s%s", VAULT_DIR, enc_filename);
                    
                    if (encrypt_file(filepath, enc_filepath, key)) {
                        unsigned long checksum = generate_checksum(enc_filepath);
                        if (add_to_vault(logged_in_user, filepath, enc_filename, checksum)) {
                            print_success("File secured in vault!");
                            printf("Encrypted filename: %s\n", enc_filename);
                            log_activity(logged_in_user, "encrypted and vaulted a file.");
                        } else {
                            remove(enc_filepath);
                        }
                    }
                    pause_screen();
                    break;
                }
                case 2: {
                    char enc_filename[MAX_FILENAME_LEN];
                    char enc_filepath[256];
                    char out_filepath[256];
                    char key[50];
                    
                    print_header("DECRYPT FILE");
                    printf("Enter encrypted filename (e.g., secure_1234.enc): ");
                    get_string_input(enc_filename, sizeof(enc_filename));
                    
                    snprintf(enc_filepath, sizeof(enc_filepath), "%s%s", VAULT_DIR, enc_filename);
                    
                    printf("Enter output decrypted file path: ");
                    get_string_input(out_filepath, sizeof(out_filepath));
                    
                    printf("Enter encryption key: ");
                    get_password_input(key, sizeof(key));
                    
                    if (decrypt_file(enc_filepath, out_filepath, key)) {
                        log_activity(logged_in_user, "decrypted a file.");
                    }
                    pause_screen();
                    break;
                }
                case 3:
                    list_vault_files(logged_in_user);
                    break;
                case 4: {
                    char enc_filename[MAX_FILENAME_LEN];
                    print_header("VERIFY FILE INTEGRITY");
                    printf("Enter encrypted filename to verify: ");
                    get_string_input(enc_filename, sizeof(enc_filename));
                    verify_vault_file(logged_in_user, enc_filename);
                    break;
                }
                case 5: {
                    char enc_filename[MAX_FILENAME_LEN];
                    print_header("DELETE VAULT FILE");
                    printf("Enter encrypted filename to delete: ");
                    get_string_input(enc_filename, sizeof(enc_filename));
                    delete_from_vault(logged_in_user, enc_filename);
                    break;
                }
                case 6:
                    change_password(logged_in_user);
                    break;
                case 7: {
                    print_header("ACTIVITY LOGS");
                    FILE *log_file = fopen("logs.txt", "r");
                    if (log_file) {
                        char line[256];
                        while (fgets(line, sizeof(line), log_file)) {
                            if (strstr(line, logged_in_user) != NULL) {
                                printf("%s", line);
                            }
                        }
                        fclose(log_file);
                    } else {
                        print_warning("No logs found.");
                    }
                    pause_screen();
                    break;
                }
                case 8:
                    log_activity(logged_in_user, "logged out.");
                    strcpy(logged_in_user, "");
                    print_success("Logged out successfully.");
                    pause_screen();
                    break;
                default:
                    print_error("Invalid choice. Please try again.");
                    pause_screen();
            }
        }
    }
    
    return 0;
}
