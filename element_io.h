#pragma once
#include <string>
#include "Complex.h"
#include "Matrix.h"

bool isValidFloatString(const std::string& s);
bool paresElement(const std::string& input, Complex& out);

std::string formatNumber(float value);
std::string formatComplex(const Complex& c);
std::string matrixToString(const Matrix& mat);