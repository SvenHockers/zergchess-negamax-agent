//
// Created by Sven Hockers on 28/09/2025.
//
#pragma once

#ifndef ZERGCHESS_NEGAMAX_H
#define ZERGCHESS_NEGAMAX_H
#include "core/headers/gameState.h"
#include "bot/tables/transposition_table.h"
#include "bot/evaluation/eval.h"

namespace Search {
    int negamax(Core::GameState& pState,
                int pDepth,
                int pAlpha,
                int pBeta,
                Tables::TranspositionTable& pTT,
                std::uint64_t& pNodes,
                Search::EvaluatorFn pEvaluationFunction);
}

#endif //ZERGCHESS_NEGAMAX_H