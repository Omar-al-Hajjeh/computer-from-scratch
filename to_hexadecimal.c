#include "conversions.h"

#include <stdint.h>

const char *toHexadecimal(const char *number) {
    static char output[sizeof(uintmax_t) * 2 + 1];
    const char digits[] = "0123456789ABCDEF";
    char reversed[sizeof(uintmax_t) * 2 + 1];
    uintmax_t value = 0;
    size_t inputIndex = 0;
    size_t digitCount = 0;
    size_t outputIndex = 0;

    if (number == NULL || number[0] == '\0') return NULL;

    for (; number[inputIndex] != '\0'; inputIndex++) {
        unsigned int digit;
        if (number[inputIndex] < '0' || number[inputIndex] > '9') return NULL;
        digit = (unsigned int)(number[inputIndex] - '0');
        if (value > (UINTMAX_MAX - digit) / 10) return NULL;
        value = value * 10 + digit;
    }

    do {
        reversed[digitCount++] = digits[value % 16];
        value /= 16;
    } while (value != 0);

    while (digitCount > 0) output[outputIndex++] = reversed[--digitCount];
    output[outputIndex] = '\0';
    return output;
}
