#include "utils.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void log_error(const char *format, ...) {
    va_list args;
    va_start(args, format);
    fprintf(stderr, "[ERROR] ");
    vfprintf(stderr, format, args);
    fprintf(stderr, "\n");
    va_end(args);
}

void log_info(const char *format, ...) {
    va_list args;
    va_start(args, format);
    printf("[INFO] ");
    vfprintf(stdout, format, args);
    printf("\n");
    va_end(args);
}

char *trim_whitespace(char *str) {
    if (str == NULL) {
        return NULL;
    }
    
    // Trim leading whitespace
    char *start = str;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }
    
    // Trim trailing whitespace
    char *end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
    
    // Move trimmed string to beginning
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
    
    return str;
}

bool is_empty_string(const char *str) {
    if (str == NULL) {
        return true;
    }
    
    while (*str) {
        if (!isspace((unsigned char)*str)) {
            return false;
        }
        str++;
    }
    return true;
}

void to_lowercase(char *str) {
    if (str == NULL) {
        return;
    }
    
    for (int i = 0; str[i]; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

bool is_whitespace(char c) {
    return isspace((unsigned char)c) != 0;
}

const char *skip_whitespace(const char *str) {
    if (str == NULL) {
        return NULL;
    }
    
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    return str;
}
