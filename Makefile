# ERL-HUB build file (works on Linux, macOS and Windows with mingw32-make).
#
#   make         build the program
#   make run     build and start the menu
#   make demo    build and run the automatic demonstration
#   make clean   delete the program and the data files it created

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
CPPFLAGS = -Iinclude

SOURCES = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.h)

ifeq ($(OS),Windows_NT)
    SHELL   := cmd.exe
    TARGET  := erlhub.exe
    RUN     := .\erlhub.exe
    # Static linking: the .exe does not depend on which MinGW DLLs are in PATH.
    LDFLAGS := -static
else
    TARGET := erlhub
    RUN    := ./erlhub
endif

.PHONY: all run demo clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	$(RUN)

demo: $(TARGET)
	$(RUN) --demo

clean:
ifeq ($(OS),Windows_NT)
	if exist erlhub.exe del /Q erlhub.exe
	if exist *.bin del /Q *.bin
	if exist *.bin.tmp del /Q *.bin.tmp
else
	rm -f erlhub *.bin *.bin.tmp
endif
