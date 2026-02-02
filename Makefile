# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Iinclude

# Directories
SRC_DIR := src
INC_DIR := include
BIN_DIR := bin
DATA_DIR := data

# Output executable
TARGET := main

# Source files
SRCS := $(SRC_DIR)/Transaction.cpp \
        $(SRC_DIR)/Rollback.cpp \
        $(SRC_DIR)/main.cpp

# Object files (compiled .o)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BIN_DIR)/%.o)

# Default rule
all: $(TARGET)

# Build target
$(TARGET): $(OBJS)
	@echo "Linking..."
	$(CXX) $(CXXFLAGS) $^ -o $@
	@echo "Build complete: ./$(TARGET)"

# Compile each .cpp into .o inside bin/
$(BIN_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BIN_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Ensure bin folder exists
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Clean build artifacts
clean:
	@echo "Cleaning..."
	rm -rf $(BIN_DIR) *.exe $(TARGET)

# Run the program
run: all
	@echo "Running program..."
	./$(TARGET)
