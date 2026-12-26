#include <iostream>
#include <cmath>
using namespace std;

// ===== types.h (temporary) =====
class Complex {
public:
    float re = 0;
    float im = 0;
};

class Matrix {
public:
    int rows = 0;
    int cols = 0;
    Complex data[100][100];
};

// ===== basic_ops.h =====
// result = a + b, returns false if sizes differ
bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.rows != b.rows || a.cols != b.cols) return false;
    result.rows = a.rows;
    result.cols = a.cols;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j].re = a.data[i][j].re + b.data[i][j].re;
            result.data[i][j].im = a.data[i][j].im + b.data[i][j].im;
        }
    }
    return true;
}

// result = a - b, returns false if sizes differ
bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.rows != b.rows || a.cols != b.cols) return false;
    result.rows = a.rows;
    result.cols = a.cols;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j].re = a.data[i][j].re - b.data[i][j].re;
            result.data[i][j].im = a.data[i][j].im - b.data[i][j].im;
        }
    }
    return true;
}

// result = a * b, returns false if a.cols != b.rows
bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.cols != b.rows) return false;
    static Matrix temp; // so result may be the same object as a or b
    temp.rows = a.rows;
    temp.cols = b.cols;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            float re = 0, im = 0;
            for (int k = 0; k < a.cols; k++) {
                Complex x = a.data[i][k];
                Complex y = b.data[k][j];
                re += x.re * y.re - x.im * y.im;
                im += x.re * y.im + x.im * y.re;
            }
            temp.data[i][j].re = re;
            temp.data[i][j].im = im;
        }
    }
    result = temp;
    return true;
}

// result = transpose of a (any size)
void transposeMatrix(const Matrix& a, Matrix& result) {
    static Matrix temp; // so result may be the same object as a
    temp.rows = a.cols;
    temp.cols = a.rows;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            temp.data[j][i] = a.data[i][j];
        }
    }
    result = temp;
}

// ===== test =====
static Matrix a, b, r, wide;

void set(Matrix& m, int i, int j, float re, float im) {
    m.data[i][j].re = re;
    m.data[i][j].im = im;
}

bool is(int i, int j, float re, float im) {
    return fabs(r.data[i][j].re - re) < 0.001 && fabs(r.data[i][j].im - im) < 0.001;
}

void check(const char* name, bool ok) {
    cout << name << ": " << (ok ? "PASS" : "FAIL") << endl;
}

int main() {
    // a = [1+i 2; 3 4]    b = [5 6; 7 8-i]
    a.rows = a.cols = b.rows = b.cols = 2;
    set(a, 0, 0, 1, 1); set(a, 0, 1, 2, 0); set(a, 1, 0, 3, 0); set(a, 1, 1, 4, 0);
    set(b, 0, 0, 5, 0); set(b, 0, 1, 6, 0); set(b, 1, 0, 7, 0); set(b, 1, 1, 8, -1);

    check("add", addMatrices(a, b, r) && is(0, 0, 6, 1) && is(0, 1, 8, 0)
                 && is(1, 0, 10, 0) && is(1, 1, 12, -1));
    check("subtract", subtractMatrices(a, b, r) && is(0, 0, -4, 1) && is(0, 1, -4, 0)
                      && is(1, 0, -4, 0) && is(1, 1, -4, 1));
    check("multiply", multiplyMatrices(a, b, r) && is(0, 0, 19, 5) && is(0, 1, 22, 4)
                      && is(1, 0, 43, 0) && is(1, 1, 50, -4));

    transposeMatrix(a, r);
    check("transpose", is(0, 1, 3, 0) && is(1, 0, 2, 0));

    wide.rows = 2;
    wide.cols = 3;
    check("add size error", !addMatrices(a, wide, r));
    check("subtract size error", !subtractMatrices(a, wide, r));
    check("multiply size error", !multiplyMatrices(wide, a, r));
    return 0;
}
