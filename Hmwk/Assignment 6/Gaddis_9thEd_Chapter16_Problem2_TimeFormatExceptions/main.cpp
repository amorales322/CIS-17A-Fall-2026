/*
 * File: main.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 11:23 AM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 2 - Time Format Exceptions
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "MilTime.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes
void getInpt(int &, int &);

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    int milHrs;
    int milSec;
    cout << "Enter military time (ex. 16:30:00): ";
    getInpt(milHrs, milSec);

    // Initialize Variables
    MilTime time{static_cast<unsigned short>(milHrs), static_cast<unsigned char>(milSec)};

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "Military Time: " << time.getHour() << '\n';
    cout << "Standard Time: " << time.getStHr() << '\n';


    // Clean up memory and files

    // Exit the Program
    return 0;
}

void getInpt(int &hours, int &seconds) {
    string input;
    cin >> input;
    if (input.length() == 8) {
        int tempHrs;
        int tempSec;
        istringstream buffer{input};

        buffer >> tempHrs;
        buffer.ignore(1);
        buffer >> tempSec;
        // To get hours
        tempHrs = tempHrs * 100 + tempSec;

        buffer.ignore(1);
        buffer >> tempSec;

        if (tempHrs >= 0 && tempHrs <= 2359 && tempSec >= 0 && tempSec <= 59 && tempHrs % 100 <= 59) {
            hours = tempHrs;
            seconds = tempSec;
            return;
        }
    }

    cout << "Invalid Input, Enter new Input: ";
    return getInpt(hours, seconds);
}
