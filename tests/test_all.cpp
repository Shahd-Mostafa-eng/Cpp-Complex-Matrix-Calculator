#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// Include the project without using its main as the test main
#define main programMain
#include "main.cpp"
#undef main

int passed = 0;
int total = 0;

// Run the program with the given input
string runProgram(const string& input) {
    istringstream in(input);
    ostringstream out;
    streambuf* oldIn = cin.rdbuf(in.rdbuf());
    streambuf* oldOut = cout.rdbuf(out.rdbuf());
    ios::iostate oldState = cin.rdstate();
    ios::iostate oldOutState = cout.rdstate();

    cin.clear();
    programMain();

    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    cin.clear(oldState);
    cout.clear(oldOutState);
    return out.str();
}

// Keep the output short when printing test results
string show(const string& text) {
    string line;
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] != '\n') line += text[i];
        else if (i + 1 < (int)text.length()) line += "  |  ";
    }
    if (line.length() > 70) line = line.substr(0, 70) + "...";
    return line;
}

// Print the result of a test
void report(const string& name, const string& input, const string& expected, const string& actual, bool ok) {
    total++;
    if (ok) passed++;
    cout << total << ") " << name << endl;
    cout << "   Input:    " << show(input) << endl;
    cout << "   Expected: " << show(expected) << endl;
    cout << "   Actual:   " << show(actual) << endl;
    cout << "   " << (ok ? "PASS" : "FAIL") << endl;
}

// Test the program output
void test(const string& name, const string& input, const string& expected) {
    string actual = runProgram(input);
    // A single final newline is accepted; other whitespace is not.
    bool ok = (actual == expected || actual == expected + "\n");
    report(name, input, expected, actual, ok);
}

// Create an identity matrix
string makeIdentity(int n) {
    string s = "[";
    for (int i = 0; i < n; i++) {
        if (i > 0) s += ";";
        for (int j = 0; j < n; j++) {
            if (j > 0) s += " ";
            s += (i == j) ? "1" : "0";
        }
    }
    return s + "]";
}

// Create a row of ones
string row(int n) {
    string s = "[1";
    for (int i = 1; i < n; i++) s += " 1";
    return s + "]";
}

int main() {
    // Addition
    test("+ 2x2", "[1 2;3 4]\n+\n[5 6;7 8]", "[6 8;10 12]");
    test("+ 3x3 decimal and negative",
        "[1 -2.5 3;4 5.25 6;7 8 9.12]\n+\n[3 4.2 10.2;12 -1 0;67 2 13]",
        "[4 1.7 13.2;16 4.25 6;74 10 22.12]");
    test("+ complex", "[1+2i -i]\n+\n[1-2i i]", "[2 0]");
    test("+ different sizes", "[1 2]\n+\n[1 2 3]", "ERROR");
    test("+ wrong format", "[1 2;3 4\n+\n[1 2;3 4]", "ERROR");

    // Subtraction
    test("- 2x2", "[5 5;5 5]\n-\n[1 2;3 4]", "[4 3;2 1]");
    test("- matrix from itself", "[1.5 -2;3 4]\n-\n[1.5 -2;3 4]", "[0 0;0 0]");
    test("- complex", "[3+4i 1]\n-\n[1+i i]", "[2+3i 1-i]");
    test("- different sizes", "[1 2]\n-\n[1;2]", "ERROR");
    test("- incomplete matrix", "[1 2;3\n-\n[1 2;3 4]", "ERROR");

    // Multiplication
    test("* 2x2", "[1 2;3 4]\n*\n[5 6;7 8]", "[19 22;43 50]");
    test("* 2x3 by 3x2", "[1 2 3;4 5 6]\n*\n[7 8;9 10;11 12]", "[58 64;139 154]");
    test("* complex", "[1+i 2]\n*\n[1-i;i]", "[2+2i]");
    test("* wrong sizes", "[1 -2.5 3;4 5.25 6;7 8 9.12]\n*\n[3 4.2 10.2;12 -1 0]", "ERROR");
    test("* wrong element", "[1 a]\n*\n[1;2]", "ERROR");

    // Division
    test("/ 2x2", "[1 2;3 4]\n/\n[2 0;0 2]", "[0.5 1;1.5 2]");
    test("/ matrix by itself", "[1 2;3 4]\n/\n[1 2;3 4]", "[1 0;0 1]");
    test("/ complex", "[1 2;3 4]\n/\n[i 0;0 i]", "[-i -2i;-3i -4i]");
    test("/ wrong sizes", "[1 2;3 4]\n/\n[1]", "ERROR");
    test("/ singular second matrix", "[1 2;3 4]\n/\n[1 2;2 4]", "ERROR");

    // Power
    test("^ 1", "[1 2;3 4]\n^\n1", "[1 2;3 4]");
    test("^ 2", "[1 -2.5;4 5.2]\n^\n2", "[-9 -15.5;24.8 17.04]");
    test("^ complex", "[i 1;0 i]\n^\n2", "[-1 2i;0 -1]");
    test("^ zero", "[1 2;3 4]\n^\n0", "ERROR");
    test("^ non square", "[1 2]\n^\n2", "ERROR");

    // Transpose
    test("T 2x2", "[1 -2.5;4 5.2]\nT", "[1 4;-2.5 5.2]");
    test("T 2x3", "[1 2 3;4 5 6]\nT", "[1 4;2 5;3 6]");
    test("T complex", "[1+i 2;3 4-i]\nT", "[1+i 3;2 4-i]");
    test("T missing bracket", "1 2;3 4]\nT", "ERROR");
    test("T missing value", "[1 2 3;4 5]\nT", "ERROR");

    // Determinant
    test("D 2x2", "[1 -2.5;4 5.2]\nD", "15.2");
    test("D 3x3", "[2 1 1;1 3 2;1 0 0]\nD", "-1");
    test("D complex", "[i 1;1 i]\nD", "-2");
    test("D non square", "[1 -2.5 10;4 5.2 12]\nD", "ERROR");
    test("D wrong format", "[1 2;3 x]\nD", "ERROR");

    // Inverse
    test("I 2x2", "[1 -2.5;4 5.2]\nI", "[0.3421 0.1645;-0.2632 0.0658]");
    test("I 3x3", "[2 1 1;1 3 2;1 0 0]\nI", "[0 0 1;-2 1 3;3 -1 -5]");
    test("I complex", "[i 0;0 2]\nI", "[-i 0;0 0.5]");
    test("I singular", "[1 2;2 4]\nI", "ERROR");
    test("I non square", "[1 2]\nI", "ERROR");

    // Matrix input
    test("negative numbers", "[-2.5 -1]\nT", "[-2.5;-1]");
    test("decimal numbers", "[0.1 0.2]\n+\n[0.2 0.3]", "[0.3 0.5]");
    test("imaginary numbers", "[i -i 2.5i]\nT", "[i;-i;2.5i]");
    test("determinant of singular matrix", "[1 2 3;4 5 6;7 8 9]\nD", "0");
    test("empty matrix", "[]\nT", "ERROR");
    test("empty last row", "[1 2;3 4;]\nT", "ERROR");
    test("comma between values", "[1,2]\nT", "ERROR");
    test("extra bracket", "[1 2]]\nT", "ERROR");
    test("extra value after matrix", "[1 2] 3\nT", "ERROR");
    test("wrong second matrix", "[1 2]\n+\n[1 x]", "ERROR");

    // Operator and missing input
    test("unknown operator", "[1 2]\nX", "ERROR");
    test("two operators", "[1 2]\n++", "ERROR");
    test("missing operator", "[1 2]", "ERROR");
    test("missing second matrix", "[1 2]\n*", "ERROR");
    test("missing power", "[1 2;3 4]\n^", "ERROR");
    test("power not integer", "[1 2;3 4]\n^\n2.5", "ERROR");
    test("power negative", "[1 2;3 4]\n^\n-1", "ERROR");
    test("power not a number", "[1 2;3 4]\n^\nabc", "ERROR");
    test("empty input", "", "ERROR");

    // Matrix size
    test("T 100x100", makeIdentity(100) + "\nT", makeIdentity(100));
    test("* 100x100", makeIdentity(100) + "\n*\n" + makeIdentity(100), makeIdentity(100));
    test("D 100x100", makeIdentity(100) + "\nD", "1");
    test("101 columns", row(101) + "\nT", "ERROR");

    // Additional PDF requirements: 1x1, rectangular, complex, and bounds.
    test("+ 1x1", "[2]\n+\n[-3]", "[-1]");
    test("+ rectangular", "[1 2 3;4 5 6]\n+\n[6 5 4;3 2 1]", "[7 7 7;7 7 7]");
    test("+ unequal rows", "[1 2;3]\n+\n[1 2;3 4]", "ERROR");
    test("- 1x1", "[2]\n-\n[5]", "[-3]");
    test("- rectangular", "[1 2 3;4 5 6]\n-\n[1 1 1;1 1 1]", "[0 1 2;3 4 5]");
    test("- missing second matrix", "[1]\n-", "ERROR");
    test("* 1x1", "[3]\n*\n[-2]", "[-6]");
    test("* rectangular 1x3 by 3x1", "[1 2 3]\n*\n[4;5;6]", "[32]");
    test("* missing second matrix", "[1]\n*", "ERROR");
    test("/ 1x1", "[6]\n/\n[2]", "[3]");
    test("/ rectangular numerator", "[2 4;6 8;10 12]\n/\n[2 0;0 2]", "[1 2;3 4;5 6]");
    test("/ non square divisor", "[1 2]\n/\n[1 2 3;4 5 6]", "ERROR");
    test("^ 3", "[1 1;0 1]\n^\n3", "[1 3;0 1]");
    test("^ 1x1", "[-2]\n^\n3", "[-8]");
    test("^ missing exponent", "[1]\n^", "ERROR");
    test("T 1x1", "[3]\nT", "[3]");
    test("T column vector", "[1;2;3]\nT", "[1 2 3]");
    test("T 101 columns", row(101) + "\nT", "ERROR");
    test("D 1x1", "[7]\nD", "7");
    test("D triangular", "[2 1 0;0 3 4;0 0 -2]\nD", "-12");
    test("D malformed matrix", "[1 2;3]\nD", "ERROR");
    test("I identity", "[1 0;0 1]\nI", "[1 0;0 1]");
    test("I diagonal", "[2 0;0 4]\nI", "[0.5 0;0 0.25]");
    test("I malformed matrix", "[1 2;3]\nI", "ERROR");
    test("101 rows", makeIdentity(101) + "\nT", "ERROR");
    test("zero power", "[1]\n^\n0", "ERROR");
    test("fractional power", "[1]\n^\n1.5", "ERROR");
    test("missing opening bracket", "1 2]\nT", "ERROR");
    test("missing closing bracket", "[1 2\nT", "ERROR");
    test("empty middle row", "[1 2;;3 4]\nT", "ERROR");
    test("invalid complex token", "[1+xi]\nT", "ERROR");

    // Additional complex matrix edge cases
    test("D complex with row swap", "[0 1+i;2-i 3]\nD", "-3-i");
    test("I complex non-diagonal", "[i 1;1 i]\nI", "[-0.5i 0.5;0.5 -0.5i]");
    test("^ complex upper triangular", "[i 1;0 i]\n^\n3", "[-i -3;0 -i]");
    test("* complex rectangular cancellation", "[1+i 2-i]\n*\n[1-i;2+i]", "[7]");
    test("/ complex non-diagonal divisor", "[1+i 2;3-i 4i]\n/\n[i 1;0 i]", "[1-i 1-i;-1-3i 7-i]");

    cout << "Summary: " << passed << " / " << total << " passed" << endl;
    return passed == total ? 0 : 1;
}
