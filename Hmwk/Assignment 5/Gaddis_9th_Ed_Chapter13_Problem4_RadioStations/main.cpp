/*
 * File:   main.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 6:37 PM
 * Purpose: Gaddis 9th Ed. Chapter 13 Problem 4 - Radio Stations
 */

// System Libraries
#include <iostream> // Input Output Library
using namespace std;

// User Libraries
#include "BroadcastStation.h"
#include "RadioReceiver.h"

// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare Variables
    RadioReceiver recvr;
    BroadcastStation fv1{"93.5 KDEY Back in the Day", 93.5, BNDTYPE::FM, "Hip-Hop"};
    BroadcastStation fv2{"KVCR", 91.9, BNDTYPE::FM, "Public Radio"};
    // Initialize Variables

    // Map/Process the Inputs -> Outputs

    // Display Inputs/Outputs
    cout << "Factory Default Receiver State:\n";
    recvr.prntSte();
    cout << "\n\n";

    recvr.stFavSt(1, fv1);
    recvr.stFavSt(2, fv2);
    cout << "After setting favorites:\n";
    recvr.prntSte();

    cout << "\n\n";
    recvr.stCurSt(recvr.gtFavSt(1));
    recvr.setVol(75);
    cout << "After tuning to station and increasing volume:\n";
    recvr.prntSte();

    // Clean up memory and files

    // Exit the Program
    return 0;
}
