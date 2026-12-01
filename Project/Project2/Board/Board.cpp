/*
 * File:   Board.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 4:30 PM
 * Purpose: Board Class Implementation
 */

#include "Board.h"

/*
 * Utility Allocator/Deallocator Functions
 */
Piece ***Board::alocNul() {
    Piece ***pceArry = new Piece **[VERTSZE];
    for (size_t row{0}; row < VERTSZE; row++) {
        pceArry[row] = new Piece *[HORZNSZ];
        for (size_t col{0}; col < HORZNSZ; col++)
            pceArry[row][col] = nullptr;
    }

    return pceArry;
}

Piece ***Board::alocEmp(Piece ***pceArry) {
    if (pceArry == nullptr)
        pceArry = this->alocNul();

    for (size_t row{0}; row < VERTSZE; row++)
        for (size_t col{0}; col < HORZNSZ; col++)
            if (pceArry[row][col] == nullptr)
                pceArry[row][col] = new Piece{};

    return pceArry;
}

void Board::dealloc(Piece ***pceArry) {
    for (size_t row{0}; row < VERTSZE; row++) {
        for (size_t col{0}; col < HORZNSZ; col++)
            delete pceArry[row][col];
        delete []pceArry[row];
    }
    delete []pceArry;
}

Piece ***Board::alocPce() {
    // Allocate memory for board array
    Piece ***pceArry = alocNul();

    /*
     *  Pawn Initialization
     */
    for (size_t col{1}; col < 9; col++) {
        pceArry[2][col] = new Piece(PlyrClr::BLACK, PieceID::PAWN);
        pceArry[7][col] = new Piece(PlyrClr::WHITE, PieceID::PAWN);
    }

    /*
    *  King Initialization
    */
    pceArry[1][5] = new Piece(PlyrClr::BLACK, PieceID::KING);
    pceArry[8][5] = new Piece(PlyrClr::WHITE, PieceID::KING);

    /*
    *  Queen Initialization
    */
    pceArry[1][4] = new Piece(PlyrClr::BLACK, PieceID::QUEEN);
    pceArry[8][4] = new Piece(PlyrClr::WHITE, PieceID::QUEEN);

    /*
    *  Rook Initialization
    */
    pceArry[1][1] = new Piece(PlyrClr::BLACK, PieceID::ROOK);
    pceArry[1][8] = new Piece(PlyrClr::BLACK, PieceID::ROOK);

    pceArry[8][1] = new Piece(PlyrClr::WHITE, PieceID::ROOK);
    pceArry[8][8] = new Piece(PlyrClr::WHITE, PieceID::ROOK);

    /*
    *  Bishop Initialization
    */
    pceArry[1][3] = new Piece(PlyrClr::BLACK, PieceID::BISHOP);
    pceArry[1][6] = new Piece(PlyrClr::BLACK, PieceID::BISHOP);

    pceArry[8][3] = new Piece(PlyrClr::WHITE, PieceID::BISHOP);
    pceArry[8][6] = new Piece(PlyrClr::WHITE, PieceID::BISHOP);


    /*
    *  Knight Initialization
    */
    pceArry[1][2] = new Piece(PlyrClr::BLACK, PieceID::KNIGHT);
    pceArry[1][7] = new Piece(PlyrClr::BLACK, PieceID::KNIGHT);

    pceArry[8][2] = new Piece(PlyrClr::WHITE, PieceID::KNIGHT);
    pceArry[8][7] = new Piece(PlyrClr::WHITE, PieceID::KNIGHT);

    // Allocate remaining blank spaces with empty pieces
    this->alocEmp(pceArry);

    return pceArry;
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
    board->board = board->alocEmp();

    for (size_t row{0}; row < Board::VERTSZE; row++) {
        board->board[row] = new Piece *[Board::HORZNSZ];
        for (size_t col{0}; col < Board::HORZNSZ; col++)
            file >> board->board[row][col];
    }

    file >> board->wKngPos;
    file >> board->bKngPos;

    return file;
}

void Board::rstBrd() {
    dealloc(this->board);
    delete []this->board;
    this->board = this->alocPce();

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

    if (!pceB->isEmpty()) {
        if (pceA->whosPce() == PlyrClr::WHITE)
            cout << this->white->getName() << " has captured " << this->black->getName() << "'s " << this->getName(b) << "!\n";
        else
            cout << this->black->getName() << " has captured " << this->white->getName() << "'s " << this->getName(b) << "!\n";

        delete this->board[b.getRow()][b.getCol()];
        this->board[b.getRow()][b.getCol()] = new Piece{};
        pceB = getPce(b);
    }

    this->board[a.getRow()][a.getCol()] = pceB;
    this->board[b.getRow()][b.getCol()] = tmp;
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
    return isOOB(coord.getRow(), coord.getCol());
}

bool Board::isOOB(const size_t row, const size_t col) const {
    return row < 1 || row > 8 || col < 1 || col > 8;
}

Board::~Board() {
    dealloc(this->board);
    delete []this->board;

    delete this->white;
    delete this->black;
}


/*
 * Move Calculation Functions
 */

void Board::kingMov(const bool tgtMode, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 0}, Coord{-1, 1}, Coord{0, -1}, Coord{0, 1}, Coord{1, -1}, Coord{1, 0}, Coord{1, 1}};
    Piece *initPce{this->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{initPos};
        curPos += offsets[i];

        if (!this->isOOB(curPos)) {
            Piece *tgtPce{this->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(false, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::KING)
                        data->push_back(&curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (vldPcMv(initPce, &curPos))
                    data->push_back(&curPos);
            }
        }
    }
}

void Board::lineMov(const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Up, Down, Left, Right
    static const Coord offsets[] = {Coord{-1, 0}, Coord{1, 0}, Coord{0, -1}, Coord{0, 1}};
    Piece *initPce{this->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{walkPth(initPos, offsets[i].getRow(), offsets[i].getCol())};
        if (!tgtMode) {
            Array *path{calcPth(initPos, curPos)};
            data->push_back(path);
        }
        if (!this->isOOB(curPos)) {
            Piece *tgtPce{this->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::QUEEN || tgtPce->pceType() == PieceID::ROOK)
                        data->push_back(curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the target location
                if (vldPcMv(initPce, curPos))
                    data->push_back(curPos);
            }
        }
    }
}

void Board::diagMov(const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Top-Left, Top-Right, Bottom-Left, Bottom-Right
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}};
    Piece *initPce{this->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{walkPth(initPos, offsets[i].getRow(), offsets[i].getCol())};
        if (!tgtMode) {
            Array *path{calcPth(initPos, curPos)};
            data->push_back(path);
        }
        if (!this->isOOB(curPos)) {
            Piece *tgtPce{this->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::QUEEN || tgtPce->pceType() == PieceID::BISHOP)
                        data->push_back(curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (vldPcMv(initPce, curPos))
                    data->push_back(curPos);
            }
        }
    }
}

void Board::knitMov(const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-2, -1}, Coord{-2, 1}, Coord{-1, 2}, {1, 2}, Coord{2, 1}, Coord{2, -1}, Coord{1, -2}, Coord{-1, -2}};
    Piece *initPce{this->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{initPos};
        curPos += offsets[i];

        if (!this->isOOB(curPos)) {
            Piece *tgtPce{this->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::KNIGHT)
                        data->push_back(&curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (vldPcMv(initPce, &curPos))
                    data->push_back(&curPos);
            }
        }
    }
}

void Board::pawnMov(const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // {+-2, 0} offsets are calculated if the pawn has not moved yet
    // Order: (White) 2 Space Forward, 1 Space Forward, Diagonal Left, Diagonal Right, (Black) Diagonal Right, Diagonal Left, 1 Space Forward, 2 Space Forward
    static const Coord offsets[] = {Coord{-2, 0}, Coord{-1, 0}, Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}, Coord{1, 0}, Coord{2, 0}};
    const Piece *const initPce{this->getPce(initPos)};
    Coord curPos{};
    size_t start;
    size_t end;

    // tgtMode does not need to account for forward (one or two space) because pawns cannot capture forward and cannot move forward to a space if there is a piece occupying that space
    // interpose mode does not need to account for diagonals because pawns cannot move diagonally if there is no space to capture
    if (tgtMode) {
        if (intrpse) {
            start = player == PlyrClr::WHITE ? 6 : 0;
            end = player == PlyrClr::WHITE ? 8 : 2;
        } else {
            start = player == PlyrClr::WHITE ? 2 : 4;
            end = player == PlyrClr::WHITE ? 4 : 6;
        }

        for (size_t i{start}; i < end; i++) {
            curPos = initPos;
            curPos += offsets[i];

            if (!this->isOOB(curPos)) {
                Piece *tgtPce{this->getPce(curPos)};
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (intrpse) {
                        if (i == 0 || i == 8) {
                            if (tgtPce->isFstMv() && tgtPce->pceType() == PieceID::PAWN)
                                data->push_back(&curPos);
                        } else {
                            if (tgtPce->pceType() == PieceID::PAWN)
                                data->push_back(&curPos);
                        }
                    } else {
                        if (tgtPce->pceType() == PieceID::PAWN)
                            data->push_back(&curPos);
                    }
                }
            }
        }
    } else {
        // Not in target mode: checking if the piece can move to the final position
        start = initPce->whosPce() == PlyrClr::WHITE ? (initPce->isFstMv() ? 0 : 1) : 4;
        end = initPce->whosPce() == PlyrClr::WHITE ? 4 : (initPce->isFstMv() ? 8 : 7);
        size_t diagSta = initPce->whosPce() == PlyrClr::WHITE ? 2 : 4;
        size_t strStrt = initPce->whosPce() == PlyrClr::WHITE ? start : 6;
        size_t strEnd = initPce->whosPce() == PlyrClr::WHITE ? 2 : end;
        for (size_t i{start}; i < end; i++) {
            curPos = initPos;
            curPos += offsets[i];
            if (vldPcMv(this->getPce(initPos), &curPos)) {
                // If checking diagonals
                if (i >= diagSta && i < diagSta + 2) {
                    if (!this->getPce(curPos)->isEmpty() && this->getPce(curPos)->whosPce() != initPce->whosPce())
                        data->push_back(&curPos);
                } else if (i >= strStrt && i < strEnd) {
                    // If checking straight line paths
                    if (this->getPce(curPos)->isEmpty())
                        data->push_back(&curPos);
                } else
                // Normal Checks
                    data->push_back(&curPos);
            }
        }
    }
}

void Board::castle(const Coord &initPos, Array *const data) {
    static const Coord offsets[] = {Coord{8, 1}, Coord{8, 3}, Coord{8, 8}, Coord{8, 7}, Coord{1, 1}, Coord{1, 3}, Coord{1, 8}, Coord{1, 7}};
    Piece *initPce{this->getPce(initPos)};

    if (initPce->pceType() == PieceID::KING && initPce->isFstMv()) {
        size_t start = initPce->whosPce() == PlyrClr::WHITE ? 0 : 4;
        size_t end = initPce->whosPce() == PlyrClr::WHITE ? 4 : 8;
        for (size_t i{start}; i < end; i += 2) {
            Piece *offPce{this->getPce(offsets[i])};
            if (offPce->pceType() == PieceID::ROOK && offPce->isFstMv() && sfeSpce(&offsets[i + 1], initPce->whosPce()) && unObPth(initPos, &offsets[i]))
                data->push_back(&offsets[i + 1]);
        }
    }
}

bool Board::pceIntr(const Coord &kingPos, const Coord &enmyPos, Array *const pceLoc, Array *const toWhere, const PlyrClr &player) {
    //If the positions are the same
    if (kingPos == enmyPos)
        return false;

    // Checks if a valid path exists between the two points
    if (!unObPth(kingPos, enmyPos))
        return false;

    Array *path{calcPth(kingPos, enmyPos)};
    for (size_t i{0}; i < path->size(); i++) {
        size_t initSze{pceLoc->size()};
        lineMov(true, true, (*path)[i], pceLoc, player);
        diagMov(true, true, (*path)[i], pceLoc, player);
        pawnMov(true, true, (*path)[i], pceLoc, player);
        size_t fnlSize{pceLoc->size()};

        // Interposing pieces were found
        if (fnlSize > initSze)
            for (size_t j{0}; j < fnlSize - initSze; j++)
                toWhere->push_back((*path)[i]);
    }

    return !pceLoc->empty();
}

bool Board::sfeSpce(const Coord &tgtPos, const bool ipseMde, Array *const data, const PlyrClr &player) {
    kingMov(true, tgtPos, data, player);
    lineMov(true, ipseMde, tgtPos, data, player);
    diagMov(true, ipseMde, tgtPos, data, player);
    knitMov(true, ipseMde, tgtPos, data, player);
    pawnMov(true, ipseMde, tgtPos, data, player);

    return data->empty();
}

bool Board::sfeSpce(const Coord &tgtPos, const PlyrClr &player) {
    Array *posData = new Array;
    bool isSafe{sfeSpce(tgtPos, false, posData, player)};
    return isSafe;
}

Array *Board::sfeMves(const Coord &kingPos, Array *const whoChk) {
    Array *vldMves = new Array;
    Piece *kingPce{this->getPce(kingPos)};

    // Determines the locations of the pieces that are putting the king in check
    sfeSpce(kingPos, false, whoChk, kingPce->whosPce());

    // Determine which spaces the king can move to, not yet accounting for spaces where the king would still be in check
    kingMov(false, kingPos, vldMves);

    // Eliminate surrounding spaces the king cannot move to, accounting for ones where the king would still be in check
    if (!vldMves->empty()) {
        for (size_t i{vldMves->size() - 1}; i > 0; i--)
            if (!sfeSpce((*vldMves)[i], kingPce->whosPce()))
                vldMves->remove(i);
        if (!sfeSpce((*vldMves)[0], kingPce->whosPce()))
            vldMves->remove(0);
    }
    return vldMves;
}

Array *Board::sfeMves(const Coord &kingPos) {
    Array *whoChk = new Array;
    Array *sfePos{sfeMves(kingPos, whoChk)};
    return sfePos;
}

bool Board::stlmte(const PlyrClr &player) {
    Coord curCord;
    Array *vldMves = new Array;
    Piece *curPce;
    for (size_t row{1}; row < this->getVtSz() - 1; row++) {
        for (size_t col{1}; col < this->getHrSz() - 1; col++) {
            curCord = Coord(row, col);
            curPce = this->getPce(curCord);
            if (curPce->whosPce() == player) {
                switch (curPce->pceType()) {
                    case PieceID::KING:
                        vldMves = sfeMves(&curCord);
                        break;
                    case PieceID::QUEEN:
                        lineMov(false, false, &curCord, vldMves);
                        diagMov(false, false, &curCord, vldMves);
                        break;
                    case PieceID::ROOK:
                        lineMov(false, false, &curCord, vldMves);
                        break;
                    case PieceID::BISHOP:
                        diagMov(false, false, &curCord, vldMves);
                        break;
                    case PieceID::KNIGHT:
                        knitMov(false, false, &curCord, vldMves);
                        break;
                    case PieceID::PAWN:
                        pawnMov(false, false, &curCord, vldMves);
                        break;
                }
                if (!vldMves->empty())
                    return false;
            }
        }
    }
    return true;
}

Array *Board::calcPth(const Coord &initPos, const Coord &tgtPos, const bool incBnds) {
    Array *path = new Array;

    if (initPos != tgtPos) {
        Coord start;
        Coord end;

        Coord incAmt;
        Piece *curPce;
        Coord curPos;

        if (abs(initPos.getRow() - tgtPos.getRow()) == abs(initPos.getCol() - tgtPos.getCol())) {
            // Diagonal Path
            start = initPos.getRow() > tgtPos.getRow() ? tgtPos : initPos;
            end = initPos.getRow() > tgtPos.getRow() ? initPos : tgtPos;
            incAmt = start.getRow() < end.getRow() && start.getCol() > end.getCol() ? Coord(1, -1) : Coord(1, 1);
        } else if (initPos.getRow() == tgtPos.getRow()) {
            // Horizontal Path
            start = initPos <= tgtPos ? initPos : tgtPos;
            end = initPos <= tgtPos ? tgtPos : initPos;
            incAmt = Coord(0, 1);
        } else if (initPos.getCol() == tgtPos.getCol()) {
            // Vertical Path
            start = initPos <= tgtPos ? initPos : tgtPos;
            end = initPos <= tgtPos ? tgtPos : initPos;
            incAmt = Coord(1, 0);
        }
        if (incAmt.getRow() != CHAR_MIN) {
            if (incBnds && !this->isOOB(start))
                path->push_back(start);

            curPos = start;
            curPos += incAmt;
            curPce = this->getPce(curPos);
            while (!this->isOOB(curPos) && curPos != end && curPce->isEmpty()) {
                path->push_back(&curPos);
                curPos += incAmt;
                curPce = this->getPce(curPos);
            }
            if (incBnds && !this->isOOB(end))
                path->push_back(end);
        }
    }
    return path;
}


Coord Board::walkPth(const Coord &initPos, const char rowOfst, const char colOfst) {
    Coord curPos{initPos};
    Piece *tgtPce;

    do {
        curPos += Coord{rowOfst, colOfst};
        tgtPce = this->getPce(curPos);
    } while (!this->isOOB(curPos) && tgtPce->isEmpty());

    return curPos;
}


bool Board::unObPth(const Coord &initPos, const Coord &tgtPos) {
    if (initPos == tgtPos)
        return true;

    Coord start;
    Coord end;

    if (abs(initPos.getRow() - tgtPos.getRow()) == abs(initPos.getCol() - tgtPos.getCol())) {
        // Diagonal Path
        start = initPos.getRow() > tgtPos.getRow() ? tgtPos : initPos;
        end = initPos.getRow() > tgtPos.getRow() ? initPos : tgtPos;
    } else {
        // Vertical/Horizontal Path
        // Vertical/Horizontal Path
        start = initPos <= tgtPos ? initPos : tgtPos;
        end = initPos <= tgtPos ? tgtPos : initPos;
    }

    Array *path{calcPth(initPos, tgtPos, true)};
    bool uobsPth{false};

    if (!path->empty())
        uobsPth = (*path)[0] == start && (*path)[path->size() - 1] == end;
    return uobsPth;
}

bool Board::vldMove(const Coord &target, const Array *const vldMves) {
    for (size_t i{0}; i < vldMves->size(); i++)
        if ((*vldMves)[i] == target)
            return true;
    return false;
}

bool Board::vldPcMv(const Piece *const init, const Coord &curPos) {
    Piece *tgt{this->getPce(curPos)};
    return !this->isOOB(curPos) && (tgt->isEmpty() || tgt->whosPce() != init->whosPce());
}

bool tgtChk(const bool intrpse, const Piece *const init, const Piece *const tgt, const PlyrClr &player) {
    /*
     * For interpose mode, three criteria must be met
     * 1. The target space must not be empty
     * 2. The piece at the target space must be the player's piece
     * 3. The initial position must be empty
     */

    /*
     * For target mode, these criteria must be met
     * 1. The target space must not be empty
     * 2. The target space must be an enemy piece
     */
    if (intrpse)
        return !tgt->isEmpty() && init->isEmpty() && tgt->whosPce() == player;
    return !tgt->isEmpty() && tgt->whosPce() != player;
}
