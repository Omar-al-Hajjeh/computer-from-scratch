#include "conversions.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    DECIMAL = 1,
    BINARY = 2,
    HEXADECIMAL = 3
} NumberType;

/* Return -1 for an overlong line, 0 for EOF, and 1 for a complete line. */
static int read_line(char *buffer, size_t size) {
    int next;
    size_t end;

    if (fgets(buffer, size, stdin) == NULL) return 0;
    end = strcspn(buffer, "\n");
    if (buffer[end] == '\n') {
        buffer[end] = '\0';
        if (end > 0 && buffer[end - 1] == '\r') buffer[end - 1] = '\0';
        return 1;
    }
    next = fgetc(stdin);
    if (next == EOF || next == '\n') {
        if (end > 0 && buffer[end - 1] == '\r') buffer[end - 1] = '\0';
        return 1;
    }
    if (next == '\r' && fgetc(stdin) == '\n') return 1;
    return -1;
}

static int chooseType(const char *prompt, NumberType *type) {
    char choice[32];

    printf("%s", prompt);
    if (read_line(choice, sizeof(choice)) != 1) return 0;
    if (strcmp(choice, "1") == 0) *type = DECIMAL;
    else if (strcmp(choice, "2") == 0) *type = BINARY;
    else if (strcmp(choice, "3") == 0) *type = HEXADECIMAL;
    else return 0;
    return 1;
}

static unsigned int number_base(NumberType type) {
    if (type == BINARY) return 2;
    if (type == HEXADECIMAL) return 16;
    return 10;
}

int main(void) {
    char number[256];
    char result[sizeof(uintmax_t) * CHAR_BIT + 1];
    NumberType inputType;
    NumberType outputType;
    uintmax_t value;
    int read_status;

    printf("Input type:\n1. Decimal\n2. Binary\n3. Hexadecimal\n");
    if (!chooseType("Choose input type (1-3): ", &inputType)) {
        fprintf(stderr, "Invalid input type.\n");
        return 1;
    }

    printf("Enter the number (digits only, without 0b or 0x prefix): ");
    read_status = read_line(number, sizeof(number));
    if (read_status < 0) {
        fprintf(stderr, "The number exceeds the input buffer.\n");
        return 1;
    }
    if (read_status == 0) return 1;
    if (number[0] == '\0') {
        fprintf(stderr, "The number cannot be empty.\n");
        return 1;
    }
    if (!parse_number(number, number_base(inputType), &value)) {
        fprintf(stderr, "That number is invalid for the selected input type or is too large.\n");
        return 1;
    }

    printf("Output type:\n1. Decimal\n2. Binary\n3. Hexadecimal\n");
    if (!chooseType("Choose output type (1-3): ", &outputType)) {
        fprintf(stderr, "Invalid output type.\n");
        return 1;
    }
    if (!format_number(value, number_base(outputType), result, sizeof(result))) {
        fprintf(stderr, "Could not convert the number.\n");
        return 1;
    }
    printf("Converted number: %s\n", result);
    return 0;
}
