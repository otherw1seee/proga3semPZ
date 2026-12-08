#include "DynamicArray.h"
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <cmath>
#include <string>

template <typename T>
DynamicArray<T>::DynamicArray(int n){
    if (n <= 0) {
        throw std::invalid_argument("Invalid array size");
    }
    size = n;
    data = new T[size];

    for(int i=0; i<size; i++){
        data[i] = T{};
    }
}

template <typename T>
DynamicArray<T>::~DynamicArray(){  
    delete[] data;
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray<T> &other){
    size = other.size;
    data = new T[size];

    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& other) {
    if (this == &other) {
        return *this;
    }

    T* newData = new T[other.size];

    for (int i = 0; i < other.size; i++) {
        newData[i] = other.data[i];
    }

    delete[] data;

    data = newData;
    size = other.size;

    return *this;
}

template <typename T>
DynamicArray<T>::DynamicArray(DynamicArray<T>&& other) noexcept {
    data = other.data;
    size = other.size;

    other.data = nullptr;
    other.size = 0;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray<T>&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    delete[] data;

    data = other.data;
    size = other.size;

    other.data = nullptr;
    other.size = 0;

    return *this;
}

template <typename T>
void DynamicArray<T>::print(){
    for(int i=0; i<size; i++){
        std::cout << data[i] << ' ';
    }
}

template <typename T>
bool DynamicArray<T>::set(int index, T value){
    if (index < 0 || index >= size){
        throw std::out_of_range("Index out of range");
    }

    if constexpr (std::is_integral_v<T>) {
        if (value < -100 || value > 100) {
            throw std::invalid_argument("Value must be from -100 to 100");
        }
    }

    data[index] = value;
    return true;
}

template <typename T>
T DynamicArray<T>::get(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

template <typename T>
bool DynamicArray<T>::pushBack(T value) {
    if constexpr (std::is_integral_v<T>) {
        if (value < -100 || value > 100) {
            throw std::invalid_argument("Value must be from -100 to 100");
        }
    }

    T* newData = new T[size + 1];

    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    newData[size] = value;

    delete[] data;

    data = newData;
    size++;

    return true;
}

template <typename T>
void DynamicArray<T>::add(const DynamicArray<T>& other) {
    if (size != other.size) {
        throw std::out_of_range("Arrays have different sizes");
    }
    for (int i = 0; i < size; i++) {
        data[i] += other.data[i];
    }
}

template <typename T>
void DynamicArray<T>::subtract(const DynamicArray<T>& other) {
    if (size != other.size) {
        throw std::out_of_range("Arrays have different sizes");
    }

    if constexpr (std::is_arithmetic_v<T>) {
        for (int i = 0; i < size; i++) {
            data[i] -= other.data[i];
        }
    }
    else {
        throw std::bad_typeid();
    }
}

template <typename T>
int DynamicArray<T>::getSize() const {
    return size;
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const DynamicArray<T>& arr) {
    for (int i = 0; i < arr.getSize(); i++) {
        out << arr.get(i) << ' ';
    }
    return out;
}

template <typename T>
double distance(const DynamicArray<T>& a, const DynamicArray<T>& b) {
    if (a.getSize() != b.getSize()) {
        throw std::invalid_argument("Arrays have different sizes");
    }

    if constexpr (std::is_arithmetic_v<T>) {
        double sum = 0;

        for (int i = 0; i < a.getSize(); i++) {
            double difference = static_cast<double>(a.get(i)) - static_cast<double>(b.get(i));
            sum += difference * difference;
        }

        return std::sqrt(sum);
    }
    else {
        throw std::bad_typeid();
    }
}


template <typename T>
DynamicArray<T>::ElementProxy::ElementProxy(DynamicArray<T>* arr, int index) {
    this->arr = arr;
    this->index = index;
}

template <typename T>
DynamicArray<T>::ElementProxy::operator T() const {
    return arr->get(index);
}

template <typename T>
typename DynamicArray<T>::ElementProxy& DynamicArray<T>::ElementProxy::operator=(T value) {
    arr->set(index, value);
    return *this;
}

template <typename T>
typename DynamicArray<T>::ElementProxy DynamicArray<T>::operator[](int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of range");
    }
    return ElementProxy(this, index);
}

template <typename T>
const T& DynamicArray<T>::operator[](int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

template <typename T>
bool DynamicArray<T>::operator==(const DynamicArray<T>& other) const {
    if (size != other.size) {
        return false;
    }

    for (int i = 0; i < size; i++) {
        if (data[i] != other.data[i]) {
            return false;
        }
    }

    return true;
}

template <typename T>
bool DynamicArray<T>::operator!=(const DynamicArray<T>& other) const {
    return !(*this == other);
}


template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray<T>& other) {
    for (int i = 0; i < size; i++) {
        T value = T{};

        if (i < other.size) {
            value = other.data[i];
        }

        if constexpr (std::is_integral_v<T>) {
            set(i, data[i] + value);
        }
        else {
            data[i] += value;
        }
    }

    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(const DynamicArray<T>& other) {
    for (int i = 0; i < size; i++) {
        T value = T{};

        if (i < other.size) {
            value = other.data[i];
        }

        if constexpr (std::is_arithmetic_v<T>) {
            if constexpr (std::is_integral_v<T>) {
                set(i, data[i] - value);
            }
            else {
                data[i] -= value;
            }
        }
        else {
            throw std::bad_typeid();
        }
    }

    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(T value) {
    for (int i = 0; i < size; i++) {
        if constexpr (std::is_integral_v<T>) {
            set(i, data[i] + value);
        }
        else {
            data[i] += value;
        }
    }

    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator-=(T value) {
    for (int i = 0; i < size; i++) {
        if constexpr (std::is_arithmetic_v<T>) {
            if constexpr (std::is_integral_v<T>) {
                set(i, data[i] - value);
            }
            else {
                data[i] -= value;
            }
        }
        else {
            throw std::bad_typeid();
        }
    }

    return *this;
}


template <typename T>
T* DynamicArray<T>::begin() {
    return data;
}

template <typename T>
T* DynamicArray<T>::end() {
    return data + size;
}

template <typename T>
const T* DynamicArray<T>::begin() const {
    return data;
}

template <typename T>
const T* DynamicArray<T>::end() const {
    return data + size;
}

template class DynamicArray<int>;
template class DynamicArray<std::string>;

template std::ostream& operator<<(std::ostream& out, const DynamicArray<int>& arr);
template std::ostream& operator<<(std::ostream& out, const DynamicArray<std::string>& arr);

template double distance(const DynamicArray<int>& a, const DynamicArray<int>& b);
template double distance(const DynamicArray<std::string>& a, const DynamicArray<std::string>& b);