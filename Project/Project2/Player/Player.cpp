/*
 * File: Player.cpp
 * Author: Anthony Morales
 * Created on November 28, 2026, 2:39 PM
 * Purpose: Player Class Implementation
 */

#include "Player.h"

/*
 * Constructor
 */
Player::Player(char *name) : name{name}, nWins{0}, nLoss{0} {}

/*
 * Operator Overloads
 */
fstream &operator<<(fstream &file, const Player *const player) {
    file.seekp(0, ios::beg);
    write(file, player->nWins);
    write(file, player->nLoss);
    write(file, player->name);
    return file;
}

fstream &operator>>(fstream &file, Player *const player) {
    file.seekp(0, ios::beg);
    read(file, player->nWins);
    read(file, player->nLoss);
    player->name = read(file);
    return file;
}

ostream &operator<<(ostream &out, const Player *const player) {
    out << player->name << "'s Stats: \n";
    out << "# Wins: " << player->nWins << '\n';
    out << "# Losses: " << player->nLoss;

    return out;
}

/*
 * Input Functions
 */
const char *getName(const size_t plrNum) {
    string input;
    bool vldInpt;
    cout << "Player " << plrNum << ", enter your name (a-z, A-Z, and space only): ";
    do {
        getline(cin, input);
        vldInpt = true;
        for (size_t i{0}; i < input.length(); i++)
            if (!(toupper(input[i]) >= 65 && toupper(input[i]) <= 90) && input[i] != 32)
                vldInpt = false;

        if (!vldInpt)
            cout << "Invalid name, enter new name: ";
    } while (!vldInpt);

    char *name = new char[input.length() + 1];
    strcpy(name, input.c_str());

    return name;
}

bool getOpt() {
    char opt;
    cin >> opt;
    opt = static_cast<char>(toupper(opt));

    if (opt == 'Y' || opt == 'N') {
        cin.ignore();
        return opt == 'Y';
    }

    cout << "Invalid option, enter new option: ";
    return getOpt();
}

const char *getFPth(const char *comp1, const char *comp2) {
    string input{};
    cin >> input;
    // Make sure its just a filename, not a filepath
    if (input.find('.') == string::npos && strcmp(input.c_str(), comp1) != 0 && strcmp(input.c_str(), comp2) != 0) {
        cin.ignore();
        return input.c_str();
    }
    cout << "Invalid file, enter new filename: ";
    return getFPth(comp1, comp2);
}
