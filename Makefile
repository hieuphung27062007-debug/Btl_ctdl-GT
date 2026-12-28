CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude

BUILD_DIR := build

COMMON_SRCS := src/models.cpp src/data_loader.cpp src/validator.cpp
APP_SRCS := $(COMMON_SRCS) \
            src/greedy_scheduler.cpp \
            src/display_and_report.cpp \
            src/backtracking_scheduler.cpp \
            src/improved_scheduler.cpp \
            src/benchmark.cpp \
            src/main.cpp
TEST_SRCS := $(COMMON_SRCS) tests/test_loader_validator.cpp

APP_BIN := $(BUILD_DIR)/tkb_app
TEST_BIN := $(BUILD_DIR)/test_loader_validator

.PHONY: all app test test_greedy test_improved run clean

all: app test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

app: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(APP_SRCS) -o $(APP_BIN)

test: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o $(TEST_BIN)
	./$(TEST_BIN)
	$(CXX) $(CXXFLAGS) $(COMMON_SRCS) src/backtracking_scheduler.cpp tests/test_backtracking.cpp -o $(BUILD_DIR)/test_backtracking
	./$(BUILD_DIR)/test_backtracking
	$(MAKE) test_greedy test_improved

test_greedy: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(COMMON_SRCS) src/greedy_scheduler.cpp tests/test_greedy.cpp -o $(BUILD_DIR)/test_greedy
	./$(BUILD_DIR)/test_greedy

test_improved: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(COMMON_SRCS) src/improved_scheduler.cpp tests/test_improved.cpp -o $(BUILD_DIR)/test_improved
	./$(BUILD_DIR)/test_improved

run: app
	./$(APP_BIN)

clean:
	rm -rf $(BUILD_DIR)
