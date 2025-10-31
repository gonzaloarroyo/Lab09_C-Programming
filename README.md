# Lab 9 — C++ Matrix Operations (VS Code + Git)

**Author:** Gonzalo Arroyo  
**Language:** C++17

This repo contains a small, human-readable C++ program that:
- Loads two `N x N` matrices from a file
- Prints them in aligned columns
- Adds and multiplies them
- Computes main/secondary diagonal sums
- Swaps rows/columns
- Updates a single cell

## File layout
```
.
├── Makefile
├── main.cpp
└── sample_input.txt
```

## Build & Run (VS Code Terminal or any shell)
```bash
make          # builds ./matrix_lab
make run      # builds and runs with sample_input.txt
./matrix_lab sample_input.txt   # run manually with a file
```

If you run `./matrix_lab` without a filename, it will prompt you to type one.

## Input file format
The file must start with an integer `N`, then two `N x N` matrices.
For example:
```
4
01 02 03 04
05 06 07 08
09 10 11 12
13 14 15 16
13 14 15 16
09 10 11 12
05 06 07 08
01 02 03 04
```

## Program usage
On start, the program loads matrices A and B from the given file and shows a simple menu:
```
1) Show matrices A and B
2) A + B
3) A x B
4) Diagonal sums (A and B)
5) Swap rows in A
6) Swap columns in A
7) Update a cell in A
8) Reload from file
9) Quit
```

Indices are **0-based**. Invalid indices are handled without crashing.

## Git & GitHub quick steps
```bash
# 1) Initialize repo (run inside the project folder)
git init
git add .
git commit -m "Lab 9: C++ matrix operations (Gonzalo Arroyo)"

# 2) Create a new empty repo on GitHub (browser: github.com -> New)
#    Then connect local to remote and push:
git branch -M main
git remote add origin https://github.com/<your-username>/lab9-cpp-matrix.git
git push -u origin main
```
Make sure the GitHub repo is **public** so TAs can grade it.

## Common VS Code tips
- Open the folder (`File > Open Folder...`) and select this project.
- Use the built-in terminal (`` Ctrl+` ``) to run `make`.
- If you see build errors, click them in the **Problems** panel to jump to the line.
- If you're on Windows and don't have `make`, use `MSYS2`/`WSL` or run the compile command directly:
  ```bash
  g++ -std=c++17 -Wall -Wextra -O2 -o matrix_lab main.cpp
  ```
- To debug: create a simple C++ debug config in `.vscode/launch.json` that runs `matrix_lab` with `sample_input.txt` as an argument.

Good luck!
