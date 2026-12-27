#include "Complex.h"
#include "Matrix.h"
#include "Elimination.h"
#include "MatrixOps.h"




 bool multiplyMatrices(const Matrix& A, const Matrix& B, Matrix& result) {
    int rA = A.getRows();
    int cA = A.getCols();
    int rB = B.getRows();
    int cB = B.getCols();

    if (rA <= 0 || cA <= 0 || rB <= 0 || cB <= 0 || cA != rB) {
        return false;
    }
    if (rA > 100 || cB > 100) {
        return false;
    }

    result.resize(rA, cB);

    for (int i = 0; i < rA; i++) {
        for (int j = 0; j < cB; j++) {
            Complex sum(0.0f, 0.0f);
            for (int k = 0; k < cA; k++) {
                Complex prod = A.get(i, k).multiply(B.get(k, j));
                sum = sum.add(prod);
            }
            result.set(i, j, sum);
        }
    }
    return true;
}

 bool powerMatrix(const Matrix& A, int exp, Matrix& result) {
    if (!A.isSquare() || exp <= 0) {
        return false;
    }

    int n = A.getRows();
    if (n > 100) {
        return false;
    }

    result.resize(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result.set(i, j, A.get(i, j));
        }
    }

    for (int step = 1; step < exp; step++) {
        Matrix temp;
        if (!multiplyMatrices(result, A, temp)) {
            return false;
        }
        result = temp;
    }
    return true;
}

 bool divideMatrices(const Matrix& A, const Matrix& B, Matrix& result) {
    if (!B.isSquare()) {
        return false;
    }
    if (A.getCols() != B.getRows() || A.getRows() <= 0 || B.getCols() <= 0) {
        return false;
    }

    Matrix invB;
    if (!inverseMatrix(B, invB)) {
        return false;
    }

    return multiplyMatrices(A, invB, result);
}
