//
// Created by Sven Hockers on 28/09/2025.
//

#include "core/headers/gameState.h"
#include "bot/evaluation/eval.h"
#include "bot/tables/hashing/zobrist.h"
#include "bot/tables/transposition_table.h"
#include "bot/search/ordering.h"
#include "bot/search/negamax.h"
#include "bot/movegen/movegen.h"

using namespace Core;

namespace Search {
    int negamax(GameState& pState, int pDepth, int pAlpha, int pBeta, Tables::TranspositionTable& pTT, std::uint64_t& pNodes, Search::EvaluatorFn pEvaluationFunction) {
		int storedDepth; int storedScore; Tables::Bound storedFlag; Move storedMove;

		pNodes++;
    int OriginalAlpha = pAlpha;
		const std::uint64_t hash = Tables::ZobristHasher::instance().getHash(pState);
		bool entryExists = pTT.retrieve(hash, storedDepth, storedScore, storedFlag, storedMove);

		if (entryExists && storedDepth >= pDepth) {
			if (storedFlag == Tables::Bound::EXACT) return storedScore;
			if (storedFlag == Tables::Bound::LOWER) { if (storedScore > pAlpha) pAlpha = storedScore; }
			if (storedFlag == Tables::Bound::UPPER) { if (storedScore < pBeta) pBeta = storedScore; }
			if (pAlpha >= pBeta) return storedScore;
		}

		if (pDepth == 0) { return pEvaluationFunction(pState); }

        std::vector<Move> moves;
        MoveGen::generateMoves(pState, moves);
		if (moves.empty()) { return pEvaluationFunction(pState); }

		Move ttBestMove = entryExists ? storedMove : Move();
		Move* ptrTTBest = entryExists ? &ttBestMove : nullptr;
		orderMoves(pState, ptrTTBest, moves);

		int bestScore = std::numeric_limits<int>::min() / 4;
		Move bestMoveLocal;
		for (size_t i = 0; i < moves.size(); ++i) {
			const Move& move = moves[i];
			GameState stateBackup = pState;
			pState.applyMove(move);
            int score = -negamax(pState, pDepth - 1, -pBeta, -pAlpha, pTT, pNodes, pEvaluationFunction);
			pState = stateBackup;
			if (score > bestScore) {
				bestScore = score;
				bestMoveLocal = move;
			}
			if (bestScore > pAlpha) pAlpha = bestScore;
			if (pAlpha >= pBeta) break;
		}

		Tables::Bound flag = Tables::Bound::EXACT;
		if (bestScore <= OriginalAlpha) flag = Tables::Bound::UPPER;
		if (bestScore >= pBeta) flag = Tables::Bound::LOWER;
		if (!moves.empty()) { pTT.store(hash, pDepth, bestScore, flag, bestMoveLocal); }
		return bestScore;
	}
}
