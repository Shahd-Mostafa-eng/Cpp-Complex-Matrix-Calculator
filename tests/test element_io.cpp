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
cout << " isValidFloatString\n";
  cout << "2.5: " << (isValidFloatString("2.5") == true ? "PASS" : "FAIL") << "\n";
  cout << "-3: " << (isValidFloatString("-3") == true ? "PASS" : "FAIL") << "\n";
  cout << ".: " << (isValidFloatString(".") == true ? "PASS" : "FAIL") << "\n";
  cout << "1.2.3: " << (isValidFloatString("1.2.3") == true ? "PASS" : "FAIL") << "\n";

cout << "\n formatNumber \n";
	cout << "2.0f -> "<< formatNumber(2.0f) << "\n";
	cout << "3.5f -> "<< formatNumber(3.5f) << "\n";
	cout << "1.23456f -> "<< formatNumber(1.23456f) << "\n";
	cout << "1e-8f -> "<< formatNumber(1e-8f) << "\n";

	cout << "\n paresElement & formatComplex \n";
	const char* samples[] = { "3+4i", "-2-i", "i", "-i", "5", " 2.5i ", "3+4j" };
	for (const char* raw : samples) {
		Complex c;
		bool ok = parseElement(raw, c);
		cout << "[" << raw << "] -> ok=" <<ok<< ",out=" << formatComplex(c) << "\n";
	}
cout << "\nmatrixToString \n";
	Matrix m;
	m.rows = 1;
	m.cols = 2;
	m.data[0][0] = Complex(1.0f, 2.0f);
	m.data[0][1] = Complex(0.0f, -1.0f);
	cout << matrixToString(m) << "\n";
	return 0;
}