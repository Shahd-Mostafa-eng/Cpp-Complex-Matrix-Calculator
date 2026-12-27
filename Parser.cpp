#include "Parser.h"
#include "element_io.h"
#include <string>

std::string trim(std::string s) {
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

bool parseMatrix(std::string rawInput, Matrix& mat) {
    std::string s = trim(rawInput);

    // لازم تبدأ بـ [ وتنتهي بـ ]
    if (s.length() < 2 || s[0] != '[' || s[s.length() - 1] != ']') {
        return false;
    }

    // نشيل القوسين من البداية والنهاية
    std::string content = trim(s.substr(1, s.length() - 2));
    if (content == "") return false;

    Complex temp[MAX_SIZE][MAX_SIZE]; // مصفوفة مؤقتة عشان ما نعدلش على mat غير لما نتأكد إن كله سليم
    int row = 0;
    int col = 0;
    int expectedCols = -1;
    std::string token = "";

    // بنمشي على النص حرف حرف، وبنعتبر النهاية كأنها ';' عشان نحفظ آخر صف
    for (int i = 0; i <= content.length(); i++) {
        char ch = (i < content.length()) ? content[i] : ';';

        if (ch == ' ' || ch == ';') {
            if (token != "") {
                if (row >= MAX_SIZE || col >= MAX_SIZE) return false;

                Complex num;
                if (!parseElement(token, num)) {
                    return false;
                }

                temp[row][col] = num;
                col++;
                token = "";
            }

            if (ch == ';') {
                if (col == 0) return false; // صف فاضي

                if (expectedCols == -1) {
                    expectedCols = col;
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

    // نقل القيم من المصفوفة المؤقتة إلى mat بعد التأكد إن النص كله سليم
    mat.resize(row, expectedCols);
    for (int r = 0; r < row; r++) {
        for (int c = 0; c < expectedCols; c++) {
            mat.set(r, c, temp[r][c]);
        }
    }
    return true;
}