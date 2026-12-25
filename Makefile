CC = gcc
CFLAGS = -Wall -Wextra
CPPFLAGS = -I.

ifeq ($(OS),Windows_NT)
TARGET = converter.exe
else
TARGET = converter
endif

SOURCES = main.c common/to_binary.c common/to_decimal.c common/to_hexadecimal.c

.PHONY: all test clean
all: $(TARGET)

$(TARGET): $(SOURCES) conversions.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $@

test: all
	@echo No automated tests yet.

clean:
	$(RM) $(TARGET)
