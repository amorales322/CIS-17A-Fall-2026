/*
 * File: Employee.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 11:35 AM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 1 - Employee Class Implementation
 */

#include "Employee.h"

Employee::Employee() {
	this->name = string("Unknown");
	this->number = string("Unknown");
	this->hireDte = string("01/01/1970");
}

Employee::Employee(const string &name, const string &number, const string &hireDte) {
	this->name = name;
	this->number = number;
	this->hireDte = hireDte;
}

const char *Employee::getName() const {
	return this->name.c_str();
}

const char *Employee::getNmbr() const {
	return this->number.c_str();
}

const char *Employee::getHrDt() const {
	return this->hireDte.c_str();
}

void Employee::setName(const string &name) {
	this->name = name;
}

void Employee::setNmbr(const string &number) {
	this->number = number;
}

void Employee::setHrDt(const string &hireDte) {
	this->hireDte = hireDte;
}
