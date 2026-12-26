#include "matrix_core.h"

#include <cctype>
#include <cfloat>
#include <climits>
#include <cstdlib> 
#include <string>

using namespace std;

static string trim(const string& s) {
    const string blanks = " \t\r\n";
    size_t first = s.find_first_not_of(blanks);
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(blanks);
    return s.substr(first, last - first + 1);
}

static bool isDigitAt(const string& s, size_t pos) {
    return pos < s.length() && isdigit(static_cast<unsigned char>(s[pos]));
}

static bool isUnit(char c) {
    return c == 'i' || c == 'j';
}

static bool scanNumber(const string& s, size_t& pos, double& value) {
    size_t start = pos;
    int digits = 0;

    while (isDigitAt(s, pos)) { pos++; digits++; }
    if (pos < s.length() && s[pos] == '.') {
        pos++;
        while (isDigitAt(s, pos)) { pos++; digits++; }
    }
    if (digits == 0) return false;

    if (pos < s.length() && (s[pos] == 'e' || s[pos] == 'E')) {
        pos++;
        if (pos < s.length() && (s[pos] == '+' || s[pos] == '-')) pos++;
        if (!isDigitAt(s, pos)) return false;
        while (isDigitAt(s, pos)) pos++;
    }

    value = atof(s.substr(start, pos - start).c_str());
    return value <= FLT_MAX;
}

bool parseComplex(const string& text, float& re, float& im) {
    re = 0;
    im = 0;
    size_t pos = 0;
    bool hasReal = false;
    bool hasImag = false;

    if (text.empty()) return false;

    while (pos < text.length()) {
        if (hasImag) return false;

        double sign = 1;
        if (text[pos] == '+' || text[pos] == '-') {
            if (text[pos] == '-') sign = -1;
            pos++;
        }
        else if (hasReal) {
            return false;
        }

        double number = 1;
        bool hasNumber = false;
        if (pos < text.length() && !isUnit(text[pos])) {
            if (!scanNumber(text, pos, number)) return false;
            hasNumber = true;
        }

        if (pos < text.length() && isUnit(text[pos])) {
            pos++;
            im = static_cast<float>(sign * number);
            hasImag = true;
        }
        else {
            if (!hasNumber || hasReal) return false;
            re = static_cast<float>(sign * number);
            hasReal = true;
        }
    }
    return true;
}

bool parseMatrix(const string& text, Matrix& m) {
    m.setSize(0, 0);

    string s = trim(text);
    if (s.length() < 2 || s[0] != '[' || s[s.length() - 1] != ']') return false;
    string body = s.substr(1, s.length() - 2);

    int row = 0;
    int col = 0;
    int expectedCols = 0;
    string token;

    for (size_t i = 0; i <= body.length(); i++) {
        char c = (i < body.length()) ? body[i] : ';';

        if (c != ' ' && c != '\t' && c != ';') {
            token += c;
            continue;
        }

        if (!token.empty()) {
            if (row >= MAX || col >= MAX) return false;
            float re = 0.0f, im = 0.0f;
            if (!parseComplex(token, re, im)) return false;
            m.set(row, col, re, im);
            col++;
            token.clear();
        }

        if (c == ';') {
            if (col == 0) return false;
            if (row == 0) expectedCols = col;
            else if (col != expectedCols) return false;
            row++;
            col = 0;
        }
    }

    m.setSize(row, expectedCols);
    return true;
}

bool parsePositiveInt(const string& text, int& value) {
    value = 0;
    string s = trim(text);
    if (s.empty()) return false;

    int result = 0;
    for (size_t i = 0; i < s.length(); i++) {
        if (!isDigitAt(s, i)) return false;
        int digit = s[i] - '0';
        if (result > (INT_MAX - digit) / 10) return false;
        result = result * 10 + digit;
    }

    if (result == 0) return false;
    value = result;
    return true;
}
