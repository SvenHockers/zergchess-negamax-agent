//
// Created by Sven Hockers on 30/09/2025.
//

#include "bot/movegen/bitboards.h"
using Core::GameState;

namespace MoveGen {

BitBoard KING_ATTACKS[40] = {};
BitBoard KNIGHT_ATTACKS[40] = {};
BitBoard WHITE_PAWN_ATTACKS[40] = {};
BitBoard BLACK_PAWN_ATTACKS[40] = {};

static inline bool isValidBBCoordinate(int pRow, int pCol) { return pRow >= 0 && pRow < GameState::BOARD_ROWS && pCol >= 0 && pCol < GameState::BOARD_COLS; }

void initAttackMasks() {
    for (int row = 0; row < Core::GameState::BOARD_ROWS; ++row) {
        for (int col = 0; col < Core::GameState::BOARD_COLS; ++col) {
            int sq = getSquareIndex(row, col);

            // King: all adjacent squares (8 directions)
            BitBoard kingAttacks = 0;
            for (int deltaRow = -1; deltaRow <= 1; ++deltaRow) {
                for (int deltaCol = -1; deltaCol <= 1; ++deltaCol) {
                    if (deltaRow == 0 && deltaCol == 0) { continue; }
                    int newRow = row + deltaRow;
                    int newCol = col + deltaCol;
                    if (isValidBBCoordinate(newRow, newCol)) {
                        kingAttacks |= bbOf(getSquareIndex(newRow, newCol));
                    }
                }
            }
            KING_ATTACKS[sq] = kingAttacks;

            // Knight: L-shaped jumps
            BitBoard knightAttacks = 0;
            const int knightDeltaRows[8] = { 2, 2, 1, 1, -1, -1, -2, -2 };
            const int knightDeltaCols[8] = { 1, -1, 2, -2, 2, -2, 1, -1 };
            for (int deltaIndex = 0; deltaIndex < 8; ++deltaIndex) {
                int newRow = row + knightDeltaRows[deltaIndex];
                int newCol = col + knightDeltaCols[deltaIndex];
                if (isValidBBCoordinate(newRow, newCol)) {
                    knightAttacks |= bbOf(getSquareIndex(newRow, newCol));
                }
            }
            KNIGHT_ATTACKS[sq] = knightAttacks;

            // Pawn captures (no pushes here)
            BitBoard wpa = 0;
            BitBoard bpa = 0;
            // White moves toward increasing row indices
            int whiteRowForwardOne = row + 1, whiteColLeft = col - 1, whiteColRight = col + 1;
            if (isValidBBCoordinate(whiteRowForwardOne, whiteColLeft)) { wpa |= bbOf(getSquareIndex(whiteRowForwardOne, whiteColLeft)); }
            if (isValidBBCoordinate(whiteRowForwardOne, whiteColRight)) { wpa |= bbOf(getSquareIndex(whiteRowForwardOne, whiteColRight)); }
            // Black moves toward decreasing row indices
            int blackRowForwardOne = row - 1, blackColLeft = col - 1, blackColRight = col + 1;
            if (isValidBBCoordinate(blackRowForwardOne, blackColLeft)) { bpa |= bbOf(getSquareIndex(blackRowForwardOne, blackColLeft)); }
            if (isValidBBCoordinate(blackRowForwardOne, blackColRight)) { bpa |= bbOf(getSquareIndex(blackRowForwardOne, blackColRight)); }

            WHITE_PAWN_ATTACKS[sq] = wpa;
            BLACK_PAWN_ATTACKS[sq] = bpa;
        }
    }
}

Bitboards getBitBoardFromState(const GameState& pState) {
    Bitboards bb;
    for (int row = 0; row < GameState::BOARD_ROWS; ++row) {
        for (int col = 0; col < GameState::BOARD_COLS; ++col) {
            Core::PawnType pawn = pState.getPiece(row, col);
            if (pawn == Core::PawnType::EMPTY) continue;
            BitBoard b = bbOf(getSquareIndex(row, col));
            switch (pawn) {
                case Core::PawnType::WHITE_PAWN: bb.whitePawns |= b; break;
                case Core::PawnType::WHITE_KNIGHT: bb.whiteKnights |= b; break;
                case Core::PawnType::WHITE_BISHOP: bb.whiteBishops |= b; break;
                case Core::PawnType::WHITE_ROOK: bb.whiteRooks |= b; break;
                case Core::PawnType::WHITE_KING: bb.whiteKing |= b; break;
                case Core::PawnType::BLACK_PAWN: bb.blackPawns |= b; break;
                default: break; // if no match this would result in missing pieces
            }
        }
    }
    bb.whiteAll = bb.whitePawns | bb.whiteKnights | bb.whiteBishops | bb.whiteRooks | bb.whiteKing;
    bb.blackAll = bb.blackPawns;
    bb.occupied = bb.whiteAll | bb.blackAll;
    return bb;
}

Bitboards getBitBoardFromFen(std::string_view pFen) { return getBitBoardFromState(GameState::fromFen(pFen)); }

static inline BitBoard slidingMovesFrom(int pFromSquare, int pDeltaRow, int pDeltaCol, BitBoard pOccupied) {
    int row = getRow(pFromSquare);
    int col = getCol(pFromSquare);
    BitBoard moves = 0;
    while (true) {
        row += pDeltaRow;
        col += pDeltaCol;
        if (!isValidBBCoordinate(row, col)) {
            break;
        }
        int sq = getSquareIndex(row, col);
        BitBoard b = bbOf(sq);
        moves |= b;
        if (pOccupied & b) {
            break;
        }
    }
    return moves;
}

BitBoard rookAttacksFrom(int pFromSquare, BitBoard pOccupied) {
    return slidingMovesFrom(pFromSquare, 1, 0, pOccupied) | slidingMovesFrom(pFromSquare, -1, 0, pOccupied) |
           slidingMovesFrom(pFromSquare, 0, 1, pOccupied) | slidingMovesFrom(pFromSquare, 0, -1, pOccupied);
}

BitBoard bishopAttacksFrom(int pFromSquare, BitBoard pOccupied) {
    return slidingMovesFrom(pFromSquare, 1, 1, pOccupied) | slidingMovesFrom(pFromSquare, 1, -1, pOccupied) |
           slidingMovesFrom(pFromSquare, -1, 1, pOccupied) | slidingMovesFrom(pFromSquare, -1, -1, pOccupied);
}

}


