CC = gcc
CFLAGS = -Wall -Wextra
CPPFLAGS = -I.

ifeq ($(OS),Windows_NT)
EXE = .exe
TARGET = converter.exe
else
EXE =
TARGET = converter
endif

SOURCES = main.c common/to_binary.c common/to_decimal.c common/to_hexadecimal.c

.PHONY: all test clean
all: $(TARGET) tools/noise_margins$(EXE)

$(TARGET): $(SOURCES) conversions.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $@

tools/noise_margins$(EXE): tools/noise_margins.c tools/noise_margins.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@

tests/test_noise_margins$(EXE): tests/test_noise_margins.c tools/noise_margins.c tools/noise_margins.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -DNOISE_MARGINS_NO_MAIN tests/test_noise_margins.c tools/noise_margins.c -o $@

test: all tests/test_noise_margins$(EXE)
	./tests/test_noise_margins$(EXE)

clean:
	$(RM) $(TARGET) tools/noise_margins$(EXE) tests/test_noise_margins$(EXE)
