// test_advanced_ops.cpp - Mohannad Ikrima Siddig Alhag (2500944)
// Tests powerMatrix, determinantMatrix, inverseMatrix and divideMatrices.
// Build together with basic_ops.cpp and advanced_ops.cpp.
#include <iostream>
#include <string>
#include <cmath>
#include "matrix_core.h"

using namespace std;

bool powerMatrix(const Matrix& A, int exponent, Matrix& out);
bool determinantMatrix(const Matrix& A, Complex& detOut);
bool inverseMatrix(const Matrix& A, Matrix& invOut);
bool divideMatrices(const Matrix& A, const Matrix& B, Matrix& out);

// static: Matrix objects are large
static Matrix A, B, R;
static int passed = 0, total = 0;

static void check(const string& name, bool condition) {
    total++;
    if (condition) passed++;
    cout << (condition ? "PASS  " : "FAIL  ") << name << endl;
}

static bool close(float a, float b) { return fabs(a - b) < 0.001f; }

// Fills M row by row. im may be left out for a real matrix.
static void fill(Matrix& M, int rows, int cols, const float* re, const float* im = 0) {
    M.setSize(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            M.set(i, j, re[i * cols + j], im ? im[i * cols + j] : 0.0f);
}

static bool equals(const Matrix& M, int rows, int cols, const float* re, const float* im = 0) {
    if (M.getRows() != rows || M.getCols() != cols) return false;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (!close(M.getReal(i, j), re[i * cols + j]) ||
                !close(M.getImag(i, j), im ? im[i * cols + j] : 0.0f)) return false;
    return true;
}

// value on the diagonal, 0 elsewhere
static void diagonal(Matrix& M, int n, float value) {
    M.setSize(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M.set(i, j, i == j ? value : 0.0f, 0.0f);
}

int main() {
    const float a[] = { 1, -2.5f, 4, 5.2f };
    const float identity[] = { 1, 0, 0, 1 };
    const float zero[] = { 0, 0, 0, 0 };
    const float singular[] = { 1, 2, 2, 4 };
    const float rect[] = { 1, 2, 3, 4, 5, 6 };
    Complex det;

    // ---- power ----
    const float squared[] = { -9, -15.5f, 24.8f, 17.04f };
    fill(A, 2, 2, a);
    check("power 2 (Example 2)", powerMatrix(A, 2, R) && equals(R, 2, 2, squared));
    check("power 1", powerMatrix(A, 1, R) && equals(R, 2, 2, a));
    check("power 0 rejected", !powerMatrix(A, 0, R));
    fill(A, 2, 2, zero, identity);          // i times the identity
    const float minusOne[] = { -1, 0, 0, -1 };
    check("complex power", powerMatrix(A, 2, R) && equals(R, 2, 2, minusOne));
    fill(A, 2, 3, rect);
    check("power non-square rejected", !powerMatrix(A, 2, R));

    // ---- determinant ----
    fill(A, 2, 2, a);
    check("determinant (Example 4)", determinantMatrix(A, det) && close(det.getReal(), 15.2f));
    const float three[] = { 2, 0, 1, 1, 3, 2, 1, 1, 4 };
    fill(A, 3, 3, three);
    check("determinant 3x3", determinantMatrix(A, det) && close(det.getReal(), 18));
    fill(A, 2, 2, singular);
    check("determinant singular = 0", determinantMatrix(A, det) && close(det.getReal(), 0));
    const float cRe[] = { 1, 2, 0, 1 };
    const float cIm[] = { 1, 0, 0, -1 };
    fill(A, 2, 2, cRe, cIm);                // [1+i 2; 0 1-i]
    check("complex determinant", determinantMatrix(A, det) &&
          close(det.getReal(), 2) && close(det.getImag(), 0));
    fill(A, 2, 3, rect);
    check("determinant non-square rejected", !determinantMatrix(A, det));

    // ---- inverse ----
    const float inv[] = { 0.342105f, 0.164474f, -0.263158f, 0.065789f };
    fill(A, 2, 2, a);
    check("inverse (Example 5)", inverseMatrix(A, R) && equals(R, 2, 2, inv));
    fill(A, 2, 2, zero, identity);
    const float minusI[] = { -1, 0, 0, -1 };
    check("complex inverse", inverseMatrix(A, R) && equals(R, 2, 2, zero, minusI));
    fill(A, 2, 2, singular);
    check("inverse singular rejected", !inverseMatrix(A, R));
    fill(A, 2, 3, rect);
    check("inverse non-square rejected", !inverseMatrix(A, R));

    // ---- divide ----
    fill(A, 2, 2, a);
    fill(B, 2, 2, a);
    check("A / A = identity", divideMatrices(A, B, R) && equals(R, 2, 2, identity));
    fill(B, 2, 2, singular);
    check("divide by singular rejected", !divideMatrices(A, B, R));
    fill(B, 3, 3, three);
    check("divide size mismatch rejected", !divideMatrices(A, B, R));

    // ---- 100 x 100 ----
    diagonal(A, 100, 1);
    check("100x100 determinant", determinantMatrix(A, det) && close(det.getReal(), 1));
    diagonal(A, 100, 2);
    check("100x100 inverse", inverseMatrix(A, R) && R.getRows() == 100 &&
          close(R.getReal(99, 99), 0.5f) && close(R.getReal(0, 99), 0));

    cout << passed << " / " << total << " tests passed" << endl;
    return passed == total ? 0 : 1;
}
