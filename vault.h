#ifndef VAULT_H
#define VAULT_H

#define MAX_FILENAME_LEN 100
#define VAULT_DIR "vault/"
#define VAULT_META_FILE "vault_meta.dat"

typedef struct {
    char original_name[MAX_FILENAME_LEN];
    char encrypted_name[MAX_FILENAME_LEN];
    char owner[50];
    unsigned long checksum;
    char timestamp[50];
} VaultFile;

int add_to_vault(const char *username, const char *original_path, const char *encrypted_name, unsigned long checksum);
void list_vault_files(const char *username);
int delete_from_vault(const char *username, const char *encrypted_name);
int verify_vault_file(const char *username, const char *encrypted_name);

#endif
