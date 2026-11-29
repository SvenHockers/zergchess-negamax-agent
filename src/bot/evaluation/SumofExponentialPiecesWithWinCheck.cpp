//
// Created by Sven Hockers on 03/10/2025.
//

#include "core/headers/baseTypes.h"
#include "core/headers/gameState.h"
#include <limits>

namespace Evaluation {
    static int getPieceWeight(Core::PawnType pPiece) {
		switch (pPiece) {
			case Core::PawnType::EMPTY: return 0;
			case Core::PawnType::BLACK_PAWN: return -100;
			case Core::PawnType::WHITE_PAWN: return 100;
			case Core::PawnType::WHITE_KNIGHT: return 300;
			case Core::PawnType::WHITE_BISHOP: return 350;
			case Core::PawnType::WHITE_ROOK: return 500;
			case Core::PawnType::WHITE_KING: return 100;
		}
		return 0;
	}

    int EvaluateSumOfExponentialPiecesWithWinCheck(const Core::GameState& pState) {
        int score = 0;

        // terminal detection first (bounded INF and correct winner sign)
        const Core::GameStatus status = (pState.mStatus != Core::GameStatus::NOT_DONE) ? pState.mStatus : pState.checkWinConditions();
        if (status != Core::GameStatus::NOT_DONE) {
            const int INF = std::numeric_limits<int>::max() / 8; 
            score = (status == Core::GameStatus::WHITE_WINS) ? INF : (status == Core::GameStatus::BLACK_WINS) ? -INF : 0;
            return pState.mWhiteToMove ? score : -score; 
        }

        // otherwise same evaluation as AgressiveWhiteDefence
		for (int row = 0; row < Core::GameState::BOARD_ROWS; ++row) {
			for (int col = 0; col < Core::GameState::BOARD_COLS; ++col) {
				Core::PawnType piece = pState.getPiece(row, col);
				score += getPieceWeight(piece);
				if (piece == Core::PawnType::BLACK_PAWN) {
					score -= 1 << (Core::GameState::BOARD_ROWS - row);
				}
			}
		}
		return pState.mWhiteToMove ? score : -score;
    }
}