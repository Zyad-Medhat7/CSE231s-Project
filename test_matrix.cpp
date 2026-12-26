#include <iostream>
#include "matrix_core.h"

using namespace std;

int main() {
    Matrix M;
    M.setSize(2, 2);
    M.set(0, 0, 1.0f, 2.0f);
    M.set(0, 1, -3.0f, 0.0f);
    M.set(1, 0, 0.0f, 4.0f);
    M.set(1, 1, 5.0f, -1.0f);

    cout << "Matrix : ";
    M.print();

    if (M.getRows() == 2 && M.getCols() == 2 &&
        M.getReal(0, 0) == 1.0f && M.getImag(0, 0) == 2.0f) {
        cout << "PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }

    return 0;
}
