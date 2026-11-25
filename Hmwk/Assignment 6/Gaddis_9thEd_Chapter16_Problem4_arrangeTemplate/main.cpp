/*
 * File: main.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 2:19 PM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 4 - arrange Function Template
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes
template<typename T>
void swapVal(T &, T &);

template<typename U>
void arrange(U &, U &, U &);

template<typename V>
void prntArry(V [], size_t);

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables

    // Initialize Variables
    const unsigned int ARRSIZE{3};

    int array1[ARRSIZE]{7, 4, 3};
    float array2[ARRSIZE]{14.32, 9.54, 10.11};
    char array3[ARRSIZE]{'a', 'H', 'C'};

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "Before Sorting: ";
    prntArry(array1, ARRSIZE);
    arrange(array1[0], array1[1], array1[2]);
    cout << "After Sorting: ";
    prntArry(array1, ARRSIZE);

    cout << "Before Sorting: ";
    prntArry(array2, ARRSIZE);
    arrange(array2[0], array2[1], array2[2]);
    cout << "After Sorting: ";
    prntArry(array2, ARRSIZE);

    cout << "Before Sorting: ";
    prntArry(array3, ARRSIZE);
    arrange(array3[0], array3[1], array3[2]);
    cout << "After Sorting: ";
    prntArry(array3, ARRSIZE);
    // Clean up memory and files

    // Exit the Program
    return 0;
}

template<typename T>
void swapVal(T &a, T &b) {
    T temp{a};
    a = b;
    b = temp;
}

template<typename U>
void arrange(U &a, U &b, U &c) {
    if (a > b)
        swapVal(a, b);
    if (a > c)
        swapVal(a, c);
    if (b > c)
        swapVal(b, c);
}


template<typename V>
void prntArry(V array[], size_t size) {
    for (unsigned int i{0}; i < size; i++)
        cout << array[i] << (i < size - 1 ? " " : "\n");
}
