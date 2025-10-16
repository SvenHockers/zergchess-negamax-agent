//
// Created by Sven Hockers on 25/09/2025.
//

#include "bot.h"
#include "bot/search/negamaxWithTT.h"
#include "bot/evaluation/eval.h"
#include "bot/tables/openingBook.h"
#include "bot/tables/transposition_table.h"

using namespace Core;

static Tables::TranspositionTable TT(64ULL * 1024ULL * 1024ULL);
static Tables::OpeningBook book;

bool Bot::sUseOpeningBook = true;

// I played around with testing 2 different eval functions
// static int MoveEvaluation(const Core::GameState& pState) {
// 	return pState.mWhiteToMove ? Evaluation::EvaluateWhiteDefence(pState) : Evaluation::EvaluateExponentialLandscape(pState);
// }
static int MoveEvaluation(const Core::GameState& pState) {
	return Evaluation::EvaluateSumOfExponentialPiecesWithWinCheck(pState);
}

SearchResult Bot::getSearchResult(GameState &pState) {
	int max_depth = 10; // hardcoded this through empirical experimentation
	
	Tables::OpeningBook* bookPtr = sUseOpeningBook ? &book : nullptr;
    return Search::negamaxSearchTT(pState, max_depth, TT, bookPtr, &MoveEvaluation);
}

Tables::OpeningBook &Bot::openingBook() { return book; }
Tables::TranspositionTable &Bot::transpositionTable() { return TT; }
void Bot::setUseOpeningBook(bool pEnable) { sUseOpeningBook = pEnable; }

