#include <stdio.h>
#include "integrity.h"

unsigned long generate_checksum(const char *filepath) {
    FILE *file = fopen(filepath, "rb");
    if (!file) return 0;

    unsigned long checksum = 0;
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        checksum = (checksum + ch) % 0xFFFFFFFF;
        checksum ^= ch; // Simple combination of Add and XOR
    }

    fclose(file);
    return checksum;
}
