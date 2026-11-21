/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 2:07 PM
 * Purpose:  Gaddis 9th Ed. Chapter 14 Problem 4 - NumDays Class
 */

// System Libraries
#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

// User Libraries
#include "NumDays.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    NumDays nDays{12};

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << fixed << setprecision(1);
    cout << "NumDays class initialized with 12 hours.\nInitial Number of Hours: " << nDays.getHrs() << '\n';
    cout << "In Days: " << nDays.clcDays() << "\n\n";
    cout << "After incrementing by an hour: " << (++nDays).getHrs() << '\n';
    cout << "In Days: " << nDays.clcDays() << "\n\n";

    nDays = nDays + 8;
    cout << "After updating by 8 hours: " << nDays.getHrs() << '\n';
    cout << "In Days: " << nDays.clcDays() << "\n\n";

    cout << "After decrementing by an hour to remove excess time: " << (--nDays).getHrs() << '\n';
    cout << "In Days: " << nDays.clcDays() << "\n\n";

    nDays = nDays - 4;
    cout << "After removing 4 extra hours accidentally added: " << nDays.getHrs() << '\n';
    cout << "In Days: " << nDays.clcDays() << '\n';

    // Clean up memory and files

    // Exit the Program
    return 0;
}
