# word-search-solver
# Word Search Solver

A word search solver developed in C for CSE 31 at the University of California, Merced.

## Features

- Recursive depth-first search and backtracking
- Search across eight neighboring directions
- Case-insensitive character matching
- Detection of matches from multiple starting positions
- Search path visualization
- Dynamic memory allocation and deallocation

## Technical Concepts

- Pointer arithmetic
- Recursion and backtracking
- Two-dimensional data structures
- Memory management
- File input/output
- Boundary validation

## Compilation

Compile using GCC:

```bash
gcc wordsearch-1.c -o wordsearch
```

## Usage

```bash
./wordsearch puzzle.txt
```
## Usage

Run the program using one of the included puzzle files:

```bash
./wordsearch puzzle1.txt
./wordsearch puzzle2.txt
./wordsearch puzzle3.txt
```

The included puzzles provide 5×5 and 6×6 grids for testing the search algorithm.


The program reads a puzzle from a text file, prompts the user for a word, and displays whether the word was found along with its search path.

## Author

Matthew Proctor  
University of California, Merced  
CSE 31 — Fall 2026

