#include "Elimination.h"
#include <cmath>

namespace {

// Complex number in double precision
class Num {
private:
    double re;
    double im;

public:
    // Constructors
    Num() : re(0), im(0) {}
    Num(double r, double i) : re(r), im(i) {}

    // Getters
    double real() const { return re; }
    double imag() const { return im; }

    // Arithmetic operations
    Num subtract(const Num& other) const { return Num(re - other.re, im - other.im); }

    Num multiply(const Num& other) const {
        return Num(re * other.re - im * other.im, re * other.im + im * other.re);
    }

    Num divide(const Num& other) const {
        double den = other.re * other.re + other.im * other.im;
        return Num((re * other.re + im * other.im) / den,
                   (im * other.re - re * other.im) / den);
    }

    // Magnitude
    double magnitude() const { return std::sqrt(re * re + im * im); }
};

// Pivots smaller than this are treated as zero
const double SINGULAR_LIMIT = 1e-6;

// Gauss-Jordan elimination
bool gaussJordan(const Matrix& a, Num& det, Matrix& inv) {
    static Num w[MAX_SIZE][2 * MAX_SIZE];
static double scale[MAX_SIZE];
    int n = a.getRows();
    det = Num(1, 0);

    // Step 1: Build [A | I]
    for (int i = 0; i < n; i++) {
        scale[i] = 0;
        for (int j = 0; j < 2 * n; j++) w[i][j] = Num(0, 0);
        for (int j = 0; j < n; j++) {
            w[i][j] = Num(a.get(i, j).real(), a.get(i, j).imag());
            if (w[i][j].magnitude() > scale[i]) scale[i] = w[i][j].magnitude();
        }
        w[i][n + i] = Num(1, 0);
        if (scale[i] == 0) {
            det = Num(0, 0);
            return false;
        }
    }

    for (int k = 0; k < n; k++) {
        // Step 2: Choose the pivot row
        int p = k;
        for (int i = k + 1; i < n; i++)
            if (w[i][k].magnitude() / scale[i] > w[p][k].magnitude() / scale[p]) p = i;

        if (w[p][k].magnitude() / scale[p] < SINGULAR_LIMIT) {
            det = Num(0, 0);
            return false;
        }

        // Swap rows
        if (p != k) {
            for (int j = 0; j < 2 * n; j++) {
                Num temp = w[p][j];
                w[p][j] = w[k][j];
                w[k][j] = temp;
            }
            double tempScale = scale[p];
            scale[p] = scale[k];
            scale[k] = tempScale;
            det = det.multiply(Num(-1, 0));
        }

        // Step 3: Update the determinant
        Num pivot = w[k][k];
        det = det.multiply(pivot);

        // Step 4: Make the pivot equal to 1
        for (int j = 0; j < 2 * n; j++) w[k][j] = w[k][j].divide(pivot);

        // Step 5: Clear the rest of the column
        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            Num factor = w[i][k];
            for (int j = 0; j < 2 * n; j++)
                w[i][j] = w[i][j].subtract(factor.multiply(w[k][j]));
        }
    }

    // Step 6: Copy the inverse
    inv.resize(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inv.set(i, j, Complex(static_cast<float>(w[i][n + j].real()),
                                  static_cast<float>(w[i][n + j].imag())));
    return true;
}

}

// Determinant
bool determinant(const Matrix& a, Complex& result) {
    if (!a.isSquare()) return false;
    Num det;
    Matrix unused;
    gaussJordan(a, det, unused);
    result = Complex(static_cast<float>(det.real()), static_cast<float>(det.imag()));
    return true;
}

// Inverse
bool inverseMatrix(const Matrix& a, Matrix& result) {
    if (!a.isSquare()) return false;
    Num det;
    return gaussJordan(a, det, result);
}
