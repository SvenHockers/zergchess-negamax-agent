//
// Created by Sven Hockers on 29/09/2025.
//

#ifndef ZERGCHESS_NEGAMAX_WITH_TT_H
#define ZERGCHESS_NEGAMAX_WITH_TT_H

#include <cstdint>
#include <vector>
#include "bot/structs.h"
#include "core/headers/gameState.h"
#include "core/headers/move.h"
#include "bot/tables/transposition_table.h"
#include "bot/evaluation/eval.h"

namespace Tables { class TranspositionTable; class OpeningBook; }

namespace Search {
    SearchResult negamaxSearchTT(Core::GameState& pState,
                               int pMaxDepth,
                               Tables::TranspositionTable& pTT,
                               Tables::OpeningBook* pBook = nullptr,
                               EvaluatorFn pEvaluator = nullptr);

    struct MoveScore {
        Core::Move move;
        int score;
    };

    // this method is used for the opening book as we want to store multiple moves (i.e. multiple plies and if enemy is not optimal a k-number of best moves)
    std::vector<MoveScore> negamaxRootScoresTT(Core::GameState& pState,
                                              int pMaxDepth,
                                              Tables::TranspositionTable& pTT,
                                              EvaluatorFn pEvaluator = nullptr);
}


#endif //ZERGCHESS_NEGAMAX_WITH_TT_H