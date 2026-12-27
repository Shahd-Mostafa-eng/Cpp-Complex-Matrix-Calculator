#pragma once
#include "Matrix.h"

// Determinant (square matrices only)
bool determinant(const Matrix& a, Complex& result);

// Inverse (square and non-singular matrices only)
bool inverseMatrix(const Matrix& a, Matrix& result);
