//
// Created by Sven Hockers on 30/09/2025.
//

#include "core/headers/attackBB.h"
#include "core/headers/bitboard.h"
#include "core/headers/gameState.h"

namespace Core::AttackBB {

BitBoard KING_ATTACKS[40] = {};
BitBoard KNIGHT_ATTACKS[40] = {};
BitBoard WHITE_PAWN_ATTACKS[40] = {};
BitBoard BLACK_PAWN_ATTACKS[40] = {};

static inline bool inBounds(int pRow, int pCol) {
    return pRow >= 0 && pRow < GameState::BOARD_ROWS && pCol >= 0 && pCol < GameState::BOARD_COLS;
}

void init() {
    using namespace Core::BB;
    for (int row = 0; row < GameState::BOARD_ROWS; ++row) {
        for (int col = 0; col < GameState::BOARD_COLS; ++col) {
            int sq = squareIndex(row, col);

            BitBoard kingAttacks = 0;
            for (int deltaRow = -1; deltaRow <= 1; ++deltaRow) {
                for (int deltaCol = -1; deltaCol <= 1; ++deltaCol) {
                    if (deltaRow == 0 && deltaCol == 0) { continue; }
                    int newRow = row + deltaRow;
                    int newCol = col + deltaCol;
                    if (inBounds(newRow, newCol)) { kingAttacks |= bbOf(squareIndex(newRow, newCol)); }
                }
            }
            KING_ATTACKS[sq] = kingAttacks;

            BitBoard knightAttacks = 0;
            const int knightDeltaRows[8] = { 2, 2, 1, 1, -1, -1, -2, -2 };
            const int knightDeltaCols[8] = { 1, -1, 2, -2, 2, -2, 1, -1 };
            for (int deltaIndex = 0; deltaIndex < 8; ++deltaIndex) {
                int newRow = row + knightDeltaRows[deltaIndex];
                int newCol = col + knightDeltaCols[deltaIndex];
                if (inBounds(newRow, newCol)) { knightAttacks |= bbOf(squareIndex(newRow, newCol)); }
            }
            KNIGHT_ATTACKS[sq] = knightAttacks;

            BitBoard whitePawnAttacks = 0, blackPawnAttacks = 0;
            int whiteRowForwardOne = row + 1, whiteColLeft = col - 1, whiteColRight = col + 1;
            if (inBounds(whiteRowForwardOne, whiteColLeft)) { whitePawnAttacks |= bbOf(squareIndex(whiteRowForwardOne, whiteColLeft)); }
            if (inBounds(whiteRowForwardOne, whiteColRight)) { whitePawnAttacks |= bbOf(squareIndex(whiteRowForwardOne, whiteColRight)); }

            int blackRowForwardOne = row - 1, blackColLeft = col - 1, blackColRight = col + 1;
            if (inBounds(blackRowForwardOne, blackColLeft)) { blackPawnAttacks |= bbOf(squareIndex(blackRowForwardOne, blackColLeft)); }
            if (inBounds(blackRowForwardOne, blackColRight)) { blackPawnAttacks |= bbOf(squareIndex(blackRowForwardOne, blackColRight)); }

            WHITE_PAWN_ATTACKS[sq] = whitePawnAttacks;
            BLACK_PAWN_ATTACKS[sq] = blackPawnAttacks;
        }
    }
}

}


