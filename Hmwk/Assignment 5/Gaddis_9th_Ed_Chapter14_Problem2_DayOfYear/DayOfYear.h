/*
* File:   DayOfYear.h
 * Author: Anthony Morales
 * Created on November 20, 2026, 12:10 PM
 * Purpose:  DayOfYear Header File
 */

#ifndef DAYOFYEAR_H
#define DAYOFYEAR_H


class DayOfYear {
private:
    unsigned short day;

    static const char *months[];

public:
    DayOfYear() {
        this->day = 1;
    }

    DayOfYear(unsigned short);

    DayOfYear &operator=(unsigned short);

    void prntDte() const;
};


#endif
