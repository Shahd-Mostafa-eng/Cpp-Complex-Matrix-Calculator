#pragma once
#include "Complex.h"

const int MAX_SIZE = 100;

class Matrix {
private:
    int rows;
    int cols;
    Complex data[MAX_SIZE][MAX_SIZE]; // مصفوفة ثنائية لتخزين الأرقام

public:
    Matrix();
    void resize(int r, int c);
    int getRows() const;
    int getCols() const;
    void set(int r, int c, const Complex& val);
    Complex get(int r, int c) const;
    bool isSquare() const;
};