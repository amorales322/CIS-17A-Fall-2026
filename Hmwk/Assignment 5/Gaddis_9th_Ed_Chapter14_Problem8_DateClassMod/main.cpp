/*
* File: main.cpp
 * Author: Anthony Morales
 * Created on November 21, 2026, 9:49 AM
 * Purpose: Gaddis 9th Ed. Chapter 14 Problem 8 - Date Class Modification
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "Date.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    Date date{};
    Date date2{};

    cout << "Enter Date (MM/DD/YYYY): ";
    cin >> date;

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << '\n';
    cout << date << '\n';
    cout << "After incrementing the date: " << ++date << '\n';
    cout << "After decrementing the date: " << --date << '\n';

    cout << "Enter New Date (MM/DD/YYYY): ";
    cin >> date2;

    cout << "Difference between the two dates: " << date2 - date << '\n';

    // Clean up memory and files

    // Exit the Program
    return 0;
}
