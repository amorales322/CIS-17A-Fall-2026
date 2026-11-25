/*
 * File: ProductionWorker.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 11:35 AM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 1 - ProductionWorker Class Implementation
 */

#include "ProductionWorker.h"

ProductionWorker::ProductionWorker() : Employee() {
	this->dayShft = true;
	this->payRate = 0.0f;
}

ProductionWorker::ProductionWorker(const string &name, const string &number, const string &hireDte, const bool dayShft, const float payRate) : Employee(name, number, hireDte) {
	this->dayShft = dayShft;
	this->payRate = payRate; 
}

bool ProductionWorker::getSfTm() const {
	return this->dayShft;
}

float ProductionWorker::getPyRt() const {
	return this->payRate;
}

void ProductionWorker::setSfTm(const bool dayShft) {
	this->dayShft = dayShft;
}

void ProductionWorker::setPyRt(const float payRate) {
	this->payRate = payRate;
}

void ProductionWorker::print() const {
	cout << fixed;
	cout << "Worker Information\n";
	cout << "Name: " << this->getName() << '\n';
	cout << "Phone Number: " << this->getNmbr() << '\n';
	cout << "Hire Date: " << this->getHrDt() << '\n';
	cout << "Day Shift?: " << (this->getSfTm() ? "True" : "False") << '\n';
	cout << "Pay Rate: $" << setprecision(2) << this->payRate << "/Hr\n";
}