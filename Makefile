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

.PHONY: all app test run clean

all: app test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

app: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(APP_SRCS) -o $(APP_BIN)

test: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o $(TEST_BIN)
	./$(TEST_BIN)

run: app
	./$(APP_BIN)

clean:
	rm -rf $(BUILD_DIR)
