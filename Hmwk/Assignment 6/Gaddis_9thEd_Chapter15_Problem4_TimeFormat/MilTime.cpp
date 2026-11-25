/*
 * File: MilTime.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 3:45 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 4 - MilTime Class Implementation
 */

#include "MilTime.h"

MilTime::MilTime(const unsigned short milHrs, const unsigned char milSec) {
    if (milHrs > 2359 && (milHrs % 100) >= 60)
        cout << "Invalid number of hours. Defaulting to 12 PM.\n";
    this->milHrs = (milHrs <= 2359 && (milHrs % 100) <= 59) ? milHrs : 1200;

    if (milSec > 59)
        cout << "Invalid number of seconds. Defaulting to 0 seconds.\n";
    this->milSec = milSec <= 59 ? milSec : 0;

    this->toSdTme();
}

void MilTime::toSdTme() {
    this->sec = this->milSec;
    this->min = this->milHrs % 100;
    this->hour = (this->milHrs / 100 == 0 || this->milHrs / 100 == 12) ? 12 : this->milHrs / 100 % 12;
}

void MilTime::setTime(const unsigned short milHrs, const unsigned char milSec) {
    if (milHrs > 2359 && (milHrs % 100) >= 60)
        cout << "Invalid number of hours. Keeping existing value.\n";
    else
        this->milHrs = milHrs;

    if (milSec > 59)
        cout << "Invalid number of seconds. Keeping existing value.\n";
    else
        this->milSec = milSec;

    this->toSdTme();
}

const char *MilTime::getHour() const {
    ostringstream buffer{};
    buffer << setfill('0') << setw(2) << to_string(this->milHrs / 100) << ':' << setw(2) << to_string(this->milHrs % 100) << ':' << setw(2) << to_string(this->milSec);
    string output{buffer.str()};
    return output.c_str();
}

const char *MilTime::getStHr() const {
    ostringstream buffer{};
    buffer << setfill('0') << setw(2) << to_string(this->hour) << ':' << setw(2) << to_string(this->min) << ':' << setw(2) << to_string(this->sec) << ' ' << (
        this->milHrs >= 1200 ? "PM" : "AM");
    string output{buffer.str()};
    return output.c_str();
}
