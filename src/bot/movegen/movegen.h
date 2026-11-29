//
// Created by Sven Hockers on 01/10/2025.
//

#pragma once

#ifndef ZERGCHESS_MOVEGEN_H
#define ZERGCHESS_MOVEGEN_H

#include <vector>
#include "core/headers/gameState.h"
#include "core/headers/move.h"
// bitboard attack init
namespace MoveGen { void initAttackMasks(); }

namespace MoveGen {
    void generateMoves(const Core::GameState& pState, std::vector<Core::Move>& pOutMoves);
}

#endif //ZERGCHESS_MOVEGEN_H


