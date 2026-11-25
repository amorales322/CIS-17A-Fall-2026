/*
 * File: Date.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 1:50 PM
 * Purpose: Modified Date Class Implementation
 */

#include <sstream> // Stringstream Library
#include <iomanip> // Output Formatting Library
#include <climits> // C Numeric Limits Library
using namespace std;

#include "Date.h"
#include "InvalidDay.h"
#include "InvalidMonth.h"

const char *Date::MONTHS[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
const unsigned char Date::DOMTBLE[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

Date::Date() {
    this->day = 1;
    this->month = 1;
    this->year = 1970;
}

Date::Date(const Date &date) {
    this->day = date.day;
    this->month = date.month;
    this->year = date.year;
}

Date::Date(const unsigned char d, const unsigned char m, const unsigned short y) {
    try {
        if (d >= 1 && d <= 31)
            this->day = d;
        else
            throw InvalidDay("Day is out of range, must be between 1 and 31. Defaulting to 1.");
    } catch (InvalidDay &e) {
        cout << e.getMsg() << '\n';
        this->day = 1;
    }

    try {
        if (m >= 1 && m <= 12)
            this->month = m;
        else
            throw InvalidMonth("Month is out of range, must be between 1 and 12. Defaulting to 1.");
    } catch (InvalidMonth &e) {
        cout << e.getMsg() << '\n';
        this->month = 1;
    }

    this->year = y;
}


Date &Date::operator++() {
    if (this->day >= DOMTBLE[this->month - 1]) {
        if (this->month >= 12) {
            this->month = 1;
            this->year++;
        } else
            this->month++;
        this->day = 1;
    } else
        this->day++;

    return *this;
}

Date Date::operator++(int) {
    Date temp{*this};
    ++*this;
    return temp;
}

Date &Date::operator--() {
    if (this->day <= 1) {
        if (this->month <= 1) {
            this->month = 12;
            this->year--;
        } else
            this->month--;
        this->day = DOMTBLE[this->month - 1];
    } else
        this->day--;

    return *this;
}

Date Date::operator--(int) {
    Date temp{*this};
    --*this;
    return temp;
}

size_t operator-(const Date &date1, const Date &date2) {
    size_t d1{(static_cast<size_t>(date1.year) - 1970) * 365 + date1.day};
    size_t d2{(static_cast<size_t>(date2.year) - 1970) * 365 + date2.day};

    for (size_t i{1}; i < date1.month; i++)
        d1 += Date::DOMTBLE[i - 1];
    for (size_t i{1}; i < date2.month; i++)
        d2 += Date::DOMTBLE[i - 1];

    return d1 <= d2 ? d2 - d1 : d1 - d2;
}

ostream &operator<<(ostream &out, const Date &date) {
    out << date.getDate(Format::MTHDY);
    return out;
}

istream &operator>>(istream &in, Date &date) {
    string input;
    cin >> input;
    int m;
    int d;
    int y;

    if (input.length() == 10) {
        istringstream buffer{input};
        buffer >> m;
        buffer.ignore(LONG_MAX, '/');
        buffer >> d;
        buffer.ignore(LONG_MAX, '/');
        buffer >> y;
        if (m >= 1 && m <= 12 && d >= 1 && d <= Date::DOMTBLE[m - 1] && y > 1970) {
            date.day = d;
            date.month = m;
            date.year = y;
            return in;
        }
    }
    cout << "Invalid date. Enter new Date: ";
    return in >> date;
}

string Date::getDate(const Format format) const {
    ostringstream buffer;
    switch (format) {
        case Format::MDY:
            buffer << setfill('0') << setw(2) << static_cast<int>(this->month) << '/' << setfill('0') << setw(2) << static_cast<int>(this->day) << '/' << this->year;
            return buffer.str();
        case Format::MTHDY:
            buffer << MONTHS[this->month - 1] << ' ' << setfill('0') << setw(2) << static_cast<int>(this->day) << ", " << this->year;
            return buffer.str();
        case Format::DMY:
            buffer << setfill('0') << setw(2) << static_cast<int>(this->day) << ' ' << MONTHS[month - 1] << ' ' << this->year;
            return buffer.str();
    }
    return "Invalid Format.";
}
