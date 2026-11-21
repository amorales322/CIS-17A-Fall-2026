/*
 * File:   BroadcastStation.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 6:37 PM
 * Purpose: BroadcastStation Class Implementation
 */

#include <iostream> // Input Output Library
#include <cmath>    // C Math Library
#include <iomanip>  // Output Formatting Library

#include "BroadcastStation.h"

BroadcastStation::BroadcastStation() {
    this->name = "Unknown Station";
    this->stFreq = 88.1;
    this->band = BNDTYPE::FM;
    this->genre = "Unknown";
}

BroadcastStation::BroadcastStation(const char *n, const float freq, const BNDTYPE b, const char *g) {
    this->name = n;
    this->stFreq = freq;
    this->band = b;
    this->genre = g;
}

void BroadcastStation::setFreq(const float newFreq) {
    int temp;
    if (this->band == BNDTYPE::FM) {
        if (newFreq > 107.9f)
            this->stFreq = 88.0f;
        else if (newFreq < 88.0f)
            this->stFreq = 107.9f;
        else {
            // Validates input to only allow odd frequencies to be added
            temp = static_cast<int>(newFreq * 10);
            this->stFreq = temp % 2 != 0 ? newFreq : static_cast<float>(temp) / 10 + 0.1f;
        }
    } else {
        if (newFreq > 1700)
            this->stFreq = 540.0f;
        else if (newFreq < 540)
            this->stFreq = 1700.0f;
        else {
            // Validates input to only allow frequencies that are multiples of 10
            temp = static_cast<int>(newFreq);
            this->stFreq = (temp % 10 == 0 && floor(newFreq) == newFreq) ? newFreq : static_cast<float>(temp + (10 - (temp % 10)));
        }
    }
}

void BroadcastStation::setBand(const BNDTYPE newBand) {
    if (newBand != BNDTYPE::FM || newBand != BNDTYPE::AM)
        this->band = BNDTYPE::FM;
    this->band = newBand;
}

void BroadcastStation::print() const {
    cout << "Station Name: " << this->name << '\n';

    cout << fixed << "Station Frequency: ";
    if (this->band == BNDTYPE::FM)
        cout << setprecision(1) << this->stFreq;
    else
        cout << setprecision(0) << this->stFreq;
    cout << ' ' << (this->band == BNDTYPE::FM ? "FM" : "AM") << '\n';

    cout << "Station Genre: " << this->genre << '\n';
}
