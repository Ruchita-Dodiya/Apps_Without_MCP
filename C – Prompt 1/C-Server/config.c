#include "config.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int parse_line(const char *line, char *key, char *value) {
    char *equals_pos = strchr(line, '=');
    if (equals_pos == NULL) {
        return -1;
    }
    
    size_t key_len = equals_pos - line;
    if (key_len >= MAX_CONFIG_KEY_LEN) {
        return -1;
    }
    
    strncpy(key, line, key_len);
    key[key_len] = '\0';
    
    // Trim whitespace from key
    while (key_len > 0 && isspace(key[key_len - 1])) {
        key[--key_len] = '\0';
    }
    size_t key_start = 0;
    while (key_start < key_len && isspace(key[key_start])) {
        key_start++;
    }
    if (key_start > 0) {
        memmove(key, key + key_start, key_len - key_start + 1);
    }
    
    // Get value (after =)
    const char *value_start = equals_pos + 1;
    while (*value_start && isspace(*value_start)) {
        value_start++;
    }
    
    size_t value_len = strlen(value_start);
    while (value_len > 0 && isspace(value_start[value_len - 1])) {
        value_len--;
    }
    
    if (value_len >= MAX_CONFIG_VALUE_LEN) {
        return -1;
    }
    
    strncpy(value, value_start, value_len);
    value[value_len] = '\0';
    
    return 0;
}

int config_load(const char *filename, server_config_t *config) {
    if (filename == NULL || config == NULL) {
        log_error("config_load: NULL parameter");
        return -1;
    }
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        log_error("config_load: Failed to open file: %s", filename);
        return -1;
    }
    
    // Initialize with defaults
    config_set_defaults(config);
    
    char line[MAX_CONFIG_LINE_LEN];
    int line_num = 0;
    
    while (fgets(line, sizeof(line), file) != NULL) {
        line_num++;
        
        // Remove newline
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        
        // Skip empty lines and comments
        if (line[0] == '\0' || line[0] == '#' || line[0] == ';') {
            continue;
        }
        
        // Trim leading whitespace
        char *trimmed = line;
        while (*trimmed && isspace(*trimmed)) {
            trimmed++;
        }
        if (*trimmed == '\0') {
            continue;
        }
        
        char key[MAX_CONFIG_KEY_LEN];
        char value[MAX_CONFIG_VALUE_LEN];
        
        if (parse_line(trimmed, key, value) != 0) {
            log_error("config_load: Invalid line %d: %s", line_num, line);
            fclose(file);
            return -1;
        }
        
        // Parse configuration values
        if (strcmp(key, "host") == 0) {
            if (strlen(value) >= sizeof(config->host)) {
                log_error("config_load: Host value too long");
                fclose(file);
                return -1;
            }
            strncpy(config->host, value, sizeof(config->host) - 1);
            config->host[sizeof(config->host) - 1] = '\0';
        } else if (strcmp(key, "port") == 0) {
            int port = atoi(value);
            if (port <= 0 || port > 65535) {
                log_error("config_load: Invalid port: %s", value);
                fclose(file);
                return -1;
            }
            config->port = (uint16_t)port;
        } else if (strcmp(key, "max_connections") == 0) {
            int max_conn = atoi(value);
            if (max_conn <= 0 || max_conn > 10000) {
                log_error("config_load: Invalid max_connections: %s", value);
                fclose(file);
                return -1;
            }
            config->max_connections = max_conn;
        } else if (strcmp(key, "log_file") == 0) {
            if (strlen(value) >= sizeof(config->log_file)) {
                log_error("config_load: Log file path too long");
                fclose(file);
                return -1;
            }
            strncpy(config->log_file, value, sizeof(config->log_file) - 1);
            config->log_file[sizeof(config->log_file) - 1] = '\0';
        } else if (strcmp(key, "log_level") == 0) {
            int level = atoi(value);
            if (level < 0 || level > 3) {
                log_error("config_load: Invalid log_level (0-3): %s", value);
                fclose(file);
                return -1;
            }
            config->log_level = level;
        } else {
            log_error("config_load: Unknown key: %s", key);
            fclose(file);
            return -1;
        }
    }
    
    fclose(file);
    return 0;
}

int config_validate(const server_config_t *config) {
    if (config == NULL) {
        log_error("config_validate: NULL parameter");
        return -1;
    }
    
    if (strlen(config->host) == 0) {
        log_error("config_validate: Host is empty");
        return -1;
    }
    
    if (config->port == 0 || config->port > 65535) {
        log_error("config_validate: Invalid port: %u", config->port);
        return -1;
    }
    
    if (config->max_connections <= 0 || config->max_connections > 10000) {
        log_error("config_validate: Invalid max_connections: %d", config->max_connections);
        return -1;
    }
    
    if (config->log_level < 0 || config->log_level > 3) {
        log_error("config_validate: Invalid log_level: %d", config->log_level);
        return -1;
    }
    
    return 0;
}

void config_print(const server_config_t *config) {
    if (config == NULL) {
        printf("Config: NULL\n");
        return;
    }
    
    printf("Server Configuration:\n");
    printf("  Host: %s\n", config->host);
    printf("  Port: %u\n", config->port);
    printf("  Max Connections: %d\n", config->max_connections);
    printf("  Log File: %s\n", config->log_file);
    printf("  Log Level: %d\n", config->log_level);
}

void config_set_defaults(server_config_t *config) {
    if (config == NULL) {
        return;
    }
    
    strncpy(config->host, "127.0.0.1", sizeof(config->host) - 1);
    config->host[sizeof(config->host) - 1] = '\0';
    config->port = 8080;
    config->max_connections = 100;
    strncpy(config->log_file, "server.log", sizeof(config->log_file) - 1);
    config->log_file[sizeof(config->log_file) - 1] = '\0';
    config->log_level = 1;
}
