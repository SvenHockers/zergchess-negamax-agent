//
// Created by Sven Hockers on 25/09/2025.
//

#include "bot.h"
#include "bot/search/negamax_with_tt.h"
#include "bot/evaluation/eval.h"
#include "bot/tables/opening_book.h"
#include "bot/tables/transposition_table.h"

using namespace Core;

// Static singletons for minimal resource use
static Tables::TranspositionTable gTT(64ULL * 1024ULL * 1024ULL);
static Tables::OpeningBook gBook;

bool Bot::sUseOpeningBook = true;

static int MoveEvaluation(const Core::GameState& pState) {
	return pState.mWhiteToMove ? Evaluation::EvaluateWhiteDefence(pState) : Evaluation::EvaluateExponentialLandscape(pState);
}

SearchResult Bot::getSearchResult(GameState &pState) {
	SearchLimits limits{8, 0, 0};
	
	Tables::OpeningBook* bookPtr = sUseOpeningBook ? &gBook : nullptr;
    return Search::negamaxSearchTT(pState, limits, gTT, bookPtr, &MoveEvaluation);
}

Tables::OpeningBook &Bot::openingBook() { return gBook; }
Tables::TranspositionTable &Bot::transpositionTable() { return gTT; }
void Bot::setUseOpeningBook(bool pEnable) { sUseOpeningBook = pEnable; }

