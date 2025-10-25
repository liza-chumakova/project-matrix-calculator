#pragma once
#include "matrix.h"

template<typename T>
class TriangleMatrix : public Matrix<T> {
public:
    TriangleMatrix();
    TriangleMatrix(int size);
    TriangleMatrix(const TriangleMatrix& other);
    TriangleMatrix(std::initializer_list<std::initializer_list<T>> list);

    TriangleMatrix<T> operator+(const TriangleMatrix<T>& other) const;
    TriangleMatrix<T> operator*(const TriangleMatrix<T>& other) const;
};

template<typename T>
TriangleMatrix<T>::TriangleMatrix() : Matrix<T>() {}

template<typename T>
TriangleMatrix<T>::TriangleMatrix(int size) : Matrix<T>(size, size) {}

template<typename T>
TriangleMatrix<T>::TriangleMatrix(const TriangleMatrix& other) : Matrix<T>(other) {}

template<typename T>
TriangleMatrix<T>::TriangleMatrix(std::initializer_list<std::initializer_list<T>> list): Matrix<T>(list) {}

template<typename T>
TriangleMatrix<T> TriangleMatrix<T>::operator+(const TriangleMatrix<T>& other) const {
    TriangleMatrix<T> result(this->getRows());
    return result;
}

template<typename T>
TriangleMatrix<T> TriangleMatrix<T>::operator*(const TriangleMatrix<T>& other) const {
    TriangleMatrix<T> result(this->getRows());
    return result;
}

// template<typename T>
// std::ostream& operator<<(std::ostream& os, const Matrix<T>& matrix){
//     os << "Matrix[" << matrix._rows << "x" << matrix._cols << "]";
//     return os;
// }

// template<typename T>
// std::istream& operator>>(std::istream& is, Matrix<T>& matrix){
//     int rows, cols;
//     is >> rows >> cols;
//     return is;
// }