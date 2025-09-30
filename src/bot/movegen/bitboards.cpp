//
// Created by Sven Hockers on 29/09/2025.
//

#include "bot/movegen/bitboards.h"
using Core::GameState;

namespace MoveGen {

BitBoard KING_ATTACKS[40] = {};
BitBoard KNIGHT_ATTACKS[40] = {};
BitBoard WHITE_PAWN_ATTACKS[40] = {};
BitBoard BLACK_PAWN_ATTACKS[40] = {};

static inline bool isValidBBCoordinate(int pRow, int pCol) { return pRow >= 0 && pRow < Core::GameState::BOARD_ROWS && pCol >= 0 && pCol < Core::GameState::BOARD_COLS; }

void initAttackMasks() {
    for (int row = 0; row < Core::GameState::BOARD_ROWS; ++row) {
        for (int col = 0; col < Core::GameState::BOARD_COLS; ++col) {
            int sq = getSquareIndex(row, col);

            // King: all adjacent squares (8 directions)
            BitBoard kingAttacks = 0;
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) { continue; }
                    int nr = row + dr;
                    int nc = col + dc;
                    if (isValidBBCoordinate(nr, nc)) {
                        kingAttacks |= bbOf(getSquareIndex(nr, nc));
                    }
                }
            }
            KING_ATTACKS[sq] = kingAttacks;

            // Knight: L-shaped jumps
            BitBoard knightAttacks = 0;
            const int kdr[8] = { 2, 2, 1, 1, -1, -1, -2, -2 };
            const int kdc[8] = { 1, -1, 2, -2, 2, -2, 1, -1 };
            for (int i = 0; i < 8; ++i) {
                int nr = row + kdr[i];
                int nc = col + kdc[i];
                if (isValidBBCoordinate(nr, nc)) {
                    knightAttacks |= bbOf(getSquareIndex(nr, nc));
                }
            }
            KNIGHT_ATTACKS[sq] = knightAttacks;

            // Pawn captures (no pushes here)
            BitBoard wpa = 0;
            BitBoard bpa = 0;
            // White moves toward increasing row indices
            int wr1 = row + 1, wcL = col - 1, wcR = col + 1;
            if (isValidBBCoordinate(wr1, wcL)) { wpa |= bbOf(getSquareIndex(wr1, wcL)); }
            if (isValidBBCoordinate(wr1, wcR)) { wpa |= bbOf(getSquareIndex(wr1, wcR)); }
            // Black moves toward decreasing row indices
            int br1 = row - 1, bcL = col - 1, bcR = col + 1;
            if (isValidBBCoordinate(br1, bcL)) { bpa |= bbOf(getSquareIndex(br1, bcL)); }
            if (isValidBBCoordinate(br1, bcR)) { bpa |= bbOf(getSquareIndex(br1, bcR)); }

            WHITE_PAWN_ATTACKS[sq] = wpa;
            BLACK_PAWN_ATTACKS[sq] = bpa;
        }
    }
}

Bitboards getBitBoardFromState(const Core::GameState& pState) {
    Bitboards bb;
    for (int row = 0; row < Core::GameState::BOARD_ROWS; ++row) {
        for (int col = 0; col < Core::GameState::BOARD_COLS; ++col) {
            Core::PawnType p = pState.getPiece(row, col);
            if (p == Core::PawnType::EMPTY) continue;
            int sq = getSquareIndex(row, col);
            BitBoard b = bbOf(sq);
            switch (p) {
                case Core::PawnType::WHITE_PAWN: bb.whitePawns |= b; break;
                case Core::PawnType::WHITE_KNIGHT: bb.whiteKnights |= b; break;
                case Core::PawnType::WHITE_BISHOP: bb.whiteBishops |= b; break;
                case Core::PawnType::WHITE_ROOK: bb.whiteRooks |= b; break;
                case Core::PawnType::WHITE_QUEEN: bb.whiteQueens |= b; break;
                case Core::PawnType::WHITE_KING: bb.whiteKing |= b; break;
                case Core::PawnType::BLACK_PAWN: bb.blackPawns |= b; break;
                default: break;
            }
        }
    }
    bb.whiteAll = bb.whitePawns | bb.whiteKnights | bb.whiteBishops | bb.whiteRooks | bb.whiteQueens | bb.whiteKing;
    bb.blackAll = bb.blackPawns;
    bb.occupied = bb.whiteAll | bb.blackAll;
    return bb;
}

Bitboards getBitBoardFromFen(std::string_view pFen) {
    GameState state = GameState::fromFen(pFen);
    return getBitBoardFromState(state);
}

// Walks in (pDeltaRow, pDeltaCol) direction from pFromSquare until blocked or off board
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


