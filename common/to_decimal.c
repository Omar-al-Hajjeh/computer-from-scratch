#include "conversions.h"

#include <stdint.h>

const char *toDecimal(const char *number) {
    static char output[sizeof(uintmax_t) * 3 + 2];
    char reversed[sizeof(uintmax_t) * 3 + 2];
    uintmax_t value = 0;
    unsigned int base = 10;
    size_t inputIndex = 0;
    size_t digitCount = 0;
    size_t outputIndex = 0;

    if (number == NULL) return NULL;

    if (number[0] == '0' && (number[1] == 'b' || number[1] == 'B')) {
        base = 2;
        inputIndex = 2;
    } else if (number[0] == '0' && (number[1] == 'x' || number[1] == 'X')) {
        base = 16;
        inputIndex = 2;
    }
    if (number[inputIndex] == '\0') return NULL;

    for (; number[inputIndex] != '\0'; inputIndex++) {
        unsigned int digit;
        char current = number[inputIndex];

        if (current >= '0' && current <= '9') digit = (unsigned int)(current - '0');
        else if (base == 16 && current >= 'a' && current <= 'f') digit = (unsigned int)(current - 'a' + 10);
        else if (base == 16 && current >= 'A' && current <= 'F') digit = (unsigned int)(current - 'A' + 10);
        else return NULL;

        if (digit >= base || value > (UINTMAX_MAX - digit) / base) return NULL;
        value = value * base + digit;
    }

    do {
        reversed[digitCount++] = (char)('0' + value % 10);
        value /= 10;
    } while (value != 0);

    while (digitCount > 0) output[outputIndex++] = reversed[--digitCount];
    output[outputIndex] = '\0';
    return output;
}
