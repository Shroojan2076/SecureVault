#include <stdio.h>
#include <time.h>
#include <string.h>
#include "logs.h"

void log_activity(const char *username, const char *action) {
    FILE *log_file = fopen("logs.txt", "a");
    if (log_file == NULL) {
        return; // Silent fail if we can't write to log
    }

    time_t rawtime;
    struct tm *timeinfo;
    char time_buffer[80];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    // Format: [MM-DD-YYYY hh:mm:ss AM/PM]
    strftime(time_buffer, sizeof(time_buffer), "[%m-%d-%Y %I:%M:%S %p]", timeinfo);

    fprintf(log_file, "%s User '%s' %s\n", time_buffer, username, action);
    fclose(log_file);
}
