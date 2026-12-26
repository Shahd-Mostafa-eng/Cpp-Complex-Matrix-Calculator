#pragma once
#include "Complex.h"

class Matrix {
private:
    int rows;
    int cols;
    Complex data[100][100]; // مصفوفة ثنائية لتخزين الأرقام

public:
    // تهيئة المصفوفة بحجم 0
    Matrix() {
        rows = 0;
        cols = 0;
    }

    // تغيير حجم المصفوفة
    void resize(int r, int c) {
        rows = r;
        cols = c;
    }

    // دوال إرجاع عدد الصفوف والأعمدة
    int getRows() const {
        return rows;
    }

    int getCols() const {
        return cols;
    }

    // هل المصفوفة مربعة؟
    bool isSquare() const {
        if (rows == cols && rows > 0) {
            return true;
        }
        return false;
    }

    // جلب عنصر من المصفوفة
    Complex get(int i, int j) const {
        return data[i][j];
    }

    // تعديل عنصر في المصفوفة
    void set(int i, int j, Complex v) {
        data[i][j] = v;
    }
};