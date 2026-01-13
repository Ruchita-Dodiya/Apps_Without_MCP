#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define MAX_CONFIG_KEY_LEN 128
#define MAX_CONFIG_VALUE_LEN 256
#define MAX_CONFIG_LINE_LEN 512

typedef struct {
    char host[256];
    uint16_t port;
    int max_connections;
    char log_file[256];
    int log_level;
} server_config_t;

/**
 * Load configuration from file
 * @param filename Path to configuration file
 * @param config Pointer to config structure to populate
 * @return 0 on success, -1 on error
 */
int config_load(const char *filename, server_config_t *config);

/**
 * Validate configuration values
 * @param config Pointer to config structure to validate
 * @return 0 on success, -1 on error
 */
int config_validate(const server_config_t *config);

/**
 * Print configuration to stdout
 * @param config Pointer to config structure to print
 */
void config_print(const server_config_t *config);

/**
 * Get default configuration
 * @param config Pointer to config structure to populate with defaults
 */
void config_set_defaults(server_config_t *config);

#endif /* CONFIG_H */
