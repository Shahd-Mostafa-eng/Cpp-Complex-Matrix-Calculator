#include "Complex.h"
#include <cmath>
#include <sstream>

using namespace std;

// Default Constructor
Complex::Complex() : Rm(0.0f), Im(0.0f) {}

// Overloaded Constructor
Complex::Complex(float r, float i) : Rm(r), Im(i) {}

// Getters
float Complex::real() const {
    return Rm;
}

float Complex::imag() const {
    return Im;
}

// Arithmetic operations
Complex Complex::add(const Complex& other) const {
    return Complex(Rm + other.Rm, Im + other.Im);
}

Complex Complex::subtract(const Complex& other) const {
    return Complex(Rm - other.Rm, Im - other.Im);
}

Complex Complex::multiply(const Complex& other) const {
    float r = Rm * other.Rm - Im * other.Im;
    float i = Rm * other.Im + Im * other.Rm;
    return Complex(r, i);
}

Complex Complex::divide(const Complex& other) const {
    float denom = other.Rm * other.Rm + other.Im * other.Im;
    if (denom == 0.0f) {
        return Complex(NAN, NAN);
    }
    float r = (Rm * other.Rm + Im * other.Im) / denom;
    float i = (Im * other.Rm - Rm * other.Im) / denom;
    return Complex(r, i);
}

// Magnitude
double Complex::magnitude() const {
    return std::sqrt(Rm * Rm + Im * Im);
}

// Check if finite
bool Complex::isFinite() const {
    return std::isfinite(Rm) && std::isfinite(Im);
}

// Parse string token to Complex
bool parseComplex(string token, Complex& out) {
    if (token == "") return false;

    char lastChar = token[token.length() - 1];
    bool hasImagUnit = (lastChar == 'i' || lastChar == 'I' || lastChar == 'j' || lastChar == 'J');

    // Case 1: Real number only
    if (!hasImagUnit) {
        stringstream ss(token);
        float r;
        char extra;
        if (!(ss >> r) || (ss >> extra)) return false;
        out = Complex(r, 0.0f);
        return out.isFinite();
    }

    string body = token.substr(0, token.length() - 1);

    // Case 2: Just i, +i, or -i
    if (body == "" || body == "+") { out = Complex(0.0f, 1.0f); return true; }
    if (body == "-") { out = Complex(0.0f, -1.0f); return true; }

    // Find '+' or '-' separating real and imaginary parts
    int splitPos = -1;
    for (int k = 1; k < (int)body.length(); k++) {
        if (body[k] == '+' || body[k] == '-') {
            splitPos = k;
        }
    }

    // Case 3: Imaginary part only
    if (splitPos == -1) {
        stringstream ss(body);
        float im;
        char extra;
        if (!(ss >> im) || (ss >> extra)) return false;
        out = Complex(0.0f, im);
        return out.isFinite();
    }

    // Case 4: Both real and imaginary parts
    string realPart = body.substr(0, splitPos);
    string imagPart = body.substr(splitPos);

    stringstream ssR(realPart);
    float r;
    char extraR;
    if (!(ssR >> r) || (ssR >> extraR)) return false;

    float im;
    if (imagPart == "+") im = 1.0f;
    else if (imagPart == "-") im = -1.0f;
    else {
        stringstream ssI(imagPart);
        char extraI;
        if (!(ssI >> im) || (ssI >> extraI)) return false;
    }

    out = Complex(r, im);
    return out.isFinite();
}