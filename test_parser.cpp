#include <iostream>
#include <string>
#include "matrix_core.h"

using namespace std;

bool parseComplex(const string& text, float& re, float& im);
bool parseMatrix(const string& text, Matrix& m);
bool parsePositiveInt(const string& text, int& out);

static int passed = 0;
static int total = 0;
static Matrix m;

static void check(const string& name, bool condition) {
    total++;
    if (condition) passed++;
    cout << (condition ? "PASS  " : "FAIL  ") << name << endl;
}

static void testComplex(const string& text, float expRe, float expIm) {
    float re, im;
    bool ok = parseComplex(text, re, im);
    check("parseComplex " + text, ok && re == expRe && im == expIm);
}

static void testBadComplex(const string& text) {
    float re, im;
    check("parseComplex rejects \"" + text + "\"", !parseComplex(text, re, im));
}

static void testBadMatrix(const string& text) {
    check("parseMatrix rejects \"" + text + "\"", !parseMatrix(text, m));
}

static string makeMatrix(int rows, int cols) {
    string s = "[";
    for (int i = 0; i < rows; i++) {
        if (i > 0) s += ";";
        for (int j = 0; j < cols; j++) {
            if (j > 0) s += " ";
            s += "1";
        }
    }
    return s + "]";
}

int main() {
    testComplex("3", 3, 0);
    testComplex("-2.5", -2.5f, 0);
    testComplex("4i", 0, 4);
    testComplex("-i", 0, -1);
    testComplex("3+4i", 3, 4);
    testComplex("3-i", 3, -1);
    testComplex("-1.5-2.5j", -1.5f, -2.5f);

    const char* badNumbers[] = { "", "+", "abc", "1.2.3", "3+", "3+4",
                                "4i+3", "3++4i", "2i3", "nan", "1e999" };
    for (const char* text : badNumbers) testBadComplex(text);

    bool ok = parseMatrix("[10 2.13 3;-5 0 4;16.5 1 8]", m);
    check("3x3 matrix", ok && m.getRows() == 3 && m.getCols() == 3 &&
        m.getReal(0, 1) == 2.13f && m.getReal(1, 0) == -5 && m.getReal(2, 2) == 8);

    ok = parseMatrix("[1+2i -i;3 4.5j]", m);
    check("complex matrix", ok && m.getRows() == 2 && m.getCols() == 2 &&
        m.getReal(0, 0) == 1 && m.getImag(0, 0) == 2 && m.getImag(0, 1) == -1 &&
        m.getReal(1, 0) == 3 && m.getImag(1, 1) == 4.5f);

    const char* badMatrices[] = { "", "[]", "1 2;3 4", "[1 2;3 4", "1 2]",
                                 "[1 -2.5 10;4 5.2]", "[1 2;]", "[;1 2]",
                                 "[1 2;;3 4]", "[1,2]", "[1 a]", "[[1 2]]",
                                 "[1 2] 3" };
    for (const char* text : badMatrices) testBadMatrix(text);

    ok = parseMatrix(makeMatrix(100, 100), m);
    check("100x100 accepted", ok && m.getRows() == 100 && m.getCols() == 100);
    check("101 rows rejected", !parseMatrix(makeMatrix(101, 1), m));
    check("101 columns rejected", !parseMatrix(makeMatrix(1, 101), m));

    int x;
    check("power 2", parsePositiveInt("2", x) && x == 2);
    check("power 15", parsePositiveInt(" 15\r", x) && x == 15);
    const char* badPowers[] = { "", "0", "-2", "2.5", "2.0", "abc", "3a",
                               "99999999999" };
    for (const char* text : badPowers)
        check(string("parsePositiveInt rejects \"") + text + "\"",
            !parsePositiveInt(text, x));

    cout << passed << " / " << total << " tests passed" << endl;
    return passed == total ? 0 : 1;
}
