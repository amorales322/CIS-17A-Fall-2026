/*
* File: main.cpp
 * Author: Anthony Morales
 * Created on November 7, 2026, 12:18 AM
 * Purpose: Gaddis 9th Ed. Chapter 13 Problem 1 - Date Class
 */

// System Libraries
#include <iostream> // Input Output Library
#include <climits>  // C Numeric Limits Library
using namespace std;

// User Libraries
#include "Date.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes
int getInpt(const char *, int, int);

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    unsigned char month{static_cast<unsigned char>(getInpt("Enter month: ", 1, 12))};
    unsigned char day{static_cast<unsigned char>(getInpt("Enter day: ", 1, 31))};
    unsigned short year{static_cast<unsigned short>(getInpt("Enter year: ", 1, SHRT_MAX))};
    Date date(day, month, year);

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << '\n';
    cout << date.getDate(Format::MDY) << '\n';
    cout << date.getDate(Format::AM_MDY) << '\n';
    cout << date.getDate(Format::DMY) << '\n';

    // Clean up memory and files

    // Exit the Program
    return 0;
}

int getInpt(const char *prompt, const int min = INT_MIN, const int max = INT_MAX) {
    int input;
    cout << prompt;
    cin >> input;

    if (input >= min && input <= max)
        return input;

    cout << "Invalid Option. ";
    return getInpt(prompt, min, max);
}
