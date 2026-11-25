/*
 * File: main.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 3:21 PM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 5 - Sum of Squares Function Template
 */

// System Libraries
#include <iostream> // Input Output Library
#include <cstdlib>  // C Standard Library
#include <ctime>    // C Time Library

using namespace std;

// User Libraries

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes
template<typename T>
T sumSq(T [], size_t);

template<typename U>
// Generates random values from [1, 15]
void filArry(U [], size_t);

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed
    srand(time(0));

    // Declare Variables
    const unsigned int ARRSIZE{5};

    int array1[ARRSIZE];
    unsigned short array2[ARRSIZE];
    long long array3[ARRSIZE];
    unsigned char array4[ARRSIZE];
    float array5[ARRSIZE];

    // Initialize Variables
    filArry(array1, ARRSIZE);
    filArry(array2, ARRSIZE);
    filArry(array3, ARRSIZE);
    filArry(array4, ARRSIZE);
    filArry(array5, ARRSIZE);

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "int Array Sum of Squares: " << sumSq(array1, ARRSIZE) << '\n';
    cout << "unsigned short Array Sum of Squares: " << sumSq(array2, ARRSIZE) << '\n';
    cout << "long long Array Sum of Squares: " << sumSq(array3, ARRSIZE) << '\n';
    cout << "unsigned char Array Sum of Squares: " << static_cast<int>(sumSq(array4, ARRSIZE)) << '\n';
    cout << "float Array Sum of Squares: " << sumSq(array5, ARRSIZE) << '\n';

    // Clean up memory and files

    // Exit the Program
    return 0;
}


template<typename T>
T sumSq(T array[], size_t size) {
    T sum{0};
    for (size_t i{0}; i < size; ++i)
        sum += array[i] * array[i];
    return sum;
}

template<typename U>
void filArry(U array[], size_t size) {
    for (size_t i{0}; i < size; ++i)
        array[i] = static_cast<U>(rand() % 16 + 1);
}