# Tools

This directory contains the noise-margin calculator. Timing and Turing machine exercises are planned.

## Noise margins

From the repository root, run `make` and then `./tools/noise_margins`. In PowerShell, run `.\tools\noise_margins.exe` after building.

Enter VOL, VIL, VIH, and VOH in volts, in that order. Each value must be finite and the levels must satisfy `VOL < VIL < VIH < VOH`.

The calculator reports the following values to two decimal places.

| Value | Calculation |
| --- | --- |
| NML | `VIL - VOL` |
| NMH | `VOH - VIH` |
| Noise immunity | Smaller of NML and NMH |

Next, enter an input voltage. Values at or below VIL are classified as 0, values at or above VIH as 1, and values between the thresholds as forbidden.

For example, with VOL = 0, VIL = 1, VIH = 2, and VOH = 3.5, NML is 1.00 V, NMH is 1.50 V, and noise immunity is 1.00 V. An input of 1.5 V is forbidden.

Run `make test` from the repository root to build and run the tests in `tests/test_noise_margins.c`.
