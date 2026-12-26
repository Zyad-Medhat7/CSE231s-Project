#include "matrix_core.h"

bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result);

static Matrix makeIdentity(int n) {
    static Matrix I;
    I.setSize(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            I.set(i, j, (i == j) ? 1.0f : 0.0f, 0.0f);
        }
    }
    return I;
}

bool powerMatrix(const Matrix& A, int exponent, Matrix& out) {
    if (A.getRows() != A.getCols() || A.getRows() <= 0 || A.getRows() > MAX) return false;
    if (exponent < 1) return false;

    static Matrix result, base;
    result = makeIdentity(A.getRows());
    base = A;
    int exp = exponent;

    while (exp > 0) {
        if (exp % 2 == 1) {
            if (!multiplyMatrices(result, base, result)) return false;
        }
        exp /= 2;
        if (exp > 0) {
            if (!multiplyMatrices(base, base, base)) return false;
        }
    }

    out = result;
    return true;
}

bool determinantMatrix(const Matrix& A, Complex& detOut) {
    if (A.getRows() != A.getCols() || A.getRows() <= 0 || A.getRows() > MAX) return false;

    int n = A.getRows();
    static Complex aug[MAX][MAX];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            aug[i][j] = Complex(A.getReal(i, j), A.getImag(i, j));
        }
    }

    Complex det(1.0f, 0.0f);
    int sign = 1;

    for (int col = 0; col < n; ++col) {
        int pivotRow = col;
        float bestMag = aug[col][col].magnitude();
        for (int r = col + 1; r < n; ++r) {
            float mag = aug[r][col].magnitude();
            if (mag > bestMag) {
                bestMag = mag;
                pivotRow = r;
            }
        }

        if (bestMag <= EPS) {
            detOut = Complex(0.0f, 0.0f);
            return true;
        }

        if (pivotRow != col) {
            for (int j = col; j < n; ++j) {
                Complex tmp = aug[col][j];
                aug[col][j] = aug[pivotRow][j];
                aug[pivotRow][j] = tmp;
            }
            sign = -sign;
        }

        Complex pivot = aug[col][col];
        det = Complex::mul(det, pivot);

        for (int r = col + 1; r < n; ++r) {
            Complex factor = Complex::div(aug[r][col], pivot);
            for (int c = col; c < n; ++c) {
                aug[r][c] = Complex::sub(aug[r][c], Complex::mul(factor, aug[col][c]));
            }
        }
    }

    if (sign < 0) {
        det = Complex(-det.getReal(), -det.getImag());
    }
    detOut = det;
    return true;
}

bool inverseMatrix(const Matrix& A, Matrix& invOut) {
    if (A.getRows() != A.getCols() || A.getRows() <= 0 || A.getRows() > MAX) return false;

    int n = A.getRows();
    static Complex aug[MAX][2 * MAX];

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            aug[i][j] = Complex(A.getReal(i, j), A.getImag(i, j));
        }
        for (int j = 0; j < n; ++j) {
            aug[i][n + j] = (i == j) ? Complex(1.0f, 0.0f) : Complex(0.0f, 0.0f);
        }
    }

    for (int col = 0; col < n; ++col) {
        int pivotRow = col;
        float bestMag = aug[col][col].magnitude();
        for (int r = col + 1; r < n; ++r) {
            float mag = aug[r][col].magnitude();
            if (mag > bestMag) {
                bestMag = mag;
                pivotRow = r;
            }
        }

        if (bestMag <= EPS) {
            return false;
        }

        if (pivotRow != col) {
            for (int j = 0; j < 2 * n; ++j) {
                Complex tmp = aug[col][j];
                aug[col][j] = aug[pivotRow][j];
                aug[pivotRow][j] = tmp;
            }
        }

        Complex pivot = aug[col][col];
        for (int j = 0; j < 2 * n; ++j) {
            aug[col][j] = Complex::div(aug[col][j], pivot);
        }

        for (int r = 0; r < n; ++r) {
            if (r == col) continue;
            Complex factor = aug[r][col];
            for (int j = 0; j < 2 * n; ++j) {
                aug[r][j] = Complex::sub(aug[r][j], Complex::mul(factor, aug[col][j]));
            }
        }
    }

    invOut.setSize(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            invOut.set(i, j, aug[i][n + j].getReal(), aug[i][n + j].getImag());
        }
    }
    return true;
}

bool divideMatrices(const Matrix& A, const Matrix& B, Matrix& out) {
    if (A.getCols() != B.getRows() || B.getRows() != B.getCols()) return false;

    static Matrix invB;
    if (!inverseMatrix(B, invB)) return false;

    return multiplyMatrices(A, invB, out);
}
