# C Algorithms

Three small, self-contained command-line programs in C. Each one is a single file, validates its input and comes with tests.

| Program | Problem | Main idea |
|---|---|---|
| [`window_join`](src/window_join.c) | For every two events close in time, print the LCM and GCD of their values | Sorted events and early exit, Euclid's algorithm |
| [`akari`](src/akari.c) | Mark and check boards of the logic puzzle Akari (Light Up) | Ray casting in four directions |
| [`helicopters`](src/helicopters.c) | Find the helicopters whose triangular shadow covers too many sensitive cells | One scan that handles all four triangle orientations |

The comment at the top of each file describes the input and output format.

## Build and run

Requires GCC or Clang and GNU Make.

```sh
make
./build/window_join < tests/window_join/basic.in
```

## Examples

**Window join** with a window of 5 time units:

```
5              36 6
1 12           60 1
4 18     ->    90 1
6 5
20 7
0 0
```

**Akari**, mode 1, marks with `x` every cell that can no longer hold a bulb (`L`):

```
L - - # -        L x x # -
- - - - -        x x - x -
- 1 - 0 -   ->   x 1 x 0 x
- L - - -        x L x x x
- # - - -        x # - - -
```

## Complexity

| Program | Time | Memory |
|---|---|---|
| `window_join` | O(n + p log v) for n events, p reported pairs and values up to v | O(n) |
| `akari` | O(r c (r + c)) for an r x c board | O(r c) |
| `helicopters` | O(r c + s) for an r x c grid and s shaded cells in total | O(r c) |

## Tests

```sh
make test
make memcheck  # the same tests under Valgrind
```

Both run on every push through GitHub Actions.

## Background

These started as an assignment for the first-year C programming course at POLITEHNICA Bucharest. The code was later cleaned up, with input validation, tests and several bug fixes.
