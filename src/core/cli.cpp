//
// Created by Sven Hockers on 16/09/2025.
//

#include "cli.h"
#include "parser.h"
#include "move.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#endif

namespace ZergChess {
    void CLI::runGame(const std::string& pFen) {
        std::string gameFen = pFen.empty() ? promptForFen() : pFen; // this should never occur but if it does its handled nicely
        GameState state = GameState::fromFen(gameFen);

        displayHeader();

        while (state.mStatus == GameStatus::NOT_DONE) {
            clearScreen();
            displayHeader();
            displayBoard(state);
            displayGameStatus(state);
            displayPrompt(state);

            std::string input = getUserInput();

            Command cmd = parseCommand(input);

            if (cmd == Command::QUIT) {
                break;
            }
            handleCommand(cmd, input, state);
        }

        if (state.mStatus != GameStatus::NOT_DONE) {
            displayGameOver(state);
        }
    }

     // helper fn below
    void CLI::displayBoard(const GameState& pState) {
        std::cout << getBoardFromState(pState) << "\n";
    }

    void CLI::displayGameStatus(const GameState& pState) {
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

    void CLI::displayGameOver(const GameState& pState) {
        clearScreen();
        displayHeader();
        displayBoard(pState);
        displayGameStatus(pState);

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

    void CLI::displayHelp() {
        std::cout << "\n=== Help ===\n";
        std::cout << "Move format: e2-e4 (from-to)\n";
        std::cout << "Promotion: e7-e8=Q (add =PieceType)\n";
        std::cout << "Commands:\n";
        std::cout << "  help    - Show this help\n";
        std::cout << "  quit    - Exit the game\n";
        std::cout << "  undo    - Undo last move\n";
        std::cout << "  fen     - Show current FEN\n";
        std::cout << "  load    - Load position from FEN\n";
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
    }

    void CLI::displayMoveResult(const std::string& pMove, bool pSuccess, const std::string& pMessage) {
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
        }
        std::cout << "\n";
    }

    std::string CLI::getUserInput() {
        std::string input;
        std::cout << "Enter move or command: ";
        std::getline(std::cin, input);

        // Convert to lowercase for command processing
        std::transform(input.begin(), input.end(), input.begin(), ::tolower);

        return input;
    }

    Command CLI::parseCommand(const std::string& pInput) {
        if (pInput == "help" || pInput == "h" || pInput == "?") return Command::HELP;
        if (pInput == "quit" || pInput == "q" || pInput == "exit" || pInput == ":q") return Command::QUIT;
        if (pInput == "undo" || pInput == "u") return Command::UNDO;
        if (pInput == "fen" || pInput == "f") return Command::FEN;
        if (pInput == "load" || pInput == "l") return Command::LOAD;
        return Command::MOVE;
    }

    void CLI::handleCommand(Command pCmd, const std::string& pInput, GameState& pState) {
        switch (pCmd) {
            case Command::HELP:
                displayHelp();
                break;

            case Command::UNDO:
                if (!pState.mMoveHistory.empty()) {
                    pState.undoMove();
                    displayMoveResult("undo", true, "Move undone");
                } else {
                    displayMoveResult("undo", false, "No moves in moveHistory");
                }
                break;

            case Command::FEN:
                displayFen(pState);
                break;

            case Command::LOAD:
                {
                    std::string newFen = promptForFen();
                    pState = GameState::fromFen(newFen);
                    displayMoveResult("load", true, "New position loaded");
                }
                break;

            case Command::MOVE:
                try {
                    std::string rawInput = pInput;
                    Move move = Move::fromString(rawInput);
                    if (!move.isValid(pState)) {
                        displayMoveResult(rawInput, false, "Invalid move");
                        break;
                    }
                    pState.applyMove(move);
                    displayMoveResult(rawInput, true, "Move applied");
                } catch (const std::exception& /* e */) {
                    displayMoveResult(pInput, false, "Invalid move format");
                }
                break;

            case Command::UNKNOWN:
            default:
                displayMoveResult(pInput, false, "Unknown command");
                break;
        }
    }

    void CLI::processCommand(const std::string& pInput, GameState& pState) {
        Command cmd = parseCommand(pInput);
        handleCommand(cmd, pInput, pState);
    }

    void CLI::displayFen(const GameState& pState) {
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

    void CLI::displayHeader() {
        std::cout << "========================================\n";
        std::cout << "           ZERG CHESS\n";
        std::cout << "========================================\n\n";
    }

    void CLI::displayPrompt(const GameState& pState) {
        std::cout << (pState.mWhiteToMove ? "White" : "Black") << " to move.\n";
    }

    std::string CLI::promptForFen() {
        displayHeader();

        std::cout << "Enter starting FEN position:\n";
        std::cout << "Default: " << GameState::INITIAL_FEN << "\n";
        std::cout << "FEN format: <board> <active_color> <en_passant> <fullmove_number>\n";
        std::cout << "Example: ppppp/ppppp/ppppp/8/8/8/PPPPPP/RNBQK w - 1\n\n";
        std::cout << "FEN: ";

        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cout << "No FEN provided.\n\n";
            return promptForFen();
        }
        return input;
    }
}
