#ifndef CONVERSIONS_H
#define CONVERSIONS_H

#include <stddef.h>

/* Accepts decimal digits, binary digits prefixed with 0b, or hex digits prefixed with 0x. */
const char *toDecimal(const char *number);

/* Accepts a non-negative decimal digit string and returns binary digits. */
const char *toBinary(const char *decimalNumber);

/* Accepts a non-negative decimal digit string and returns hexadecimal digits. */
const char *toHexadecimal(const char *decimalNumber);

#endif
