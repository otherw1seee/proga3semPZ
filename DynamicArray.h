#pragma once

#include <iostream>
#include <ostream>

template <typename T>
class DynamicArray{
private:
    T* data;
    int size;
public:
    DynamicArray(int n);
    ~DynamicArray();
    DynamicArray(const DynamicArray& other);
    void print();
    bool set(int index, T value);
    T get(int index) const;
    bool pushBack(T value);
    void add(const DynamicArray& other);
    void subtract(const DynamicArray& other);
    int getSize() const;
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const DynamicArray<T>& arr);

template <typename T>
double distance(const DynamicArray<T>& a, const DynamicArray<T>& b);