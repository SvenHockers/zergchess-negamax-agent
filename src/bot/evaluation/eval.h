//
// Created by Sven Hockers on 30/09/2025.
//

#pragma once

#include "core/headers/gameState.h"

namespace Search {
    using EvaluatorFn = int(*)(const Core::GameState&);
}

namespace Evaluation {
    int EvaluateSumOfPieces(const Core::GameState& pState);

    int EvaluateExponentialLandscape(const Core::GameState& pState);

    int EvaluateWhiteDefence(const Core::GameState& pState);

    int EvaluateSumOfExponentialPiecesWithWinCheck(const Core::GameState& pState);
}


