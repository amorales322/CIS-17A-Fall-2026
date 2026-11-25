/*
 * File: main.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 1:50 PM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 1 - Date Class Modification (Derived from Chapter 14 Problem 8, which is derived from Chapter 13 Problem 1)
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "Date.h"
#include "InvalidMonth.h"
#include "InvalidDay.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables

    // When getting user input directly the input is validated, since I am assigning the value directly without
    // any input validation, this is where execptions are raised and a default value is assigned
    Date date{21, 12, 2026};
    Date date2{22, 14, 2026};

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "Date 1: " << date << '\n';
    cout << "Date 2: " << date2 << '\n';

    // Clean up memory and files

    // Exit the Program
    return 0;
}
