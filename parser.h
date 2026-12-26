#pragma once
#include <string>
#include <sstream>
#include "Matrix.h"

using namespace std;

// دالة بتشيل المسافات الفاضية من أول وآخر النص
inline string trim(string s) {
    int start = 0;
    while (start < s.length() && s[start] == ' ') {
        start++;
    }

    int end = s.length() - 1;
    while (end >= start && s[end] == ' ') {
        end--;
    }

    return s.substr(start, end - start + 1);
}

// دالة مؤقتة بتحول نص لرقم عادي عشان نجرب كودنا الآن
inline bool tempParseElement(string token, Complex& out) {
    if (token == "") return false;

    stringstream ss(token);
    float val;
    if (!(ss >> val)) {
        return false; // النص ده مش رقم
    }

    char extra;
    if (ss >> extra) {
        return false; // في حروف زيادة بعد الرقم زي 12abc
    }

    out = Complex(val, 0.0f);
    return true;
}

// الدالة الأساسية اللي بتحول النص لمصفوفة
inline bool parseMatrix(string rawInput, Matrix& mat) {
    string s = trim(rawInput);

    // لازم تبدأ بـ [ وتنتهي بـ ]
    if (s.length() < 2 || s[0] != '[' || s[s.length() - 1] != ']') {
        return false;
    }

    // نشيل القوسين من البداية والنهاية
    string content = trim(s.substr(1, s.length() - 2));
    if (content == "") return false;

    int row = 0;
    int col = 0;
    int expectedCols = -1; // عدد الأعمدة في أول صف
    string token = "";     // لتجميع حروف الرقم الواحد

    // بنمشي على النص حرف حرف، وبنعتبر النهاية كأنها ';' عشان نحفظ آخر صف
    for (int i = 0; i <= content.length(); i++) {
        char ch = (i < content.length()) ? content[i] : ';';

        if (ch == ' ' || ch == ';') {
            if (token != "") {
                if (row >= 100 || col >= 100) return false;

                Complex num;
                if (!tempParseElement(token, num)) {
                    return false;
                }

                mat.set(row, col, num);
                col++;
                token = "";
            }

            if (ch == ';') {
                if (col == 0) return false; // صف فاضي

                if (expectedCols == -1) {
                    expectedCols = col; // نحفظ عدد أعمدة أول صف
                } else if (col != expectedCols) {
                    return false; // عدد الأعمدة مش متساوي
                }

                row++;
                col = 0;
            }
        } else {
            token += ch;
        }
    }

    if (row == 0 || expectedCols <= 0) return false;

    mat.resize(row, expectedCols);
    return true;
}