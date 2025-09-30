//
// Created by Sven Hockers on 15/09/2025.
//

#include "game_state.h"
#include "move.h"
#include "parser.h"
#include <random>
#include <algorithm>
#include <sstream>
#include <cctype>

namespace Core {

GameState::GameState() 
    : mWhiteToMove(true), mEnPassantTarget(std::nullopt), 
      mFullmoveNumber(1), mStatus(GameStatus::NOT_DONE) {
    for (auto& row : mBoard) {
        row.fill(PawnType::EMPTY);
    }
    recomputeBitboards();
}

std::string GameState::toFen() const {
    std::ostringstream fen;

    for (int row = 7; row >= 0; --row) {
        int emptyCount = 0;
        for (int col = 0; col < 5; ++col) {
            PawnType piece = mBoard[row][col];
            if (piece == PawnType::EMPTY) {
                emptyCount++;
            } else {
                if (emptyCount > 0) {
                    fen << emptyCount;
                    emptyCount = 0;
                }
                fen << toChar(piece);
            }
        }
        if (emptyCount > 0) {
            fen << emptyCount;
        }
        if (row > 0) {
            fen << "/";
        }
    }
    fen << " " << (mWhiteToMove ? "w" : "b");
    fen << " ";
    if (mEnPassantTarget.has_value()) {
        fen << mEnPassantTarget->toFenSquare();
    } else {
        fen << "-";
    }
    
    fen << " " << mFullmoveNumber;
    return fen.str();
}

GameState GameState::fromFen(std::string_view pFen) {
    GameState parsedState;

    std::string fenInput(pFen);
    std::istringstream fenStream(fenInput);
    std::string boardSection, activeColor, enPassantSquare, moveCounter;

    if (!(fenStream >> boardSection >> activeColor >> enPassantSquare >> moveCounter)) {
        throw std::invalid_argument("Invalid FEN format");
    }

    std::istringstream boardRowsStream(boardSection);
    int boardRowIdx = 7;
    std::string rowDescriptor;
    while (std::getline(boardRowsStream, rowDescriptor, '/') && boardRowIdx >= 0) {
        int boardColIdx = 0;
        for (char symbol : rowDescriptor) {
            if (std::isdigit(symbol)) {
                int emptyCellCount = symbol - '0';
                for (int i = 0; i < emptyCellCount && boardColIdx < 5; ++i) {
                    parsedState.mBoard[boardRowIdx][boardColIdx++] = PawnType::EMPTY;
                }
            } else if (boardColIdx < 5) {
                parsedState.mBoard[boardRowIdx][boardColIdx++] = fromChar(symbol);
            }
        }
        --boardRowIdx;
    }

    parsedState.mWhiteToMove = (activeColor == "w");

    if (enPassantSquare == "-") {
        parsedState.mEnPassantTarget = std::nullopt;
    } else {
        parsedState.mEnPassantTarget = Coordinate::fromString(enPassantSquare);
    }

    parsedState.mFullmoveNumber = std::stoi(moveCounter);

    parsedState.recomputeBitboards();
    parsedState.mStatus = parsedState.checkWinConditions();

    return parsedState;
}

void GameState::applyMove(const Move& pMove) {
    if (!pMove.isValid(*this)) {
        throw std::invalid_argument("Invalid move");
    }

    auto [fromRow, fromCol] = pMove.mFrom.toArrayIndex();
    auto [toRow, toCol] = pMove.mTo.toArrayIndex();

    PawnType movingPiece = mBoard[fromRow][fromCol];
    PawnType destPiece = mBoard[toRow][toCol];

    // Determine captured piece for history (EP has empty destination)
    PawnType capturedForHistory = pMove.mIsEnPassant ? PawnType::EMPTY : destPiece;

    // Apply move to board
    mBoard[fromRow][fromCol] = PawnType::EMPTY;
    if (pMove.mIsEnPassant) {
        // Remove the pawn that is captured en passant
        int capRow = toRow - (mWhiteToMove ? 1 : -1);
        // capRow was implied valid by isValid(state)
        mBoard[capRow][toCol] = PawnType::EMPTY;
    }
    mBoard[toRow][toCol] = movingPiece;

    if (pMove.mIsPromotion) {
        mBoard[toRow][toCol] = pMove.mPromotionPiece;
    }

    // Prepare and record move with metadata for undo
    Move appliedMove = pMove;
    appliedMove.mPiece = movingPiece;
    appliedMove.mCapturedPiece = capturedForHistory;
    mMoveHistory.push_back(appliedMove);

    // Update en passant target (only white double pawn push currently supported)
    mEnPassantTarget = std::nullopt;
    if (movingPiece == PawnType::WHITE_PAWN && pMove.mFrom.mRow == 2 && pMove.mTo.mRow == 4) {
        mEnPassantTarget = Coordinate(3, pMove.mFrom.mCol);
    }

    if (!mWhiteToMove) {
        mFullmoveNumber++;
    }

    mWhiteToMove = !mWhiteToMove;

    recomputeBitboards();
    mStatus = checkWinConditions();
}

void GameState::undoMove() {
    if (mMoveHistory.empty()) {
        return;
    }
    
    Move lastMove = mMoveHistory.back();
    mMoveHistory.pop_back();
    
    mWhiteToMove = !mWhiteToMove;
    
    if (mWhiteToMove) {
        mFullmoveNumber--;
    }
    
    // Restore piece at source
    auto [fromRow, fromCol] = lastMove.mFrom.toArrayIndex();
    mBoard[fromRow][fromCol] = lastMove.mPiece;
    
    // Restore captured piece at destination
    auto [toRow, toCol] = lastMove.mTo.toArrayIndex();
    mBoard[toRow][toCol] = lastMove.mCapturedPiece;
    
    // Handle en passant undo
    if (lastMove.mIsEnPassant) {
        // Restore the captured pawn
        PawnType capturedPawn = mWhiteToMove ? PawnType::BLACK_PAWN : PawnType::WHITE_PAWN;
        mBoard[toRow - (mWhiteToMove ? 1 : -1)][toCol] = capturedPawn;
    }
    
    // Reset en passant target (simplified - would need more complex logic for full undo)
    mEnPassantTarget = std::nullopt;
    
    // Reset status
    mStatus = GameStatus::NOT_DONE;
    recomputeBitboards();
}

bool GameState::isValidPosition(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 5;
}

PawnType GameState::getPiece(int row, int col) const {
    if (!isValidPosition(row, col)) {
        return PawnType::EMPTY;
    }
    return mBoard[row][col];
}

void GameState::setPiece(int row, int col, PawnType piece) {
    if (isValidPosition(row, col)) {
        mBoard[row][col] = piece;
    }
}

GameStatus GameState::checkWinConditions() const {
    bool blackPiecesExist = false;
    bool whitePiecesExist = false;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 5; ++col) {
            PawnType piece = mBoard[row][col];
            if (piece == PawnType::BLACK_PAWN) {
                blackPiecesExist = true;
                break;
            }
        }
        if (blackPiecesExist) break;
    }
    if (!blackPiecesExist) {
        return GameStatus::WHITE_WINS;
    }
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 5; ++col) {
            PawnType piece = mBoard[row][col];
            if (piece == PawnType::WHITE_PAWN || piece == PawnType::WHITE_KING ||
                piece == PawnType::WHITE_ROOK || piece == PawnType::WHITE_BISHOP ||
                piece == PawnType::WHITE_KNIGHT || piece == PawnType::WHITE_QUEEN) {
                whitePiecesExist = true;
                break;
            }
        }
        if (whitePiecesExist) break;
    }
    if (!whitePiecesExist) {
        return GameStatus::BLACK_WINS;
    }
    for (int col = 0; col < 5; ++col) {
        if (mBoard[0][col] == PawnType::BLACK_PAWN) {
            return GameStatus::BLACK_WINS;
        }
    }
    if (isDraw()) {
        return GameStatus::DRAW;
    }
    return GameStatus::NOT_DONE;
}

bool GameState::isDraw() const {
    return !hasLegalMoves();
}

bool GameState::hasLegalMoves() const {
    // This is a simplified version - would need full move generation
    // For now, just check if there are any pieces of the current player
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 5; ++col) {
            PawnType piece = mBoard[row][col];
            if (mWhiteToMove) {
                if (piece == PawnType::WHITE_PAWN || piece == PawnType::WHITE_KING ||
                    piece == PawnType::WHITE_ROOK || piece == PawnType::WHITE_BISHOP ||
                    piece == PawnType::WHITE_KNIGHT || piece == PawnType::WHITE_QUEEN) {
                    return true; // At least one white piece exists
                }
            } else {
                if (piece == PawnType::BLACK_PAWN) {
                    return true; // At least one black piece exists
                }
            }
        }
    }
    return false;
}

std::string GameState::toString() const {
    return toFen();
}
void GameState::recomputeBitboards() {
    mBBWhitePawns = 0;
    mBBWhiteKnights = 0;
    mBBWhiteBishops = 0;
    mBBWhiteRooks = 0;
    mBBWhiteQueens = 0;
    mBBWhiteKing = 0;
    mBBBlackPawns = 0;

    for (int row = 0; row < BOARD_ROWS; ++row) {
        for (int col = 0; col < BOARD_COLS; ++col) {
            PawnType p = mBoard[row][col];
            if (p == PawnType::EMPTY) { continue; }
            int square = row * BOARD_COLS + col;
            BitBoard b = BitBoard(1) << square;
            switch (p) {
                case PawnType::WHITE_PAWN: mBBWhitePawns |= b; break;
                case PawnType::WHITE_KNIGHT: mBBWhiteKnights |= b; break;
                case PawnType::WHITE_BISHOP: mBBWhiteBishops |= b; break;
                case PawnType::WHITE_ROOK: mBBWhiteRooks |= b; break;
                case PawnType::WHITE_QUEEN: mBBWhiteQueens |= b; break;
                case PawnType::WHITE_KING: mBBWhiteKing |= b; break;
                case PawnType::BLACK_PAWN: mBBBlackPawns |= b; break;
                default: break;
            }
        }
    }
    mBBWhiteAll = mBBWhitePawns | mBBWhiteKnights | mBBWhiteBishops | mBBWhiteRooks | mBBWhiteQueens | mBBWhiteKing;
    mBBBlackAll = mBBBlackPawns;
    mBBOccupied = mBBWhiteAll | mBBBlackAll;
}

}
