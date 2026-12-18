CC = gcc
CFLAGS = -std=c17 -O2 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
TARGET = filediff.exe
else
TARGET = filediff
endif

all: $(TARGET)

$(TARGET): main.c lines.c diff.c lines.h diff.h
	$(CC) $(CFLAGS) main.c lines.c diff.c -o "$@"
