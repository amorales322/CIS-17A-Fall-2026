/*
 * File: Player.cpp
 * Author: Anthony Morales
 * Created on November 28, 2026, 2:39 PM
 * Purpose: Player Class Implementation
 */

#include "Player.h"

fstream &operator<<(fstream &file, Player *player) {
    file.seekp(0, ios::beg);
    write(file, player->nWins);
    write(file, player->nLoss);
    write(file, player->name);
    return file;
}

fstream &operator>>(fstream &file, Player *player) {
    file.seekp(0, ios::beg);
    read(file, player->nWins);
    read(file, player->nLoss);
    read(file, player->name);
    return file;
}

ostream &operator<<(ostream &out, Player *player) {
    out << player->name << "'s Stats: \n";
    out << "# Wins: " << player->nWins << '\n';
    out << "# Losses: " << player->nLoss;

    return out;
}

const char *getPlNm(const size_t plrNum) {
    string name;
    bool vldInpt;
    cout << "Player " << plrNum << ", enter your name (a-z, A-Z, and space only): ";
    getline(cin, name);
    do {
        vldInpt = true;
        for (size_t i{0}; i < name.length(); i++)
            if (!(toupper(name[i]) >= 65 && toupper(name[i]) <= 90) && name[i] != 32)
                vldInpt = false;

        if (!vldInpt) {
            cout << "Invalid name, enter new name: ";
            getline(cin, name);
        }
    } while (!vldInpt);

    return name.c_str();
}

bool getOpt() {
    char opt;
    cin >> opt;
    opt = static_cast<char>(toupper(opt));
    if (opt == 'Y' || opt == 'N')
        return opt == 'Y';

    cout << "Invalid option, enter new option: ";
    return getOpt();
}

const char *getFPth(const string &comp1, const string &comp2) {
    string input{};
    cin >> input;
    // Make sure its just a filename, not a filepath
    if (input.find('.') == string::npos) {
        cin.ignore();
        return input.c_str();
    }
    cout << "Invalid file, enter new filename: ";
    return getFPth(comp1, comp2);
}