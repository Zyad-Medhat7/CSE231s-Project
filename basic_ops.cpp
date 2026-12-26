#include "matrix_core.h"

bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    result.setSize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.set(i, j,
                a.getReal(i, j) + b.getReal(i, j),
                a.getImag(i, j) + b.getImag(i, j));
        }
    }
    return true;
}

bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    result.setSize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.set(i, j,
                a.getReal(i, j) - b.getReal(i, j),
                a.getImag(i, j) - b.getImag(i, j));
        }
    }
    return true;
}

bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getCols() != b.getRows() || a.getRows() <= 0 || a.getCols() <= 0 || b.getCols() <= 0) return false;
    if (a.getRows() > MAX || a.getCols() > MAX || b.getCols() > MAX) return false;

    static Matrix temp;
    temp.setSize(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < b.getCols(); j++) {
            float re = 0.0f, im = 0.0f;
            for (int k = 0; k < a.getCols(); k++) {
                float xr = a.getReal(i, k), xi = a.getImag(i, k);
                float yr = b.getReal(k, j), yi = b.getImag(k, j);
                re += xr * yr - xi * yi;
                im += xr * yi + xi * yr;
            }
            temp.set(i, j, re, im);
        }
    }
    result = temp;
    return true;
}

void transposeMatrix(const Matrix& a, Matrix& result) {
    static Matrix temp;
    temp.setSize(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            temp.set(j, i, a.getReal(i, j), a.getImag(i, j));
        }
    }
    result = temp;
}
