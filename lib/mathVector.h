#ifndef _MATH_VECTOR_H
#define _MATH_VECTOR_H

#include "vector.h"

template <typename T>
class MathVector : public TVector<T> {
public:
    using TVector<T>::_data;
    MathVector(const T* data, int n);
    MathVector(std::initializer_list<T> data);
    MathVector(int n);
    MathVector(const TVector<T>& other);
    MathVector();

    MathVector<T> operator+(const MathVector<T>& other) const;
    MathVector<T> operator-(const MathVector<T>& other) const;

    MathVector& operator=(const MathVector<T>& other);

    T operator*(const MathVector<T>& other) const;
    MathVector<T> operator*(T scalar) const;

    bool operator==(const MathVector<T>& other) const;
    bool operator!=(const MathVector<T>& other) const;

    friend std::ostream& operator<<(std::ostream& os, const MathVector<T>& vec) {
        os << "(";
        for (int i = 0; i < vec.size(); ++i) {
            os << vec[i];
            if (i < vec.size() - 1) os << ", ";
        }
        os << ")";

        return os;
    }
    
    friend std::istream& operator>>(std::istream& is, MathVector<T>& vec) {
        for (int i = 0; i < vec.size(); ++i) {
            is >> vec[i];
        }

        return is;
    }
};

template <typename T>
MathVector<T>::MathVector(): TVector<T>() {}

template <typename T>
MathVector<T>::MathVector(const T* data, int n): TVector<T>(data, n) {}

template <typename T>
MathVector<T>::MathVector(int size): TVector<T>(size) {}

template <typename T>
MathVector<T>::MathVector(std::initializer_list<T> data) : TVector<T>(data) {};

template <typename T>
MathVector<T>::MathVector(const TVector<T> &other): TVector<T>(other) {}

template <typename T>
MathVector<T> MathVector<T>::operator+(const MathVector<T> &other) const
{
    if (this->size() != other.size()) {
        throw std::invalid_argument("Vectors must have same size");
    }
    MathVector<T> result(other.size());
    for (int i = 0; i < other.size(); ++i) {
        result[i] = (*this)[i] + other[i];
    }
    return result;
}

template <typename T>
MathVector<T> MathVector<T>::operator-(const MathVector<T>&other) const
{
    if (this->size() != other.size()) {
        throw std::invalid_argument("Vectors must have same size");
    }
    MathVector<T> result(other.size());
    for (int i = 0; i < other.size(); ++i) {
        result[i] = (*this)[i] - other[i];
    }
    return result;
}

template <typename T>
T MathVector<T>::operator*(const MathVector<T>&other) const
{
    if (this->size() != other.size()) {
        throw std::logic_error("Vectors must have same size");
    }
    
    T result = T();
    for (int i = 0; i < other.size(); ++i) {
        result += (*this)[i] * other[i];
    }

    return result;
}

template <typename T>
MathVector<T> MathVector<T>::operator*(T scalar) const {
    MathVector<T> result(this->size());
    for (int i = 0; i < this->size(); ++i) {
        result[i] = (*this)[i] * scalar;
    }

    return result;
}

template <typename T>
MathVector<T>& MathVector<T>::operator=(const MathVector<T>& other)
{
    if (this != &other) {
        this->TVector<T>::operator=(other);
    }
    return *this;
}

template<typename T>
bool MathVector<T>::operator==(const MathVector<T>& other) const {
    if (this->size() != other.size()) {
        return false;
    }

    for (int i = 0; i < this->size(); ++i) {
        if ((*this)[i] != other[i]) {
            return false;
        }
    }

    return true;
}

template<typename T>
bool MathVector<T>::operator!=(const MathVector<T>& other) const {
    return (!(*this == other));
}

#endif //_MATH_VECTOR_H