# Compiler
CXX = g++

# Compiler and linker flags
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude
LDFLAGS =

# Project files
SOURCES =  $(wildcard src/*.cpp) \
           $(wildcard src/graph/*.cpp) \
           $(wildcard src/solution/*.cpp) \
           $(wildcard src/utils/*.cpp) \
           $(wildcard src/algorithms/*.cpp)

TARGET = main

# Detect Windows
ifeq ($(OS),Windows_NT)
    EXE = .exe
    RM = del /Q
    NULL = 2>NUL
else
    EXE =
    RM = rm -f
    CXXFLAGS += -pthread
endif

TARGET := $(TARGET)$(EXE)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

clean:
ifeq ($(OS),Windows_NT)
	@if exist $(TARGET) $(RM) $(TARGET)
else
	$(RM) $(TARGET)
endif

run: all
	./$(TARGET)