#include "../lib/matrix.h"
#include "../lib/triangleMatrix.h"

#include <iostream>

using namespace std;

void printMainMenu() {
    cout << endl;
    cout << "\n======= MATRIX CALCULATOR =======" << endl;
    cout << "1. Add matrices" << endl;
    cout << "2. Subtract matrices" << endl;
    cout << "3. Multiply matrices" << endl;
    cout << "4. Multiply matrix by scalar" << endl;
    cout << "5. Triangle matrix operations" << endl;
    cout << "6. Change matrices" << endl;
    cout << "7. Show current matrices" << endl;
    cout << "0. Exit" << endl;
    cout << "Enter your choice: ";
    cout << endl;
}

void printTriangleMenu() {
    cout << endl;
    cout << "\n======= TRIANGLE MATRIX OPERATIONS =======" << endl;
    cout << "1. Add triangle matrices" << endl;
    cout << "2. Subtract triangle matrices" << endl;
    cout << "3. Multiply triangle matrices" << endl;
    cout << "4. Multiply triangle matrix by scalar" << endl;
    cout << "5. Create new triangle matrices" << endl;
    cout << "6. Show current triangle matrices" << endl;
    cout << "0. Back to main menu" << endl;
    cout << "Enter your choice: ";
    cout << endl;
}

template<typename T>
Matrix<T> inputMatrix(const string& name) {
    int rows, cols;
    
    cout << "\n======= Input matrix " << name << " =======" << endl;

    while (true) {
        cout << "Enter number of rows: ";
        if (cin >> rows && rows > 0) {
            break;
        }
        else {
            cout << "Invalid input! Number of rows must be positive." << endl;
            
        }
    }
    
    while (true) {
        cout << "Enter number of columns: ";
        if (cin >> cols && cols > 0) {
            break;
        }
        else {
            cout << "Invalid input! Number of columns must be positive." << endl;
            
        }
    }

    Matrix<T> matrix(rows, cols);

    cout << "Enter elements of matrix " << name << " row by row (" << rows << "x" << cols << "):" << endl;
    cout << "Format: ";
    for (int j = 0; j < cols; j++) {
        cout << "a0" << j;
        if (j < cols - 1) {
            cout << " ";
        }
    }
    cout << endl;
    
    cin >> matrix;
    
    return matrix;
}

template<typename T>
TriangleMatrix<T> inputTriangleMatrix(const string& name) {
    int size;
    int startIndex;
    
    cout << "\n======= Input triangle matrix " << name << " =======" << endl;
    
    while (true) {
        cout << "Enter matrix size (n x n): ";
        if (cin >> size && size > 0) {
            break;
        }
        else {
            cout << "Invalid input! Size must be positive." << endl;
            
        }
    }

    startIndex = 0;

    TriangleMatrix<T> matrix(size, startIndex);

    cout << "Enter triangle matrix " << name << " row by row (" << size << "x" << size << "):" << endl;
    cout << "Enter full rows (including zeros in lower triangle):" << endl;

    cin >> matrix;
    
    return matrix;
}

template<typename T>
bool askToChangeMatrix(const Matrix<T>& matrix, const string& name) {
    cout << "\n======= Matrix " << name << " =======" << endl;
    cout << matrix << endl;
    
    char choice;
    while (true) {
        cout << "Do you want to change this matrix? (y/n): ";
        cin >> choice;
        
        if (choice == 'y' || choice == 'Y') {
            return true;
        }
        else if (choice == 'n' || choice == 'N') {
            return false;
        }
        else {
            cout << "Invalid input! Enter 'y' or 'n'." << endl;
        }
    }
}

template<typename T>
bool askToChangeTriangleMatrix(const TriangleMatrix<T>& matrix, const string& name) {
    cout << "\n=== Triangle matrix " << name << " ===" << endl;
    cout << matrix << endl;
    
    char choice;
    while (true) {
        cout << "Do you want to change this matrix? (y/n): ";
        cin >> choice;
        
        if (choice == 'y' || choice == 'Y') {
            return true;
        }
        else if (choice == 'n' || choice == 'N') {
            return false;
        }
        else {
            cout << "Invalid input! Enter 'y' or 'n'." << endl;
        }
    }
}

int main() {
    // Default matrices
    Matrix<double> A = {{1.0, 2.0, 3.0}, 
                       {4.0, 5.0, 6.0}, 
                       {7.0, 8.0, 9.0}};
    
    Matrix<double> B = {{2.0, 0.0, 1.0},
                       {1.0, 3.0, 2.0},
                       {0.0, 1.0, 1.0}};
    
    // Default triangle matrices
    TriangleMatrix<double> TA(3, 0);
    TA.element(0, 0) = 1;
    TA.element(0, 1) = 2;
    TA.element(0, 2) = 3;
    TA.element(1, 1) = 4;
    TA.element(1, 2) = 5;
    TA.element(2, 2) = 6;
    
    TriangleMatrix<double> TB(3, 0);
    TB.element(0, 0) = 2;
    TB.element(0, 1) = 0;
    TB.element(0, 2) = 1;
    TB.element(1, 1) = 3;
    TB.element(1, 2) = 2;
    TB.element(2, 2) = 4;
    
    int mainChoice;
    bool continueProgram = true;
    
    cout << "____________ MATRIX CALCULATOR ____________" << endl;
    
    while (continueProgram) {
        printMainMenu();
        cin >> mainChoice;
        
        switch (mainChoice) {
            case 1: { // Add
                cout << "\n=== MATRIX ADDITION ===" << endl;

                if (askToChangeMatrix(A, "A")) {
                    A = inputMatrix<double>("A");
                }
                if (askToChangeMatrix(B, "B")) {
                    B = inputMatrix<double>("B");
                }

                Matrix<double> result = A + B;
                cout << "\nA + B = " << endl;
                cout << result << endl;
                
                break;
            }
            
            case 2: { // Sub
                cout << "\n=== MATRIX SUBTRACTION ===" << endl;
                
                if (askToChangeMatrix(A, "A")) {
                    A = inputMatrix<double>("A");
                }
                if (askToChangeMatrix(B, "B")) {
                    B = inputMatrix<double>("B");
                }

                Matrix<double> result = A - B;
                cout << "\nA - B = " << endl;
                cout << result << endl;
                
                break;
            }
            
            case 3: { // Mult
                cout << "\n=== MATRIX MULTIPLICATION ===" << endl;
                
                if (askToChangeMatrix(A, "A")) {
                    A = inputMatrix<double>("A");
                }
                if (askToChangeMatrix(B, "B")) {
                    B = inputMatrix<double>("B");
                }

                Matrix<double> result = A * B;
                cout << "\nResult of A * B:" << endl;
                cout << result << endl;
                
                break;
            }
            
            case 4: { // Mult scalar
                cout << "\n=== SCALAR MULTIPLICATION ===" << endl;
                
                if (askToChangeMatrix(A, "A")) {
                    A = inputMatrix<double>("A");
                }
                
                double scalar;
                while (true) {
                    cout << "Enter scalar value: ";
                    cin >> scalar;
                }
                
                Matrix<double> result = A * scalar;
                cout << "\nA * " << scalar << " = " << endl;
                cout << result << endl;
                
                break;
            }
            
            case 5: { // Triangle matrix
                int triangleChoice;
                bool triangleContinue = true;
                
                while (triangleContinue) {
                    printTriangleMenu();
                    cin >> triangleChoice;
                    
                    
                    switch (triangleChoice) {
                        case 1: { // Add
                            cout << "\n=== TRIANGLE MATRIX ADDITION ===" << endl;
                            
                            if (askToChangeTriangleMatrix(TA, "TA")) {
                                TA = inputTriangleMatrix<double>("TA");
                            }
                            if (askToChangeTriangleMatrix(TB, "TB")) {
                                TB = inputTriangleMatrix<double>("TB");
                            }

                            TriangleMatrix<double> result = TA + TB;
                            cout << "\nTA + TB = " << endl;
                            cout << result << endl;
                            
                            break;
                        }
                        
                        case 2: { // Sub
                            cout << "\n=== TRIANGLE MATRIX SUBTRACTION ===" << endl;
                            
                            if (askToChangeTriangleMatrix(TA, "TA")) {
                                TA = inputTriangleMatrix<double>("TA");
                            }
                            if (askToChangeTriangleMatrix(TB, "TB")) {
                                TB = inputTriangleMatrix<double>("TB");
                            }

                            TriangleMatrix<double> result = TA - TB;
                            cout << "\nTA - TB = " << endl;
                            cout << result << endl;
                            
                            break;
                        }
                        
                        case 3: { // Mult
                            cout << "\n=== TRIANGLE MATRIX MULTIPLICATION ===" << endl;
                            
                            if (askToChangeTriangleMatrix(TA, "TA")) {
                                TA = inputTriangleMatrix<double>("TA");
                            }
                            if (askToChangeTriangleMatrix(TB, "TB")) {
                                TB = inputTriangleMatrix<double>("TB");
                            }

                            TriangleMatrix<double> result = TA * TB;
                            cout << "\nResult of TA * TB:" << endl;
                            cout << result << endl;
                            
                            break;
                        }
                        
                        case 4: { // Mult scalar
                            cout << "\n=== TRIANGLE MATRIX SCALAR MULTIPLICATION ===" << endl;
                            
                            if (askToChangeTriangleMatrix(TA, "TA")) {
                                TA = inputTriangleMatrix<double>("TA");
                            }
                            
                            double scalar;
                            cin >> scalar;
                            
                            TriangleMatrix<double> result = TA * scalar;
                            cout << "\nTA * " << scalar << " = " << endl;
                            cout << result << endl;
                            
                            break;
                        }
                        
                        case 5: { // Create new triangle matrices
                            cout << "\n=== CREATE NEW TRIANGLE MATRICES ===" << endl;
                            TA = inputTriangleMatrix<double>("TA");
                            TB = inputTriangleMatrix<double>("TB");
                            cout << "success" << endl;
                            break;
                        }
                        
                        case 6: { // Show current triangle matrices
                            cout << "\n=== CURRENT TRIANGLE MATRICES ===" << endl;
                            cout << "Matrix TA:" << endl;
                            cout << TA << endl;
                            cout << "\nMatrix TB:" << endl;
                            cout << TB << endl;
                            break;
                        }
                        
                        case 0: { // Back to main menu
                            triangleContinue = false;
                            cout << "Returning to main menu..." << endl;
                            break;
                        }
                        
                        default: {
                            cout << "Invalid choice! Please try again." << endl;
                            break;
                        }
                    }
                }
                
                break;
            }
            
            case 6: { // Change matrices
                cout << "\n=== CHANGE MATRICES ===" << endl;
                
                cout << "Current matrix A:" << endl;
                cout << A << endl;
                
                char changeA;
                while (true) {
                    cout << "Change matrix A? (y/n): ";
                    cin >> changeA;

                    if (changeA == 'y' || changeA == 'Y') {
                        A = inputMatrix<double>("A");
                        break;
                    }
                    else if (changeA == 'n' || changeA == 'N') {
                        break;
                    }
                    else {
                        cout << "Invalid input! Enter 'y' or 'n'." << endl;
                    }
                }
                
                cout << "\nCurrent matrix B:" << endl;
                cout << B << endl;
                
                char changeB;
                while (true) {
                    cout << "Change matrix B? (y/n): ";
                    cin >> changeB;
                    
                    
                    if (changeB == 'y' || changeB == 'Y') {
                        B = inputMatrix<double>("B");
                        break;
                    }
                    else if (changeB == 'n' || changeB == 'N') {
                        break;
                    }
                    else {
                        cout << "Invalid input! Enter 'y' or 'n'." << endl;
                    }
                }
                
                cout << "Matrices changed" << endl;
                break;
            }
            
            case 7: { // Show current matrices
                cout << "\n=== CURRENT MATRICES ===" << endl;
                cout << "Matrix A:" << endl;
                cout << A << endl;
                cout << "\nMatrix B:" << endl;
                cout << B << endl;
                
                cout << "\n=== CURRENT TRIANGLE MATRICES ===" << endl;
                cout << "Matrix TA:" << endl;
                cout << TA << endl;
                cout << "\nMatrix TB:" << endl;
                cout << TB << endl;
                break;
            }
            
            case 0: { // Exit
                cout << "BYE" << endl;
                continueProgram = false;
                break;
            }
            
            default: {
                cout << "Invalid choice! Please try again." << endl;
                break;
            }
        }
    }
    
    return 0;
}