/*
 * File: main.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 2:10 PM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 3 - Multiple Parameter Templates
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes
template<typename T1, typename T2>
void showValues(T1, T2);

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    int val1{12};
    float val2{3.1415826f};
    char val3{'H'};
    char *val4 = {&val3};
    // Specified by the problem
    long double val5{3.141592653589793L};

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "int, float\n";
    showValues(val1, val2);

    cout << "int, char\n";
    showValues(val1, val3);

    cout << "int, char *\n";
    showValues(val1, val4);

    cout << "int, long double\n";
    showValues(val1, val5);

    // Clean up memory and files

    // Exit the Program
    return 0;
}


template<typename T1, typename T2>
void showValues(T1 a, T2 b) {
    cout << "Type 1 Value: " << a << ", Size in Bytes: " << sizeof(T1) << '\n';
    cout << "Type 2 Value: " << b << ", Size in Bytes: " << sizeof(T2) << "\n\n";
}
