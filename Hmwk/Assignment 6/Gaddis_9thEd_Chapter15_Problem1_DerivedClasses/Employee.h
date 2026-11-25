/*
 * File: Employee.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 11:35 AM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 1 - Employee Class Header File
 */

#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string> // String Library
using namespace std;

class Employee {
private:
    string name;
    string number;
    string hireDte;

public:
    Employee();

    Employee(const string &, const string &, const string &);

    const char *getName() const;

    const char *getNmbr() const;

    const char *getHrDt() const;

    void setName(const string &);

    void setNmbr(const string &);

    void setHrDt(const string &);

    virtual void print() const = 0;

    virtual ~Employee() = default;
};


#endif
