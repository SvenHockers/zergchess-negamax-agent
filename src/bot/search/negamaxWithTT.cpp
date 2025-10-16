//
// Created by Sven Hockers on 29/09/2025.
//

#include "negamaxWithTT.h"

#include <iostream>
#include <limits>
#include <unordered_map>
#include "bot/search/negamax.h"
#include "bot/evaluation/eval.h"
#include "bot/movegen/movegen.h"
#include "bot/tables/openingBook.h"
#include "bot/tables/hashing/zobrist.h"
#include "bot/tables/transposition_table.h"

using namespace Core;

namespace { }

namespace Search {
    SearchResult negamaxSearchTT(GameState& pState,
                              int pMaxDepth,
                              Tables::TranspositionTable& pTT,
                              Tables::OpeningBook* pBook,
                              EvaluatorFn pEvaluator) {
		SearchResult result;
		result.depth = pMaxDepth;
		result.nodes = 0;

		// if book not nullptr we try to get a move from the book (since this only contains early game moves after some plies this will just result in none being found
		if (pBook) {
			Move bookMove;
			std::uint64_t key = Tables::ZobristHasher::instance().getHash(pState);
			if (pBook->find(key, bookMove)) {
				result.bestMove = bookMove;
				result.score = (pEvaluator ? pEvaluator : Evaluation::EvaluateSumOfPieces)(pState);
				return result;
			}
		}

		int alpha = std::numeric_limits<int>::min() / 4;
		int beta = std::numeric_limits<int>::max() / 4;
        std::vector<Move> moves;
        MoveGen::generateMoves(pState, moves);
		if (moves.empty()) {
			result.bestMove = Move();
			result.score = (pEvaluator ? pEvaluator : Evaluation::EvaluateSumOfPieces)(pState);
			return result;
		}

		int bestScore = std::numeric_limits<int>::min() / 4;
		Move bestMove;
		for (size_t i = 0; i < moves.size(); ++i) {
			GameState prev = pState;
			pState.applyMove(moves[i]);
            int sc = -negamax(pState, pMaxDepth - 1, -beta, -alpha, pTT, result.nodes, (pEvaluator ? pEvaluator : Evaluation::EvaluateSumOfPieces));
			pState = prev;
			if (sc > bestScore) { bestScore = sc; bestMove = moves[i]; }
			if (bestScore > alpha) alpha = bestScore;
			if (alpha >= beta) break;
		}

		result.bestMove = bestMove;
		result.score = bestScore;
		return result;
	}

    std::vector<MoveScore> negamaxRootScoresTT(GameState& pState,
                                               int pMaxDepth,
                                               Tables::TranspositionTable& pTT,
                                               EvaluatorFn pEvaluator) {
        std::vector<Move> moves;
        MoveGen::generateMoves(pState, moves);
        std::vector<MoveScore> results;
        results.reserve(moves.size());
        if (moves.empty()) { return results; }

        int alpha = std::numeric_limits<int>::min() / 4;
        int beta = std::numeric_limits<int>::max() / 4;
        for (size_t i = 0; i < moves.size(); ++i) {
            GameState prev = pState;
            pState.applyMove(moves[i]);
            std::uint64_t dummyNodes = 0;
            int sc = -negamax(pState, pMaxDepth - 1, -beta, -alpha, pTT, dummyNodes, (pEvaluator ? pEvaluator : Evaluation::EvaluateSumOfPieces));
            pState = prev;
            results.push_back(MoveScore{ moves[i], sc });
        }
        std::sort(results.begin(), results.end(), [](const MoveScore& a, const MoveScore& b){ return a.score > b.score; });
        return results;
    }
}