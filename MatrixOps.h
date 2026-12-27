#pragma once

class Matrix;

bool multiplyMatrices(const Matrix& A, const Matrix& B, Matrix& result);
bool powerMatrix(const Matrix& A, int exp, Matrix& result);
bool divideMatrices(const Matrix& A, const Matrix& B, Matrix& result);
