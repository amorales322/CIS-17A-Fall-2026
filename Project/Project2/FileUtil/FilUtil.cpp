/*
 * File: fileUtil.cpp
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:13 AM
 * Purpose: File Handling Utility Functions
 */

#include "fileUtil.h"

#include <cstring>  // C String Library
#include <iostream> // Input Output Library
using namespace std;

void opnFile(fstream &file, const string &filePth, const bool newFile) {
    if (newFile)
        file.open(filePth, ios::binary | ios::in | ios::out | ios::trunc);
    else {
        file.open(filePth, ios::binary | ios::in | ios::out);
        if (!file.is_open()) {
            cout << "File does not exist. Creating new file.\n";
            file.open(filePth, ios::binary | ios::in | ios::out | ios::trunc);
        } else
            file.seekg(0, ios::end);
    }
}

char *recast(bool &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, bool &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, bool data) {
    file.write(recast(data), sizeof(data));
}

char *recast(PlyrClr &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, PlyrClr &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, PlyrClr data) {
    file.write(recast(data), sizeof(data));
}

char *recast(unsigned short &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, unsigned short &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, unsigned short data) {
    file.write(recast(data), sizeof(data));
}

char *recast(size_t &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, size_t &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, size_t data) {
    file.write(recast(data), sizeof(data));
}

void read(fstream &file, string &data) {
    size_t nameLen{};
    read(file, nameLen);
    data.resize(nameLen);
    file.read(data.data(), nameLen * sizeof(data[0]));
}

void write(fstream &file, const string &data) {
    const size_t nameLen{data.length()};
    write(file, nameLen);
    file.write(data.data(), nameLen * sizeof(data[0]));
}

char *read(fstream &file) {
    size_t nameLen;
    read(file, nameLen);

    char *data = new char[nameLen + 1];
    file.read(data, nameLen * sizeof(data[0]));

    return data;
}

void write(fstream &file, const char * data) {
    const size_t nameLen{strlen(data)};

    // Write length of name (Not including null terminator) and the name itself
    write(file, nameLen);
    file.write(data, nameLen * sizeof(data[0]));
}
