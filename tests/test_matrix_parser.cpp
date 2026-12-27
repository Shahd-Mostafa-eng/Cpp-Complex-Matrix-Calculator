#include <iostream>
#include "Complex.h"
#include "Matrix.h"
#include "Parser.h"

using namespace std;

int main() {
    Matrix m;

    // اختبار 1: مصفوفة صحيحة
    string input1 = "  [1 -2.5 3; 4 5.25 6]  ";
    cout << "Test 1 (Valid matrix): ";
    if (parseMatrix(input1, m)) {
        cout << "PASS! Rows = " << m.getRows() << ", Cols = " << m.getCols() << endl;
        cout << "Element (0,1) = " << m.get(0, 1).real() << endl;
    } else {
        cout << "FAIL!" << endl;
    }

    // اختبار 2: مصفوفة غلط (عدد الأعمدة مش متساوي)
    string input2 = "[1 2 3; 4 5]";
    cout << "Test 2 (Invalid columns): ";
    if (!parseMatrix(input2, m)) {
        cout << "PASS! Detected ERROR correctly." << endl;
    } else {
        cout << "FAIL!" << endl;
    }

    // اختبار 3: مصفوفة غلط (بدون أقواس)
    string input3 = "1 2; 3 4";
    cout << "Test 3 (Missing brackets): ";
    if (!parseMatrix(input3, m)) {
        cout << "PASS! Detected ERROR correctly." << endl;
    } else {
        cout << "FAIL!" << endl;
    }

    // اختبار 4: مصفوفة فيها أرقام مركبة
    string input4 = "[1+2i -2.5; 4 -i]";
    cout << "Test 4 (Complex matrix): ";
    if (parseMatrix(input4, m)) {
        cout << "PASS! Element (0,0) = " << m.get(0, 0).real() << " + " << m.get(0, 0).imag() << "i" << endl;
        cout << "Element (1,1) = " << m.get(1, 1).real() << " + " << m.get(1, 1).imag() << "i" << endl;
    } else {
        cout << "FAIL!" << endl;
    }

    // اختبار 5: isSquare() لمصفوفة مش مربعة (2x3)
    Matrix rect;
    rect.resize(2, 3);
    cout << "Test 5 (isSquare - non-square 2x3): ";
    if (!rect.isSquare()) {
        cout << "PASS!" << endl;
    } else {
        cout << "FAIL!" << endl;
    }

    // اختبار 6: isSquare() لمصفوفة مربعة (2x2)
    Matrix sq;
    sq.resize(2, 2);
    cout << "Test 6 (isSquare - square 2x2): ";
    if (sq.isSquare()) {
        cout << "PASS!" << endl;
    } else {
        cout << "FAIL!" << endl;
    }

    // اختبار 7: اختبار مباشر لـ set() و get()
    Complex c(3.5f, -1.5f);
    sq.set(0, 1, c);
    Complex res = sq.get(0, 1);
    cout << "Test 7 (set & get): ";
    if (res.real() == 3.5f && res.imag() == -1.5f) {
        cout << "PASS! Got (" << res.real() << ", " << res.imag() << "i)" << endl;
    } else {
        cout << "FAIL!" << endl;
    }

    return 0;
}
