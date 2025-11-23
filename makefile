# Directories
SRC_DIR := src
LIB_DIR := lib
OBJ_DIR := obj
BIN_DIR := bin

# Target
TARGET := mem_test
BIN := $(BIN_DIR)/$(TARGET)

# Toolchain
CC := gcc
CFLAGS := -g -std=c11 -Wall -Wextra -Wno-deprecated-declarations -I$(LIB_DIR) -MMD -MP
LDFLAGS :=
LDLIBS :=

# Source and object lists
SRC := $(wildcard $(SRC_DIR)/*.c)
LIB_SRC := $(wildcard $(LIB_DIR)/*.c)

OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/src/%.o,$(SRC))
LIB_OBJS := $(patsubst $(LIB_DIR)/%.c,$(OBJ_DIR)/lib/%.o,$(LIB_SRC))

DEPS := $(OBJS:.o=.d) $(LIB_OBJS:.o=.d)

.PHONY: all build clean rebuild run

all: $(BIN)
build: all

# Link
$(BIN): $(OBJS) $(LIB_OBJS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Compile source files
$(OBJ_DIR)/src/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile library files
$(OBJ_DIR)/lib/%.o: $(LIB_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Ensure binary directory exists
$(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

rebuild: clean all

run: $(BIN)
	./$(BIN)

# Auto dependencies
-include $(DEPS)

