/*
* File:   Inventory.h
 * Author: Anthony Morales
 * Created on November 19, 2026, 9:11 PM
 * Purpose:  Inventory Class Header File
 */

#ifndef INVENTORY_H
#define INVENTORY_H


class Inventory {
private:
    unsigned int itemNum;
    unsigned int itmQty;
    float unitCst;

public:
    Inventory();

    Inventory(unsigned int, unsigned int, float);

    unsigned int getItmN() const {
        return this->itemNum;
    };

    void setItmN(const unsigned int newItmN) {
        this->itemNum = newItmN;
    }

    unsigned int getItmQ() const {
        return this->itmQty;
    }

    void setItmQ(const unsigned int newItmQ) {
        this->itmQty = newItmQ;
    }

    float getUntC() const {
        return this->unitCst;
    }

    void setUntC(const float newUntP) {
        this->unitCst = newUntP;
    }

    float clcTtlC() {
        return this->unitCst * this->itmQty;
    }

    void pntItem() const;
};


#endif
