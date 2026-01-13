#include "server.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <io.h>
#define close closesocket
#define SHUT_RDWR SD_BOTH
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netdb.h>
#include <signal.h>
#endif

static server_t *g_server = NULL;

#ifndef _WIN32
static void signal_handler(int sig) {
    if (g_server != NULL) {
        log_info("Received signal %d, shutting down server...", sig);
        server_stop(g_server);
    }
}
#endif

int server_init(server_t *server, const server_config_t *config) {
    if (server == NULL || config == NULL) {
        log_error("server_init: NULL parameter");
        return -1;
    }
    
    memset(server, 0, sizeof(server_t));
    server->config = *config;
    server->socket_fd = -1;
    server->running = 0;
    
#ifdef _WIN32
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        log_error("server_init: WSAStartup failed");
        return -1;
    }
#else
    // Setup signal handlers
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
#endif
    g_server = server;
    
    return 0;
}

int server_start(server_t *server) {
    if (server == NULL) {
        log_error("server_start: NULL parameter");
        return -1;
    }
    
    struct sockaddr_in server_addr;
    int opt = 1;
    
    // Create socket
    server->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->socket_fd < 0) {
#ifdef _WIN32
        log_error("server_start: Failed to create socket: error %d", WSAGetLastError());
#else
        log_error("server_start: Failed to create socket: %s", strerror(errno));
#endif
        return -1;
    }
    
    // Set socket options
    if (setsockopt(server->socket_fd, SOL_SOCKET, SO_REUSEADDR, 
                   (char *)&opt, sizeof(opt)) < 0) {
#ifdef _WIN32
        log_error("server_start: Failed to set SO_REUSEADDR: error %d", WSAGetLastError());
#else
        log_error("server_start: Failed to set SO_REUSEADDR: %s", strerror(errno));
#endif
        close(server->socket_fd);
        return -1;
    }
    
    // Setup address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server->config.port);
    
    if (inet_pton(AF_INET, server->config.host, &server_addr.sin_addr) <= 0) {
        log_error("server_start: Invalid address: %s", server->config.host);
        close(server->socket_fd);
        return -1;
    }
    
    // Bind socket
    if (bind(server->socket_fd, (struct sockaddr *)&server_addr, 
             sizeof(server_addr)) < 0) {
#ifdef _WIN32
        log_error("server_start: Failed to bind to %s:%u: error %d", 
                  server->config.host, server->config.port, WSAGetLastError());
#else
        log_error("server_start: Failed to bind to %s:%u: %s", 
                  server->config.host, server->config.port, strerror(errno));
#endif
        close(server->socket_fd);
        return -1;
    }
    
    // Listen for connections
    if (listen(server->socket_fd, server->config.max_connections) < 0) {
#ifdef _WIN32
        log_error("server_start: Failed to listen: error %d", WSAGetLastError());
#else
        log_error("server_start: Failed to listen: %s", strerror(errno));
#endif
        close(server->socket_fd);
        return -1;
    }
    
    server->running = 1;
    log_info("Server started on %s:%u", server->config.host, server->config.port);
    
    // Main server loop
    while (server->running) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        log_debug("Waiting for connections...");
        int client_fd = accept(server->socket_fd, 
                               (struct sockaddr *)&client_addr, 
                               &client_len);
        
        if (client_fd < 0) {
            if (server->running) {
#ifdef _WIN32
                log_error("server_start: Failed to accept connection: error %d", 
                         WSAGetLastError());
#else
                log_error("server_start: Failed to accept connection: %s", 
                         strerror(errno));
#endif
            }
            continue;
        }
        
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        log_info("Accepted connection from %s:%d", 
                 client_ip, ntohs(client_addr.sin_port));
        
        handle_client(client_fd);
        close(client_fd);
    }
    
    return 0;
}

void server_stop(server_t *server) {
    if (server != NULL) {
        server->running = 0;
        log_info("Server stopping...");
    }
}

void server_cleanup(server_t *server) {
    if (server == NULL) {
        return;
    }
    
    if (server->socket_fd >= 0) {
        close(server->socket_fd);
        server->socket_fd = -1;
    }
    
    server->running = 0;
    log_info("Server cleaned up");
}

void handle_client(int client_fd) {
    if (client_fd < 0) {
        return;
    }
    
    char buffer[BUFFER_SIZE];
    int bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
    
    if (bytes_read < 0) {
#ifdef _WIN32
        log_error("handle_client: Failed to receive data: error %d", WSAGetLastError());
#else
        log_error("handle_client: Failed to receive data: %s", strerror(errno));
#endif
        return;
    }
    
    if (bytes_read == 0) {
        log_debug("handle_client: Client disconnected");
        return;
    }
    
    buffer[bytes_read] = '\0';
    log_debug("Received request:\n%s", buffer);
    
    // Simple HTTP response
    const char *response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 13\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Hello, World!";
    
    int bytes_sent = send(client_fd, response, (int)strlen(response), 0);
    if (bytes_sent < 0) {
#ifdef _WIN32
        log_error("handle_client: Failed to send response: error %d", WSAGetLastError());
#else
        log_error("handle_client: Failed to send response: %s", strerror(errno));
#endif
    } else {
        log_debug("Sent %d bytes to client", bytes_sent);
    }
}
