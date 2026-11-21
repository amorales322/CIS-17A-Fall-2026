/*
* File:   RetailItem.h
 * Author: Anthony Morales
 * Created on November 19, 2026, 8:47 PM
 * Purpose: RetailItem Class Header File
 */

#ifndef RETAILITEM_H
#define RETAILITEM_H

#include <string> // String Library

class RetailItem {
private:
    string descr;
    size_t untOnHd;
    float price;

public:
    RetailItem();

    RetailItem(const string &, size_t, float);

    const char *getDscr() const {
        return this->descr.c_str();
    }

    void setDscr(const string &newDesc) {
        this->descr = newDesc;
    }

    size_t getNUnt() const {
        return this->untOnHd;
    }

    void setNUnt(const size_t newUntQ) {
        this->untOnHd = newUntQ;
    }

    float getPrce() const {
        return price;
    }

    void setPrce(const float newPrce) {
        this->price = newPrce;
    }

    void prntItm() const;
};


#endif
