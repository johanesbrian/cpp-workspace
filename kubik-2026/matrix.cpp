#include <iostream>
using namespace std;

int main() {
    int a[2][2];
    int transpose[2][2];
    int product[2][2];

    cout << "=== INPUT MATRIX A (2x2) ===" << endl;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            cout << "Enter element [" << i << "][" << j << "]: ";
            cin >> a[i][j];
        }
    }

    cout << "\n1. Original Matrix (A):" << endl;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            cout << a[i][j] << " ";
        }
        cout << endl;
    }

    // Transpose: swap row and column indices (row i of A becomes column i of A^T)
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            transpose[j][i] = a[i][j];
        }
    }

    cout << "\n2. Transpose Matrix (A^T):" << endl;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            cout << transpose[i][j] << " ";
        }
        cout << endl;
    }

    // Matrix multiplication: product[i][j] = sum of a[i][k] * transpose[k][j]
    // (row i of A multiplied by column j of A^T)
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            product[i][j] = 0;
            for (int k = 0; k < 2; k++) {
                product[i][j] += a[i][k] * transpose[k][j];
            }
        }
    }

    cout << "\n3. Product Matrix (A x A^T):" << endl;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            cout << product[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}