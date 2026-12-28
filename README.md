# Complex Matrix Calculator

A C++ console program that performs basic and advanced operations on matrices with real and complex numbers.

## Supported Operations
* `(+)` Addition
* `(-)` Subtraction
* `(*)` Multiplication
* `(/)` Division (`A * B^-1`)
* `(^)` Power (`A^n`)
* `(T)` Transpose
* `(D)` Determinant
* `(I)` Inverse

**Input example:** `[1+2i 3-i; 4 5i]`

## Design Diagram
![Matrix Calculator Design Diagram](<matrix_design_diagram (7).png>)


## Project Files
* `main.cpp` – takes user input, runs the selected operation, and prints the result.
* `Complex.h / Complex.cpp` – handles complex numbers and their math operations.
* `Matrix.h / Matrix.cpp` – stores the matrix data (up to 100x100) and size.
* `Parser.h / Parser.cpp` & `element_io.h / element_io.cpp` – reads, checks, and formats input/output.
* `BasicOps.h / BasicOps.cpp` – add, subtract, and transpose.
* `MatrixOps.h / MatrixOps.cpp` – multiply, power, and divide.
* `Elimination.h / Elimination.cpp` – determinant and inverse.
* `test_all.cpp` – test cases for the project.

## Testing & GitHub Copilot
We tested the project using `test_all.cpp` in Visual Studio and got **99/99 passed**.

We used **GitHub Copilot** to review our tests and add 5 extra edge-case tests for complex matrices (lines 205–209):
* Complex determinant with row swap
* Non-diagonal complex inverse
* Upper-triangular complex power
* Rectangular complex multiplication with cancellation
* Division by a non-diagonal complex matrix

Running those new tests helped us catch a bug in complex inversion and division (it was **91/99** at first). After updating `Elimination.cpp` with the fix, all **99 tests passed**.
