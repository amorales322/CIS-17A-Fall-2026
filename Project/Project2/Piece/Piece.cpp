/*
 * File: Piece.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 5:27 PM
 * Purpose: Piece Class Implementation
 */

#include "Piece.h"
    
const char *Piece::getName(const bool captlze) const {
    static const char *PCENME_U[7] = {"N/A", "King", "Queen", "Rook", "Bishop", "Knight", "Pawn"};
    static const char *PCENME_L[7] = {"N/A", "king", "queen", "rook", "bishop", "knight", "pawn"};
    if (captlze)
        return PCENME_U[static_cast<size_t>(this->pceType())];
    return PCENME_L[static_cast<size_t>(this->pceType())];
}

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
