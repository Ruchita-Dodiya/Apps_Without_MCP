#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdbool.h>

/**
 * Log an error message
 */
void log_error(const char *format, ...);

/**
 * Log an info message
 */
void log_info(const char *format, ...);

/**
 * Trim whitespace from string (modifies in place)
 */
char *trim_whitespace(char *str);

/**
 * Check if string is empty or whitespace only
 */
bool is_empty_string(const char *str);

/**
 * Convert string to lowercase (modifies in place)
 */
void to_lowercase(char *str);

/**
 * Check if character is whitespace
 */
bool is_whitespace(char c);

/**
 * Skip whitespace in string, return pointer to first non-whitespace
 */
const char *skip_whitespace(const char *str);

#endif /* UTILS_H */
