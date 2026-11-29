//
// Created by Sven Hockers on 16/09/2025.
//

#include "core/headers/cli.h"
#include "core/headers/parser.h"
#include "core/headers/move.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#else
#endif

namespace Core {
    void CLI::showBoard(const GameState& pState) {
        std::cout << getBoardFromState(pState) << "\n";
    }

    void CLI::showGameStatus(const GameState& pState) {
        std::cout << "\n";
        std::cout << "Current FEN: " << pState.toFen() << "\n";
        std::cout << "Move: " << pState.mFullmoveNumber << "\n";
        std::cout << "Turn: " << (pState.mWhiteToMove ? "White" : "Black") << "\n";

        if (pState.mEnPassantTarget.has_value()) {
            std::cout << "En passant target: " << pState.mEnPassantTarget->toString() << "\n";
        }

        std::cout << "Moves played: " << pState.mMoveHistory.size() << "\n";
        std::cout << "\n";
    }

    void CLI::showGameOver(const GameState& pState) {
        clearScreen();
        showHeader();
        showBoard(pState);
        showGameStatus(pState);

        std::cout << "\nGame Over! ";
        switch (pState.mStatus) {
            case GameStatus::WHITE_WINS:
                std::cout << "White wins!\n";
                break;
            case GameStatus::BLACK_WINS:
                std::cout << "Black wins!\n";
                break;
            case GameStatus::DRAW:
                std::cout << "Draw!\n";
                break;
            default:
                break;
        }
    }

    void CLI::showHelp() {
        std::cout << "\n=== Help ===\n";
        std::cout << "Move format: e2-e4 (from-to)\n";
        std::cout << "Promotion: e7-e8=Q (add =PieceType)\n";
        std::cout << "Commands:\n";
        std::cout << "  help    - Show help\n";
        std::cout << "  quit    - Exit the game\n";
        std::cout << "  undo    - Undo last move\n";
        std::cout << "  fen     - Show current FEN\n";
        std::cout << "  load    - Load position from FEN\n";
        std::cout << "  train   - Generate opening book\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
    }

    void CLI::showMoveResult(const std::string& pMove, bool pSuccess, const std::string& pMessage) {
        if (pSuccess) {
            std::cout << pMove;
            if (!pMessage.empty()) {
                std::cout << " - " << pMessage;
            }
        } else {
            std::cout << pMove;
            if (!pMessage.empty()) {
                std::cout << " - " << pMessage;
            }
        } std::cout << "\n";
    }

    std::string CLI::getUserInput() {
        std::string input;
        std::cout << "Enter move or command: ";
        std::getline(std::cin, input);

        // Convert to lowercase for command processing
        std::transform(input.begin(), input.end(), input.begin(), [](char c) { return static_cast<char>(std::tolower(c)); });

        return input;
    }

    Command CLI::routeCmd(const std::string& pInput) {
        if (pInput == "help" || pInput == "h" || pInput == "?") return Command::HELP;
        if (pInput == "quit" || pInput == "q" || pInput == "exit" || pInput == ":q") return Command::QUIT;
        if (pInput == "undo" || pInput == "u") return Command::UNDO;
        if (pInput == "fen" || pInput == "f") return Command::FEN;
        if (pInput == "load" || pInput == "l" || pInput == "restart") return Command::LOAD;
        if (pInput == "train") return Command::TRAIN;
        return Command::MOVE;
    }

    void CLI::showFen(const GameState& pState) {
        std::cout << "\nCurrent FEN: " << pState.toFen() << "\n";
        std::cout << "Press Enter to continue...";
        std::cin.ignore();
    }

    void CLI::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    }

    void CLI::showHeader() {
        std::cout << "========================================\n";
        std::cout << "           ZERG CHESS\n";
        std::cout << "========================================\n\n";
    }

    void CLI::showPrompt(const GameState& pState) {
        std::cout << (pState.mWhiteToMove ? "White" : "Black") << " to move.\n";
    }

    std::string CLI::promptForFen() {
        showHeader();

        std::cout << "Enter starting FEN position:\n";
        std::cout << "FEN format: <board> <active_color> <en_passant> <fullmove_number>\n";
        std::cout << "Example: " << GameState::INITIAL_FEN << "\n";
        std::cout << "FEN: ";

        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cout << "No FEN provided.\n\n";
            return promptForFen();
        }
        return input;
    }

    PlayerSide CLI::promptForSide() {
        std::cout << "Choose sides:\n";
        std::cout << "  1) player=white, AI=black\n";
        std::cout << "  2) player=black, AI=white\n";
        std::cout << "  3) player vs player\n";
        std::cout << "  4) AI vs AI\n";
        std::cout << "Selection [1-4]: ";
        std::string input;
        std::getline(std::cin, input);
        if (!input.empty()) {
            char c = input[0];
            if (c == '1') return PlayerSide::HUMAN_WHITE_BOT_BLACK;
            if (c == '2') return PlayerSide::HUMAN_BLACK_BOT_WHITE;
            if (c == '3') return PlayerSide::BOTH_HUMAN;
            if (c == '4') return PlayerSide::BOTH_BOT;
            // Invalid input, ask again
            std::cout << "Invalid selection. Please choose 1-4.\n";
            return promptForSide();
        }
        else {
            std::cout << "No (valid) input provided.\n";
            return promptForSide();
        }
    }
}
