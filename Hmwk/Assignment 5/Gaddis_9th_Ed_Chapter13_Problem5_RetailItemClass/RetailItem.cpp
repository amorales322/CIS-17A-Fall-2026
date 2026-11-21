/*
* File:   RetailItem.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 8:47 PM
 * Purpose: RetailItem Class Implementation
 */

#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

#include "RetailItem.h"

RetailItem::RetailItem() {
    this->descr = "Generic Item";
    this->untOnHd = 0;
    this->price = 0.0f;
}

RetailItem::RetailItem(const string &itmName, const size_t nUnits, const float prce) {
    this->descr = itmName;
    this->untOnHd = nUnits;
    this->price = prce;
}

void RetailItem::prntItm() const {
    cout << fixed << setprecision(2);
    cout << "Item Name: " << this->descr << '\n';
    cout << "Number of Units in Stock: " << this->untOnHd << '\n';
    cout << "Price: $" << this->price << "\n\n";
}
