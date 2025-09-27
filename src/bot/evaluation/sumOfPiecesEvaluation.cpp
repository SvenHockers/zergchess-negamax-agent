//
// Created by Sven Hockers on 27/09/2025.
//

#include "base_types.h"
#include "game_state.h"

namespace Evaluation {
	class sumOfPiecesEvaluation {
	public:
		int Evaluate(const Core::GameState& pState) {
			int score = 0;
			for (int row = 0; row < 8; ++row) {
				for (int col = 0; col < 5; ++col) {
					Core::PawnType piece = pState.getPiece(row, col);
					score += getPieceWeight(piece);
				}
			}
			return pState.mWhiteToMove ? score : -score;
		}
	private:
		int getPieceWeight(Core::PawnType pPiece) const {
			switch (pPiece) {
				case Core::PawnType::EMPTY: return 0;
				case Core::PawnType::BLACK_PAWN: return 100;
				case Core::PawnType::WHITE_PAWN: return 100;
				case Core::PawnType::WHITE_KNIGHT: return 300;
				case Core::PawnType::WHITE_BISHOP: return 350;
				case Core::PawnType::WHITE_ROOK: return 500;
				case Core::PawnType::WHITE_QUEEN: return 900;
				case Core::PawnType::WHITE_KING: return 0;
			} // NOTE: this causes silent failure if something goes through the switch
			return 0;
		}
	};
}
