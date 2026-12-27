#include <iostream>
#include <string>
#include "../Parser.h"
#include "../element_io.h"
#include "../Elimination.h"
using namespace std;

// Print the expected result
void expect(const string& expected) {
    cout << "Expected: " << expected << "   Actual: ";
}

int main() {
    Matrix a, r;
    Complex d;

    // Test 1: Determinant and inverse
    parseMatrix("[1 -2.5;4 5.2]", a);
    determinant(a, d);
    expect("15.2");  cout << formatComplex(d);  cout << endl;
    inverseMatrix(a, r);
    expect("[0.3421 0.1645;-0.2632 0.0658]");  cout << matrixToString(r);  cout << endl;

    // Test 2: Singular matrix
    parseMatrix("[1 2 3;4 5 6;7 8 9]", a);
    determinant(a, d);
    expect("0");  cout << formatComplex(d);  cout << endl;
    expect("0");  cout << inverseMatrix(a, r);  cout << endl;
    return 0;
}
