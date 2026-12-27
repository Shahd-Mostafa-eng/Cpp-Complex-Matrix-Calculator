#pragma once
#include <cmath>

class Complex {
private:
    float Rm;
    float Im;

public:
    // Default Constructor
    Complex() : Rm(0.0f), Im(0.0f) {}

    // Overloaded Constructor
    Complex(float r, float i) : Rm(r), Im(i) {}

    // Getters (Accessors)
    float real() const { return Rm; }
    float imag() const { return Im; }

    // العمليات الأربع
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
        float r = (Rm * other.Rm + Im * other.Im) / denom;
        float i = (Im * other.Rm - Rm * other.Im) / denom;
        return Complex(r, i);
    }

    // المقياس (Magnitude)
    double magnitude() const {
        return std::sqrt(Rm * Rm + Im * Im);
    }

    // التأكد إن الرقم مش infinity أو NaN
    bool isFinite() const {
        return std::isfinite(Rm) && std::isfinite(Im);
    }
};