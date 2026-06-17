# ***
# *** Cross-platform Makefile (Windows + Linux/macOS)
# ***

WARNING = -Wall -Wshadow --pedantic
ERROR   = -Wvla -Werror
GCC     = gcc -std=c99 -g $(WARNING) $(ERROR)

SRCS = main.c eliminate.c
OBJS = $(SRCS:%.c=%.o)

# -------- Platform detection --------
# If OS=Windows_NT but we're inside MSYS/MinGW Bash, prefer POSIX tools.
ifeq ($(OS),Windows_NT)
  UNAME_S := $(shell uname -s 2>NUL)
  ifneq (,$(findstring MINGW,$(UNAME_S)))
    WINDOWS_BASH := 1
  endif
endif

ifeq ($(OS),Windows_NT)
  ifdef WINDOWS_BASH
    # Windows, but POSIX shell available (Git Bash/MSYS)
    EXE   := eliminate
    RUN   := ./$(EXE)
    DIFF  := diff
    RM    := rm -f
    SHELL := /usr/bin/sh
  else
    # Pure Windows (PowerShell/cmd)
    EXE   := eliminate.exe
    RUN   := .\$(EXE)
    DIFF  := fc /n
    RM    := del /Q
    # Use cmd for recipes so redirection/globs behave as expected
    SHELL := cmd
  endif
else
  # Linux/macOS
  EXE   := eliminate
  RUN   := ./$(EXE)
  DIFF  := diff
  RM    := rm -f
  SHELL := /bin/sh
endif

# -------- Build rules --------
.PHONY: all main testall test1 test2 test3 clean
all: main

# Keep the target name 'main' for compatibility with the original file
main: $(EXE)

$(EXE): $(OBJS)
	$(GCC) $(OBJS) -o $(EXE)

# Compile .c -> .o
.c.o:
	$(GCC) -c $< -o $@

# -------- Tests --------
testall: test1 test2 test3

test1: main
	$(RUN) 6 3 > output1
	$(DIFF) output1 expected/expected1

test2: main
	$(RUN) 6 4 > output2
	$(DIFF) output2 expected/expected2

test3: main
	$(RUN) 25 7 > output3
	$(DIFF) output3 expected/expected3

# -------- Clean --------
clean:
ifeq ($(OS),Windows_NT)
	-$(RM) $(EXE) main *.o output1 output2 output3 2>NUL || true
	-$(RM) *.bak *~ 2>NUL || true
else
	-$(RM) $(EXE) main *.o output1 output2 output3 2>/dev/null || true
	-$(RM) *.bak *~ 2>/dev/null || true
endif


