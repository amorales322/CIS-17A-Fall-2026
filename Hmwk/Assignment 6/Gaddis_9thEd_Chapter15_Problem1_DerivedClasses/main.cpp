/*
 * File: main.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 11:35 AM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 1 - Derived Classes
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "ProductionWorker.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv)
{
    // Set random number seed

    // Declare Variables
    ProductionWorker worker;
    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "Default Worker State:\n";
    worker.print();
    cout << "\nAfter Declaring a new worker with information specified: ";
    worker = ProductionWorker("Anthony Morales", "(999) 999-9999", "01/01/2026", true, 17.25f);
    worker.print();

    // Clean up memory and files

    // Exit the Program
    return 0;
}
