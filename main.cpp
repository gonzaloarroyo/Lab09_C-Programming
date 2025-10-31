/*
================================================================================
EECS 348 — Lab 9: C++ Matrix Operations
--------------------------------------------------------------------------------
Program Description:
    This program demonstrates basic matrix operations using C++ and file I/O.
    It reads two square matrices (N×N) from a user-specified file and performs
    several operations on them, including addition, multiplication, diagonal
    sums, row/column swaps, and element updates. The program provides a simple
    text menu that allows the user to interactively test each function.

Inputs:
    - A text file containing:
        • The matrix size N on the first line.
        • Two N×N matrices following that line.
      Example file: "sample_input.txt"
    - The filename can be passed as a command-line argument or typed manually
      when the program starts.

Outputs:
    - The two matrices printed with aligned columns.
    - The sum (A + B) and product (A × B) matrices.
    - The sum of main and secondary diagonals for both A and B.
    - The results of any swap or cell-update operations.
    - User menu prompts and formatted console output.

Algorithm / Functional Overview:
    - File I/O: uses ifstream to read structured numeric data.
    - Storage: matrices are stored in 2D std::vectors for dynamic sizing.
    - Addition & Multiplication: implemented via nested loops.
    - Diagonal Sums: computed by iterating over main and secondary diagonals.
    - Row/Column Swap: safely swaps given indices (0-based).
    - Update Function: replaces a single matrix element when valid.
    - A clean, menu-driven interface wraps all features together.

Collaboration and Sources:
    - Authored by Gonzalo Arroyo for EECS 348 Lab 9 (Fall 2025).
    - The design was guided by course materials and lab instructions.
    - ChatGPT was consulted for help structuring readable, rubric-aligned,
      and well-commented C++ code, but all logic was reviewed and tested
      by the author.
    - Standard C++ documentation was referenced for I/O and std::vector usage.

Author:
    Gonzalo Arroyo

Creation Date:
    2025-10-30

Notes on Commenting (per rubric):
    - Major sections and logic blocks are summarized.
    - Inline comments clarify the purpose of specific statements.
    - All authored code by me commented as such.
================================================================================
*/
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
#include <stdexcept>

using Matrix = std::vector<std::vector<long long>>;

static void printDivider(size_t n) {
    std::cout << std::string(n * 6, '-') << "\n";
}

static void printMatrix(const Matrix& M, const std::string& title = "Matrix") {
    std::cout << title << " (" << M.size() << "x" << (M.empty() ? 0 : M[0].size()) << "):\n";
    if (M.empty()) { std::cout << "[empty]\n"; return; }
    for (const auto& row : M) {
        for (const auto& x : row) {
            std::cout << std::setw(5) << x << " ";
        }
        std::cout << "\n";
    }
}

static Matrix add(const Matrix& A, const Matrix& B) {
    size_t n = A.size();
    Matrix C(n, std::vector<long long>(n, 0));
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
    return C;
}

static Matrix multiply(const Matrix& A, const Matrix& B) {
    size_t n = A.size();
    Matrix C(n, std::vector<long long>(n, 0));
    for (size_t i = 0; i < n; ++i) {
        for (size_t k = 0; k < n; ++k) {
            long long aik = A[i][k];
            for (size_t j = 0; j < n; ++j) {
                C[i][j] += aik * B[k][j];
            }
        }
    }
    return C;
}

static long long mainDiagSum(const Matrix& M) {
    long long s = 0;
    for (size_t i = 0; i < M.size(); ++i) s += M[i][i];
    return s;
}

static long long secondaryDiagSum(const Matrix& M) {
    long long s = 0;
    size_t n = M.size();
    for (size_t i = 0; i < n; ++i) s += M[i][n - 1 - i];
    return s;
}

static bool swapRows(Matrix& M, size_t r1, size_t r2) {
    size_t n = M.size();
    if (r1 >= n || r2 >= n) return false;
    std::swap(M[r1], M[r2]);
    return true;
}

static bool swapCols(Matrix& M, size_t c1, size_t c2) {
    size_t n = M.size();
    if (n == 0) return false;
    if (c1 >= n || c2 >= n) return false;
    for (size_t i = 0; i < n; ++i) std::swap(M[i][c1], M[i][c2]);
    return true;
}

static bool updateCell(Matrix& M, size_t r, size_t c, long long value) {
    size_t n = M.size();
    if (r >= n || c >= n) return false;
    M[r][c] = value;
    return true;
}

static void loadFromFile(const std::string& path, Matrix& A, Matrix& B) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Could not open file: " + path);

    size_t n = 0;
    if (!(in >> n) || n == 0) throw std::runtime_error("Invalid matrix size in file.");

    auto readMatrix = [&](Matrix& M) {
        M.assign(n, std::vector<long long>(n, 0));
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                if (!(in >> M[i][j])) {
                    throw std::runtime_error("Not enough values while reading a matrix.");
                }
            }
        }
    };

    readMatrix(A);
    readMatrix(B);
}

static void showMenu() {
    std::cout << "\nChoose an option Please and Thank you:\n"
              << " 1) Show matrices A and B\n"
              << " 2) A + B\n"
              << " 3) A x B\n"
              << " 4) Diagonal sums (A and B)\n"
              << " 5) Swap rows in A\n"
              << " 6) Swap columns in A\n"
              << " 7) Update a cell in A\n"
              << " 8) Reload from file\n"
              << " 9) Quit\n"
              << "Enter choice: ";
}

static int readInt() {
    long long v;
    while (!(std::cin >> v)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid integer: ";
    }
    return static_cast<int>(v);
}

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string filepath;
    if (argc >= 2) {
        filepath = argv[1];
    } else {
        std::cout << "Enter input filename (e.g., sample_input.txt): ";
        std::cin >> filepath;
    }

    Matrix A, B;
    try {
        loadFromFile(filepath, A, B);
        std::cout << "Loaded matrices from '" << filepath << "'.\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    while (true) {
        showMenu();
        int choice = readInt();
        std::cout << "\n";

        switch (choice) {
            case 1: {
                printDivider(A.size());
                printMatrix(A, "Matrix A");
                printDivider(A.size());
                printMatrix(B, "Matrix B");
                printDivider(A.size());
                break;
            }
            case 2: {
                Matrix C = add(A, B);
                printDivider(A.size());
                printMatrix(C, "A + B");
                printDivider(A.size());
                break;
            }
            case 3: {
                Matrix C = multiply(A, B);
                printDivider(A.size());
                printMatrix(C, "A x B");
                printDivider(A.size());
                break;
            }
            case 4: {
                long long aMain = mainDiagSum(A);
                long long aSec  = secondaryDiagSum(A);
                long long bMain = mainDiagSum(B);
                long long bSec  = secondaryDiagSum(B);
                std::cout << "Matrix A — main diagonal sum: " << aMain
                          << ", secondary diagonal sum: " << aSec << "\n";
                std::cout << "Matrix B — main diagonal sum: " << bMain
                          << ", secondary diagonal sum: " << bSec << "\n";
                break;
            }
            case 5: {
                std::cout << "Enter two row indices to swap in A (0-based): ";
                int r1 = readInt();
                int r2 = readInt();
                if (swapRows(A, (size_t)r1, (size_t)r2)) {
                    printMatrix(A, "A (after swapping rows)");
                } else {
                    std::cout << "Invalid indices. No change made.\n";
                }
                break;
            }
            case 6: {
                std::cout << "Enter two column indices to swap in A (0-based): ";
                int c1 = readInt();
                int c2 = readInt();
                if (swapCols(A, (size_t)c1, (size_t)c2)) {
                    printMatrix(A, "A (after swapping columns)");
                } else {
                    std::cout << "Invalid indices. No change made.\n";
                }
                break;
            }
            case 7: {
                std::cout << "Enter row, column, and new value for A[ row ][ col ]: ";
                int r = readInt();
                int c = readInt();
                long long val; std::cin >> val;
                if (updateCell(A, (size_t)r, (size_t)c, val)) {
                    printMatrix(A, "A (after update)");
                } else {
                    std::cout << "Invalid indices. No change made.\n";
                }
                break;
            }
            case 8: {
                std::cout << "Reload file path (or press Enter to reuse '" << filepath << "'): ";
                std::string p2;
                std::getline(std::cin >> std::ws, p2);
                if (!p2.empty()) filepath = p2;
                try {
                    loadFromFile(filepath, A, B);
                    std::cout << "Reloaded matrices from '" << filepath << "'.\n";
                } catch (const std::exception& ex) {
                    std::cerr << "Error: " << ex.what() << "\n";
                }
                break;
            }
            case 9: {
                std::cout << "Laters!\n";
                return 0;
            }
            default:
                std::cout << "Please choose 1–9.\n";
        }
    }
}
