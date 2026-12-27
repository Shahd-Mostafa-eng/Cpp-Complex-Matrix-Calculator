// Tests the class Complex with sample input.
#include <iostream>
#include <cmath>
#include "Complex.h"
using namespace std;

int main() {
    Complex a(3, 4);
    Complex b(1, -2);

    Complex sum = a.add(b);
    cout << "Expected sum: 4 + 2i" << endl;
    cout << "Actual sum:   " << sum.real() << " + " << sum.imag() << "i" << endl;
    if (fabs(sum.real() - 4) < 0.001 && fabs(sum.imag() - 2) < 0.001) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    Complex diff = a.subtract(b);
    cout << "\nExpected diff: 2 + 6i" << endl;
    cout << "Actual diff:   " << diff.real() << " + " << diff.imag() << "i" << endl;
    if (fabs(diff.real() - 2) < 0.001 && fabs(diff.imag() - 6) < 0.001) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    Complex prod = a.multiply(b);
    cout << "\nExpected prod: 11 + -2i" << endl;
    cout << "Actual prod:   " << prod.real() << " + " << prod.imag() << "i" << endl;
    if (fabs(prod.real() - 11) < 0.001 && fabs(prod.imag() - (-2)) < 0.001) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    Complex quot = a.divide(b);
    cout << "\nExpected quot: -1 + 2i" << endl;
    cout << "Actual quot:   " << quot.real() << " + " << quot.imag() << "i" << endl;
    if (fabs(quot.real() - (-1)) < 0.001 && fabs(quot.imag() - 2) < 0.001) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    float mag = a.magnitude();
    cout << "\nExpected magnitude: 5" << endl;
    cout << "Actual magnitude:   " << mag << endl;
    if (fabs(mag - 5) < 0.001) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    Complex zero(0, 0);
    Complex bad = a.divide(zero);
    cout << "\nExpected divide by zero: Error" << endl;
    if (!bad.isFinite()) {
        cout << "Actual divide by zero:   Error" << endl;
        cout << "PASS" << endl;
    } else {
        cout << "Actual divide by zero:   " << bad.real() << " + " << bad.imag() << "i" << endl;
        cout << "FAIL" << endl;
    }

    return 0;
}
