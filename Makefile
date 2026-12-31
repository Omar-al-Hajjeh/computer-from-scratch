CC = gcc
CFLAGS = -Wall -Wextra
CPPFLAGS = -Icommon

ifeq ($(OS),Windows_NT)
EXE = .exe
TARGET = converter.exe
else
EXE =
TARGET = converter
endif

SOURCES = common/main.c common/conversions.c

.PHONY: all test clean
all: $(TARGET) tools/noise_margins$(EXE)

$(TARGET): $(SOURCES) common/conversions.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $@

tools/noise_margins$(EXE): tools/noise_margins.c tools/noise_margins.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@

tests/test_noise_margins$(EXE): tests/test_noise_margins.c tools/noise_margins.c tools/noise_margins.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -DNOISE_MARGINS_NO_MAIN tests/test_noise_margins.c tools/noise_margins.c -o $@

tests/test_conversions$(EXE): tests/test_conversions.c common/conversions.c common/conversions.h
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_conversions.c common/conversions.c -o $@

test: all tests/test_noise_margins$(EXE) tests/test_conversions$(EXE)
	./tests/test_noise_margins$(EXE)
	./tests/test_conversions$(EXE)

clean:
	$(RM) $(TARGET) tools/noise_margins$(EXE) tests/test_noise_margins$(EXE) tests/test_conversions$(EXE)
