#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vault.h"
#include "utils.h"
#include "logs.h"
#include "integrity.h"

int add_to_vault(const char *username, const char *original_path, const char *encrypted_name, unsigned long checksum) {
    VaultFile vf;
    
    strncpy(vf.original_name, original_path, MAX_FILENAME_LEN - 1);
    vf.original_name[MAX_FILENAME_LEN - 1] = '\0';
    
    strncpy(vf.encrypted_name, encrypted_name, MAX_FILENAME_LEN - 1);
    vf.encrypted_name[MAX_FILENAME_LEN - 1] = '\0';
    
    strncpy(vf.owner, username, 49);
    vf.owner[49] = '\0';
    
    vf.checksum = checksum;

    time_t rawtime;
    struct tm *timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(vf.timestamp, sizeof(vf.timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);

    FILE *file = fopen(VAULT_META_FILE, "ab");
    if (!file) {
        print_error("Could not open vault metadata file.");
        return 0;
    }
    
    fwrite(&vf, sizeof(VaultFile), 1, file);
    fclose(file);
    return 1;
}

void list_vault_files(const char *username) {
    print_header("VAULT FILES");
    
    FILE *file = fopen(VAULT_META_FILE, "rb");
    if (!file) {
        print_warning("No files in vault.");
        pause_screen();
        return;
    }
    
    VaultFile vf;
    int count = 0;
    
    printf("%-5s | %-20s | %-30s | %-20s\n", "No.", "Encrypted Name", "Original File", "Added On");
    printf("------------------------------------------------------------------------------------\n");
    
    while (fread(&vf, sizeof(VaultFile), 1, file)) {
        if (strcmp(vf.owner, username) == 0) {
            count++;
            printf("%-5d | %-20s | %-30s | %-20s\n", count, vf.encrypted_name, vf.original_name, vf.timestamp);
        }
    }
    
    fclose(file);
    
    if (count == 0) {
        print_warning("You have no files in the vault.");
    }
    printf("------------------------------------------------------------------------------------\n");
    pause_screen();
}

int delete_from_vault(const char *username, const char *encrypted_name) {
    FILE *file = fopen(VAULT_META_FILE, "rb");
    if (!file) {
        print_error("Vault is empty.");
        pause_screen();
        return 0;
    }
    
    FILE *temp_file = fopen("temp_meta.dat", "wb");
    if (!temp_file) {
        print_error("Error creating temporary file.");
        fclose(file);
        return 0;
    }
    
    VaultFile vf;
    int found = 0;
    
    while (fread(&vf, sizeof(VaultFile), 1, file)) {
        if (strcmp(vf.owner, username) == 0 && strcmp(vf.encrypted_name, encrypted_name) == 0) {
            found = 1;
            char filepath[256];
            snprintf(filepath, sizeof(filepath), "%s%s", VAULT_DIR, encrypted_name);
            
            if (remove(filepath) == 0) {
                print_success("File securely deleted from vault.");
                log_activity(username, "deleted a file from vault.");
            } else {
                print_error("Could not delete physical file, but removing from metadata.");
            }
        } else {
            fwrite(&vf, sizeof(VaultFile), 1, temp_file);
        }
    }
    
    fclose(file);
    fclose(temp_file);
    
    remove(VAULT_META_FILE);
    rename("temp_meta.dat", VAULT_META_FILE);
    
    if (!found) {
        print_error("File not found in your vault.");
        pause_screen();
        return 0;
    }
    
    pause_screen();
    return 1;
}

int verify_vault_file(const char *username, const char *encrypted_name) {
    FILE *file = fopen(VAULT_META_FILE, "rb");
    if (!file) {
        print_error("Vault is empty.");
        pause_screen();
        return 0;
    }
    
    VaultFile vf;
    int found = 0;
    
    while (fread(&vf, sizeof(VaultFile), 1, file)) {
        if (strcmp(vf.owner, username) == 0 && strcmp(vf.encrypted_name, encrypted_name) == 0) {
            found = 1;
            char filepath[256];
            snprintf(filepath, sizeof(filepath), "%s%s", VAULT_DIR, encrypted_name);
            
            unsigned long current_checksum = generate_checksum(filepath);
            if (current_checksum == 0) {
                print_error("Could not read physical file for verification.");
            } else if (current_checksum == vf.checksum) {
                print_success("Integrity Check Passed: File has not been modified.");
                log_activity(username, "verified file integrity successfully.");
            } else {
                print_error("INTEGRITY CHECK FAILED: File has been tampered with or corrupted!");
                log_activity(username, "detected file tampering.");
            }
            break;
        }
    }
    
    fclose(file);
    
    if (!found) {
        print_error("File not found in your vault.");
    }
    
    pause_screen();
    return found;
}
