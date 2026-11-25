/*
 * File: main.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 12:47 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 6 - Publishing Company
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "Book.h"
#include "Magazine.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    Book book{"Cook Book", "Anthony Morales", 121, 2026, 11.99f};
    Magazine magzine{"Cool Magazine", 2026, 11, 32, 4.99f, 49.99f};

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    book.print();
    magzine.print();

    cout << "Updating Cook Book Price\n";
    book.setPrce(16.99f);
    book.print();

    cout << "Updating Magazine Yearly Subscription Price\n";
    magzine.setSbPr(46.99f);
    magzine.print();
    // Clean up memory and files

    // Exit the Program
    return 0;
}
