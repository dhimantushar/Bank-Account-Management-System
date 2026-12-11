# Makefile for Bank Account Management System
# Supports MinGW-w64 (Windows) and GCC/Clang (Linux/macOS)

CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude -O2

SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
DATA_DIR = data

SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/Account.cpp \
       $(SRC_DIR)/Transaction.cpp \
       $(SRC_DIR)/AuthenticationService.cpp \
       $(SRC_DIR)/FileManager.cpp \
       $(SRC_DIR)/Bank.cpp \
       $(SRC_DIR)/UserInterface.cpp

# Platform detection
ifeq ($(OS),Windows_NT)
    TARGET = BankSystem.exe
    MKDIR = if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
    RM = del /Q /F
    RRM = rmdir /S /Q
    FIXPATH = $(subst /,\,$1)
else
    TARGET = BankSystem
    MKDIR = mkdir -p $(BUILD_DIR)
    RM = rm -f
    RRM = rm -rf
    FIXPATH = $1
endif

OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))

.PHONY: all clean run setup help

all: setup $(TARGET)

setup:
	@$(MKDIR)

$(TARGET): $(OBJS)
	@echo [LINKING] $(TARGET)...
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo Build finished successfully! Executable: $(TARGET)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo [COMPILING] $<...
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
ifeq ($(OS),Windows_NT)
	.\$(TARGET)
else
	./$(TARGET)
endif

clean:
ifeq ($(OS),Windows_NT)
	-$(RM) $(call FIXPATH,$(BUILD_DIR)\*.o) 2>nul
	-$(RM) $(TARGET) 2>nul
	-$(RRM) $(BUILD_DIR) 2>nul
else
	$(RM) $(OBJS) $(TARGET)
	$(RRM) $(BUILD_DIR)
endif
	@echo Cleaned build artifacts.

help:
	@echo Bank Account Management System - Build Options:
	@echo   make          - Compiles the project and produces $(TARGET)
	@echo   make run      - Compiles and runs the console application
	@echo   make clean    - Removes object files and executable
