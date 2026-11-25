/*
 * File: Magazine.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 12:47 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 6 - Magazine Class Header File
 */

#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "Publication.h"

class Magazine : public Publication {
private:
    unsigned char month;
    float subPrce;

public:
    Magazine();

    Magazine(const string &title, unsigned short, unsigned char, unsigned short, float, float);

    size_t getMnth() const;

    float getSbPr() const;

    void setMnth(size_t);

    void setSbPr(float);

    void print() const;
};


#endif
