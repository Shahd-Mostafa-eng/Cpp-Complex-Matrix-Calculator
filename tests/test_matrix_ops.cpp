#include <cmath>
#include <iostream>
#include "MatrixOps.h"
#include "Complex.h"
#include "Matrix.h"
#include "Elimination.h"

static bool nearFloat(float a, float b, float eps = 1e-3f) {
    return std::fabs(a - b) <= eps;
}

static bool nearComplex(const Complex& a, const Complex& b, float eps = 1e-3f) {
    return nearFloat(a.real(), b.real(), eps) && nearFloat(a.imag(), b.imag(), eps);
}

int main() {
    std::cout << std::boolalpha;

    int passed = 0;
    int total = 0;

    // 1) اختبار الضرب (2x2)
    Matrix A, B, res;
    A.resize(2, 2);
    B.resize(2, 2);
    A.set(0, 0, Complex(1.0f, 0.0f)); A.set(0, 1, Complex(2.0f, 0.0f));
    A.set(1, 0, Complex(3.0f, 0.0f)); A.set(1, 1, Complex(4.0f, 0.0f));

    B.set(0, 0, Complex(5.0f, 0.0f)); B.set(0, 1, Complex(6.0f, 0.0f));
    B.set(1, 0, Complex(7.0f, 0.0f)); B.set(1, 1, Complex(8.0f, 0.0f));

    total++;
    bool okMul = multiplyMatrices(A, B, res) &&
        nearComplex(res.get(0, 0), Complex(19.0f, 0.0f)) &&
        nearComplex(res.get(0, 1), Complex(22.0f, 0.0f)) &&
        nearComplex(res.get(1, 0), Complex(43.0f, 0.0f)) &&
        nearComplex(res.get(1, 1), Complex(50.0f, 0.0f));
    std::cout << "Test 1 (multiply 2x2): " << (okMul ? "PASS" : "FAIL") << "\n";
    if (okMul) passed++;

    // 2) اختبار الـ ERROR في الضرب
    Matrix badB;
    badB.resize(3, 2);
    total++;
    bool retMulErr = multiplyMatrices(A, badB, res);
    bool okMulErr = !retMulErr;
    std::cout << "Test 2 (multiply mismatch): returned " << retMulErr
        << (okMulErr ? " (ERROR)" : " (FAIL)") << "\n";
    if (okMulErr) passed++;

    // 3) اختبار الأس A^2
    Matrix pRes;
    total++;
    bool okPow = powerMatrix(A, 2, pRes) &&
        nearComplex(pRes.get(0, 0), Complex(7.0f, 0.0f)) &&
        nearComplex(pRes.get(0, 1), Complex(10.0f, 0.0f)) &&
        nearComplex(pRes.get(1, 0), Complex(15.0f, 0.0f)) &&
        nearComplex(pRes.get(1, 1), Complex(22.0f, 0.0f));
    std::cout << "Test 3 (power A^2): " << (okPow ? "PASS" : "FAIL") << "\n";
    if (okPow) passed++;

    // 4) اختبار الـ ERROR في الأس (exp = 0)
    total++;
    bool retPowErr1 = powerMatrix(A, 0, pRes);
    bool okPowErr1 = !retPowErr1;
    std::cout << "Test 4 (power exp=0): returned " << retPowErr1
        << (okPowErr1 ? " (ERROR)" : " (FAIL)") << "\n";
    if (okPowErr1) passed++;

    // 5) اختبار الـ ERROR في الأس (مصفوفة مش مربعة)
    total++;
    bool retPowErr2 = powerMatrix(badB, 2, pRes);
    bool okPowErr2 = !retPowErr2;
    std::cout << "Test 5 (power non-square): returned " << retPowErr2
        << (okPowErr2 ? " (ERROR)" : " (FAIL)") << "\n";
    if (okPowErr2) passed++;

    // 6) اختبار القسمة (A / A = I)
    Matrix divRes;
    total++;
    bool okDiv = divideMatrices(A, A, divRes) &&
        nearComplex(divRes.get(0, 0), Complex(1.0f, 0.0f)) &&
        nearComplex(divRes.get(0, 1), Complex(0.0f, 0.0f)) &&
        nearComplex(divRes.get(1, 0), Complex(0.0f, 0.0f)) &&
        nearComplex(divRes.get(1, 1), Complex(1.0f, 0.0f));
    std::cout << "Test 6 (divide A/A = I): " << (okDiv ? "PASS" : "FAIL") << "\n";
    if (okDiv) passed++;

    // 7) اختبار الضرب بأرقام مركبة (جزء تخيلي != 0)
    Matrix C1, C2, cRes;
    C1.resize(2, 2);
    C2.resize(2, 2);
    C1.set(0, 0, Complex(1.0f, 1.0f));  C1.set(0, 1, Complex(2.0f, 0.0f));
    C1.set(1, 0, Complex(0.0f, -1.0f)); C1.set(1, 1, Complex(3.0f, 2.0f));

    C2.set(0, 0, Complex(1.0f, -1.0f)); C2.set(0, 1, Complex(0.0f, 1.0f));
    C2.set(1, 0, Complex(2.0f, 1.0f));  C2.set(1, 1, Complex(1.0f, 0.0f));

    total++;
    bool okMulComplex = multiplyMatrices(C1, C2, cRes) &&
        nearComplex(cRes.get(0, 0), Complex(6.0f, 2.0f)) &&
        nearComplex(cRes.get(0, 1), Complex(1.0f, 1.0f)) &&
        nearComplex(cRes.get(1, 0), Complex(3.0f, 6.0f)) &&
        nearComplex(cRes.get(1, 1), Complex(4.0f, 2.0f));
    std::cout << "Test 7 (multiply complex 2x2): " << (okMulComplex ? "PASS" : "FAIL") << "\n";
    if (okMulComplex) passed++;

    // 8) اختبار الـ ERROR في الأس (أس سالب)
    total++;
    bool retPowNeg = powerMatrix(A, -2, pRes);
    bool okPowNeg = !retPowNeg;
    std::cout << "Test 8 (power negative exp): returned " << retPowNeg
        << (okPowNeg ? " (ERROR)" : " (FAIL)") << "\n";
    if (okPowNeg) passed++;

    // 9) اختبار الـ ERROR في القسمة (مصفوفة B غير مربعة)
    total++;
    bool retDivNonSq = divideMatrices(A, badB, divRes);
    bool okDivNonSq = !retDivNonSq;
    std::cout << "Test 9 (divide non-square B): returned " << retDivNonSq
        << (okDivNonSq ? " (ERROR)" : " (FAIL)") << "\n";
    if (okDivNonSq) passed++;

    // 10) اختبار الـ ERROR في القسمة (مصفوفة singular محددها = 0)
    Matrix sing;
    sing.resize(2, 2);
    sing.set(0, 0, Complex(1.0f, 0.0f)); sing.set(0, 1, Complex(2.0f, 0.0f));
    sing.set(1, 0, Complex(2.0f, 0.0f)); sing.set(1, 1, Complex(4.0f, 0.0f));
    total++;
    bool retDivSing = divideMatrices(A, sing, divRes);
    bool okDivSing = !retDivSing;
    std::cout << "Test 10 (divide singular B): returned " << retDivSing
        << (okDivSing ? " (ERROR)" : " (FAIL)") << "\n";
    if (okDivSing) passed++;

    std::cout << "Summary: " << passed << "/" << total << " passed\n";
    return (passed == total) ? 0 : 1;
}
