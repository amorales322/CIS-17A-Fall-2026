/*
 * File: Date.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 1:50 PM
 * Purpose: Modified Date Class Header File
 */

#ifndef DATE_H
#define DATE_H

#include <string> // String Library
#include <iostream> // Input Output Library
using namespace std;

enum class Format { MDY, MTHDY, DMY };

class Date {
private:
    unsigned char day;
    unsigned char month;
    unsigned short year;

    // Reference Tables
    static const char *MONTHS[12];
    static const unsigned char DOMTBLE[12];

public:
    // Constructors
    Date();

    Date(const Date &);

    Date(unsigned char, unsigned char, unsigned short);

    // Operator Overloads
    Date &operator++();

    Date operator++(int);

    Date &operator--();

    Date operator--(int);

    friend size_t operator-(const Date &, const Date &);

    friend ostream &operator<<(ostream &, const Date &);

    friend istream &operator>>(istream &, Date &);

    // Output
    string getDate(Format) const;
};

#endif
