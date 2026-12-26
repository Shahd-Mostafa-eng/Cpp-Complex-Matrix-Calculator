#pragma once
#include <string>

class Complex {
private:
    float Rm;
    float Im;

public:
    // Constructors
    Complex();
    Complex(float r, float i);

    // Getters
    float real() const;
    float imag() const;

    // Arithmetic operations
    Complex add(const Complex& other) const;
    Complex subtract(const Complex& other) const;
    Complex multiply(const Complex& other) const;
    Complex divide(const Complex& other) const;

    // Magnitude & Validation
    double magnitude() const;
    bool isFinite() const;
};

// Convert string token to Complex (e.g., "3+4i", "-2.5", "4j", "-i")
bool parseComplex(std::string token, Complex& out);
