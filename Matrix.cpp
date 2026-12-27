#include "Matrix.h"

// تهيئة المصفوفة بحجم 0
Matrix::Matrix() {
    rows = 0;
    cols = 0;
}

// تغيير حجم المصفوفة
void Matrix::resize(int r, int c) {
    if (r >= 0 && r <= MAX_SIZE && c >= 0 && c <= MAX_SIZE) {
        rows = r;
        cols = c;
    }
}

// دوال إرجاع عدد الصفوف والأعمدة
int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

// تخزين عنصر في مكان معين
void Matrix::set(int r, int c, const Complex& val) {
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        data[r][c] = val;
    }
}

// قراءة عنصر من مكان معين
Complex Matrix::get(int r, int c) const {
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        return data[r][c];
    }
    return Complex(0.0f, 0.0f);
}

// التحقق إذا كانت المصفوفة مربعة
bool Matrix::isSquare() const {
    return (rows > 0 && rows == cols);
}