#include <iostream>
#include "matrix.h"
#include "triangleMatrix.h"

using namespace std;

void printMenu() {
    cout << "=== MATRIX CALCULATOR ===" << endl;
    cout << "1. Add matrix" << endl;
    cout << "2. Sub matrix" << endl;
    cout << "3. Multiplicate matrix" << endl;
    cout << "4. Scalar multiplicate" << endl;
    cout << "5. Triangle matrix" << endl;
    cout << "0. Exit" << endl;
    cout << "Enter choice: ";
}

int main() {

    Matrix<double> A{{1.0, 2.0, 3.0}, 
                     {4.0, 5.0, 6.0}, 
                     {7.0, 8.0, 9.0}};
    
    cout << "Матрица A (3x3):" << endl;
    cout << A << endl;
    
    Matrix<double> B{{2.0, 0.0, 1.0},
                     {1.0, 3.0, 2.0},
                     {0.0, 1.0, 1.0}};
    
    cout << "Матрица B (3x3):" << endl;
    cout << B << endl;

    int choice;
    
    do {
        printMenu();
        cin >> choice;
        
        switch (choice) {
            case 1: {
                Matrix<double> Add = A + B;
                cout << Add << endl;
                break;
            }
            case 2: {
                Matrix<double> Sub = A - B;
                cout << Sub << endl;
                break;
            }
            case 3: {
                Matrix<double> Mul = A * B;
                cout << Mul << endl;
                break;
            }
            case 4: {
                double scalar = 2.5;
                Matrix<double> MulS = A * scalar;
                cout << MulS << endl;
                break;
            }
            case 5: {
                TriangleMatrix<double> A(3);
                TriangleMatrix<double> B(3);
                TriangleMatrix<double> C = A + B;
                TriangleMatrix<double> D = A * B;
                
                cout << A << endl;
                cout << B << endl;
                cout << C << endl;
                cout << D << endl;
                break;
            }
            case 0:
                cout << "Exit." << endl;
                break;
            default:
                cout << "Uncorrect choice." << endl;
                break;
        }
        
    } while (choice != 0);
    
    return 0;
}