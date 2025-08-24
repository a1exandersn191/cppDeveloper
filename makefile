ifeq ($(OS),Windows_NT)
    # Windows
    CC = g++
    TARGET = x64/app.exe
    Target2 = x64
    RM = del /Q
    RM_TXT = del /Q x64\*.txt
    MKDIR = if not exist
    RMDIR = rmdir /S /Q
else
    #Linux
    CC = gcc
    TARGET = x64/app_linux
    Target2 = x64
    RM = rm -f
    RM_TXT = rm -f x64/*.txt
    MKDIR = mkdir -p
    RMDIR = rm -rf
endif

CFLAGS = -Wall -std=c++17 -O2
LDFLAGS = 

SRC_DIR = libr
BUILD_DIR = x64

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)

$(shell if not exist $(BUILD_DIR) mkdir $(BUILD_DIR))

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(LDFLAGS)
	@echo Compiled: $(TARGET)

run: $(TARGET)
	@echo Running application...
	cd x64 && app.exe

clean:
	$(RM) $(Target2)
	$(RM_TXT)
	@echo Cleaned up x64 directory

.PHONY: all run clean info