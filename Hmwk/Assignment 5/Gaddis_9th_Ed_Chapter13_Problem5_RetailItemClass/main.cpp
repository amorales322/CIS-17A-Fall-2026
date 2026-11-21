/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 8:47 PM
 * Purpose: Gaddis 9th Ed, Chapter 13 Problem 5 - RetailItem Class
 */

// System Libraries
#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

// User Libraries
#include "RetailItem.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    RetailItem item1{"Jacket", 12, 59.95};
    RetailItem item2{"Designer Jeans", 40, 34.95};
    RetailItem item3{"Shirt", 20, 24.95};

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "Item 1:\n";
    item1.prntItm();

    cout << "Item 2:\n";
    item2.prntItm();

    cout << "Item 3:\n";
    item3.prntItm();

    // Clean up memory and files

    // Exit the Program
    return 0;
}
