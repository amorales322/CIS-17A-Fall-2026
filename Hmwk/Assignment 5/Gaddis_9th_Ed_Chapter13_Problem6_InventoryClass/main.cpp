/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 9:11 PM
 * Purpose:  Gaddis 9th Ed. Chapter 13 Problem 6 - Inventory Class
 */

// System Libraries
#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

// User Libraries
#include "Inventory.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes
int getInpt(const char *);

float getFlt(const char *);

// Execution begins here at main
int main(int argc, char **argv)
{
    // Set random number seed

    // Declare Variables
    unsigned int itmNum{static_cast<unsigned int>(getInpt("Item Number"))};
    unsigned int itmQty{static_cast<unsigned int>(getInpt("Item Quantity"))};
    float itmPrce{getFlt("Item Price")};

    // Initialize Variables
    Inventory item{itmNum, itmQty, itmPrce};

    // Map/Process the Inputs -> Outputs
    cout << "\nInventory Item Info:\n";
    item.pntItem();
    cout << "Total Inventory Cost: $" << setprecision(2) << item.clcTtlC() << '\n';

    // Display Inputs/Outputs

    // Clean up memory and files

    // Exit the Program
    return 0;
}


int getInpt(const char* toGet) {
    int input;
    cout << "Enter the " << toGet << " (Positive Values Only): ";
    cin >> input;
    if (input >= 0)
        return input;

    cout << "Invalid input. ";
    return getInpt(toGet);
}

float getFlt(const char* toGet) {
    float input;
    cout << "Enter the " << toGet << " (Positive Values Only): ";
    cin >> input;
    if (input >= 0.0f)
        return input;

    cout << "Invalid input. ";
    return getInpt(toGet);
}