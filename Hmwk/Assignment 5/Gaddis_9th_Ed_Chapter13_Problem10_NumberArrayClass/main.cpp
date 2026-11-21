/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 9:41 PM
 * Purpose:  Gaddis 9th Ed. Chapter 13 Problem 10 - Number Array Class
 */

// System Libraries
#include <iostream> // Input Output Library
#include <ctime>    // C Time Library
#include <cstdlib>  // C Standard Library
using namespace std;

// User Libraries
#include "NumberArray.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed
    srand(time(0));

    // Declare Variables
    NumberArray array(25, true);

    // Initialize Variables

    // Map/Process the Inputs -> Outputs
    cout << "Contents of Array: ";
    array.print();
    cout << "Array Size: " << array.getSize() << '\n';
    cout << "Array Maximum: " << array.getMax() << '\n';
    cout << "Array Minimum: " << array.getMin() << '\n';
    cout << "Array Average: " << array.getAvg() << "\n\n";

    cout << "Storing 2.5 at beginning of array.\n";
    array[0] = 2.5f;
    array.print();

    // Display Inputs/Outputs

    // Clean up memory and files

    // Exit the Program
    return 0;
}
