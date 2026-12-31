#include "conversions.h"

#include <limits.h>

static int supported_base(unsigned int base) {
    return base == 2 || base == 10 || base == 16;
}

int parse_number(const char *text, unsigned int base, uintmax_t *value) {
    uintmax_t result = 0;

    if (text == NULL || text[0] == '\0' || value == NULL || !supported_base(base))
        return 0;

    for (; *text != '\0'; ++text) {
        unsigned int digit;
        if (*text >= '0' && *text <= '9') digit = (unsigned int)(*text - '0');
        else if (*text >= 'a' && *text <= 'f') digit = (unsigned int)(*text - 'a' + 10);
        else if (*text >= 'A' && *text <= 'F') digit = (unsigned int)(*text - 'A' + 10);
        else return 0;

        if (digit >= base || result > (UINTMAX_MAX - digit) / base) return 0;
        result = result * base + digit;
    }
    *value = result;
    return 1;
}

int format_number(uintmax_t value, unsigned int base, char *buffer, size_t size) {
    const char *digits = "0123456789ABCDEF";
    char reversed[sizeof(uintmax_t) * CHAR_BIT];
    size_t count = 0;
    size_t i;

    if (buffer == NULL || !supported_base(base)) return 0;
    do {
        reversed[count++] = digits[value % base];
        value /= base;
    } while (value != 0);

    if (size <= count) return 0;
    for (i = 0; i < count; ++i) buffer[i] = reversed[count - i - 1];
    buffer[count] = '\0';
    return 1;
}
