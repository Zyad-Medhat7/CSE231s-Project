#include <iostream>
#include <string>
#include "matrix_core.h"

using namespace std;

bool parseMatrix(const string& input, Matrix& m);
bool parsePositiveInt(const string& s, int& value);
bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result);
bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result);
bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result);
void transposeMatrix(const Matrix& a, Matrix& result);
bool powerMatrix(const Matrix& A, int exponent, Matrix& out);
bool determinantMatrix(const Matrix& A, Complex& detOut);
bool inverseMatrix(const Matrix& A, Matrix& invOut);
bool divideMatrices(const Matrix& A, const Matrix& B, Matrix& out);

int main() {
    string lineA, op;
    static Matrix A, result;

    if (!getline(cin, lineA) || !parseMatrix(lineA, A)) {
        cout << "ERROR" << endl;
        return 0;
    }

    if (!getline(cin, op) || op.length() != 1) {
        cout << "ERROR" << endl;
        return 0;
    }

    char operation = op[0];

    if (operation == '+' || operation == '-' || operation == '*' || operation == '/') {
        string lineB;
        static Matrix B;

        if (!getline(cin, lineB) || !parseMatrix(lineB, B)) {
            cout << "ERROR" << endl;
            return 0;
        }

        bool ok = false;
        if (operation == '+') ok = addMatrices(A, B, result);
        else if (operation == '-') ok = subtractMatrices(A, B, result);
        else if (operation == '*') ok = multiplyMatrices(A, B, result);
        else if (operation == '/') ok = divideMatrices(A, B, result);

        if (!ok) {
            cout << "ERROR" << endl;
            return 0;
        }
        result.print();
    }
    else if (operation == '^') {
        string expStr;
        int exp = 0;

        if (!getline(cin, expStr) || !parsePositiveInt(expStr, exp) || !powerMatrix(A, exp, result)) {
            cout << "ERROR" << endl;
            return 0;
        }
        result.print();
    }
    else if (operation == 'T') {
        transposeMatrix(A, result);
        result.print();
    }
    else if (operation == 'D') {
        Complex det;
        if (!determinantMatrix(A, det)) {
            cout << "ERROR" << endl;
            return 0;
        }
        printComplex(det.getReal(), det.getImag());
        cout << endl;
    }
    else if (operation == 'I') {
        if (!inverseMatrix(A, result)) {
            cout << "ERROR" << endl;
            return 0;
        }
        result.print();
    }
    else {
        cout << "ERROR" << endl;
    }

    return 0;
}
