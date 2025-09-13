# RISC-V Photon Correlator Simulation Makefile

# Compiler settings
CC = riscv64-unknown-elf-gcc
CFLAGS = -Wall -Wextra -O2 -g -std=c99
LDFLAGS = -lm

# Directories
SRC_DIR = src
TEST_DIR = test
INCLUDE_DIR = include
BUILD_DIR = build

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
HEADERS = $(wildcard $(INCLUDE_DIR)/*.h)

# Test files
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:$(TEST_DIR)/%.c=$(BUILD_DIR)/%.o)

# Target executable
TARGET = $(BUILD_DIR)/photon_correlator
TEST_TARGET = $(BUILD_DIR)/test_correlator

# Default target
all: $(TARGET)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Build main executable
$(TARGET): $(BUILD_DIR) $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build completed: $(TARGET)"

# Build test executable
$(TEST_TARGET): $(BUILD_DIR) $(OBJECTS) $(TEST_OBJECTS)
	$(CC) $(OBJECTS) $(TEST_OBJECTS) -o $(TEST_TARGET) $(LDFLAGS)
	@echo "Test build completed: $(TEST_TARGET)"

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Compile test files
$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Run tests
test: $(TEST_TARGET)
	@echo "Running tests..."
	@if [ -f $(TEST_TARGET) ]; then \
		$(TEST_TARGET); \
	else \
		echo "Test executable not found. Building first..."; \
		$(MAKE) $(TEST_TARGET); \
		$(TEST_TARGET); \
	fi

# Run simulation
sim: $(TARGET)
	@echo "Running simulation..."
	@if [ -f $(TARGET) ]; then \
		$(TARGET) --sim; \
	else \
		echo "Main executable not found. Building first..."; \
		$(MAKE) $(TARGET); \
		$(TARGET) --sim; \
	fi

# Run interactive mode
run: $(TARGET)
	@echo "Starting interactive mode..."
	@if [ -f $(TARGET) ]; then \
		$(TARGET); \
	else \
		echo "Main executable not found. Building first..."; \
		$(MAKE) $(TARGET); \
		$(TARGET); \
	fi

# Clean build files
clean:
	rm -rf $(BUILD_DIR)
	@echo "Clean completed"

# Install (copy to system path)
install: $(TARGET)
	@echo "Installing photon correlator..."
	@if [ -d /usr/local/bin ]; then \
		cp $(TARGET) /usr/local/bin/; \
		echo "Installed to /usr/local/bin/"; \
	else \
		echo "Error: /usr/local/bin not found"; \
	fi

# Uninstall
uninstall:
	@echo "Uninstalling photon correlator..."
	@if [ -f /usr/local/bin/photon_correlator ]; then \
		rm /usr/local/bin/photon_correlator; \
		echo "Uninstalled from /usr/local/bin/"; \
	else \
		echo "photon_correlator not found in /usr/local/bin/"; \
	fi

# Show help
help:
	@echo "RISC-V Photon Correlator Simulation Makefile"
	@echo "============================================="
	@echo ""
	@echo "Available targets:"
	@echo "  all      - Build main executable (default)"
	@echo "  test     - Build and run tests"
	@echo "  sim      - Build and run simulation"
	@echo "  run      - Build and run interactive mode"
	@echo "  clean    - Remove build files"
	@echo "  install  - Install to system path"
	@echo "  uninstall- Remove from system path"
	@echo "  help     - Show this help"
	@echo ""
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Libraries: $(LDFLAGS)"

# Debug build
debug: CFLAGS += -DDEBUG -g3
debug: $(TARGET)
	@echo "Debug build completed: $(TARGET)"

# Release build
release: CFLAGS += -O3 -DNDEBUG
release: $(TARGET)
	@echo "Release build completed: $(TARGET)"

# Show build information
info:
	@echo "Build Information:"
	@echo "  Compiler: $(CC)"
	@echo "  Flags: $(CFLAGS)"
	@echo "  Libraries: $(LDFLAGS)"
	@echo "  Source files: $(SOURCES)"
	@echo "  Object files: $(OBJECTS)"
	@echo "  Headers: $(HEADERS)"
	@echo "  Target: $(TARGET)"
	@echo "  Test target: $(TEST_TARGET)"

# Dependencies
-include $(OBJECTS:.o=.d)

# Generate dependency files
$(BUILD_DIR)/%.d: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -MM $< | sed 's,\($*\)\.o[ :]*,$(BUILD_DIR)/\1.o $@ : ,g' > $@

# Phony targets
.PHONY: all test sim run clean install uninstall help debug release info
