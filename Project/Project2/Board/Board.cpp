/*
 * File:   Board.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 4:30 PM
 * Purpose: Board Class Implementation
 */

#include "Board.h"

void Board::dealloc(Piece ***pceArry, const size_t vertSze, const size_t horzSze) {
    if (pceArry != nullptr) {
        for (size_t row{0}; row < vertSze; row++) {
            for (size_t col{0}; col < horzSze; col++)
                delete pceArry[row][col];
            delete []pceArry[row];
            pceArry[row] = nullptr;
        }
        delete []pceArry;
        pceArry = nullptr;
    }
}

void Board::alocPce() {
    this->board = new Piece **[VERTSZE];

    // Piece Initialization
    for (size_t row{0}; row < VERTSZE; row++) {
        this->board[row] = new Piece *[HORZNSZ];
        for (size_t col{0}; col < HORZNSZ; col++)
            this->board[row][col] = nullptr;
    }

    /*
     *  Pawn Initialization
     */
    for (size_t col{1}; col < 9; col++) {
        this->board[2][col] = new Piece(PlyrClr::BLACK, PieceID::PAWN);
        this->board[7][col] = new Piece(PlyrClr::WHITE, PieceID::PAWN);
    }

    /*
    *  King Initialization
    */
    this->board[1][5] = new Piece(PlyrClr::BLACK, PieceID::KING);
    this->board[8][5] = new Piece(PlyrClr::WHITE, PieceID::KING);

    /*
    *  Queen Initialization
    */
    this->board[1][4] = new Piece(PlyrClr::BLACK, PieceID::QUEEN);
    this->board[8][4] = new Piece(PlyrClr::WHITE, PieceID::QUEEN);

    /*
    *  Rook Initialization
    */
    this->board[1][1] = new Piece(PlyrClr::BLACK, PieceID::ROOK);
    this->board[1][8] = new Piece(PlyrClr::BLACK, PieceID::ROOK);

    this->board[8][1] = new Piece(PlyrClr::WHITE, PieceID::ROOK);
    this->board[8][8] = new Piece(PlyrClr::WHITE, PieceID::ROOK);

    /*
    *  Bishop Initialization
    */
    this->board[1][3] = new Piece(PlyrClr::BLACK, PieceID::BISHOP);
    this->board[1][6] = new Piece(PlyrClr::BLACK, PieceID::BISHOP);

    this->board[8][3] = new Piece(PlyrClr::WHITE, PieceID::BISHOP);
    this->board[8][6] = new Piece(PlyrClr::WHITE, PieceID::BISHOP);


    /*
    *  Knight Initialization
    */
    this->board[1][2] = new Piece(PlyrClr::BLACK, PieceID::KNIGHT);
    this->board[1][7] = new Piece(PlyrClr::BLACK, PieceID::KNIGHT);

    this->board[8][2] = new Piece(PlyrClr::WHITE, PieceID::KNIGHT);
    this->board[8][7] = new Piece(PlyrClr::WHITE, PieceID::KNIGHT);

    // Allocate remaining if empty
    for (size_t row{0}; row < VERTSZE; row++) {
        for (size_t col{0}; col < HORZNSZ; col++)
            if (this->board[row][col] == nullptr)
                this->board[row][col] = new Piece();
    }
}

Board::Board() : wKngPos{Coord(8, 5)}, bKngPos{Coord(1, 5)} {
    this->whoTurn = PlyrClr::WHITE;
    this->check = PlyrClr::NONE;
    this->chkmte = PlyrClr::NONE;
    this->surndr = PlyrClr::NONE;
    this->exitGme = PlyrClr::NONE;
    this->stlemte = false;
    this->deadPos = false;
    this->white = nullptr;
    this->black = nullptr;

    this->alocPce();
}

fstream &operator<<(fstream &file, Board *const board) {
    // Save Game Data
    file.seekp(0, ios::beg);
    write(file, board->whoTurn);
    write(file, board->check);
    write(file, board->chkmte);
    write(file, board->surndr);
    write(file, board->stlemte);
    write(file, board->deadPos);

    for (size_t row{0}; row < Board::VERTSZE; row++)
        for (size_t col{0}; col < Board::HORZNSZ; col++)
            file << board->board[row][col];

    file << board->wKngPos;
    file << board->bKngPos;

    return file;
}

fstream &operator>>(fstream &file, Board *const board) {
    file.seekg(0, ios::beg);

    board->whoTurn = PlyrClr::WHITE;
    board->check = PlyrClr::NONE;
    board->chkmte = PlyrClr::NONE;
    board->surndr = PlyrClr::NONE;
    board->exitGme = PlyrClr::NONE;
    board->stlemte = false;
    board->deadPos = false;

    read(file, board->whoTurn);
    read(file, board->check);
    read(file, board->chkmte);
    read(file, board->surndr);
    read(file, board->stlemte);
    read(file, board->deadPos);
    board->board = new Piece **[Board::VERTSZE];
    for (size_t row{0}; row < Board::VERTSZE; row++) {
        board->board[row] = new Piece *[Board::HORZNSZ];
        for (size_t col{0}; col < Board::HORZNSZ; col++) {
            board->board[row][col] = new Piece;
            file >> board->board[row][col];
        }
    }

    file >> board->wKngPos;
    file >> board->bKngPos;

    return file;
}

void Board::rstBrd() {
    dealloc(this->board, VERTSZE, HORZNSZ);

    this->alocPce();
    this->wKngPos = new Coord(8, 5);
    this->bKngPos = new Coord(1, 5);

    this->whoTurn = PlyrClr::WHITE;
    this->check = PlyrClr::NONE;
    this->chkmte = PlyrClr::NONE;
    this->surndr = PlyrClr::NONE;
    this->exitGme = PlyrClr::NONE;
    this->stlemte = false;
    this->deadPos = false;
}

Piece *Board::getPce(const Coord &coord) const {
    return getPce(coord.row(), coord.col());
}

Piece *Board::getPce(const size_t row, const size_t col) const {
    return this->board[row][col];
}

void Board::mvePce(const Coord &a, const Coord &b) {
    Piece *pceA{getPce(a)};
    Piece *pceB{getPce(b)};
    Piece *tmp{pceA};

    if (!pceB->isEmpty()) {
        if (pceA->whosPce() == PlyrClr::WHITE)
            cout << this->white->getName() << " has captured " << this->black->getName() << "'s " << getName(b) << "!\n";
        else
            cout << this->black->getName() << " has captured " << this->white->getName() << "'s " << getName(b) << "!\n";

        delete this->board[b.row()][b.col()];
        this->board[b.row()][b.col()] = new Piece();
        pceB = getPce(b);
    }
    this->board[a.row()][a.col()] = pceB;
    this->board[b.row()][b.col()] = tmp;
}

const char *Board::getName(const Coord &coord, const bool captlze) const {
    return getName(coord.row(), coord.col(), captlze);
}

const char *Board::getName(const size_t row, const size_t col, const bool captlze) const {
    static const char *PCENME_U[7] = {"N/A", "King", "Queen", "Rook", "Bishop", "Knight", "Pawn"};
    static const char *PCENME_L[7] = {"N/A", "king", "queen", "rook", "bishop", "knight", "pawn"};
    if (captlze)
        return PCENME_U[static_cast<size_t>(this->getPce(row, col)->pceType())];
    return PCENME_L[static_cast<size_t>(this->getPce(row, col)->pceType())];
}


void Board::chkDPos() {
    // Condition 1: Checks if only kings, bishops and knights remain
    for (size_t row{1}; row < VERTSZE - 1; row++) {
        for (size_t col{1}; col < HORZNSZ - 1; col++) {
            Piece *curPce{this->getPce(row, col)};
            if (curPce->pceType() != PieceID::KING && curPce->pceType() != PieceID::BISHOP && curPce->pceType() != PieceID::KNIGHT) {
                this->deadPos = false;
                return;
            }
        }
    }

    this->deadPos = true;
}

bool Board::isOOB(const Coord &coord) const {
    return isOOB(coord.row(), coord.col());
}

bool Board::isOOB(const size_t row, const size_t col) const {
    return row < 1 || row > 8 || col < 1 || col > 8;
}

Board::~Board() {
    dealloc(this->board, VERTSZE, HORZNSZ);
    delete this->white;
    delete this->black;
}
