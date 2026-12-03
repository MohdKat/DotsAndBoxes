
CC        := gcc
CFLAGS    := -std=c99 -Wall -Wextra -Wpedantic -g -Iinclude
SRC_DIR   := src
BUILD_DIR := build
LOG_DIR   := docs/debugging
TARGET    := dots_and_boxes

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

TEST_SRCS := $(filter-out $(SRC_DIR)/main.c,$(SRCS)) tests/test_board.c
VALUE_TEST_SRCS := $(filter-out $(SRC_DIR)/main.c,$(SRCS)) tests/test_value.c
BOT_TEST_SRCS := $(filter-out $(SRC_DIR)/main.c,$(SRCS)) tests/test_bot.c

.PHONY: all run test testvalue testbot valgrind debug clean debugchains gdbchains valgrindchains

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

test: | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TEST_SRCS) -o $(BUILD_DIR)/test_board
	./$(BUILD_DIR)/test_board

testvalue: | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(VALUE_TEST_SRCS) -o $(BUILD_DIR)/test_value
	./$(BUILD_DIR)/test_value

testbot: | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(BOT_TEST_SRCS) -o $(BUILD_DIR)/test_bot

valgrind: $(TARGET)
	mkdir -p $(LOG_DIR)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --log-file=$(LOG_DIR)/valgrind_$(or $(USER),$(shell whoami))_$(shell date +%Y%m%d_%H%M%S).log ./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)

# Chain map debugging (T07). STEP is the step number, e.g. make gdbchains STEP=1
debugchains: | $(BUILD_DIR)
	$(CC) $(CFLAGS) src/board.c src/chains.c tests/debug_chains.c -o $(BUILD_DIR)/debug_chains

gdbchains: debugchains
	gdb -q -batch -x tests/gdb/chains_step$(STEP).gdb ./$(BUILD_DIR)/debug_chains

valgrindchains: debugchains
	valgrind --leak-check=full --log-file=$(LOG_DIR)/valgrind_chains_step$(STEP).txt ./$(BUILD_DIR)/debug_chains
	grep -E "All heap|ERROR SUMMARY" $(LOG_DIR)/valgrind_chains_step$(STEP).txt
