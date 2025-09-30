//
// Created by Sven Hockers on 28/09/2025.
//

#include "bot/search/ordering.h"
#include <algorithm>

using namespace Core;

namespace Search {

static inline int pieceValue(PawnType p) { 
	switch (p) {
		case PawnType::BLACK_PAWN: return 100;
		case PawnType::WHITE_PAWN: return 100;
		case PawnType::WHITE_KNIGHT: return 300;
		case PawnType::WHITE_BISHOP: return 350;
		case PawnType::WHITE_ROOK: return 500;
		case PawnType::WHITE_QUEEN: return 900;
		case PawnType::WHITE_KING: return 0;
		default: return 0;
	}
}

void orderMoves(const GameState& pState, const Move* pTTBestMove, std::vector<Move>& pMoves) {
	std::stable_sort(pMoves.begin(), pMoves.end(), [&](const Move& moveA, const Move& moveB){
		// If a transposition table best move is provided, prefer it first
		if (pTTBestMove) {
			bool isMoveATT = (moveA == *pTTBestMove);
			bool isMoveBTT = (moveB == *pTTBestMove);
			if (isMoveATT != isMoveBTT) {
				return isMoveATT; // Place TT move first
			}
		}
		// For captures, prefer moves that capture higher-value pieces
		auto [moveATargetRow, moveATargetCol] = moveA.mTo.toArrayIndex();
		auto [moveBTargetRow, moveBTargetCol] = moveB.mTo.toArrayIndex();

		PawnType moveATargetPiece = pState.getPiece(moveATargetRow, moveATargetCol);
		PawnType moveBTargetPiece = pState.getPiece(moveBTargetRow, moveBTargetCol);

		int moveATargetPieceValue = pieceValue(moveATargetPiece);
		int moveBTargetPieceValue = pieceValue(moveBTargetPiece);

		// Moves that capture higher-value pieces come first
		return moveATargetPieceValue > moveBTargetPieceValue;
	});
}

}