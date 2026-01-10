# Makefile
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -D_GNU_SOURCE -I./src -I./src/libs
LDFLAGS = -lm

# Directories
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
TEST_DIR = tests
LIBS_DIR = src/libs

# Files
SRCS = $(wildcard $(SRC_DIR)/*.c)
# Exclude unity.c from the main CLIMP executable source list
APP_SRCS = $(filter-out $(SRC_DIR)/libs/unity.c, $(SRCS))
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(APP_SRCS))
DEPS = $(OBJS:.o=.d)

TARGET = $(BIN_DIR)/climp

# --- TARGETS ---

.PHONY: all clean test test_mem install_deps install uninstall

all: $(TARGET)

# Link Main Executable
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Compile Sources
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# --- TESTING ---

# Helper target to run Valgrind checks only if available
test_mem: $(OBJS)
	@echo "\n--- CHECKING FOR MEMORY LEAKS ---"
	@if command -v valgrind >/dev/null 2>&1; then \
		echo "Valgrind detected. Running memory analysis..."; \
		chmod +x $(TEST_DIR)/e2e_script.sh; \
		VALGRIND_CMD="valgrind --leak-check=full --error-exitcode=1 --quiet" ./$(TEST_DIR)/e2e_script.sh; \
	else \
		echo "WARNING: Valgrind not found. Skipping memory leak tests."; \
		echo "To enable memory testing, install Valgrind (e.g., sudo apt install valgrind)."; \
	fi

# Main test target (Runs Unit Tests + E2E Tests)
test: $(OBJS) test_mem
	@if [ ! -f $(LIBS_DIR)/unity.h ]; then echo "Error: Unity not found. Run 'make install_deps'"; exit 1; fi
	@mkdir -p $(BIN_DIR)
	# Compile Unit Tests
	$(CC) $(CFLAGS) $(TEST_DIR)/test_main.c $(LIBS_DIR)/unity.c $(filter-out $(OBJ_DIR)/main.o, $(OBJS)) -o $(BIN_DIR)/run_tests $(LDFLAGS)

	@echo "\n--- UNIT TESTS ---"
	@./$(BIN_DIR)/run_tests

	@echo "\n--- E2E SMOKE TESTS (Standard) ---"
	@chmod +x $(TEST_DIR)/e2e_script.sh
	@./$(TEST_DIR)/e2e_script.sh

# --- INSTALLATION ---

install_deps:
	@mkdir -p $(LIBS_DIR)
	@echo "Downloading STB headers..."
	@if [ ! -f $(LIBS_DIR)/stb_image.h ]; then curl -s -o $(LIBS_DIR)/stb_image.h https://raw.githubusercontent.com/nothings/stb/master/stb_image.h; fi
	@if [ ! -f $(LIBS_DIR)/stb_image_write.h ]; then curl -s -o $(LIBS_DIR)/stb_image_write.h https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h; fi

	@echo "Downloading Unity framework..."
	@if [ ! -f $(LIBS_DIR)/unity.h ]; then curl -s -o $(LIBS_DIR)/unity.h https://raw.githubusercontent.com/ThrowTheSwitch/Unity/master/src/unity.h; fi
	@if [ ! -f $(LIBS_DIR)/unity_internals.h ]; then curl -s -o $(LIBS_DIR)/unity_internals.h https://raw.githubusercontent.com/ThrowTheSwitch/Unity/master/src/unity_internals.h; fi
	@if [ ! -f $(LIBS_DIR)/unity.c ]; then curl -s -o $(LIBS_DIR)/unity.c https://raw.githubusercontent.com/ThrowTheSwitch/Unity/master/src/unity.c; fi

install: $(TARGET)
	@cp $(TARGET) /usr/local/bin/climp
	@echo "Installed climp to /usr/local/bin"

uninstall:
	@rm -f /usr/local/bin/climp
	@echo "Uninstalled climp"

clean:
	@rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Cleaned build artifacts."

-include $(DEPS)