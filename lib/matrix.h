#pragma once
#include <iostream>
#include "mathVector.h"

template<typename T>
class Matrix : protected MathVector<T> {
protected:
    int _rows;
    int _cols;
    MathVector<T>* _data;

public:
    Matrix();
    Matrix(int rows, int cols);
    Matrix(const Matrix& other);
    Matrix(std::initializer_list<std::initializer_list<T>> list);
    ~Matrix();

    Matrix& operator=(const Matrix& other);

    int getRows() const;
    int getCols() const;
    T& element(int row, int col);
    const T& element(int row, int col) const;
    MathVector<T>& operator[](int row);

    Matrix<T> operator+(const Matrix<T>& other) const;
    Matrix<T> operator-(const Matrix<T>& other) const;
    Matrix<T> operator*(const Matrix<T>& other) const;
    Matrix<T> operator*(T scalar) const;

    bool operator==(const Matrix& other) const;

    template<typename U>
    friend std::ostream& operator<<(std::ostream& os, const Matrix<U>& matrix);
    
    template<typename U>
    friend std::istream& operator>>(std::istream& is, Matrix<U>& matrix);
};

template<typename T>
Matrix<T>::Matrix() : _rows(0), _cols(0), _data(nullptr) {}

template<typename T>
Matrix<T>::Matrix(int rows, int cols) : _rows(rows), _cols(cols), _data(new MathVector<T>[rows]) {
    for (int i = 0; i < _rows; ++i) {
        _data[i] = MathVector<T>(cols);
    }
}

template<typename T>
Matrix<T>::Matrix(const Matrix& other) : _rows(other._rows), _cols(other._cols), _data(new MathVector<T>[other._rows]) {
    for (int i = 0; i < other._rows; ++i) {
        _data[i] = other._data[i];
    }
}

template<typename T>
MathVector<T>& Matrix<T>::operator[](int row) {
    if (row < 0 || row >= _rows) {
        throw std::out_of_range("Matrix row index out of range");
    }

    return _data[row];
}

template<typename T>
Matrix<T>::Matrix(std::initializer_list<std::initializer_list<T>> list) {
    _rows = list.size();
    if (_rows > 0){
        _cols = list.begin()->size();
    }
    else{
        _cols = 0;
    }
    _data = new MathVector<T>[_rows];
    
    int i = 0;
    for (const auto& row : list){
        _data[i] = MathVector<T>(_cols);
        int j = 0;
        for (const auto& element : row){
            _data[i][j] = element;
            ++j;
        }
        ++i;
    }
}

template<typename T>
Matrix<T>::~Matrix() {
    delete[] _data;
}

template<typename T>
Matrix<T>& Matrix<T>::operator=(const Matrix& other) {
    delete[] _data;
    _data = nullptr;
    _rows = 0;
    _cols = 0;
    _data = new MathVector<T>[other._rows];
    _rows = other._rows;
    _cols = other._cols;
    for (int i = 0; i < other._rows; ++i) {
        _data[i] = other._data[i];
    }
}

template<typename T>
int Matrix<T>::getRows() const {
    return _rows;
}

template<typename T>
int Matrix<T>::getCols() const {
    return _cols;
}

template<typename T>
T& Matrix<T>::element(int row, int col) {
    return _data[row][col];
}

template<typename T>
const T& Matrix<T>::element(int row, int col) const {
    return _data[row][col];
}

template<typename T>
Matrix<T> Matrix<T>::operator+(const Matrix<T>& other) const {
    Matrix<T> result(_rows, _cols);

    return result;
}

template<typename T>
Matrix<T> Matrix<T>::operator-(const Matrix<T>& other) const {
    Matrix<T> result(_rows, _cols);

    return result;
}

template<typename T>
Matrix<T> Matrix<T>::operator*(const Matrix<T>& other) const {
    Matrix<T> result(_rows, other._cols);

    return result;
}

template<typename T>
Matrix<T> Matrix<T>::operator*(T scalar) const {
    Matrix<T> result(_rows, _cols);

    return result;
}

template <typename T>
bool Matrix<T>::operator==(const Matrix& other) const
{
    //std::cout<< "Testttt" << std::endl;
    if (_rows != other._rows) return false;
    if (_cols != other._cols) return false;
    for (int i = 0; i < _cols; ++i) 
    {
        for (int j = 0; j < _rows; ++j) {
            if (_data[i][j] != other._data[i][j]) return false;
        }
        //std::cout << "operator: " << i << " , " << _data[i] << " " << other._data[i] << std::endl;
    }
    return true;
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const Matrix<T>& matrix) {
    for (int i = 0; i < matrix._rows; ++i) {
        os << matrix._data[i];
        if (i < matrix._rows - 1) {
            os << std::endl;
        }
    }

    return os;
}

template<typename T>
std::istream& operator>>(std::istream& is, Matrix<T>& matrix) {
    for (int i = 0; i < matrix._rows; ++i) {
        is >> matrix._data[i];
    }

    return is;
}
