# C Server Application

A simple HTTP server application written in C that reads configuration from files and handles client connections with proper error handling and input validation.

## Features

- **Configuration Management**: Reads server configuration from a file
- **Input Validation**: Validates all configuration values and user inputs
- **Error Handling**: Comprehensive error handling throughout the application
- **Logging System**: Configurable logging with multiple levels (ERROR, INFO, DEBUG)
- **Modular Design**: Separated into multiple source and header files
- **Simple HTTP Server**: Handles HTTP requests and responds with a simple message

## Project Structure

```
C-Server/
├── main.c          # Main application entry point
├── config.h        # Configuration header
├── config.c        # Configuration loading and validation
├── server.h        # Server header
├── server.c        # Server implementation
├── utils.h         # Utility functions header
├── utils.c         # Utility functions (logging, validation)
├── server.conf     # Example configuration file
├── Makefile        # Build configuration
└── README.md       # This file
```

## Building

### Linux/macOS

```bash
make
```

### Windows

```bash
make
```

Or compile manually:
```bash
gcc -Wall -Wextra -std=c11 -pedantic -g main.c config.c server.c utils.c -o server.exe -lws2_32
```

## Configuration File

The server reads configuration from `server.conf` (or a file specified as a command-line argument). Example configuration:

```ini
# Server host (IP address)
host=127.0.0.1

# Server port (1-65535)
port=8080

# Maximum number of concurrent connections
max_connections=100

# Log file path
log_file=server.log

# Log level: 0=ERROR, 1=INFO, 2=DEBUG
log_level=1
```

### Configuration Options

- `host`: IP address to bind to (e.g., 127.0.0.1 or 0.0.0.0)
- `port`: Port number (1-65535)
- `max_connections`: Maximum number of pending connections in the queue
- `log_file`: Path to log file (leave empty for stdout)
- `log_level`: Logging verbosity (0=ERROR, 1=INFO, 2=DEBUG)

## Running

```bash
./server [config_file]
```

If no configuration file is specified, it defaults to `server.conf`.

Example:
```bash
./server server.conf
```

## Testing

Once the server is running, you can test it using:

```bash
curl http://127.0.0.1:8080
```

Or open a web browser and navigate to `http://127.0.0.1:8080`

## Error Handling

The application includes comprehensive error handling:

- **File I/O Errors**: Checks for file existence and read permissions
- **Configuration Validation**: Validates all configuration values
- **Network Errors**: Handles socket creation, binding, and connection errors
- **Input Validation**: Validates IP addresses and port numbers
- **Memory Safety**: Proper bounds checking for all string operations

## Logging

The logging system supports three levels:

- **ERROR (0)**: Only error messages
- **INFO (1)**: Error and informational messages (default)
- **DEBUG (2)**: All messages including debug information

Logs are written to the file specified in the configuration, or to stdout if no file is specified.

## Cleanup

To remove build artifacts:

```bash
make clean
```

## Requirements

- GCC compiler (or compatible C compiler)
- POSIX-compliant system (Linux, macOS) or Windows with Winsock2
- Make (optional, for using Makefile)

## Notes

- The server handles one connection at a time (sequential processing)
- Press Ctrl+C to gracefully shut down the server
- The server responds to all HTTP requests with "Hello, World!"
