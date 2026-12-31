#include "../common/conversions.h"

#include <assert.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char maximum[sizeof(uintmax_t) * CHAR_BIT + 2];
    char overflow[sizeof(maximum)];
    char output[sizeof(uintmax_t) * CHAR_BIT + 1];
    uintmax_t value;
    size_t i;

    assert(parse_number("0", 10, &value) && value == 0);
    assert(format_number(0, 2, output, sizeof(output)) && strcmp(output, "0") == 0);
    snprintf(maximum, sizeof(maximum), "%" PRIuMAX, UINTMAX_MAX);
    assert(parse_number(maximum, 10, &value) && value == UINTMAX_MAX);
    assert(format_number(UINTMAX_MAX, 10, output, sizeof(output)));
    assert(strcmp(output, maximum) == 0);

    /* Increment the decimal text without overflowing a C integer. */
    strcpy(overflow, maximum);
    i = strlen(overflow);
    while (i > 0 && overflow[i - 1] == '9') overflow[--i] = '0';
    if (i > 0) ++overflow[i - 1];
    else {
        memmove(overflow + 1, overflow, strlen(overflow) + 1);
        overflow[0] = '1';
    }
    assert(!parse_number(overflow, 10, &value));
    assert(!parse_number("2", 2, &value));
    assert(!parse_number("", 10, &value));
    assert(!parse_number("0x1F", 10, &value));
    assert(!parse_number("0b101", 10, &value));
    assert(!parse_number("+1", 10, &value));
    assert(!parse_number(" 1", 10, &value));
    assert(parse_number("af", 16, &value) && value == 175);
    assert(format_number(value, 16, output, sizeof(output)) && strcmp(output, "AF") == 0);
    assert(!format_number(15, 16, output, 1));
    assert(!parse_number("1", 3, &value));
    assert(!format_number(1, 3, output, sizeof(output)));
    assert(format_number(UINTMAX_MAX, 2, output, sizeof(output)));
    assert(parse_number(output, 2, &value) && value == UINTMAX_MAX);
    return 0;
}
