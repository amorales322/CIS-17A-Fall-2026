/*
* File:   Inventory.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 9:11 PM
 * Purpose:  Inventory Class Implementation
 */

#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

#include "Inventory.h"

Inventory::Inventory() {
    this->itemNum = 0;
    this->itmQty = 0;
    this->unitCst = 0.0f;
}

Inventory::Inventory(const unsigned int itemNum, const unsigned int itmQty, const float unitCst) {
    this->itemNum = itemNum;
    this->itmQty = itmQty;
    this->unitCst = unitCst;
}

void Inventory::pntItem() const {
    cout << fixed;
    cout << "Item Number: " << this->itemNum << "\n";
    cout << "Item Quantity: " << this->itmQty << "\n";
    cout << "Item Price: $" << setprecision(2) << this->unitCst << "\n";
}