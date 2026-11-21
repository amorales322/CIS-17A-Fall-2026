/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 11:40 PM
 * Purpose:  Gaddis 9th Ed. Chapter 14 Problem 1 - Participant Class
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "Participant.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    Participant p1{"Anthony", "Morales", "RCC"};
    Participant p2{"David", "Smith", "MVC"};
    Participant p3{"Tim", "Cook", "RCC"};

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    p1.getRec();
    cout << '\n';
    p2.getRec();
    cout << '\n';
    p3.getRec();
    cout << "\n\n";

    Participant::getTtl();

    cout << "\nEditing Participant 1's Information\n";
    p1.setRec("", "", "Cal Poly Pomona");
    p1.getRec();

    // Clean up memory and files

    // Exit the Program
    return 0;
}
