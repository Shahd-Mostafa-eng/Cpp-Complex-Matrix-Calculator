#include <iostream>
#include "Matrix.h"
#include "Parser.h"

using namespace std;

int main() {
    Matrix m;

    // اختبار 1: مصفوفة صحيحة (مع مسافات زيادة عشان نجرب trim)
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

    return 0;
}