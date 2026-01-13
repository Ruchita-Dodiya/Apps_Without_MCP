#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "server.h"
#include "utils.h"

int main(int argc, char *argv[]) {
    const char *config_file = "server.conf";
    
    // Parse command line arguments
    if (argc > 1) {
        config_file = argv[1];
    }
    
    // Initialize logging (will be reconfigured after loading config)
    if (log_init(NULL, 1) != 0) {
        fprintf(stderr, "Failed to initialize logging\n");
        return 1;
    }
    
    log_info("Starting server...");
    log_info("Loading configuration from: %s", config_file);
    
    // Load configuration
    server_config_t config;
    if (config_load(config_file, &config) != 0) {
        log_error("Failed to load configuration from %s", config_file);
        log_cleanup();
        return 1;
    }
    
    // Validate configuration
    if (config_validate(&config) != 0) {
        log_error("Configuration validation failed");
        log_cleanup();
        return 1;
    }
    
    // Reinitialize logging with config values
    log_cleanup();
    if (log_init(config.log_file, config.log_level) != 0) {
        fprintf(stderr, "Failed to initialize logging with config\n");
        return 1;
    }
    
    // Print configuration
    config_print(&config);
    
    // Validate IP and port
    if (validate_ip(config.host) != 0) {
        log_error("Invalid IP address: %s", config.host);
        log_cleanup();
        return 1;
    }
    
    if (validate_port(config.port) != 0) {
        log_error("Invalid port: %u", config.port);
        log_cleanup();
        return 1;
    }
    
    // Initialize and start server
    server_t server;
    if (server_init(&server, &config) != 0) {
        log_error("Failed to initialize server");
        log_cleanup();
        return 1;
    }
    
    if (server_start(&server) != 0) {
        log_error("Server failed to start");
        server_cleanup(&server);
        log_cleanup();
        return 1;
    }
    
    // Cleanup
    server_cleanup(&server);
    log_cleanup();
    
    log_info("Server stopped");
    return 0;
}
