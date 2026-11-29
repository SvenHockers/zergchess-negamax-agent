//
// Created by Sven Hockers on 28/09/2025.
//

#pragma once

#ifndef ZERGCHESS_NEGAMAX_H
#define ZERGCHESS_NEGAMAX_H

#include "core/headers/gameState.h"
#include <vector>

namespace Search {
	void orderMoves(const Core::GameState& pState, const Core::Move* pTTBestMove, std::vector<Core::Move>& pMoves);
}

#endif //ZERGCHESS_NEGAMAX_H
