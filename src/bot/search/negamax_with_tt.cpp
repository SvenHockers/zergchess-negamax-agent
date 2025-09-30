//
// Created by Sven Hockers on 29/09/2025.
//

#include "negamax_with_tt.h"
#include <limits>
#include <unordered_map>
#include "bot/search/negamax.h"
#include "bot/evaluation/eval.h"
#include "bot/movegen/movegen.h"
#include "bot/tables/transposition_table.h"

using namespace Core;

namespace { }

namespace Search {
    SearchResult negamaxSearchTT(GameState& pState,
                              const SearchLimits& pLimits,
                              Tables::TranspositionTable& pTT,
                              Tables::OpeningBook* /*pBook*/,
                              EvaluatorFn pEvaluator) {
		SearchResult res;
		res.depth = pLimits.maxDepth;
		res.nodes = 0;

		int alpha = std::numeric_limits<int>::min() / 4;
		int beta = std::numeric_limits<int>::max() / 4;
        std::vector<Move> moves;
        MoveGen::generateAllPseudoLegalMoves(pState, moves);
		if (moves.empty()) {
			res.bestMove = Move();
			res.score = (pEvaluator ? pEvaluator : Evaluation::EvaluateSumOfPieces)(pState);
			return res;
		}

		int bestScore = std::numeric_limits<int>::min() / 4;
		Move bestMove;
		for (size_t i = 0; i < moves.size(); ++i) {
			GameState prev = pState;
			pState.applyMove(moves[i]);
            int sc = -negamax(pState, pLimits.maxDepth - 1, -beta, -alpha, pTT, res.nodes, (pEvaluator ? pEvaluator : Evaluation::EvaluateSumOfPieces));
			pState = prev;
			if (sc > bestScore) { bestScore = sc; bestMove = moves[i]; }
			if (bestScore > alpha) alpha = bestScore;
			if (alpha >= beta) break;
		}

		res.bestMove = bestMove;
		res.score = bestScore;
		return res;
	}
}