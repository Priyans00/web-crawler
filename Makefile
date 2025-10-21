# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g -I./include
LDFLAGS = 

# Use pkg-config to get library flags
CURL_CFLAGS = $(shell pkg-config --cflags libcurl)
CURL_LIBS = $(shell pkg-config --libs libcurl)
XML2_CFLAGS = $(shell pkg-config --cflags libxml-2.0)
XML2_LIBS = $(shell pkg-config --libs libxml-2.0)

# Combine flags
ALL_CFLAGS = $(CFLAGS) $(CURL_CFLAGS) $(XML2_CFLAGS)
ALL_LIBS = $(CURL_LIBS) $(XML2_LIBS)

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
DATA_DIR = data

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/fetch.c \
          $(SRC_DIR)/parse.c \
          $(SRC_DIR)/frontier.c \
          $(SRC_DIR)/visited.c \
          $(SRC_DIR)/storage.c \
          $(SRC_DIR)/linkgraph.c \
          $(SRC_DIR)/utils.c \
          $(SRC_DIR)/report.c

# Object files (in build directory)
OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/fetch.o \
          $(BUILD_DIR)/parse.o \
          $(BUILD_DIR)/frontier.o \
          $(BUILD_DIR)/visited.o \
          $(BUILD_DIR)/storage.o \
          $(BUILD_DIR)/linkgraph.o \
          $(BUILD_DIR)/utils.o \
          $(BUILD_DIR)/report.o

# Target executable
TARGET = crawler

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(DATA_DIR)/pages
	@mkdir -p $(DATA_DIR)/links

# Link object files to create executable
$(TARGET): $(OBJECTS)
	@echo "Linking $@..."
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS) $(ALL_LIBS)
	@echo "Build complete: $(TARGET)"

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(ALL_CFLAGS) -c $< -o $@

# Dependencies (headers)
$(BUILD_DIR)/main.o: $(INCLUDE_DIR)/crawler.h $(INCLUDE_DIR)/fetch.h $(INCLUDE_DIR)/parse.h \
                     $(INCLUDE_DIR)/frontier.h $(INCLUDE_DIR)/visited.h $(INCLUDE_DIR)/storage.h \
                     $(INCLUDE_DIR)/linkgraph.h $(INCLUDE_DIR)/utils.h $(INCLUDE_DIR)/report.h

$(BUILD_DIR)/fetch.o: $(INCLUDE_DIR)/fetch.h

$(BUILD_DIR)/parse.o: $(INCLUDE_DIR)/parse.h $(INCLUDE_DIR)/utils.h

$(BUILD_DIR)/frontier.o: $(INCLUDE_DIR)/frontier.h $(INCLUDE_DIR)/crawler.h $(INCLUDE_DIR)/utils.h

$(BUILD_DIR)/visited.o: $(INCLUDE_DIR)/visited.h $(INCLUDE_DIR)/utils.h

$(BUILD_DIR)/storage.o: $(INCLUDE_DIR)/storage.h $(INCLUDE_DIR)/utils.h

$(BUILD_DIR)/linkgraph.o: $(INCLUDE_DIR)/linkgraph.h $(INCLUDE_DIR)/crawler.h $(INCLUDE_DIR)/utils.h

$(BUILD_DIR)/utils.o: $(INCLUDE_DIR)/utils.h

$(BUILD_DIR)/report.o: $(INCLUDE_DIR)/report.h $(INCLUDE_DIR)/utils.h

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)
	@echo "Clean complete"

# Clean everything including data
cleanall: clean
	@echo "Cleaning data..."
	rm -rf $(DATA_DIR)/pages/*
	rm -rf $(DATA_DIR)/links/*
	@echo "Clean all complete"

# Run the crawler with default URL
run: $(TARGET)
	./$(TARGET)

# Run the crawler with custom URL
# Usage: make run-url URL=http://example.com
run-url: $(TARGET)
	./$(TARGET) $(URL)

# Check if dependencies are installed
check-deps:
	@echo "Checking dependencies..."
	@pkg-config --exists libcurl && echo "✓ libcurl found" || echo "✗ libcurl not found"
	@pkg-config --exists libxml-2.0 && echo "✓ libxml2 found" || echo "✗ libxml2 not found"

# Display help
help:
	@echo "Web Crawler Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all        - Build the crawler (default)"
	@echo "  clean      - Remove build artifacts"
	@echo "  cleanall   - Remove build artifacts and data"
	@echo "  run        - Build and run with default URL"
	@echo "  run-url    - Build and run with custom URL (use URL=...)"
	@echo "  check-deps - Check if required dependencies are installed"
	@echo "  help       - Display this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make                              # Build the crawler"
	@echo "  make run                          # Run with default URL"
	@echo "  make run-url URL=http://example.com  # Run with custom URL"
	@echo "  make clean                        # Clean build files"

.PHONY: all clean cleanall run run-url check-deps help directories
