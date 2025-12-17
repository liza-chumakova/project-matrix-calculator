#pragma once
#include <iostream>
#include "mathVector.h"

template<typename T>
class Matrix : protected MathVector<MathVector<T>> {
protected:
    int _rows;
    int _cols;
    using MathVector<MathVector<T>>::_data;

public:
    Matrix();
    Matrix(int rows, int cols);
    Matrix(const Matrix& other);
    //конструктор по вектору векторов
    Matrix(const MathVector<MathVector<T>>& mathVec);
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
    Matrix<T> operator*(const T scalar) const;

    bool operator==(const Matrix& other) const;
    bool operator!=(const Matrix& other) const;

    template<typename U>
    friend std::ostream& operator<<(std::ostream& os, const Matrix<U>& matrix);
    
    template<typename U>
    friend std::istream& operator>>(std::istream& is, Matrix<U>& matrix);
};

template<typename T>
Matrix<T>::Matrix() : _rows(0), _cols(0) {
    _data = nullptr;
}

template<typename T>
Matrix<T>::Matrix(int rows, int cols) : _rows(rows), _cols(cols) {
    _data = new MathVector<T>[rows];
    for (int i = 0; i < _rows; ++i) {
        _data[i] = MathVector<T>(cols);
    }
    // for (int i = 0; i < rows; ++i) {
    //     (*this)[i] = MathVector<T>(cols);
    // }
    // this->_size = rows;
    // this->_capacity = rows;
    // this->_data = new MathVector<T>[rows];
    // for (int i = 0; i < rows; ++i) {
    //     this->_data[i] = MathVector<T>(cols);
    // }
}

template<typename T>
Matrix<T>::Matrix(const Matrix& other) : _rows(other._rows), _cols(other._cols) {
    _data = new MathVector<T>[other._rows];
    for (int i = 0; i < other._rows; ++i) {
        _data[i] = other._data[i];
    }
}

template<typename T>
Matrix<T>::Matrix(const MathVector<MathVector<T>>& mathVec) : MathVector<MathVector<T>>(mathVec) 
{
    //вектор не пустой
    if (mathVec.size() == 0) {
        _rows = 0;
        _cols = 0;
        return;
    }
    
    _rows = mathVec.size();
    _cols = mathVec[0].size();
    
    // все строки матрицы имеют одинаковую длину
    for (int i = 1; i < _rows; ++i) {
        if (mathVec[i].size() != _cols) {
            throw std::logic_error("All rows must have the same number of columns");
        }
    }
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
    //delete[] _data;
}

template<typename T>
Matrix<T>& Matrix<T>::operator=(const Matrix& other) {
    // this->MathVector<MathVector<T>>::operator=(other);
    // return *this;

    delete[] _data;
    _data = nullptr;

    _data = new MathVector<T>[other._rows];
    for (int i = 0; i < other._rows; ++i) {
        _data[i] = other._data[i];
    }
    _rows = other._rows;
    _cols = other._cols;

    return *this;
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
    if (row < 0 || row >= _rows || col < 0 || col >= _cols) {
        throw std::out_of_range("Matrix index out of range");
    }

    return _data[row][col];
}

template<typename T>
const T& Matrix<T>::element(int row, int col) const {
    if (row < 0 || row >= _rows || col < 0 || col >= _cols) {
        throw std::out_of_range("Matrix index out of range");
    }

    return _data[row][col];
}

template<typename T>
MathVector<T>& Matrix<T>::operator[](int row) {
    if (row < 0 || row >= _rows) {
        throw std::out_of_range("Matrix row index out of range");
    }

    return _data[row];
}

template<typename T>
Matrix<T> Matrix<T>::operator+(const Matrix<T>& other) const {
    if (_rows != other._rows || _cols != other._cols) {
        throw std::logic_error("Matrices must have same dimensions for addition");
    }

    Matrix<T> result(_rows, _cols);
    for (int i = 0; i < _rows; ++i) {
        for (int j = 0; j < _cols; ++j) {
            //result._data[i][j] = _data[i][j] + other._data[i][j];
            result.element(i, j) = element(i, j) + other.element(i, j);
        }
    }

    return result;
}

template<typename T>
Matrix<T> Matrix<T>::operator-(const Matrix<T>& other) const {
    if (_rows != other._rows || _cols != other._cols) {
        throw std::logic_error("Matrices must have same dimensions for subtraction");
    }

    Matrix<T> result(_rows, _cols);
    for (int i = 0; i < _rows; ++i) {
        for (int j = 0; j < _cols; ++j) {
            result._data[i][j] = _data[i][j] - other._data[i][j];
        }
    }

    return result;
}

template<typename T>
Matrix<T> Matrix<T>::operator*(const Matrix<T>& other) const {
    if (_cols != other._rows) {
        throw std::logic_error("Matrix dimensions don't match for multiplication");
    }

    Matrix<T> result(_rows, other._cols);
    for (int i = 0; i < _rows; ++i) {
        for (int j = 0; j < other._cols; ++j) {
            result._data[i][j] = T();
            for (int k = 0; k < _cols; ++k) {
                result._data[i][j] += _data[i][k] * other._data[k][j];
            }
        }
    }

    return result;
}

template<typename T>
Matrix<T> Matrix<T>::operator*(const T scalar) const {
    Matrix<T> result(_rows, _cols);
        for (int i = 0; i < _rows; ++i) {
            for (int j = 0; j < _cols; ++j) {
                result._data[i][j] = _data[i][j] * scalar;
            }
        }

    return result;
}

template <typename T>
bool Matrix<T>::operator==(const Matrix& other) const
{
    std::cout<< "Testttt this: " << (const void *)_data << std::endl;
    std::cout<< "Testttt other: " << (const void *)other._data << std::endl;
    if (_rows != other._rows) return false;
    if (_cols != other._cols) return false;
    for (int i = 0; i < _cols; ++i) 
    {
        for (int j = 0; j < _rows; ++j) {
            std::cout<< "Testttt " << i << " " << j << "<<<<" << std::endl;
            if (_data[i][j] != other._data[i][j]) return false;
        }
        //std::cout << "operator: " << i << " , " << _data[i] << " " << other._data[i] << std::endl;
    }
    return true;
}

template <typename T>
bool Matrix<T>::operator!=(const Matrix& other) const
{
    return (!(*this == other));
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
