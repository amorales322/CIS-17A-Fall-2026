/*
* File:   DayOfYear.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 12:10 PM
 * Purpose:  DayOfYear Class Implementation
 */

#include <iostream> // Input Output Library
using namespace std;

#include "DayOfYear.h"

const char *DayOfYear::months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

DayOfYear::DayOfYear(const unsigned short day) {
    if (day > 0 && day <= 365)
        this->day = day;
    else {
        cout << "Invalid date. Instantiating with default value.\n";
        DayOfYear();
    }
}

DayOfYear &DayOfYear::operator=(const unsigned short newDay) {
    if (newDay > 0 && newDay <= 365)
        this->day = newDay;
    else
        cout << "Invalid date. Keeping existing value.\n";
    return *this;
}

void DayOfYear::prntDte() const {
    if (this->day <= 365 && this->day > 0) {
        unsigned short temp;
        unsigned short inc;
        unsigned char month;

        if (day <= 31)
            cout << months[0] << " " << this->day << '\n';
        else if (this->day <= 59)
            cout << months[1] << " " << this->day - 31 << '\n';
        else if (this->day <= 212) {
            temp = this->day - 60;
            inc = 31;
            month = 3;
            while (temp >= inc) {
                month++;
                temp -= inc;
                inc = (inc == 31 ? 30 : 31);
            }
            cout << months[month - 1] << " " << temp + 1 << '\n';
        } else {
            temp = this->day - 213;
            inc = 31;
            month = 8;
            while (temp >= inc) {
                month++;
                temp -= inc;
                inc = (inc == 31 ? 30 : 31);
            }
            cout << months[month - 1] << " " << temp + 1 << '\n';
        }
    } else
        cout << "Invalid date.\n";
}
