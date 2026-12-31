#ifndef CONVERSIONS_H
#define CONVERSIONS_H

#include <stddef.h>
#include <stdint.h>

/* Parse digits without a prefix. Supported bases are 2, 10 and 16.
   Return 1 on success and 0 on invalid input or overflow. */
int parse_number(const char *text, unsigned int base, uintmax_t *value);

/* Write uppercase digits to the supplied buffer. Return 0 if the result
   does not fit or the base is unsupported. */
int format_number(uintmax_t value, unsigned int base, char *buffer, size_t size);

#endif
