/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 1:05 PM
 * Purpose:  Gaddis 9th Ed. Chapter 14 Problem 3 - Day of the Year Modifications
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "DayOfYear.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables

    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    for (size_t i{1}; i <= 31; i++) {
        DayOfYear dt(MONTHS::JANUARY, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 28; i++) {
        DayOfYear dt(MONTHS::FEBRUARY, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 31; i++) {
        DayOfYear dt(MONTHS::MARCH, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 30; i++) {
        DayOfYear dt(MONTHS::APRIL, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 31; i++) {
        DayOfYear dt(MONTHS::MAY, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 30; i++) {
        DayOfYear dt(MONTHS::JUNE, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 31; i++) {
        DayOfYear dt(MONTHS::JULY, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 31; i++) {
        DayOfYear dt(MONTHS::AUGUST, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 30; i++) {
        DayOfYear dt(MONTHS::SEPTEMBER, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 31; i++) {
        DayOfYear dt(MONTHS::OCTOBER, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 30; i++) {
        DayOfYear dt(MONTHS::NOVEMBER, i);
        dt.prntDte();
    }
    for (size_t i{1}; i <= 31; i++) {
        DayOfYear dt(MONTHS::DECEMBER, i);
        dt.prntDte();
    }


    // Clean up memory and files

    // Exit the Program
    return 0;
}
