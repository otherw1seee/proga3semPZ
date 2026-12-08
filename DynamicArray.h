#pragma once

#include <iostream>
#include <ostream>

template <typename T>
class DynamicArray{
private:
    T* data;
    int size;
public:
    class ElementProxy {
    private:
        DynamicArray<T>* arr;
        int index;
    public:
        ElementProxy(DynamicArray<T>* arr, int index);
        operator T() const;
        ElementProxy& operator=(T value);
    };

    DynamicArray(int n);
    ~DynamicArray();
    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    DynamicArray& operator=(DynamicArray&& other) noexcept;
    void print();
    bool set(int index, T value);
    T get(int index) const;
    bool pushBack(T value);
    void add(const DynamicArray& other);
    void subtract(const DynamicArray& other);
    int getSize() const;

    ElementProxy operator[](int index);
    const T& operator[](int index) const;

    bool operator==(const DynamicArray& other) const;
    bool operator!=(const DynamicArray& other) const;

    DynamicArray& operator+=(const DynamicArray& other);
    DynamicArray& operator-=(const DynamicArray& other);
    DynamicArray& operator+=(T value);
    DynamicArray& operator-=(T value);

    T* begin();
    T* end();
    const T* begin() const;
    const T* end() const;
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const DynamicArray<T>& arr);

template <typename T>
double distance(const DynamicArray<T>& a, const DynamicArray<T>& b);