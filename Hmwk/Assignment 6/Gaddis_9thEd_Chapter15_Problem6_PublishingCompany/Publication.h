/*
 * File: Publication.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 12:47 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 6 - Publication Class Header File
 */

#ifndef PUBLICATION_H
#define PUBLICATION_H

#include <string>   // String Library
#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

class Publication {
private:
    string title;
    unsigned short numPage;
    unsigned short year;
    float price;

public:

    Publication();

    Publication(const string &, unsigned short, unsigned short, float);

    const char *getTtle() const;

    unsigned short getNPge() const;

    unsigned short getYear() const;

    float getPrce() const;

    void setTtle(const string &);

    void setNPge(unsigned short);

    void setYear(unsigned short);

    void setPrce(float);

    virtual void print() const;

    virtual ~Publication() = default;
};


#endif
