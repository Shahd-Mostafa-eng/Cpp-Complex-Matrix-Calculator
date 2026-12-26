#pragma once
#include <cmath>
#include <string>
#include <sstream>

using namespace std;

class Complex {
private:
    float Rm;
    float Im;

public:
    // Default Constructor
    Complex() : Rm(0.0f), Im(0.0f) {}

    // Overloaded Constructor
    Complex(float r, float i) : Rm(r), Im(i) {}

    // Getters
    float real() const { return Rm; }
    float imag() const { return Im; }

    // Arithmetic operations
    Complex add(const Complex& other) const {
        return Complex(Rm + other.Rm, Im + other.Im);
    }

    Complex subtract(const Complex& other) const {
        return Complex(Rm - other.Rm, Im - other.Im);
    }

    Complex multiply(const Complex& other) const {
        float r = Rm * other.Rm - Im * other.Im;
        float i = Rm * other.Im + Im * other.Rm;
        return Complex(r, i);
    }

    Complex divide(const Complex& other) const {
        float denom = other.Rm * other.Rm + other.Im * other.Im;
        if (denom == 0.0f) {
            return Complex(NAN, NAN);
        }
        float r = (Rm * other.Rm + Im * other.Im) / denom;
        float i = (Im * other.Rm - Rm * other.Im) / denom;
        return Complex(r, i);
    }

    // Magnitude
    double magnitude() const {
        return std::sqrt(Rm * Rm + Im * Im);
    }

    // Check if finite
    bool isFinite() const {
        return std::isfinite(Rm) && std::isfinite(Im);
    }
};

// Convert string token to Complex (e.g., "3+4i", "-2.5", "4j", "-i")
inline bool parseComplex(string token, Complex& out) {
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