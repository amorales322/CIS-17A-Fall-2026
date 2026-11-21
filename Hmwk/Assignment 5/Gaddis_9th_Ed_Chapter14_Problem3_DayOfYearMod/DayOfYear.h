/*
* File:   DayOfYear.h
 * Author: Anthony Morales
 * Created on November 20, 2026, 1:05 PM
 * Purpose:  Modified DayOfYear Header File
 */


#ifndef DAYOFYEAR_H
#define DAYOFYEAR_H

enum class MONTHS: unsigned char { JANUARY, FEBRUARY, MARCH, APRIL, MAY, JUNE, JULY, AUGUST, SEPTEMBER, OCTOBER, NOVEMBER, DECEMBER };


class DayOfYear {
private:
    unsigned short day;

    static const char *months[];

public:
    DayOfYear() {
        this->day = 1;
    }

    DayOfYear(unsigned short);

    DayOfYear(MONTHS, unsigned char);

    DayOfYear &operator=(unsigned short);

    DayOfYear &operator++();

    DayOfYear operator++(int);

    DayOfYear &operator--();

    DayOfYear operator--(int);

    void prntDte() const;
};


#endif
