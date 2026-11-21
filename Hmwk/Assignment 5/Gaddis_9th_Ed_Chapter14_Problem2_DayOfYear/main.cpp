/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 12:10 PM
 * Purpose:  Gaddis 9th Ed. Chapter 14 Problem 2 - Day of the Year
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "DayOfYear.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    DayOfYear dt{};

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    for (size_t i{0}; i <= 366; i++) {
        dt = i;
        dt.prntDte();
    }

    // Clean up memory and files

    // Exit the Program
    return 0;
}
