//
// Created by Sven Hockers on 16/09/2025.
//

#pragma once

#include <string>
#include "gameState.h"
#include "playerSide.h"

namespace Core {
enum class Command {
    MOVE,
    HELP,
    QUIT,
    FEN,
    UNDO,
    LOAD,
    TRAIN,
    UNKNOWN
};

class CLI {
    public:
        static std::string promptForFen();
        static PlayerSide promptForSide();

        static Command routeCmd(const std::string& pInput);

        static void showHeader();
        static void clearScreen();
        static void showPrompt(const GameState& pState);
        static void showBoard(const GameState& pState);
        static void showGameStatus(const GameState& pState);
        static void showGameOver(const GameState& pState);
        static void showHelp();
        static void showMoveResult(const std::string& pMove, bool pSuccess, const std::string& pMessage = "");
        static void showFen(const GameState& pState);

        static std::string getUserInput();
    };
}
