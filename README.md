# Number System Converter

This command-line C project converts non-negative integers between decimal, binary, and hexadecimal. It lets the user choose the input number system, enter a value, and choose the desired output system.

Values must fit in the platform's `uintmax_t` type. Hexadecimal output uses uppercase letters.

## Build

Build with GCC from the project folder:

```sh
gcc -std=c11 -Wall -Wextra -Werror main.c to_decimal.c to_binary.c to_hexadecimal.c -o converter
```

On Windows, you can name the executable `converter.exe`:

```sh
gcc -std=c11 -Wall -Wextra -Werror main.c to_decimal.c to_binary.c to_hexadecimal.c -o converter.exe
```

## Run

```sh
./converter
```

In Windows PowerShell:

```powershell
.\converter.exe
```

Choose `1` for decimal, `2` for binary, or `3` for hexadecimal. Enter the number's digits without a `0b` or `0x` prefix.

Example: choose binary, enter `11010`, then choose hexadecimal. The result is `1A`.

## Testing

The project was compiled with GCC using `-Wall -Wextra -Werror`; compilation passed without warnings or errors.

End-to-end checks used the value 26 in each input system and tried every output system:

| Input type | Input | Output type | Expected result | Status |
|---|---:|---|---:|---|
| Decimal | `26` | Decimal | `26` | Passed |
| Decimal | `26` | Binary | `11010` | Passed |
| Decimal | `26` | Hexadecimal | `1A` | Passed |
| Binary | `11010` | Decimal | `26` | Passed |
| Binary | `11010` | Binary | `11010` | Passed |
| Binary | `11010` | Hexadecimal | `1A` | Passed |
| Hexadecimal | `1A` | Decimal | `26` | Passed |
| Hexadecimal | `1A` | Binary | `11010` | Passed |
| Hexadecimal | `1A` | Hexadecimal | `1A` | Passed |

**Result:** 9 of 9 end-to-end checks passed.

The checks cover all input/output system combinations for 26. Invalid input, zero, lowercase hexadecimal letters, and values near the integer limit were not tested.
