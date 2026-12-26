#ifndef MATRIX_CORE_H
#define MATRIX_CORE_H

#include <iostream>
#include <cmath>

using namespace std;

const int MAX = 100;
const float EPS = 1e-6f;

class Complex {
private:
    float re;
    float im;

public:
    Complex(float r = 0.0f, float i = 0.0f) {
        re = r;
        im = i;
    }

    float getReal() const { return re; }
    float getImag() const { return im; }

    float magnitude() const {
        return sqrt(re * re + im * im);
    }

    static Complex add(const Complex& a, const Complex& b) {
        return Complex(a.re + b.re, a.im + b.im);
    }

    static Complex sub(const Complex& a, const Complex& b) {
        return Complex(a.re - b.re, a.im - b.im);
    }

    static Complex mul(const Complex& a, const Complex& b) {
        return Complex(a.re * b.re - a.im * b.im,
            a.re * b.im + a.im * b.re);
    }

    static Complex div(const Complex& a, const Complex& b) {
        float d = b.re * b.re + b.im * b.im;
        return Complex((a.re * b.re + a.im * b.im) / d,
            (a.im * b.re - a.re * b.im) / d);
    }
};

inline void printComplex(float re, float im) {
    if (fabs(re) < EPS) re = 0.0f;
    if (fabs(im) < EPS) im = 0.0f;

    if (im == 0.0f) {
        cout << re;
    }
    else if (re == 0.0f) {
        if (im == 1.0f) cout << "i";
        else if (im == -1.0f) cout << "-i";
        else cout << im << "i";
    }
    else {
        cout << re;
        if (im > 0.0f) {
            cout << "+";
            if (im != 1.0f) cout << im;
            cout << "i";
        }
        else if (im == -1.0f) cout << "-i";
        else cout << im << "i";
    }
}

class Matrix {
private:
    int rows;
    int cols;
    float real[MAX][MAX];
    float imag[MAX][MAX];

public:
    Matrix() {
        rows = 0;
        cols = 0;
        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                real[i][j] = 0.0f;
                imag[i][j] = 0.0f;
            }
        }
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    void setSize(int r, int c) {
        rows = r;
        cols = c;
    }

    void set(int r, int c, float re, float im) {
        real[r][c] = re;
        imag[r][c] = im;
    }

    float getReal(int r, int c) const { return real[r][c]; }
    float getImag(int r, int c) const { return imag[r][c]; }

    void print() const {
        cout << "[";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printComplex(real[i][j], imag[i][j]);
                if (j < cols - 1) cout << " ";
            }
            if (i < rows - 1) cout << ";";
        }
        cout << "]" << endl;
    }
};

#endif
