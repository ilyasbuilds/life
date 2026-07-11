# Conway's Game of Life in C

> **Disclaimer:** I wrote this code 8.5 years ago, when I was first learning C. It is preserved as an early learning project, not as an example of modern C best practices.

This program simulates [Conway's Game of Life](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life) on a finite grid from a supplied input pattern.

The program:

- Allocates memory on the heap for up to three generations at a time
- Evaluates every cell against its eight neighbors
- Builds the next generation from those results
- Optionally prints each generation and pauses between steps
- Prints the final state

## Build

From the project root:

```sh
cd Life
make all
```

## Run

```sh
./life numberOfRows numberOfColumns generations inputFileName [printFlag] [pauseFlag]
```

The final two arguments are optional. Pass `y` to enable each mode:

- `printFlag` displays every generation.
- `pauseFlag` waits for keyboard input before advancing to the next generation.

For example:

```sh
./life 20 20 100 test2.txt y y
```

The input file is a plain-text pattern that uses `x` for live cells and `o` for dead cells. Two examples, `test1.txt` and `test2.txt`, are included in the `Life` directory.

## What I learned

This project helped me understand dynamic memory allocation, pointers, multidimensional arrays, file input, and debugging segmentation faults. 
# life
