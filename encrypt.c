#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "encrypt.h"
#include "utils.h"

int xor_file_operation(const char *input_path, const char *output_path, const char *key, const char *operation_name) {
    FILE *in_file = fopen(input_path, "rb");
    if (!in_file) {
        print_error("Could not open input file.");
        return 0;
    }

    FILE *out_file = fopen(output_path, "wb");
    if (!out_file) {
        print_error("Could not create output file.");
        fclose(in_file);
        return 0;
    }

    fseek(in_file, 0, SEEK_END);
    long file_size = ftell(in_file);
    fseek(in_file, 0, SEEK_SET);

    if (file_size == 0) {
        print_warning("Input file is empty.");
        fclose(in_file);
        fclose(out_file);
        return 1;
    }

    int key_len = strlen(key);
    if (key_len == 0) {
        print_error("Key cannot be empty.");
        fclose(in_file);
        fclose(out_file);
        return 0;
    }

    printf("%s file...\n", operation_name);

    long processed = 0;
    int last_percentage = -1;
    int ch;
    int key_index = 0;

    // Buffer to speed up large files could be used, but standard fgetc/fputc handles XOR byte-by-byte cleanly.
    // For performance, one could use fread/fwrite with a buffer. Let's stick to byte-by-byte for simplicity of XOR logic.
    while ((ch = fgetc(in_file)) != EOF) {
        int out_ch = ch ^ key[key_index];
        fputc(out_ch, out_file);

        key_index = (key_index + 1) % key_len;
        processed++;

        int percentage = (int)((processed * 100) / file_size);
        if (percentage != last_percentage) {
            show_progress(percentage);
            last_percentage = percentage;
        }
    }

    printf("\n");
    fclose(in_file);
    fclose(out_file);
    
    char success_msg[100];
    sprintf(success_msg, "File %s successfully!", operation_name);
    print_success(success_msg);
    
    return 1;
}

int encrypt_file(const char *input_path, const char *output_path, const char *key) {
    return xor_file_operation(input_path, output_path, key, "Encrypting");
}

int decrypt_file(const char *input_path, const char *output_path, const char *key) {
    return xor_file_operation(input_path, output_path, key, "Decrypting");
}
