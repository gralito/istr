# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
BIN_DIR = bin
PREFIX ?= /usr/local
INSTALL_DIR = $(PREFIX)/bin

# Files
TASK_FILE = $(HOME)/.issues
TARGET_FILE = istr
TARGET = $(BIN_DIR)/$(TARGET_FILE)

# Compiler and flags
CC ?= gcc
CFLAGS = -Wall -Wextra -std=c23
INC_FLAGS := $(addprefix -I,$(INCLUDE_DIR))
CPPFLAGS := $(INC_FLAGS) -MMD -MP

# Find sources
SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SOURCES))

# Default behavior
.DEFAULT_GOAL = help

# Build executable
$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	@echo "build target : $@"
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

# Compile object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

.PHONY: all install install_program uninstall clean help

all: $(TARGET) ## Build program
	@echo "istr file compiled..."

install: install_program clean	## Install program
	@echo "installation completed."
	
# copying executable and storage file
install_program: all 
# 	@touch $(TASK_FILE)
# 	@echo ".issues file created..."
	@sudo install -m 755 $(TARGET) $(INSTALL_DIR)
	@echo "compiled file copied in $(INSTALL_DIR)"

uninstall:	## Uninstall program
	@rm -f $(TASK_FILE)
	@sudo rm -f $(INSTALL_DIR)/$(TARGET_FILE)
	@echo "Uninstall completed..."


clean: ## Clean artifacts
	@rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "Cleaned build and bin directories."

help: ## Show help
	@echo
	@echo "HELP PAGE :"
	@echo
	@grep -E '(^[a-zA-Z_-]+:.*?##.*$$)|(^##)' $(MAKEFILE_LIST) | awk 'BEGIN {FS = ":.*?## "}; {printf "\033[32m%-15s\033[0m => %s\n", $$1, $$2}' | sed -e 's/\[32m##/[33m/'

# Include the .d makefiles.
-include $(DEPS)