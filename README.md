# computer-from-scratch

A learning project to build a small computer in C while following MIT 6.004. The repository currently includes a number converter, a noise-margin calculator, and tests for both.

## Structure

| Directory | Topic |
| --- | --- |
| `common/` | Number conversion |
| `circuits/` | Logisim Evolution circuits |
| `hw/` | ALU, registers, multiplier |
| `asm/` | ISA and assembler |
| `cc/` | Compiler |
| `cpu/` | Single-cycle and pipelined CPU simulation |
| `mem/` | Cache, page table, TLB |
| `os/` | Scheduler and interrupts |
| `parallel/` | Threads and parallel work |
| `tools/` | Noise margins, timing, Turing machine |
| `tests/` | Project tests |

Directories also serve as a roadmap for future exercises. The converter's entry point, conversion functions, and shared header live in `common/`.

## Build

With GCC and GNU Make installed, run the following commands from the repository root.

```sh
make        # Build the converter and noise-margin calculator
make test   # Build and run the converter and noise-margin tests
make clean  # Remove build outputs
```

The Makefile builds with `gcc -Wall -Wextra`. On Windows, executables have an `.exe` extension.

## Number converter

Run `./converter` on Linux or macOS, or `.\converter.exe` in PowerShell. Choose decimal, binary, or hexadecimal for the input and output. Enter digits without a `0b` or `0x` prefix. Values must fit in `uintmax_t`. Hexadecimal output uses uppercase letters.

For example, choosing binary input `11010` and hexadecimal output produces `1A`.

The converter rejects invalid digits, empty input, values outside the
`uintmax_t` range, and lines longer than its input buffer. The shared
`parse_number` and `format_number` functions are declared in
`common/conversions.h`. Formatting uses a caller-provided buffer.

The tests in `tests/test_conversions.c` cover zero, the maximum value and
overflow, invalid and empty input, decimal prefixes, and lowercase hex.

## Noise margins

Run `./tools/noise_margins` on Linux or macOS, or `.\tools\noise_margins.exe` in PowerShell. Enter VOL, VIL, VIH, and VOH in volts. They must be finite numbers satisfying `VOL < VIL < VIH < VOH`.

The calculator prints the low noise margin `VIL - VOL`, the high noise margin `VOH - VIH`, and the smaller of the two as the noise immunity. Results are shown to two decimal places. It then classifies an input voltage as low when it is at or below VIL, high when it is at or above VIH, or forbidden between the thresholds.

The tests in `tests/test_noise_margins.c` cover valid and invalid levels, margin calculations, and classification at and around the thresholds. See [tools/README.md](tools/README.md) for an example.
