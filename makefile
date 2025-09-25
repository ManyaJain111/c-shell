# ────────────────────────────────────────────
#    makefile for this project, please refer readme for usage 
#    handcrafted <3 by Manya Jain    
# ──────────────────────────────────────────── 

# ────────────────────────────────────────────
# Compiler and flags`
# ────────────────────────────────────────────
CC      := gcc
CFLAGS  := -Wall -Wextra -pedantic -std=c99 \
           -I. -Isrc

# ────────────────────────────────────────────
# Directory structure
# ────────────────────────────────────────────
SRC_DIR   := src
BUILD_DIR := build

# ────────────────────────────────────────────
# Source & object files
# ────────────────────────────────────────────
SRC_FILES := $(wildcard $(SRC_DIR)/*.c)
OBJ_FILES := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_FILES))

# ────────────────────────────────────────────
# Output binary
# ────────────────────────────────────────────
TARGET := msh

# ────────────────────────────────────────────
# Default rule
# ────────────────────────────────────────────
.PHONY: all
all: $(TARGET)

# ────────────────────────────────────────────
# Link object files
# ────────────────────────────────────────────
$(TARGET): $(OBJ_FILES)
	$(CC) $(CFLAGS) $(OBJ_FILES) -o $@

# ────────────────────────────────────────────
# Compile source files
# ────────────────────────────────────────────
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c shell.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# ────────────────────────────────────────────
# Cleanup
# ────────────────────────────────────────────
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
	-rm -f $(HOME)/.our_shell_history