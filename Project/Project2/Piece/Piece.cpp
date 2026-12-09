/*
 * File: Piece.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 5:27 PM
 * Purpose: Piece Class Implementation
 */

#include "Piece.h"
#include "../Board/Board.h"
/*
 * Helper Functions
 */
bool Piece::tgtChk(const bool intrpse, const Piece *const tgt, const PlyrClr player) const {
    return tgt != nullptr && ((intrpse && tgt->pceClr == player) || (!intrpse && tgt->pceClr != player));
}

bool Piece::vldMove(const Board *const board, const Coord &tgtLoc) const {
    Piece *tgt{board->getPce(tgtLoc)};
    return !tgtLoc.isOOB() && (tgt == nullptr || this->pceClr != tgt->pceClr);
}

/*
 * Generic move calculation functions that can be specialized by other functions
 */
Array Piece::pthMov(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player, const PieceID pceType[2], const Coord offsets[],
                    const size_t nOffset) const {
    Array data;
    Coord fnlPos;
    Piece *tgtPce;

    for (size_t i{0}; i < nOffset; i++) {
        fnlPos = board->walkPth(this->loc, offsets[i].getRow(), offsets[i].getCol());
        if (!tgtMode)
            data.push_back(board->calcPth(this->loc, fnlPos));

        if (!fnlPos.isOOB()) {
            tgtPce = board->getPce(fnlPos);
            if (tgtMode) {
                if (this->tgtChk(intrpse, tgtPce, player) && (tgtPce->pieceID == pceType[0] || tgtPce->pieceID == pceType[1]))
                    data.push_back(fnlPos);
            } else {
                // Not in target mode: checking if the piece can move to the target location
                if (this->vldMove(board, fnlPos))
                    data.push_back(fnlPos);
            }
        }
    }
    return data;
}

// Used to calculate moves that have a specific set of moves
Array Piece::specMov(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player, const PieceID pceType, const Coord offsets[],
                     const size_t nOffset) const {
    Array data;
    Piece *tgtPce;
    Coord fnlPos;

    for (size_t i{0}; i < nOffset; i++) {
        fnlPos = this->loc + offsets[i];

        if (!fnlPos.isOOB()) {
            tgtPce = board->getPce(fnlPos);
            if (tgtMode) {
                if (this->tgtChk(intrpse, tgtPce, player) && tgtPce->pieceID == pceType)
                    data.push_back(fnlPos);
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (this->vldMove(board, fnlPos))
                    data.push_back(fnlPos);
            }
        }
    }
    return data;
}

/*
 * Specialized Move Functions
 */
Array Piece::lineMov(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    // Order: Up, Down, Left, Right
    static const Coord offsets[] = {Coord{-1, 0}, Coord{1, 0}, Coord{0, -1}, Coord{0, 1}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};
    static const PieceID toCheck[] = {PieceID::QUEEN, PieceID::ROOK};

    return this->pthMov(board, tgtMode, intrpse, player, toCheck, offsets, nOffset);
}

Array Piece::diagMov(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    // Order: Top-Left, Top-Right, Bottom-Left, Bottom-Right
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};
    static const PieceID toCheck[] = {PieceID::QUEEN, PieceID::BISHOP};

    return this->pthMov(board, tgtMode, intrpse, player, toCheck, offsets, nOffset);
}

Array Piece::kingMov(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 0}, Coord{-1, 1}, Coord{0, -1}, Coord{0, 1}, Coord{1, -1}, Coord{1, 0}, Coord{1, 1}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};

    return this->specMov(board, tgtMode, intrpse, player, this->pieceID, offsets, nOffset);
}

Array Piece::pawnMov(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    // {+-2, 0} offsets are calculated if the pawn has not moved yet
    // Order: (White) 2 Space Forward, 1 Space Forward, Diagonal Left, Diagonal Right, (Black) Diagonal Right, Diagonal Left, 1 Space Forward, 2 Space Forward
    static const Coord offsets[] = {Coord{-2, 0}, Coord{-1, 0}, Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}, Coord{1, 0}, Coord{2, 0}};
    const Coord initPos{this->loc};

    Array data;
    Coord fnlPos;
    Piece *tgtPce;
    size_t start;
    size_t end;
    bool isWhte;

    // tgtMode does not need to account for forward (one or two space) because pawns cannot capture forward and cannot move forward to a space if there is a piece occupying that space
    // interpose mode does not need to account for diagonals because pawns cannot move diagonally if there is no space to capture
    if (tgtMode) {
        isWhte = player == PlyrClr::WHITE;
        start = isWhte ? (intrpse ? 6 : 2) : (intrpse ? 0 : 4);
        end = isWhte ? (intrpse ? 8 : 4) : (intrpse ? 2 : 6);

        for (size_t i{start}; i < end; i++) {
            fnlPos = initPos + offsets[i];

            if (!fnlPos.isOOB()) {
                tgtPce = board->getPce(fnlPos);

                if (this->tgtChk(intrpse, tgtPce, player) && tgtPce->pceType() == PieceID::PAWN) {
                    if (intrpse) {
                        if (i == 0 || i == 8) {
                            if (tgtPce->isFstMv())
                                data.push_back(fnlPos);
                        } else
                            data.push_back(fnlPos);
                    } else
                        data.push_back(fnlPos);
                }
            }
        }
    } else {
        isWhte = this->whosPce() == PlyrClr::WHITE;
        // Not in target mode: checking if the piece can move to the final position
        start = isWhte ? (this->isFstMv() ? 0 : 1) : 4;
        end = isWhte ? 4 : (this->isFstMv() ? 8 : 7);
        size_t diagSta = isWhte ? 2 : 4;
        size_t strStrt = isWhte ? start : 6;
        size_t strEnd = isWhte ? 2 : end;

        for (size_t i{start}; i < end; i++) {
            fnlPos = initPos + offsets[i];
            if (this->vldMove(board, fnlPos)) {
                tgtPce = board->getPce(fnlPos);
                // If checking diagonals
                if (i >= diagSta && i < diagSta + 2) {
                    if (tgtPce != nullptr && tgtPce->whosPce() != this->whosPce())
                        data.push_back(fnlPos);
                } else if (i >= strStrt && i < strEnd) {
                    // If checking straight line paths
                    if (tgtPce == nullptr)
                        data.push_back(fnlPos);
                } else
                // Normal Checks
                    data.push_back(fnlPos);
            }
        }
    }
    return data;
}

Array Piece::knitMov(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-2, -1}, Coord{-2, 1}, Coord{-1, 2}, {1, 2}, Coord{2, 1}, Coord{2, -1}, Coord{1, -2}, Coord{-1, -2}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};

    return this->specMov(board, tgtMode, intrpse, player, this->pieceID, offsets, nOffset);
}

Array Piece::castle(const Board *const board) const {
    static const Coord offsets[] = {Coord{8, 1}, Coord{8, 3}, Coord{8, 8}, Coord{8, 7}, Coord{1, 1}, Coord{1, 3}, Coord{1, 8}, Coord{1, 7}};
    Array data;
    Piece *tgtPce;
    size_t start{static_cast<size_t>(this->pceClr == PlyrClr::WHITE ? 0 : 4)};


    if (this->pieceID == PieceID::KING && this->fstMove) {
        for (size_t i{start}; i < start + 4; i += 2) {
            tgtPce = board->getPce(offsets[i]);
            if (tgtPce->pieceID == PieceID::ROOK && tgtPce->fstMove && board->getPce(offsets[i + 1])->sfeSpce(board) && board->unObPth(this->loc, offsets[i]))
                data.push_back(&offsets[i + 1]);
        }
    }
    return data;
}

bool Piece::sfeSpce(const Board *const board, const bool ipseMde, Array *const data) const {
    data->push_back(this->kingMov(board, true, ipseMde, this->pceClr));
    data->push_back(this->lineMov(board, true, ipseMde, this->pceClr));
    data->push_back(this->diagMov(board, true, ipseMde, this->pceClr));
    data->push_back(this->knitMov(board, true, ipseMde, this->pceClr));
    data->push_back(this->pawnMov(board, true, ipseMde, this->pceClr));

    return data->empty();
}

bool Piece::sfeSpce(const Board *const board) const {
    Array posData;
    return this->sfeSpce(board, false, &posData);
}

/*
 * Other Move Functions
 */

Array Piece::sfeMves(const Board *const board, Array *const whoChk) const {
    Array vldMves;
    if (this->pieceID == PieceID::KING) {
        // Determines the locations of the pieces that are putting the king in check
        this->sfeSpce(board, false, whoChk);

        // Determine which spaces the king can move to, not yet accounting for spaces where the king would still be in check
        vldMves.push_back(this->clcMves(board, false, false));

        // Eliminate surrounding spaces the king cannot move to, accounting for ones where the king would still be in check
        if (!vldMves.empty()) {
            for (size_t i{vldMves.size() - 1}; i > 0; i--)
                if (board->getPce(vldMves[i]) != nullptr)
                    if (!board->getPce(vldMves[i])->sfeSpce(board))
                        vldMves.remove(i);
            if (board->getPce(vldMves[0]) != nullptr) {
                if (!board->getPce(*vldMves[0])->sfeSpce(board))
                    vldMves.remove(0);
            }
        }
        return vldMves;
    }
    return vldMves;
}

bool Piece::pceIntr(const Board *const board, const Coord &enmyPos, Array *const pceLoc, Array *const toWhere) const {
    //If the positions are the same
    if (this->loc == enmyPos)
        return false;

    // Checks if a valid path exists between the two points
    if (!board->unObPth(this->loc, enmyPos))
        return false;

    Array path{board->calcPth(this->loc, enmyPos)};
    Piece *curPce;
    for (size_t i{0}; i < path.size(); i++) {
        curPce = board->getPce(path[i]);
        if (curPce != nullptr) {
            size_t initSze{pceLoc->size()};
            pceLoc->push_back(curPce->lineMov(board, true, true, this->pceClr));
            pceLoc->push_back(curPce->diagMov(board, true, true, this->pceClr));
            pceLoc->push_back(curPce->pawnMov(board, true, true, this->pceClr));

            // Interposing pieces were found
            if (pceLoc->size() > initSze)
                for (size_t j{0}; j < pceLoc->size() - initSze; j++)
                    toWhere->push_back(path[i]);
        }
    }

    return !pceLoc->empty();
}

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
