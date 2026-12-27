#include <iostream>
#include <string>
#include <cstdlib>
#include "Matrix.h"
#include "Parser.h"
#include "element_io.h"
#include "BasicOps.h"
#include "MatrixOps.h"
#include "Elimination.h"
using namespace std;

Matrix a, b, result;

bool readLine(string& line) {
    if (!getline(cin, line)) return false;
    if (!line.empty() && line[line.length() - 1] == '\r') line.erase(line.length() - 1);
    line = trim(line);
    return true;
}

bool readMatrix(Matrix& m) {
    string line;
    return readLine(line) && parseMatrix(line, m);
}

bool readPower(int& power) {
    string line;
    if (!readLine(line) || line.empty() || line.length() > 6) return false;

    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] < '0' || line[i] > '9') return false;
    }

    power = atoi(line.c_str());
    return power > 0;
}

int printError() {
    cout << "ERROR" << endl;
    return 0;
}

int main() {
    if (!readMatrix(a)) return printError();

    string op;
    if (!readLine(op) || op.length() != 1) return printError();

    bool ok = false;
    int power = 0;
    Complex det;

    switch (op[0]) {
    case '+':
        ok = readMatrix(b) && addMatrix(a, b, result);
        break;
    case '-':
        ok = readMatrix(b) && subtractMatrix(a, b, result);
        break;
    case '*':
        ok = readMatrix(b) && multiplyMatrices(a, b, result);
        break;
    case '/':
        ok = readMatrix(b) && divideMatrices(a, b, result);
        break;
    case '^':
        ok = readPower(power) && powerMatrix(a, power, result);
        break;
    case 'T':
        ok = transposeMatrix(a, result);
        break;
    case 'I':
        ok = inverseMatrix(a, result);
        break;
    case 'D':
        ok = determinant(a, det);
        break;
    }

    if (!ok) return printError();

    if (op[0] == 'D') cout << formatComplex(det) << endl;
    else cout << matrixToString(result) << endl;

    return 0;
}
