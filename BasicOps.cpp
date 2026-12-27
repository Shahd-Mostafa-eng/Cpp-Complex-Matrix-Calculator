#include "BasicOps.h"

bool addMatrix(const Matrix& A, const Matrix& B, Matrix& out) {
    int rows = A.getRows();
    int cols = A.getCols();

    if (rows <= 0 || cols <= 0) {
        return false;
    }
    if (rows != B.getRows() || cols != B.getCols()) {
        return false;
    }

    out.resize(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Complex sum = A.get(i, j).add(B.get(i, j));
            out.set(i, j, sum);
        }
    }
    return true;
}

bool subtractMatrix(const Matrix& A, const Matrix& B, Matrix& out) {
    int rows = A.getRows();
    int cols = A.getCols();

    if (rows <= 0 || cols <= 0) {
        return false;
    }
    if (rows != B.getRows() || cols != B.getCols()) {
        return false;
    }

    out.resize(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Complex diff = A.get(i, j).subtract(B.get(i, j));
            out.set(i, j, diff);
        }
    }
    return true;
}

bool transposeMatrix(const Matrix& A, Matrix& out) {
    int rows = A.getRows();
    int cols = A.getCols();

    if (rows <= 0 || cols <= 0) {
        return false;
    }

    Matrix temp;
    temp.resize(cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            temp.set(j, i, A.get(i, j));
        }
    }
    out = temp;
    return true;
}