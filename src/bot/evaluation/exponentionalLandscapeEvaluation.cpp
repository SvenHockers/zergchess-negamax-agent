//
// Created by Sven Hockers on 27/09/2025.
// Basic idea is that the want to minimise / maximise the number of black pawns at the lower row ranks, by applying 2^n we can prioritise the lower row ranking pawns
//

#include "core/headers/baseTypes.h"
#include "core/headers/gameState.h"
#include "bot/evaluation/eval.h"

// NOTE: I'm not sure in what capacity this would properly work for black side,
//		 Since this doenst account for looking forward, thus could result in black moving pieces forward as fast as possible and getting captured inmidiately
namespace Evaluation {
    int EvaluateExponentialLandscape(const Core::GameState& pState) {
        int score = 0;
        for (int row = 0; row < Core::GameState::BOARD_ROWS; ++row) {
            for (int col = 0; col < Core::GameState::BOARD_COLS; ++col) {
                if (pState.getPiece(row, col) == Core::PawnType::BLACK_PAWN) {
                    score += 1 << (Core::GameState::BOARD_ROWS - row);
                }
            }
        }
        return pState.mWhiteToMove ? score : -score;
    }
}