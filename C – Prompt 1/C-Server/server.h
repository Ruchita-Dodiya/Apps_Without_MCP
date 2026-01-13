#ifndef SERVER_H
#define SERVER_H

#include "config.h"
#include <stdint.h>

#define BUFFER_SIZE 4096
#define MAX_REQUEST_SIZE 8192

typedef struct {
    int socket_fd;
    server_config_t config;
    int running;
} server_t;

/**
 * Initialize server with configuration
 * @param server Pointer to server structure
 * @param config Server configuration
 * @return 0 on success, -1 on error
 */
int server_init(server_t *server, const server_config_t *config);

/**
 * Start the server
 * @param server Pointer to server structure
 * @return 0 on success, -1 on error
 */
int server_start(server_t *server);

/**
 * Stop the server
 * @param server Pointer to server structure
 */
void server_stop(server_t *server);

/**
 * Cleanup server resources
 * @param server Pointer to server structure
 */
void server_cleanup(server_t *server);

/**
 * Handle incoming client connection
 * @param client_fd Client socket file descriptor
 */
void handle_client(int client_fd);

#endif /* SERVER_H */
