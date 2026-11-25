/*
 * File: ProductionWorker.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 11:35 AM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 1 - ProductionWorker Class Header FIle
 */

#ifndef PRODUCTIONWORKER_H
#define PRODUCTIONWORKER_H

#include <string>   // String Library
#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

#include "Employee.h"

class ProductionWorker : public Employee {
private:
    bool dayShft;
    float payRate;

public:
    ProductionWorker();

    ProductionWorker(const string &, const string &, const string &, bool, float);

    bool getSfTm() const;

    float getPyRt() const;

    void setSfTm(bool);

    void setPyRt(float);

    void print() const override;
};


#endif
