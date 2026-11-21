/*
* File:   NumDays.h
 * Author: Anthony Morales
 * Created on November 20, 2026, 2:07 PM
 * Purpose:  NumDays Class Header File
 */

#ifndef NUMDAYS_H
#define NUMDAYS_H

#include <cstddef> // C Standard Definitions Library
using namespace std;

class NumDays {
private:
    size_t numHrs;

public:
    NumDays() {
        this->numHrs = 0;
    }

    NumDays(const size_t numHrs) {
        this->numHrs = numHrs;
    }

    void setHrs(const size_t newHrs) {
        this->numHrs = newHrs;
    }

    size_t getHrs() const {
        return this->numHrs;
    }

    float clcDays() const {
        return this->numHrs / 8.0f;
    }

    NumDays &operator=(size_t);

    NumDays operator+(const NumDays &toAdd) const {
        return {this->numHrs + toAdd.getHrs()};
    }

    NumDays operator-(const NumDays &toSub) const {
        return this->numHrs >= toSub.getHrs() ? NumDays{this->numHrs - toSub.getHrs()} : NumDays{toSub.getHrs() - this->numHrs};
    }

    NumDays &operator++();

    NumDays operator++(int);

    NumDays &operator--();

    NumDays operator--(int);
};


#endif
