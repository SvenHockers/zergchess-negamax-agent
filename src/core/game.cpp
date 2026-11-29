//
// Created by Sven Hockers on 27/09/2025.
//

#include "core/headers/game.h"
#include "core/headers/cli.h"
#include "bot/search/negamaxWithTT.h"
#include "bot/bot.h"
#include "bot/tables/hashing/zobrist.h"
#include "bot/tables/openingBook.h"
#include "bot/tables/transposition_table.h"
#include "bot/evaluation/eval.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <string>

namespace Core {
	PlayerSide Game::sPlayerSide = PlayerSide::HUMAN_WHITE_BOT_BLACK;

	void Game::init(const std::string& pFen) {
		Move lastBotMove;

		std::string gameFen = pFen.empty() ? CLI::promptForFen() : pFen;
		GameState state = GameState::fromFen(gameFen);
		sPlayerSide = CLI::promptForSide();

		// Try to load opening book. NOTE THIS NEEDS TO BE IN THE SAME DIR
		const std::string bookPath = "opening_book.bin";
		if (Bot::loadOpeningBook(bookPath)) {
			std::cout << "Loaded opening book: " << bookPath << "\n";
		} else {
			std::cout << "No opening book loaded (looking for '" << bookPath << "').\n";
		}

		CLI::showHeader();
		while (state.mStatus == GameStatus::NOT_DONE) {
			CLI::clearScreen();
			CLI::showHeader();
			CLI::showBoard(state);
			CLI::showGameStatus(state);
			if (lastBotMove.isValid()) { CLI::showMoveResult("Bot Moved", true, lastBotMove.toString() + "\n"); }

			CLI::showPrompt(state);

			if (isPlayerMove(sPlayerSide, state)) {
				std::string input = CLI::getUserInput();
				Command cmd = CLI::routeCmd(input);
				if (cmd == Command::QUIT) { break; }
				executeCmd(cmd, input, state);
			} else {
				Move botMove = Game::getBotMove(state);
				if (botMove.isValid(state)) {
					state.applyMove(botMove);
					lastBotMove = botMove;
				} else {
					// TODO: how should I handle this case? Just reprompt?
					CLI::showMoveResult("BOT", false, "Bot failed to make a valid move");
					break;
				}
			}
		}
		if (state.mStatus != GameStatus::NOT_DONE) { CLI::showGameOver(state); }
	}

	bool Game::isPlayerMove(PlayerSide pSide, const GameState& pState) {
		switch (pSide) {
			case PlayerSide::HUMAN_WHITE_BOT_BLACK: return pState.mWhiteToMove;
			case PlayerSide::HUMAN_BLACK_BOT_WHITE: return !pState.mWhiteToMove;
			case PlayerSide::BOTH_HUMAN: return true;
			default: return false;
		}
	}

	void Game::executeCmd(Command pCmd, const std::string &pInput, GameState &pState) {
		switch (pCmd) {
			case Command::HELP:
				CLI::showHelp();
				break;
			case Command::UNDO:
				if (!pState.mMoveHistory.empty()) {
					pState.undoMove();
					CLI::showMoveResult("undo", true, "Move undone");
				} else { CLI::showMoveResult("undo", false, "No moves in moveHistory"); } break;
			case Command::FEN:
				CLI::showFen(pState);
				break;
			case Command::LOAD: {
				std::string newFen = CLI::promptForFen();
				pState = GameState::fromFen(newFen);
				CLI::showMoveResult("load", true, "New FEN loaded");
				sPlayerSide = CLI::promptForSide();
			} break;
			case Command::TRAIN:
				Tables::OpeningBook::generateOpenBook();
				break;
			case Command::MOVE:
				try {
					std::string rawInput = pInput;
					Move move = Move::fromString(rawInput);
					if (!move.isValid(pState)) {
						CLI::showMoveResult(rawInput, false, "Invalid move");
						break;
					}
					pState.applyMove(move);
					CLI::showMoveResult(rawInput, true, "Move applied");
				} catch (const std::exception& e) {
					CLI::showMoveResult(e.what(), false, "Invalid move");
				} break;
			default:
				CLI::showMoveResult(pInput, false, "Unknown command");
				break;
		}
	}

	// TODO: once I've figured out how to properly handle the bot we can rewrite this part to streamline it!
	Move Game::getBotMove(GameState &pState) {
		return Bot::getSearchResult(pState).bestMove; // assume only exploitation during play
	}

}
