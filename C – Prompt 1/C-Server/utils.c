#include "utils.h"
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

static FILE *log_file = NULL;
static int current_log_level = 1;

int log_init(const char *log_file_path, int log_level) {
    if (log_level < 0 || log_level > 3) {
        return -1;
    }
    
    current_log_level = log_level;
    
    if (log_file_path != NULL && strlen(log_file_path) > 0) {
        log_file = fopen(log_file_path, "a");
        if (log_file == NULL) {
            return -1;
        }
    } else {
        log_file = stdout;
    }
    
    return 0;
}

void log_cleanup(void) {
    if (log_file != NULL && log_file != stdout) {
        fclose(log_file);
        log_file = NULL;
    }
}

static void log_message(const char *level, const char *format, va_list args) {
    if (log_file == NULL) {
        log_file = stdout;
    }
    
    time_t now;
    time(&now);
    struct tm *tm_info = localtime(&now);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
    
    fprintf(log_file, "[%s] [%s] ", timestamp, level);
    vfprintf(log_file, format, args);
    fprintf(log_file, "\n");
    fflush(log_file);
}

void log_error(const char *format, ...) {
    va_list args;
    va_start(args, format);
    log_message("ERROR", format, args);
    va_end(args);
}

void log_info(const char *format, ...) {
    if (current_log_level >= 1) {
        va_list args;
        va_start(args, format);
        log_message("INFO", format, args);
        va_end(args);
    }
}

void log_debug(const char *format, ...) {
    if (current_log_level >= 2) {
        va_list args;
        va_start(args, format);
        log_message("DEBUG", format, args);
        va_end(args);
    }
}

int validate_ip(const char *ip) {
    if (ip == NULL) {
        return -1;
    }
    
    // Simple IPv4 validation
    int parts[4];
    int count = sscanf(ip, "%d.%d.%d.%d", &parts[0], &parts[1], &parts[2], &parts[3]);
    
    if (count != 4) {
        return -1;
    }
    
    for (int i = 0; i < 4; i++) {
        if (parts[i] < 0 || parts[i] > 255) {
            return -1;
        }
    }
    
    return 0;
}

int validate_port(uint16_t port) {
    if (port == 0 || port > 65535) {
        return -1;
    }
    return 0;
}
