# computer-from-scratch

A learning project to build a small computer in C while following MIT 6.004. Each directory holds exercises for one part of the system.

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

## Build

With GCC and Make installed, run `make`, `make test`, or `make clean`. The targets are placeholders until exercise build rules are added.

The existing root-level number converter can be built separately.

```sh
gcc -std=c11 -Wall -Wextra main.c to_decimal.c to_binary.c to_hexadecimal.c -o converter
```

Run `./converter` (or `.\converter.exe` in PowerShell after building with that executable name). Choose decimal, binary, or hexadecimal for the input and output. Values must fit in `uintmax_t`. Hexadecimal output uses uppercase letters.
