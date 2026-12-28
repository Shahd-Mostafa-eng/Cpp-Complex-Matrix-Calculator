#include<iostream>
#include<string>
#include<cmath>
#include<sstream>
#include<cctype>
#include<cstdlib>
#include<iomanip>
using namespace std;

struct Complex {
	float r = 0.0f;
	float im = 0.0f;

	Complex(float realVal = 0.0f, float imagVal = 0.0f) : r(realVal), im(imagVal) {}
	float real() const { return r; }
	float imag() const { return im; }
};

struct Matrix {
	int rows = 1;
	int cols = 2;
	Complex data[10][10];

	int getRows() const { return rows; }
	int getCols() const { return cols; }
	Complex get(int i, int j) const { return data[i][j]; }
};


bool isValidFloatString(const string& s) {
	if (s.empty()) return false;
	int i = 0;
	if (s[i] == '+' || s[i] == '-')	i++;
	if (i == (int)s.size())   return false;
	bool hasDigit = false;
	bool hasDot = false;
	for (i; i < (int)s.size(); i++) {
		char c = s[i];
		if (isdigit((unsigned char)c)) {
			hasDigit = true;
		}
		else if (c == '.' && !hasDot) {
			hasDot = true;
		}
		else {
			return false;
		}
	}
	return hasDigit;
}

bool parseElement(const string& input, Complex& out) {
	string s = input;
	while (!s.empty() && s.front() == ' ') s.erase(0, 1);
	while (!s.empty() && s.back() == ' ') s.pop_back();
	if (s.empty())
		return false;
	int signindex = -1;
	for (int i = 1; i < (int)s.size(); i++) {
		if (s[i] == '+' || s[i] == '-') {
			signindex = i;
		}
	}
	if (signindex == -1) {
		if (s.back() == 'i' || s.back() == 'I') {
			string imagPart = s.substr(0, s.size() - 1);
			if (imagPart.empty() || imagPart == "+") {
				out = Complex(0.0f, 1.0f);
				return true;
			}
			if (imagPart == "-") {
				out = Complex(0.0f, -1.0f);
				return true;
			}
			if (!isValidFloatString(imagPart))
				return false;
			float im = (float)atof(imagPart.c_str());
			out = Complex(0.0f, im);
			return true;
		}
		if (!isValidFloatString(s))
			return false;
		float r = (float)atof(s.c_str());
		out = Complex(r, 0.0f);
		return true;
	}
	string realPart = s.substr(0, signindex);
	string imagPart = s.substr(signindex);
	if (imagPart.back() != 'i' && imagPart.back() != 'I')
		return false;
	imagPart.pop_back();

	if (!isValidFloatString(realPart))
		return false;
	float r = (float)atof(realPart.c_str());
	float im = 0.0f;
	if (imagPart == "+") {
		im = 1.0f;
	}
	else if (imagPart == "-") {
		im = -1.0f;
	}
	else {
		if (!isValidFloatString(imagPart))
			return false;
		im = (float)atof(imagPart.c_str());
	}
	out = Complex(r, im);
	return true;
}


string formatNumber(float value) {
	if (fabs(value) < 1e-6f) {
		return "0";
	}
	ostringstream ss;
	ss << fixed << setprecision(4) << value;

	string s = ss.str();
	if (s.find('.') != string::npos) {
		while (!s.empty() && s.back() == '0') {
			s.pop_back();
		}
		if (!s.empty() && s.back() == '.') {
			s.pop_back();
		}
	}
	return(s == "-0") ? "0" : s;
}
string formatComplex(const Complex& c) {
	float r = c.real();
	float im = c.imag();
	bool hasReal = fabs(r) >= 1e-6f;
	bool hasImag = fabs(im) >= 1e-6f;
	if (!hasReal && !hasImag) {
		return"0";
	}
	string rStr = formatNumber(r);
	if (!hasImag) {
		return rStr;
	}
	float absIm = fabs(im);
	string imPart;
	if (fabs(absIm - 1.0f) < 1e-6f) {
		imPart = "i";
	}
	else {
		imPart = formatNumber(absIm) + "i";

	}
	if (!hasReal) {
		return(im < 0) ? ("-" + imPart) : imPart;
	}
	char sign = (im < 0) ? '-' : '+';

	return rStr + sign + imPart;
}
string matrixToString(const Matrix& mat) {
	int rows = mat.getRows();
	int columns = mat.getCols();
	string result = "[";
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < columns;j++) {
			result += formatComplex(mat.get(i, j));
			if (j + 1 < columns) {
				result += " ";
			}
		}
		if (i + 1 < rows) {
			result += ";";
		}
	}
	result += "]";
	return result;
}
int main() {
cout << "isValidFloatString\n";
	cout << "Input=2.5 /Expected: 1 / Actual: " << isValidFloatString("2.5") << "   ";
	if (isValidFloatString("2.5") == true) cout << "PASS\n"; else cout << "FAIL\n";

	cout << "Input=-3 / Expected: 1 / Actual: " << isValidFloatString("-3") << "   ";
	if (isValidFloatString("-3") == true) cout << "PASS\n"; else cout << "FAIL\n";

	cout << "Input=. / Expected: 0 / Actual: " << isValidFloatString(".") << "   ";
	if (isValidFloatString(".") == false) cout << "PASS\n"; else cout << "FAIL\n";

	cout << "Input= 1.2.3 / Expected: 0 / Actual: " << isValidFloatString("1.2.3") << "   ";
	if (isValidFloatString("1.2.3") == false) cout << "PASS\n"; else cout << "FAIL\n";

cout << "\n formatNumber \n";
	cout << "Expected: 2 | Actual: " << formatNumber(2.0f) << "   ";
	if (formatNumber(2.0f) == "2") cout << "PASS\n"; else cout << "FAIL\n";

	cout << "Expected: 3.5 | Actual: " << formatNumber(3.5f) << "   ";
	if (formatNumber(3.5f) == "3.5") cout << "PASS\n"; else cout << "FAIL\n";

	cout << "Expected: 1.2346 | Actual: " << formatNumber(1.23456f) << "   ";
	if (formatNumber(1.23456f) == "1.2346") cout << "PASS\n"; else cout << "FAIL\n";

	cout << "Expected: 0 | Actual: " << formatNumber(1e-8f) << "   ";
	if (formatNumber(1e-8f) == "0") cout << "PASS\n"; else cout << "FAIL\n";

cout << "\n parseElement & formatComplex\n";
	Complex c;
	bool ok;
	ok = parseElement("3+4i", c);
	cout << "Input: 3+4i | Expected: 3+4i | Actual: " << formatComplex(c) << "   ";
	if (ok == true && formatComplex(c) == "3+4i") cout << "PASS\n"; else cout << "FAIL\n";

	ok = parseElement("-2-i", c);
	cout << "Input: -2-i | Expected: -2-i | Actual: " << formatComplex(c) << "   ";
	if (ok == true && formatComplex(c) == "-2-i") cout << "PASS\n"; else cout << "FAIL\n";

	ok = parseElement("i", c);
	cout << "Input: i | Expected: i | Actual: " << formatComplex(c) << "   ";
	if (ok == true && formatComplex(c) == "i") cout << "PASS\n"; else cout << "FAIL\n";

	ok = parseElement("-i", c);
	cout << "Input: -i | Expected: -i | Actual: " << formatComplex(c) << "   ";
	if (ok == true && formatComplex(c) == "-i") cout << "PASS\n"; else cout << "FAIL\n";

	ok = parseElement("5", c);
	cout << "Input: 5 | Expected: 5 | Actual: " << formatComplex(c) << "   ";
	if (ok == true && formatComplex(c) == "5") cout << "PASS\n"; else cout << "FAIL\n";

	ok = parseElement(" 2.5i ", c);
	cout << "Input:  2.5i  | Expected: 2.5i | Actual: " << formatComplex(c) << "   ";
	if (ok == true && formatComplex(c) == "2.5i") cout << "PASS\n"; else cout << "FAIL\n";

	ok = parseElement("3+4j", c);
	cout << "Input: 3+4j | Expected ok: 0 | Actual ok: " << ok << "   ";
	if (ok == false) cout << "PASS\n"; else cout << "FAIL\n";

cout << "\n matrixToString\n";
	Matrix m;
	m.rows = 1;
	m.cols = 2;
	m.data[0][0] = Complex(1.0f, 2.0f);
	m.data[0][1] = Complex(0.0f, -1.0f);

	cout << "Expected: [1+2i -i] | Actual: " << matrixToString(m) << "   ";
	if (matrixToString(m) == "[1+2i -i]") cout << "PASS\n"; else cout << "FAIL\n";

	return 0;
}