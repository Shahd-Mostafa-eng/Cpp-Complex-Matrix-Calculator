#pragma once
#include "Complex.h"
#include "Matrix.h"

bool addMatrix(const Matrix& A, const Matrix& B, Matrix& out);
bool subtractMatrix(const Matrix& A, const Matrix& B, Matrix& out);
bool transposeMatrix(const Matrix& A, Matrix& out);