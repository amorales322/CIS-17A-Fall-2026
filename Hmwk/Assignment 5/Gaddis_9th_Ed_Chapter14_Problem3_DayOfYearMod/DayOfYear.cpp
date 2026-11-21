/*
* File:   DayOfYear.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 1:05 PM
 * Purpose:  Modified DayOfYear Class Implementation
 */

#include <iostream> // Input Output Library
#include <cstdlib>  // C Standard Library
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

DayOfYear::DayOfYear(const MONTHS month, const unsigned char day) {
    if (month <= MONTHS::DECEMBER) {
        if (month == MONTHS::JANUARY)
            this->day = 0;
        else if (month == MONTHS::FEBRUARY)
            this->day = 31;
        else if (month <= MONTHS::JULY) {
            this->day = 59;
            this->day += (static_cast<int>(month) - 1) / 2 * 31;
            this->day += (static_cast<int>(month) - 2) / 2 * 30;
        } else {
            this->day = 212;
            this->day += (static_cast<int>(month) - 6) / 2 * 31;
            this->day += (static_cast<int>(month) - 7) / 2 * 30;
        }
    } else {
        cout << "Error. Invalid Month.\n";
        exit(EXIT_FAILURE);
    }

    if (month == MONTHS::JANUARY) {
        if (day > 0 && day <= 31)
            this->day += day;
        else {
            cout << "Error. Invalid Date.\n";
            exit(EXIT_FAILURE);
        }
    } else if (month == MONTHS::FEBRUARY) {
        if (day > 0 && day <= 28)
            this->day += day;
        else {
            cout << "Error. Invalid Date.\n";
            exit(EXIT_FAILURE);
        }
    } else if (month <= MONTHS::JULY) {
        if (day > 0 && day <= (static_cast<int>(month) % 2 == 0 ? 31 : 30))
            this->day += day;
        else {
            cout << "Error. Invalid Date.\n";
            exit(EXIT_FAILURE);
        }
    } else {
        if (day > 0 && day <= (static_cast<int>(month) % 2 == 0 ? 30 : 31))
            this->day += day;
        else {
            cout << "Error. Invalid Date.\n";
            exit(EXIT_FAILURE);
        }
    }
}

DayOfYear &DayOfYear::operator=(const unsigned short newDay) {
    if (newDay > 0 && newDay <= 365)
        this->day = newDay;
    else
        cout << "Invalid date. Keeping existing value.\n";
    return *this;
}

DayOfYear &DayOfYear::operator++() {
    if (this->day == 365)
        this->day = 1;
    else
        this->day++;

    return *this;
}

DayOfYear DayOfYear::operator++(int) {
    // Save old state to return
    DayOfYear temp{*this};

    // Uses the operator overload I defined above to increment the class
    ++*this;

    return temp;
}

DayOfYear &DayOfYear::operator--() {
    if (this->day == 1)
        this->day = 365;
    else
        this->day--;
    return *this;
}

DayOfYear DayOfYear::operator--(int) {
    // Save old state to return
    DayOfYear temp{*this};

    // Uses the operator overload I defined above to decrement the class
    --*this;

    return temp;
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
