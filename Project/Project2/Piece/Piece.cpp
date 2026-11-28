/*
 * File: Piece.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 5:27 PM
 * Purpose: Piece Class Implementation
 */

#include "Piece.h"

Piece::Piece() : pieceID{PieceID::EMPTY}, empty{true}, pceClr{PlyrClr::NONE}, fstMove{true} {}

Piece::Piece(const PlyrClr pceClr, const PieceID pieceID) : pieceID{pieceID}, empty{true}, pceClr{pceClr}, fstMove{true} {}


fstream &operator<<(fstream &file, Piece *const piece) {
    file.write(reinterpret_cast<char *>(piece), sizeof(Piece));
    return file;
}

fstream &operator>>(fstream &file, Piece *const piece) {
    file.read(reinterpret_cast<char *>(piece), sizeof(Piece));
    return file;
}

void Piece::pmtePce() {
    string usrChce;
    cout << "Your pawn is able to promote! Which piece would you like to promote it with\n";
    cout << "1. Queen\n";
    cout << "2. Rook\n";
    cout << "3. Knight\n";
    cout << "4. Bishop\n";

    cout << "Enter Option: ";
    cin >> usrChce;
    while (usrChce != "Queen" && usrChce != "Rook" && usrChce != "Knight" && usrChce != "Bishop") {
        cout << "Invalid choice, enter new choice: ";
        cin >> usrChce;
    }

    this->fstMove = false;
    if (usrChce == "Queen")
        this->pieceID = PieceID::QUEEN;
    else if (usrChce == "Rook")
        this->pieceID = PieceID::ROOK;
    else if (usrChce == "Knight")
        this->pieceID = PieceID::KNIGHT;
    else if (usrChce == "Bishop")
        this->pieceID = PieceID::BISHOP;
}

/*
 * Piece Drawing Functions
 */
void Piece::drawPce(const bool lghtCel, const size_t cellRow) const {
    switch (this->pieceID) {
        case PieceID::KING:
            this->drwKing(lghtCel, cellRow, this->pceClr);
            break;
        case PieceID::QUEEN:
            this->drwQuen(lghtCel, cellRow, this->pceClr);
            break;
        case PieceID::ROOK:
            this->drwRook(lghtCel, cellRow, this->pceClr);
            break;
        case PieceID::BISHOP:
            this->drwBshp(lghtCel, cellRow, this->pceClr);
            break;
        case PieceID::KNIGHT:
            this->drwKnit(lghtCel, cellRow, this->pceClr);
            break;
        case PieceID::PAWN:
            this->drwPawn(lghtCel, cellRow, this->pceClr);
            break;
        default:
            drwBlRw(lghtCel);
    }
}

void Piece::drwKing(const bool light, const size_t row, const PlyrClr &player) const {
    switch (row) {
        case 0:
            drClmRw(".::.", light);
            break;
        case 1:
            drClmRw("_::_", light);
            break;
        case 2:
            drClmRw("/", "\\", 4, light, '_');
            break;
        case 3:
            drClmRw("\\", "/", 6, light, player);
            break;
        case 4:
            drClmRw("\\", "/", 4, light, player, '_');
            break;
        case 5:
            drClmRw("(", ")", 4, light, '_');
            break;
        case 6:
            drClmRw("|", "|", 2, light, player);
            break;
        case 7:
            drClmRw("(", ")", 2, light, player, '_');
            break;
        case 8:
            drClmRw("/", "\\", 4, light, player);
            break;
        case 9:
            drClmRw("(", ")", 6, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 8, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 8, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Piece::drwQuen(const bool light, const size_t row, const PlyrClr &player) const {
    switch (row) {
        case 1:
            drClmRw("_()_", light);
            break;
        case 2:
            drClmRw("_/____\\_", light);
            break;
        case 3:
            drClmRw("\\", "/", 6, light, player);
            break;
        case 4:
            drClmRw("\\", "/", 4, light, player, '_');
            break;
        case 5:
            drClmRw("(", ")", 4, light, '_');
            break;
        case 6:
            drClmRw("|", "|", 2, light, player);
            break;
        case 7:
            drClmRw("(", ")", 2, light, player, '_');
            break;
        case 8:
            drClmRw("/", "\\", 4, light, player);
            break;
        case 9:
            drClmRw("(", ")", 6, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 8, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 6, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Piece::drwRook(const bool light, const size_t row, const PlyrClr &player) const {
    switch (row) {
        case 3:
            drClmRw("_  _  _", light);
            break;
        case 4:
            drClmRw(player == PlyrClr::WHITE ? "|#||#||#|" : "| || || |", light);
            break;
        case 5:
            drClmRw("|", "|", 7, light, player, '_');
            break;
        case 6:
            drClmRw(player == PlyrClr::WHITE ? "\\## " : "\\__ ", " /", 3, light, player, '_');
            break;
        case 7:
        case 9:
            drClmRw("|", player == PlyrClr::WHITE ? "|#|" : "| |", 3, light, player, '_');
            break;
        case 8:
            drClmRw(player == PlyrClr::WHITE ? "|#|" : "| |", "|", 3, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 7, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 7, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Piece::drwBshp(const bool light, const size_t row, const PlyrClr &player) const {
    switch (row) {
        case 2:
            drClmRw("_O", light);
            break;
        case 3:
            drClmRw("/", "//\\", 1, light, player);
            break;
        case 4:
            drClmRw("{", "}", 5, light, player, '_');
            break;
        case 5:
            drClmRw("\\", "/", 3, light, '_');
            break;
        case 6:
            drClmRw("(", ")", 3, light, player, '_');
            break;
        case 7:
            drClmRw("|", "|", 1, light, player);
            break;
        case 8:
            drClmRw("/", "\\", 3, light, player);
            break;
        case 9:
            drClmRw("(", ")", 5, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 7, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 7, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Piece::drwKnit(const bool light, const size_t row, const PlyrClr &player) const {
    switch (row) {
        case 3:
            drClmRw("^^__", light);
            break;
        case 4:
            drClmRw(" /", " _ \\_", 1, light, player);
            break;
        case 5:
            drClmRw("<|", "__<", 4, light, player);
            break;
        case 6:
            drClmRw("<|", "\\  ", 4, light, player);
            break;
        case 7:
            drClmRw("<|", "\\ ", 5, light, player);
            break;
        case 8:
            drClmRw("<|", "\\ ", 6, light, player);
            break;
        case 9:
            drClmRw("_|", "|_", 4, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 8, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 8, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Piece::drwPawn(const bool light, const size_t row, const PlyrClr &player) const {
    switch (row) {
        case 6:
            drClmRw("_", light);
            break;
        case 7:
            drClmRw("(", ")", 1, light, player, '_');
            break;
        case 8:
            drClmRw("(", ")", 3, light, player, '_');
            break;
        case 9:
            drClmRw("_|", "|_", 1, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 5, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 5, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}
