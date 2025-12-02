#pragma once
#include "matrix.h"

template<typename T>
class TriangleMatrix : public Matrix<T> {
private:
    int _startIndex;
    
    // Вспомогательный метод для вычисления размера вектора
    int rowSize(int i) const {
        return this->_cols - i - _startIndex;
    }
    
    // находится ли элемент в верхней части
    bool isStored(int row, int col) const {
        return col >= row + _startIndex;
    }

public:
    TriangleMatrix();
    TriangleMatrix(int n, int startIndex = 0);
    TriangleMatrix(const TriangleMatrix& other);
    TriangleMatrix(std::initializer_list<std::initializer_list<T>> list);

    T& element(int row, int col);
    const T& element(int row, int col) const;
    MathVector<T>& operator[](int row);

    TriangleMatrix<T> operator+(const TriangleMatrix<T>& other) const;
    TriangleMatrix<T> operator-(const TriangleMatrix<T>& other) const;
    TriangleMatrix<T> operator*(const TriangleMatrix<T>& other) const;
    TriangleMatrix<T> operator*(const T scalar) const;

    TriangleMatrix& operator=(const TriangleMatrix& other);

    template<typename U>
    friend std::ostream& operator<<(std::ostream& os, const TriangleMatrix<U>& matrix);
    
    template<typename U>
    friend std::istream& operator>>(std::istream& is, TriangleMatrix<U>& matrix);
};

template<typename T>
TriangleMatrix<T>::TriangleMatrix() : Matrix<T>(), _startIndex(0) {}

template<typename T>
TriangleMatrix<T>::TriangleMatrix(int n, int startIndex) : _startIndex(startIndex) {
    if (startIndex < 0 || startIndex >= n) {
        throw std::logic_error("Invalid start index for triangle matrix");
    }
    
    this->_rows = n;
    this->_cols = n;
    this->_data = new MathVector<T>[n];

    for (int i = 0; i < n; ++i) {
        this->_data[i] = MathVector<T>(rowSize(i));
    }
}

template<typename T>
TriangleMatrix<T>::TriangleMatrix(const TriangleMatrix& other): _startIndex(other._startIndex) {
    this->_rows = other._rows;
    this->_cols = other._cols;
    this->_data = new MathVector<T>[this->_rows];
    
    for (int i = 0; i < this->_rows; ++i) {
        this->_data[i] = other._data[i];
    }
}

template<typename T>
TriangleMatrix<T>::TriangleMatrix(std::initializer_list<std::initializer_list<T>> list) {
    int n = list.size();
    if (n == 0) {
        this->_rows = 0;
        this->_cols = 0;
        this->_data = nullptr;
        _startIndex = 0;
        return;
    }

    for (const auto& row : list) {
        if (row.size() != n) {
            throw std::logic_error("Triangle matrix must be square");
        }
    }
    
    this->_rows = n;
    this->_cols = n;
    _startIndex = 0;
    
    this->_data = new MathVector<T>[n];
    
    int i = 0;
    for (const auto& row : list) {
        this->_data[i] = MathVector<T>(rowSize(i));
        
        int j_internal = 0;
        int j_global = i + _startIndex;
        for (const auto& element : row) {
            // только элементы начиная с диагонали или выше
            if (j_global >= i + _startIndex) {
                this->_data[i][j_internal] = element;
                j_internal++;
            }
            j_global++;
        }
        i++;
    }
}

template<typename T>
T& TriangleMatrix<T>::element(int row, int col) {
    if (row < 0 || row >= this->_rows || col < 0 || col >= this->_cols) {
        throw std::logic_error("index out of range");
    }
    
    // Если элемент в нижнем треугольнике
    if (!isStored(row, col)) {
        throw std::logic_error("Accessing zero element in triangle matrix");
    }
    
    int internal_col = col - row - _startIndex;
    return this->_data[row][internal_col];
}

template<typename T>
const T& TriangleMatrix<T>::element(int row, int col) const {
    if (row < 0 || row >= this->_rows || col < 0 || col >= this->_cols) {
        throw std::logic_error("TriangleMatrix index out of range");
    }
    
    if (!isStored(row, col)) {
        throw std::logic_error("Accessing zero element in triangle matrix");
    }
    
    int internal_col = col - row - _startIndex;
    return this->_data[row][internal_col];
}

template<typename T>
MathVector<T>& TriangleMatrix<T>::operator[](int row) {
    if (row < 0 || row >= this->_rows) {
        throw std::logic_error("TriangleMatrix row index out of range");
    }
    return this->_data[row];
}

template<typename T>
TriangleMatrix<T>& TriangleMatrix<T>::operator=(const TriangleMatrix& other) {
    if (this == &other) {
        return *this;
    }
    
    delete[] this->_data;
    
    this->_rows = other._rows;
    this->_cols = other._cols;
    _startIndex = other._startIndex;
    this->_data = new MathVector<T>[this->_rows];
    
    for (int i = 0; i < this->_rows; ++i) {
        this->_data[i] = other._data[i];
    }
    
    return *this;
}

template<typename T>
TriangleMatrix<T> TriangleMatrix<T>::operator+(const TriangleMatrix<T>& other) const {
    if (this->_rows != other._rows || _startIndex != other._startIndex) {
        throw std::logic_error("Triangle matrices must have same sizes and start index for addition");
    }
    
    TriangleMatrix<T> result(this->_rows, _startIndex);
    
    for (int i = 0; i < this->_rows; ++i) {
        for (int j = 0; j < rowSize(i); ++j) {
            result._data[i][j] = this->_data[i][j] + other._data[i][j];
        }
    }
    
    return result;
}

template<typename T>
TriangleMatrix<T> TriangleMatrix<T>::operator-(const TriangleMatrix<T>& other) const {
    if (this->_rows != other._rows || _startIndex != other._startIndex) {
        throw std::logic_error("Triangle matrices must have same sizes and start index for sub");
    }
    
    TriangleMatrix<T> result(this->_rows, _startIndex);
    
    for (int i = 0; i < this->_rows; ++i) {
        for (int j = 0; j < rowSize(i); ++j) {
            result._data[i][j] = this->_data[i][j] - other._data[i][j];
        }
    }
    
    return result;
}

template<typename T>
TriangleMatrix<T> TriangleMatrix<T>::operator*(const TriangleMatrix<T>& other) const {
    if (this->_cols != other._rows || _startIndex != other._startIndex) {
        throw std::logic_error("Triangle matrix sizes don't match for multiplication");
    }
    
    TriangleMatrix<T> result(this->_rows, _startIndex);
    
    for (int i = 0; i < this->_rows; ++i) {
        for (int j = i + _startIndex; j < this->_cols; ++j) {
            T sum = T();
            for (int k = i + _startIndex; k <= j && k < this->_cols; ++k) {
                if (isStored(i, k) && isStored(k, j)) {
                    int internal_k_i = k - i - _startIndex;
                    int internal_j_k = j - k - _startIndex;
                    sum += this->_data[i][internal_k_i] * other._data[k][internal_j_k];
                }
            }
            result._data[i][j - i - _startIndex] = sum;
        }
    }
    
    return result;
}

template<typename T>
TriangleMatrix<T> TriangleMatrix<T>::operator*(const T scalar) const {
    TriangleMatrix<T> result(this->_rows, _startIndex);
    
    for (int i = 0; i < this->_rows; ++i) {
        for (int j = 0; j < rowSize(i); ++j) {
            result._data[i][j] = this->_data[i][j] * scalar;
        }
    }
    
    return result;
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const TriangleMatrix<T>& matrix) {
    for (int i = 0; i < matrix._rows; ++i) {
        // Выводим нули для нижнего треугольника
        for (int j = 0; j < matrix._startIndex + i; ++j) {
            os << T() << " ";
        }
        
        // Выводим хранимые элементы
        for (int j = 0; j < matrix.rowSize(i); ++j) {
            os << matrix._data[i][j];
            if (j < matrix.rowSize(i) - 1) {
                os << " ";
            }
        }
        
        // Выводим нули для завершения строки
        for (int j = matrix._cols; j < matrix._rows; ++j) {
            os << " " << T();
        }
        
        if (i < matrix._rows - 1) {
            os << std::endl;
        }
    }
    
    return os;
}

template<typename T>
std::istream& operator>>(std::istream& is, TriangleMatrix<T>& matrix) {
    for (int i = 0; i < matrix._rows; ++i) {
        // Пропускаем нули в начале строки
        for (int j = 0; j < matrix._startIndex + i; ++j) {
            T tmp;
            is >> tmp;
        }
        
        // Читаем хранимые элементы
        for (int j = 0; j < matrix.rowSize(i); ++j) {
            is >> matrix._data[i][j];
        }
        
        // Пропускаем оставшиеся элементы в строке (если есть)
        for (int j = matrix._cols; j < matrix._rows; ++j) {
            T tmp;
            is >> tmp;
        }
    }
    
    return is;
}