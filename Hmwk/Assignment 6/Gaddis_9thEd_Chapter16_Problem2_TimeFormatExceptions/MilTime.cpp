/*
 * File: MilTime.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 11:23 AM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 2 - Modified MilTime Class Implementation
 */

#include "MilTime.h"

MilTime::MilTime(const unsigned short milHrs, const unsigned char milSec) {
    try {
        if (milHrs > 2359 && (milHrs % 100) >= 60)
            throw BadHour("Invalid number of hours.");
        this->milHrs = milHrs;
    } catch (BadHour &e) {
        cout << e.getMsg() << '\n';
    }

    try {
        if (milSec > 59)
            throw BadSeconds("Invalid number of seconds.");
        this->milSec = milSec <= 59 ? milSec : 0;
    } catch (BadSeconds &e) {
        cout << e.getMsg() << '\n';
    }

    this->toSdTme();
}

void MilTime::toSdTme() {
    this->sec = this->milSec;
    this->min = this->milHrs % 100;
    this->hour = (this->milHrs / 100 == 0 || this->milHrs / 100 == 12) ? 12 : this->milHrs / 100 % 12;
}

void MilTime::setTime(const unsigned short milHrs, const unsigned char milSec) {
    try {
        if (milHrs > 2359 && (milHrs % 100) >= 60)
            throw BadHour("Invalid number of hours.");
        this->milHrs = milHrs;
    } catch (BadHour &e) {
        cout << e.getMsg() << '\n';
    }

    try {
        if (milSec > 59)
            throw BadSeconds("Invalid number of seconds.");
        this->milSec = milSec <= 59 ? milSec : 0;
    } catch (BadSeconds &e) {
        cout << e.getMsg() << '\n';
    }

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
