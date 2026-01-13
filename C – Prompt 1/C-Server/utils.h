#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdint.h>

/**
 * Log an error message
 * @param format printf-style format string
 * @param ... Variable arguments
 */
void log_error(const char *format, ...);

/**
 * Log an info message
 * @param format printf-style format string
 * @param ... Variable arguments
 */
void log_info(const char *format, ...);

/**
 * Log a debug message
 * @param format printf-style format string
 * @param ... Variable arguments
 */
void log_debug(const char *format, ...);

/**
 * Initialize logging system
 * @param log_file Path to log file (NULL for stdout)
 * @param log_level Logging level (0=ERROR, 1=INFO, 2=DEBUG)
 * @return 0 on success, -1 on error
 */
int log_init(const char *log_file, int log_level);

/**
 * Cleanup logging system
 */
void log_cleanup(void);

/**
 * Validate IP address format
 * @param ip IP address string
 * @return 0 if valid, -1 if invalid
 */
int validate_ip(const char *ip);

/**
 * Validate port number
 * @param port Port number
 * @return 0 if valid, -1 if invalid
 */
int validate_port(uint16_t port);

#endif /* UTILS_H */
