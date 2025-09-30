//
// Created by Sven Hockers on 23/09/2025.
//

#pragma once

#ifndef ZERGCHESS_MOVEGEN_H
#define ZERGCHESS_MOVEGEN_H

#include <vector>
#include "core/game_state.h"
#include "core/move.h"
// bitboard attack init
namespace MoveGen { void initAttackMasks(); }

namespace MoveGen {
    // Generates all pseudo-legal moves for the side to move in the given state
    void generateAllPseudoLegalMoves(const Core::GameState& pState, std::vector<Core::Move>& pOutMoves);
}

#endif //ZERGCHESS_MOVEGEN_H


