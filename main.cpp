#include "DynamicArray.h"
#include <iostream>
#include <windows.h>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <limits>
#undef max

DynamicArray<int> vvodIntArray() {
    int size;
    std::cout << "Enter array size:\n";
    std::cin >> size;

    while (size <= 0) {
        std::cout << "Size must be greater than zero. Try again:\n";
        std::cin >> size;
    }

    DynamicArray<int> arr(size);

    for (int i = 0; i < size; i++) {
        int value;
        std::cout << "Enter value for index " << i << " (from -100 to 100):\n";
        std::cin >> value;

        try {
            arr.set(i, value);
        }
        catch (const std::invalid_argument& error) {
            std::cout << error.what() << ". Try again:\n";
            i--;
        }
    }

    return arr;
}

DynamicArray<std::string> vvodStringArray() {
    int size;
    std::cout << "Enter string array size:\n";
    std::cin >> size;

    while (size <= 0) {
        std::cout << "Size must be greater than zero. Try again:\n";
        std::cin >> size;
    }

    DynamicArray<std::string> arr(size);

    for (int i = 0; i < size; i++) {
        std::string value;
        std::cout << "Enter string for index " << i << ":\n";
        std::cin >> value;
        arr.set(i, value);
    }

    return arr;
}

int main() {
    SetConsoleOutputCP(65001);

    std::cout << "INTEGER ARRAYS\n";

    std::cout << "Enter the FIRST array:\n";
    DynamicArray<int> arr1 = vvodIntArray();

    std::cout << "Enter the SECOND array:\n";
    DynamicArray<int> arr2 = vvodIntArray();

    std::cout << "First array: " << arr1 << "\n";
    std::cout << "Second array: " << arr2 << "\n";

    std::cout << "\n";
    std::cout << "GETTING AN ELEMENT\n";

    int index;
    std::cout << "Enter element index in the first array:\n";
    std::cin >> index;

    try {
        std::cout << "Element: " << arr1.get(index) << "\n";
    }
    catch (const std::out_of_range& error) {
        std::cout << error.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "DISTANCE BETWEEN ARRAYS\n";

    try {
        std::cout << "Distance: " << distance(arr1, arr2) << "\n";
    }
    catch (const std::invalid_argument& error) {
        std::cout << error.what() << "\n";
    }

    std::cout << "\n";
    std::cout << "STRING ARRAYS\n";

    DynamicArray<std::string> words = vvodStringArray();

    std::cout << "String array: " << words << "\n";

    try {
        std::cout << distance(words, words) << "\n";
    }
    catch (const std::bad_typeid& error) {
        std::cout << "Distance is not available for this type\n";
    }

    std::cout << "\n";
    std::cout << "TESTING INTEGER VALUE CHECK\n";

    int value;
    std::cout << "Enter value to check (from -100 to 100):\n";
    std::cin >> value;

    try {
        arr1.set(0, value);
        std::cout << "Value successfully accepted\n";
    }
    catch (const std::invalid_argument& error) {
        std::cout << error.what() << "\n";
    }

    std::cout << "\nFirst array: " << arr1 << "\n";

    std::cout << "\nPress Enter to exit...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();

    return 0;
}