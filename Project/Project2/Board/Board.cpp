/*
 * File:   Board.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 4:30 PM
 * Purpose: Board Class Implementation
 */

#include "Board.h"

#include "../Piece/Bishop/Bishop.h"
#include "../Piece/King/King.h"
#include "../Piece/Knight/Knight.h"
#include "../Piece/Pawn/Pawn.h"
#include "../Piece/Queen/Queen.h"
#include "../Piece/Rook/Rook.h"

/*
 * Utility Allocator/Deallocator Functions
 */
static Piece ***alocNul() {
    Piece ***pceArry = new Piece **[Board::getVtSz()];
    for (size_t row{0}; row < Board::getVtSz(); row++) {
        pceArry[row] = new Piece *[Board::getHrSz()];
        for (size_t col{0}; col < Board::getHrSz(); col++)
            pceArry[row][col] = nullptr;
    }

    return pceArry;
}

static void dealloc(Piece ***pceArry) {
    for (size_t row{0}; row < Board::getVtSz(); row++) {
        for (size_t col{0}; col < Board::getHrSz(); col++)
            if (pceArry[row][col] != nullptr)
                delete pceArry[row][col];
        delete []pceArry[row];
    }
}

static Piece ***alocPce() {
    // Allocate memory for board array
    Piece ***pceArry = alocNul();

    for (char col{1}; col < 9; col++) {
        pceArry[2][col] = new Pawn{PlyrClr::BLACK, 2, col};
        pceArry[7][col] = new Pawn(PlyrClr::WHITE, 7, col);
    }

    pceArry[1][5] = new King{PlyrClr::BLACK, 1, 5};
    pceArry[8][5] = new King{PlyrClr::WHITE, 8, 5};

    pceArry[1][4] = new Queen{PlyrClr::BLACK, 1, 4};
    pceArry[8][4] = new Queen{PlyrClr::WHITE, 8, 4};

    pceArry[1][1] = new Rook(PlyrClr::BLACK, 1, 1);
    pceArry[1][8] = new Rook(PlyrClr::BLACK, 1, 8);
    pceArry[8][1] = new Rook{PlyrClr::WHITE, 8, 1};
    pceArry[8][8] = new Rook{PlyrClr::WHITE, 8, 8};

    pceArry[1][3] = new Bishop{PlyrClr::BLACK, 1, 3};
    pceArry[1][6] = new Bishop{PlyrClr::BLACK, 1, 6};
    pceArry[8][3] = new Bishop{PlyrClr::WHITE, 8, 3};
    pceArry[8][6] = new Bishop{PlyrClr::WHITE, 8, 6};

    pceArry[1][2] = new Knight{PlyrClr::BLACK, 1, 2};
    pceArry[1][7] = new Knight{PlyrClr::BLACK, 1, 7};
    pceArry[8][2] = new Knight{PlyrClr::WHITE, 8, 2};
    pceArry[8][7] = new Knight{PlyrClr::WHITE, 8, 7};

    return pceArry;
}

Board::Board(Player *white, Player *black) : whoTurn{PlyrClr::WHITE}, check{PlyrClr::NONE}, chkmte{PlyrClr::NONE}, surndr{PlyrClr::NONE}, exitGme{PlyrClr::NONE}, stlemte{false},
                                             deadPos{false}, board{alocPce()}, white{white}, black{black}, wKngPos{Coord{8, 5}}, bKngPos{Coord{1, 5}} {}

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
            // Todo: Rewrite to account for different piece classes
            file << board->board[row][col];

    file << board->wKngPos;
    file << board->bKngPos;

    return file;
}

fstream &operator>>(fstream &file, Board *const board) {
    // Load Game Data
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
    // Todo: Fix to account for different piece classes
    // alocEmp(board->board);

    for (size_t row{0}; row < Board::VERTSZE; row++)
        for (size_t col{0}; col < Board::HORZNSZ; col++)
            file >> board->board[row][col];


    file >> board->wKngPos;
    file >> board->bKngPos;

    return file;
}

void Board::rstBrd() {
    dealloc(this->board);
    delete []this->board;
    this->board = alocPce();

    this->wKngPos = Coord{8, 5};
    this->bKngPos = Coord{1, 5};

    this->whoTurn = PlyrClr::WHITE;
    this->check = PlyrClr::NONE;
    this->chkmte = PlyrClr::NONE;
    this->surndr = PlyrClr::NONE;
    this->exitGme = PlyrClr::NONE;
    this->stlemte = false;
    this->deadPos = false;
}

void Board::mvePce(const Coord &a, const Coord &b) {
    Piece *pceA{getPce(a)};
    Piece *pceB{getPce(b)};
    Piece *tmp{pceA};

    if (pceB != nullptr) {
        if (pceA->whosPce() == PlyrClr::WHITE)
            cout << this->white->getName() << " has captured " << this->black->getName() << "'s " << pceB->getName() << "!\n";
        else
            cout << this->black->getName() << " has captured " << this->white->getName() << "'s " << pceB->getName() << "!\n";

        delete this->board[b.getRow()][b.getCol()];
        this->board[b.getRow()][b.getCol()] = nullptr;
    }

    pceA->updLoc(b);

    this->board[b.getRow()][b.getCol()] = pceA;
    this->board[a.getRow()][a.getCol()] = nullptr;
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

void Board::chkStlm() {
    Coord curCord;
    Array vldMves;
    Piece *curPce;

    for (size_t row{1}; row < Board::VERTSZE - 1; row++) {
        for (size_t col{1}; col < Board::HORZNSZ - 1; col++) {
            curCord = Coord{static_cast<char>(row), static_cast<char>(col)};
            curPce = this->getPce(curCord);
            if (curPce != nullptr && curPce->whosPce() == this->whoTurn) {
                vldMves = curPce->clcMves(this, false, false);
                if (!vldMves.empty()) {
                    this->stlemte = false;
                    return;
                }
            }
        }
    }
    this->stlemte = true;
}


Array Board::calcPth(const Coord &initPos, const Coord &tgtPos, const bool incBnds) const {
    Array path;

    if (initPos != tgtPos) {
        Coord start;
        Coord end;

        Coord incAmt;
        Coord curPos;

        if (abs(initPos.getRow() - tgtPos.getRow()) == abs(initPos.getCol() - tgtPos.getCol())) {
            // Diagonal Path
            start = initPos.getRow() > tgtPos.getRow() ? tgtPos : initPos;
            end = start == tgtPos ? initPos : tgtPos;
            incAmt = start.getRow() < end.getRow() && start.getCol() > end.getCol() ? Coord{1, -1} : Coord{1, 1};
        } else if (initPos.getRow() == tgtPos.getRow()) {
            // Horizontal Path
            start = initPos.getCol() <= tgtPos.getCol() ? initPos : tgtPos;
            end = start == initPos ? tgtPos : initPos;
            incAmt = Coord{0, 1};
        } else if (initPos.getCol() == tgtPos.getCol()) {
            // Vertical Path
            start = initPos.getRow() <= tgtPos.getRow() ? initPos : tgtPos;
            end = start == initPos ? tgtPos : initPos;
            incAmt = Coord{1, 0};
        }
        if (incAmt.getRow() != CHAR_MIN) {
            if (incBnds && !start.isOOB())
                path.push_back(start);

            curPos = start + incAmt;

            while (!curPos.isOOB() && curPos != end && this->getPce(curPos) == nullptr) {
                path.push_back(curPos);
                curPos += incAmt;
            }

            if (incBnds && !end.isOOB())
                path.push_back(end);
        }
    }
    return path;
}

Coord Board::walkPth(const Coord &initPos, const char rowOfst, const char colOfst) const {
    Coord curPos{initPos};

    do {
        curPos += Coord{rowOfst, colOfst};
    } while (!curPos.isOOB() && this->getPce(curPos) == nullptr);

    return curPos;
}


bool Board::unObPth(const Coord &initPos, const Coord &tgtPos) const {
    if (initPos == tgtPos)
        return true;

    Coord start;
    Coord end;

    if (abs(initPos.getRow() - tgtPos.getRow()) == abs(initPos.getCol() - tgtPos.getCol()))
        start = initPos.getRow() > tgtPos.getRow() ? tgtPos : initPos; // Diagonal Path
    else
        start = initPos.getRow() <= tgtPos.getRow() && initPos.getCol() <= tgtPos.getCol() ? initPos : tgtPos; // Vertical/Horizontal Path
    end = start == initPos ? tgtPos : initPos;

    Array path{calcPth(initPos, tgtPos, true)};
    if (!path.empty())
        return *path.start() == start && *path.end() == end;
    return false;
}

void Board::pmtePce(const Coord &pos) {
    Piece *toPmte{this->getPce(pos)};
    PlyrClr clr{toPmte->whosPce()};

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

    delete this->board[pos.getRow()][pos.getCol()];
    if (usrChce == "Queen")
        this->board[pos.getRow()][pos.getCol()] = new Queen{clr, pos.getRow(), pos.getCol()};
    else if (usrChce == "Rook")
        this->board[pos.getRow()][pos.getCol()] = new Rook{clr, pos.getRow(), pos.getCol()};
    else if (usrChce == "Knight")
        this->board[pos.getRow()][pos.getCol()] = new Knight{clr, pos.getRow(), pos.getCol()};
    else if (usrChce == "Bishop")
        this->board[pos.getRow()][pos.getCol()] = new Bishop{clr, pos.getRow(), pos.getCol()};

    this->board[pos.getRow()][pos.getCol()]->updLoc(pos);
}

Board::~Board() {
    dealloc(this->board);
    delete []this->board;
}
