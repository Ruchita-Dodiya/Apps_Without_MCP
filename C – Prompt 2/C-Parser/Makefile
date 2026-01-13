CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic -g
LDFLAGS = 
TARGET = parser
SOURCES = main.c parser.c validator.c data.c utils.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = parser.h validator.h data.h utils.h

# Windows-specific settings
ifeq ($(OS),Windows_NT)
    TARGET = parser.exe
endif

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) parser.exe *.log

run: $(TARGET)
	./$(TARGET) example.csv -h

test: $(TARGET)
	./$(TARGET) example.csv -h -v
	./$(TARGET) example.json -f json -v

# Debug build
debug: CFLAGS += -DDEBUG -g3
debug: $(TARGET)

# Release build
release: CFLAGS += -O2 -DNDEBUG
release: $(TARGET)
