#include <iostream>
#include "Complex.h"
#include "Matrix.h"
#include "BasicOps.h"
using namespace std;

int main() {
    Matrix A, B, sumOut, diffOut, transOut;
    A.resize(2, 2);
    B.resize(2, 2);

    A.set(0, 0, Complex(1, 2)); A.set(0, 1, Complex(3, 0));
    A.set(1, 0, Complex(0, -1)); A.set(1, 1, Complex(2, 1));

    B.set(0, 0, Complex(2, -1)); B.set(0, 1, Complex(1, 4));
    B.set(1, 0, Complex(3, 1)); B.set(1, 1, Complex(-2, 0));

    cout << "add ok: " << addMatrix(A, B, sumOut) << "\n";
    cout << "sum matrix:\n";
    for (int i = 0; i < sumOut.getRows(); i++) {
        for (int j = 0; j < sumOut.getCols(); j++) {
            Complex val = sumOut.get(i, j);
            cout << val.real() << (val.imag() >= 0 ? "+" : "") << val.imag() << "i ";
        }
        cout << "\n";
    }

    cout << "sub ok: " << subtractMatrix(A, B, diffOut) << "\n";
    cout << "diff matrix:\n";
    for (int i = 0; i < diffOut.getRows(); i++) {
        for (int j = 0; j < diffOut.getCols(); j++) {
            Complex val = diffOut.get(i, j);
            cout << val.real() << (val.imag() >= 0 ? "+" : "") << val.imag() << "i ";
        }
        cout << "\n";
    }

    cout << "transpose ok: " << transposeMatrix(A, transOut) << "\n";
    cout << "trans dims: " << transOut.getRows() << "x" << transOut.getCols() << "\n";
    for (int i = 0; i < transOut.getRows(); i++) {
        for (int j = 0; j < transOut.getCols(); j++) {
            Complex val = transOut.get(i, j);
            cout << val.real() << (val.imag() >= 0 ? "+" : "") << val.imag() << "i ";
        }
        cout << "\n";
    }

    Matrix rect, rectTrans;
    rect.resize(2, 3);
    rect.set(0, 0, Complex(1, 1)); rect.set(0, 1, Complex(2, 0)); rect.set(0, 2, Complex(3, -1));
    rect.set(1, 0, Complex(0, 2)); rect.set(1, 1, Complex(-1, 1)); rect.set(1, 2, Complex(4, 0));

    cout << "rect transpose ok: " << transposeMatrix(rect, rectTrans) << "\n";
    cout << "rect trans dims: " << rectTrans.getRows() << "x" << rectTrans.getCols() << "\n";
    for (int i = 0; i < rectTrans.getRows(); i++) {
        for (int j = 0; j < rectTrans.getCols(); j++) {
            Complex val = rectTrans.get(i, j);
            cout << val.real() << (val.imag() >= 0 ? "+" : "") << val.imag() << "i ";
        }
        cout << "\n";
    }

    Matrix diffSize, mismatchOut;
    diffSize.resize(3, 2);
    cout << "mismatch add (expect 0): " << addMatrix(A, diffSize, mismatchOut) << "\n";
    cout << "mismatch sub (expect 0): " << subtractMatrix(A, diffSize, mismatchOut) << "\n";

    return 0;
}
