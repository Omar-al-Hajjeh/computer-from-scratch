#include "conversions.h"

#include <stdio.h>
#include <string.h>

typedef enum {
    DECIMAL = 1,
    BINARY = 2,
    HEXADECIMAL = 3
} NumberType;

static int chooseType(const char *prompt, NumberType *type) {
    char choice[32];

    printf("%s", prompt);
    if (fgets(choice, sizeof(choice), stdin) == NULL) return 0;
    choice[strcspn(choice, "\r\n")] = '\0';

    if (strcmp(choice, "1") == 0) *type = DECIMAL;
    else if (strcmp(choice, "2") == 0) *type = BINARY;
    else if (strcmp(choice, "3") == 0) *type = HEXADECIMAL;
    else return 0;

    return 1;
}

int main(void) {
    char number[256];
    char normalizedNumber[258];
    NumberType inputType;
    NumberType outputType;
    const char *decimalValue;
    const char *result;

    printf("Input type:\n1. Decimal\n2. Binary\n3. Hexadecimal\n");
    if (!chooseType("Choose input type (1-3): ", &inputType)) {
        fprintf(stderr, "Invalid input type.\n");
        return 1;
    }

    printf("Enter the number (digits only, without 0b or 0x prefix): ");
    if (fgets(number, sizeof(number), stdin) == NULL) return 1;
    number[strcspn(number, "\r\n")] = '\0';
    if (number[0] == '\0') {
        fprintf(stderr, "The number cannot be empty.\n");
        return 1;
    }

    if (inputType == BINARY) snprintf(normalizedNumber, sizeof(normalizedNumber), "0b%s", number);
    else if (inputType == HEXADECIMAL) snprintf(normalizedNumber, sizeof(normalizedNumber), "0x%s", number);
    else snprintf(normalizedNumber, sizeof(normalizedNumber), "%s", number);

    decimalValue = toDecimal(normalizedNumber);
    if (decimalValue == NULL) {
        fprintf(stderr, "That number is invalid for the selected input type or is too large.\n");
        return 1;
    }

    printf("Output type:\n1. Decimal\n2. Binary\n3. Hexadecimal\n");
    if (!chooseType("Choose output type (1-3): ", &outputType)) {
        fprintf(stderr, "Invalid output type.\n");
        return 1;
    }

    if (outputType == DECIMAL) result = decimalValue;
    else if (outputType == BINARY) result = toBinary(decimalValue);
    else result = toHexadecimal(decimalValue);

    if (result == NULL) {
        fprintf(stderr, "Could not convert the number.\n");
        return 1;
    }

    printf("Converted number: %s\n", result);
    return 0;
}
