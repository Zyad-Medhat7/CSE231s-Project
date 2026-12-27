#include <iostream>
#include <cmath>
#include "matrix_core.h"

using namespace std;

bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result);
bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result);
bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result);
void transposeMatrix(const Matrix& a, Matrix& result);

static Matrix a, b, r, wide;

bool is(int i, int j, float re, float im) {
    return fabs(r.getReal(i, j) - re) < 0.001f &&
        fabs(r.getImag(i, j) - im) < 0.001f;
}

void check(const char* name, bool ok) {
    cout << name << ": " << (ok ? "PASS" : "FAIL") << endl;
}

int main() {
    a.setSize(2, 2);
    b.setSize(2, 2);

    a.set(0, 0, 1, 1);  a.set(0, 1, 2, 0);
    a.set(1, 0, 3, 0);  a.set(1, 1, 4, 0);

    b.set(0, 0, 5, 0);  b.set(0, 1, 6, 0);
    b.set(1, 0, 7, 0);  b.set(1, 1, 8, -1);

    check("add", addMatrices(a, b, r) && is(0, 0, 6, 1) && is(0, 1, 8, 0)
        && is(1, 0, 10, 0) && is(1, 1, 12, -1));
    check("subtract", subtractMatrices(a, b, r) && is(0, 0, -4, 1) && is(0, 1, -4, 0)
        && is(1, 0, -4, 0) && is(1, 1, -4, 1));
    check("multiply", multiplyMatrices(a, b, r) && is(0, 0, 19, 5) && is(0, 1, 22, 4)
        && is(1, 0, 43, 0) && is(1, 1, 50, -4));

    transposeMatrix(a, r);
    check("transpose", is(0, 1, 3, 0) && is(1, 0, 2, 0));

    wide.setSize(2, 3);
    check("add size error", !addMatrices(a, wide, r));
    check("subtract size error", !subtractMatrices(a, wide, r));
    check("multiply size error", !multiplyMatrices(wide, a, r));

    return 0;
}
