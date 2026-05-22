# ==============================================================================
#  OS Process Scheduling Simulator — Makefile
#  Cross-platform build system for macOS and Linux
# ==============================================================================

CXX       = g++
CXXFLAGS  = -std=c++17 -Wall -Wextra -O2
INCLUDES  = -Iinclude

SRC_DIR   = src
INC_DIR   = include
BUILD_DIR = build

# Collect all source files
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))

# Output binary
TARGET = scheduler_sim

# ==============================================================================
#  Build Rules
# ==============================================================================

.PHONY: all clean run help

all: $(TARGET)
	@echo ""
	@echo "  ✓ Build complete: ./$(TARGET)"
	@echo "  Run with: ./$(TARGET)"
	@echo ""

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

help:
	@echo ""
	@echo "  OS Process Scheduling Simulator — Build System"
	@echo "  ─────────────────────────────────────────────────"
	@echo "  make          Build the simulator"
	@echo "  make run      Build and run the simulator"
	@echo "  make clean    Remove build artifacts"
	@echo "  make help     Show this help message"
	@echo ""
