/*
 * File: fileUtil.h
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:13 AM
 * Purpose: File Handling Utility Functions
 */

#ifndef FILEUTIL_H
#define FILEUTIL_H

#include <fstream>  // File Stream Library
#include <iostream> // Input Output Library
#include <cstring>  // C String Library
using namespace std;

#include "../Player/PlyrClr.h"


void opnFile(fstream &, const string &, bool = false);

/*
 * File Readers/Writers
 */
char *recast(bool &);

void read(fstream &, bool &);

void write(fstream &, bool);


char *recast(PlyrClr &);

void read(fstream &, PlyrClr &);

void write(fstream &, PlyrClr);


char *recast(unsigned short &);

void read(fstream &, unsigned short &);

void write(fstream &, unsigned short);


char *recast(size_t &);

void read(fstream &, size_t &);

void write(fstream &, size_t);


void read(fstream &, string &);

void write(fstream &, const string &);

void read(fstream &, char *);

void write(fstream &, char *);

#endif
