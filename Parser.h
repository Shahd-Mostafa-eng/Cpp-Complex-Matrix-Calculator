#pragma once
#include <string>
#include "Matrix.h"

// دالة بتشيل المسافات الفاضية من أول وآخر النص
std::string trim(std::string s);

// الدالة الأساسية اللي بتحول النص لمصفوفة
bool parseMatrix(std::string rawInput, Matrix& mat);
