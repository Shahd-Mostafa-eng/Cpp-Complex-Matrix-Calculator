#include "Complex.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    float r1, i1, r2, i2;

    cout << "Enter first complex number (real imag): ";
    cin >> r1 >> i1;

    cout << "Enter second complex number (real imag): ";
    cin >> r2 >> i2;

    Complex a(r1, i1);
    Complex b(r2, i2);

    Complex sum = a.add(b);
    Complex diff = a.subtract(b);
    Complex prod = a.multiply(b);
    Complex quot = a.divide(b);

    cout << "\nSum:  " << sum.real() << " + " << sum.imag() << "i" << endl;
    cout << "Diff: " << diff.real() << " + " << diff.imag() << "i" << endl;
    cout << "Prod: " << prod.real() << " + " << prod.imag() << "i" << endl;

    if (quot.isFinite()) {
        cout << "Quot: " << quot.real() << " + " << quot.imag() << "i" << endl;
    }
    else {
        cout << "Quot: Error (cannot divide by zero)" << endl;
    }

    cout << "Magnitude of a: " << a.magnitude() << endl;
    cout << "Is a finite? " << (a.isFinite() ? "Yes" : "No") << endl;

    // Test parseComplex
    string input;
    Complex parsed;
    cout << "\nEnter a complex string to parse (e.g. 3+4i, -2j, 5): ";
    cin >> input;

    if (parseComplex(input, parsed)) {
        cout << "Parsed: " << parsed.real() << " + " << parsed.imag() << "i" << endl;
    }
    else {
        cout << "Invalid complex string!" << endl;
    }

    return 0;
}
