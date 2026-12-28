# Cpp-Complex-Matrix-Calculator

## Deliverable 2 - Distribution of the Work

| Student Name | Student ID | Files | Classes / Functions Written |
|---|---|---|---|
| Shahd Mostafa Zenhom | 2500304 | Complex | Class: `Complex`, `parseComplex` |
| Habiba Morsy Mohamed | 2500728 | MatrixOps.h | `multiplyMatrices`, `powerMatrix`, `divideMatrices` |
| Sarah Gamal Talat | 2500299 | Elimination.h | `determinant()`, `inverse()` |
| Haya Ahmed Yousry | 2501377 | BasicOps | `addMatrix`, `subtractMatrix`, `transposeMatrix` |
| Samaa Mohamed Naguib | 2500293 | element_io | `parseElement`, `formatNumber`, `formatComplex`, `matrixToString` |
| Alaa Sami Fayg Abu Sabet | 2400095 | Matrix, Parser | `Matrix()`, `resize`, `getRows`, `getCols`, `set`, `get`, `isSquare`, `trim`, `parseMatrix` |

---

## Design Diagram

```mermaid
flowchart TD
    %% Main Flow
    Main["main()\n1. Read Matrix input\n2. Call parseMatrix()\n3. Choose Operation\n4. Display Result via matrixToString()"]

    %% Classes
    ComplexClass["class Complex\n----------------\n- private: re, im (float/double)\n----------------\n+ public: Complex(), real(), imag()\n+ parseComplex(string)"]
    MatrixClass["class Matrix\n----------------\n- private: rows, cols, data[100][100]\n----------------\n+ public: Matrix()\n+ resize(int r, int c) : void\n+ getRows() : int\n+ getCols() : int\n+ set(int r, int c, const Complex& val) : void\n+ get(int r, int c) : Complex\n+ isSquare() : bool"]

    %% Parser & IO
    ParserMod["Parser (Parser.h / .cpp)\n----------------\n+ trim(string s) : string\n+ parseMatrix(string rawInput, Matrix& mat) : bool"]
    ElementIO["element_io (element_io.h / .cpp)\n----------------\n+ parseElement(string, Complex&) : bool\n+ formatNumber(...)\n+ formatComplex(...)\n+ matrixToString(...)"]

    %% Operations
    BasicOps["BasicOps\n----------------\n+ addMatrix(...)\n+ subtractMatrix(...)\n+ transposeMatrix(...)"]
    MatrixOps["MatrixOps.h\n----------------\n+ multiplyMatrices(...)\n+ powerMatrix(...)\n+ divideMatrices(...)"]
    Elimination["Elimination.h\n----------------\n+ determinant(...)\n+ inverse(...)"]

    %% Relationships / Calls
    Main --> ParserMod
    Main --> BasicOps
    Main --> MatrixOps
    Main --> Elimination
    Main --> ElementIO

    ParserMod --> ElementIO
    ParserMod --> MatrixClass
    ElementIO --> ComplexClass
    MatrixClass --> ComplexClass

    BasicOps --> MatrixClass
    MatrixOps --> MatrixClass
    MatrixOps --> Elimination
    Elimination --> MatrixClass
  
