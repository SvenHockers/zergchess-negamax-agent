//
// Created by Sven Hockers on 16/09/2025.
//

#pragma once

#include <string>
#include "game_state.h"

namespace ZergChess {

enum class Command {
    MOVE,
    HELP,
    QUIT,
    FEN,
    UNDO,
    LOAD,
    UNKNOWN
};

class CLIInterface {
public:
    static void runGame(const std::string& pFen = "");
    static std::string promptForFen();
    
    static void displayBoard(const GameState& pState);
    static void displayGameStatus(const GameState& pState);
    static void displayGameOver(const GameState& pState);
    static void displayHelp();
    static void displayMoveResult(const std::string& pMove, bool pSuccess, const std::string& pMessage = "");
    
    static void displayFen(const GameState& pState);
    
    static std::string getUserInput();
    static void processCommand(const std::string& pInput, GameState& pState);
    
private:
    static void clearScreen();
    static void displayHeader();
    static void displayPrompt(const GameState& pState);
    static Command parseCommand(const std::string& pInput);
    static void handleCommand(Command pCmd, const std::string& pInput, GameState& pState);
};

}
