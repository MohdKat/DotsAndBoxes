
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

.PHONY: all run test valgrind debug clean debugchains valgrindchains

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

valgrind: $(TARGET)
	mkdir -p $(LOG_DIR)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --log-file=$(LOG_DIR)/valgrind_$(or $(USER),$(shell whoami))_$(shell date +%Y%m%d_%H%M%S).log ./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)

# Chain map debugging (T07). STEP is the step number, e.g. make valgrindchains STEP=1
debugchains: | $(BUILD_DIR)
	$(CC) $(CFLAGS) src/board.c src/chains.c tests/debug_chains.c -o $(BUILD_DIR)/debug_chains

valgrindchains: debugchains
	valgrind --leak-check=full --log-file=$(LOG_DIR)/valgrind_chains_step$(STEP).txt ./$(BUILD_DIR)/debug_chains
	grep -E "All heap|ERROR SUMMARY" $(LOG_DIR)/valgrind_chains_step$(STEP).txt

# Strategy debugging (T06, T07, T08): run it under gdb and valgrind
debugstrategy: | $(BUILD_DIR)
	$(CC) $(CFLAGS) src/board.c src/chains.c src/strategy.c tests/debug_strategy.c -o $(BUILD_DIR)/debug_strategy

# Bot simulation (Martin): 1000 games against a random player
testbot: | $(BUILD_DIR)
	$(CC) $(CFLAGS) src/board.c src/bot.c src/chains.c src/strategy.c tests/test_bot.c -o $(BUILD_DIR)/test_bot
	./$(BUILD_DIR)/test_bot
