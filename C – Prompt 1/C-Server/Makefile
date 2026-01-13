CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic -g
LDFLAGS = 
TARGET = server
SOURCES = main.c config.c server.c utils.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = config.h server.h utils.h

# Windows-specific settings
ifeq ($(OS),Windows_NT)
    LDFLAGS += -lws2_32
    TARGET = server.exe
endif

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) server.exe *.log

run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CFLAGS += -DDEBUG -g3
debug: $(TARGET)

# Release build
release: CFLAGS += -O2 -DNDEBUG
release: $(TARGET)
