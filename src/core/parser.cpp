//
// Created by Sven Hockers on 14/09/2025.
//

#include "parser.h"
#include "base_types.h"
#include "game_state.h"
#include <sstream>
#include <iomanip>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace ZergChess {

void initConsole() {
	#ifdef _WIN32
		SetConsoleOutputCP(CP_UTF8);
		SetConsoleCP(CP_UTF8);
		
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		if (hOut != INVALID_HANDLE_VALUE) {
			DWORD dwMode = 0;
			if (GetConsoleMode(hOut, &dwMode)) {
				dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
				SetConsoleMode(hOut, dwMode);
			}
		}
	#endif
}	

static std::map<PawnType, std::string> pieceIcons = {
	// source: https://en.wikipedia.org/wiki/Chess_symbols_in_Unicode
	{PawnType::EMPTY, "\u00B7"},  
	{PawnType::BLACK_PAWN, "\u265F"},
	{PawnType::WHITE_PAWN, "\u2659"},
	{PawnType::WHITE_ROOK, "\u2656"},
	{PawnType::WHITE_BISHOP, "\u2657"},
	{PawnType::WHITE_KNIGHT, "\u2658"},
	{PawnType::WHITE_KING, "\u2654"},
	{PawnType::WHITE_QUEEN, "\u2655"}
};

void parseFen(GameState& pState, std::string_view pFen) {
	pState = GameState::fromFen(pFen);
}

std::string createFen(const GameState& pState) {
	return pState.toFen();
}

std::string getBoardFromState(const GameState& pState) {
	std::ostringstream board;
	
	for (int row = 7; row >= 0; --row) {
		board << " " << (row + 1) << " ";
		for (int col = 0; col < 5; ++col) {
			PawnType Piece = pState.mBoard[row][col];
			board << " " << getPieceIcon(Piece) << " ";
		}
		board << "\n";
	}
	
	board << "   ";
	for (char col = 'A'; col <= 'E'; ++col) {
		board << " " << col << " ";
	}
	board << "\n";
	
	return board.str();
}

bool isValidFen(std::string_view pFen) {
	try {
		GameState testState = GameState::fromFen(pFen);
			return true;
		} catch (...) {
			return false;
		}
	}

std::string getPieceIcon(PawnType pPiece) {
	auto it = pieceIcons.find(pPiece);
	if (it != pieceIcons.end()) {
		return it->second;
	}
	return "?";
}
}
