/*
 * File: MilTime.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 11:23 AM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 2 - Modified MilTime Class Header File
 */

#ifndef MILTIME_H
#define MILTIME_H

#include <iostream> // Input Output Library
#include <sstream>  // Stringstream Library
#include <iomanip>  // Output Formatting Library
using namespace std;

#include "Time.h"
#include "BadHour.h"
#include "BadSeconds.h"

class MilTime : Time {
private:
    unsigned short milHrs;
    unsigned char milSec;

    void toSdTme();

public:
    MilTime(unsigned short, unsigned char);

    void setTime(unsigned short, unsigned char);

    const char *getHour() const;

    const char *getStHr() const;
};

#endif
