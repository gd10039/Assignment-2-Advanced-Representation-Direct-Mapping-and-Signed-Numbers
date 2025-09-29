# CS 3503 Assignment 2 - Data Representation and Mapping

## Included
- `convert.c` – Implementations for:
  - `oct_to_bin`, `oct_to_hex`, `hex_to_bin`
  - `to_sign_magnitude`, `to_ones_complement`, `to_twos_complement`
- `main.c` – Test driver for `A2_tests.txt`
- `A2_tests.txt` – Provided tests (copied from the assignment file)
- `output.txt` – Test run results (generated from the above tests)

## Build
```bash
gcc -std=c11 -O2 -Wall -Wextra -o convert main.c convert.c
```

## Run
```bash
./convert A2_tests.txt > output.txt
# If no argument is given, it tries A2_tests.txt then a2_test.txt
./convert > output.txt
```

## Notes
- Direct mappings preserve fixed bit widths per digit: octal→3 bits, hex→4 bits.
- `oct_to_hex` converts via binary, left-pads to a multiple of 4, maps to uppercase hex, then strips leading zeros (keeping one digit).
- Signed representations produce 32-bit strings.

## Test Summary
```
Summary: 51/51 tests passed
```
