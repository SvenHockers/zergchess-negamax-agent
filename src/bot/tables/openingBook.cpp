//
// Created by Sven Hockers on 10/10/2025.
//

#include "openingBook.h"
#include <fstream>
#include <iostream>

#include "bot/bot.h"

#include "hashing/zobrist.h"

namespace Tables {
    void OpeningBook::clear() { mKeyToMoves.clear(); }

    void OpeningBook::add(std::uint64_t pKey, const std::vector<Core::Move>& pMoves) { mKeyToMoves[pKey] = pMoves; }

    bool OpeningBook::find(std::uint64_t pKey, Core::Move& outMove) const {
        auto it = mKeyToMoves.find(pKey);
        if (it == mKeyToMoves.end() || it->second.empty()) return false;
        outMove = it->second.front();
        return true;
    }

    bool OpeningBook::save(const std::string& pPath) const {
        std::ofstream outputStream(pPath, std::ios::binary);
        if (!outputStream) return false;
        std::uint64_t positionsCount = mKeyToMoves.size();
        outputStream.write(reinterpret_cast<const char*>(&positionsCount), sizeof(positionsCount));
        for (const auto& [key, moves] : mKeyToMoves) {
            outputStream.write(reinterpret_cast<const char*>(&key), sizeof(key));
            std::uint64_t moveCount = moves.size();
            outputStream.write(reinterpret_cast<const char*>(&moveCount), sizeof(moveCount));
            for (const auto& move : moves) {
                std::string moveString = move.toString();
                std::uint64_t moveStringLength = moveString.size();
                outputStream.write(reinterpret_cast<const char*>(&moveStringLength), sizeof(moveStringLength));
                outputStream.write(moveString.data(), static_cast<std::streamsize>(moveString.size()));
            }
        }
        return true;
    }

    bool OpeningBook::load(const std::string& pPath) {
        std::ifstream inputStream(pPath, std::ios::binary);
        if (!inputStream) return false;
        mKeyToMoves.clear();
        std::uint64_t positionsCount = 0; inputStream.read(reinterpret_cast<char*>(&positionsCount), sizeof(positionsCount));
        for (std::uint64_t positionIndex = 0; positionIndex < positionsCount; ++positionIndex) {
            std::uint64_t positionKey = 0; inputStream.read(reinterpret_cast<char*>(&positionKey), sizeof(positionKey));
            std::uint64_t moveCount = 0; inputStream.read(reinterpret_cast<char*>(&moveCount), sizeof(moveCount));
            std::vector<Core::Move> moves; moves.reserve(static_cast<size_t>(moveCount));
            for (std::uint64_t moveIndex = 0; moveIndex < moveCount; ++moveIndex) {
                std::uint64_t stringLength = 0; inputStream.read(reinterpret_cast<char*>(&stringLength), sizeof(stringLength));
                std::string moveString(stringLength, '\0');
                inputStream.read(moveString.data(), static_cast<std::streamsize>(stringLength));
                moves.emplace_back(Core::Move::fromString(moveString));
            }
            mKeyToMoves.emplace(positionKey, std::move(moves));
        }
        return true;
    }

    void OpeningBook::generateOpenBook() {
        // generate all possible init states from by shuffeling the pieces at the bottom row
        std::vector<std::string> fenSeeds;
        {
            std::string row = "KRNB1";
            std::sort(row.begin(), row.end());
            const std::string basePrefix = "ppppp/ppppp/ppppp/5/5/5/PPPPP/";
            const std::string suffix = " w - 1";
            do { fenSeeds.emplace_back(basePrefix + row + suffix); }
            while (std::next_permutation(row.begin(), row.end()));
        }

        int maxDepth = 10; // at least same depth as normal search
        std::size_t topNumMoves = 1;

        std::cout << "Enter depth for opening book generation: ";
        std::string depthInput; std::getline(std::cin, depthInput);
        if (!depthInput.empty()) { try { maxDepth = std::stoi(depthInput); } catch (...) {} }

        std::cout << "Enter number of top moves to keep per position: ";
        std::string topNumMovesInput; std::getline(std::cin, topNumMovesInput);
        if (!topNumMovesInput.empty()) { try { topNumMoves = std::stoul(topNumMovesInput); } catch (...) {} }

        std::cout << "Enter number of iterations (plies) to store per seed/side (default 1): ";
        int maxIterations = 1; std::string iterationInput; std::getline(std::cin, iterationInput);
        if (!iterationInput.empty()) { try { maxIterations = std::stoi(iterationInput); } catch (...) {} }

        Bot::setUseOpeningBook(false);
        OpeningBook& openingBook = Bot::openingBook(); openingBook.clear();
        TranspositionTable& transpositionTable = Bot::transpositionTable();

        std::cout << "Generating opening book for " << fenSeeds.size() << " seed(s)\n";

        std::size_t positionsProcessed = 0;
        for (std::size_t fenIndex = 0; fenIndex < fenSeeds.size(); ++fenIndex) {
            const auto& fenString = fenSeeds[fenIndex];
            Core::GameState seedState = Core::GameState::fromFen(fenString);

            for (int sideIndex = 0; sideIndex < 2; ++sideIndex) {
                Core::GameState currentState = seedState;
                if (sideIndex == 1) { currentState.mWhiteToMove = !currentState.mWhiteToMove; }
                if (currentState.mStatus != Core::GameStatus::NOT_DONE) { continue; }

                for (int iterationIndex = 0; iterationIndex < maxIterations; ++iterationIndex) {
                    if (currentState.mStatus != Core::GameStatus::NOT_DONE) { break; }
                    transpositionTable.clear();
                    std::cout << "  [" << (fenIndex + 1) << "/" << fenSeeds.size() << "] " << (currentState.mWhiteToMove ? "white" : "black") << " it " << (iterationIndex + 1) << "/" << maxIterations << "..." << std::flush;

                    auto scoredMoves = Search::negamaxRootScoresTT(currentState, maxDepth, transpositionTable, &Evaluation::EvaluateSumOfExponentialPiecesWithWinCheck);
                    if (!scoredMoves.empty()) {
                        std::vector<Core::Move> bestMoves;
                        bestMoves.reserve(static_cast<size_t>(std::min<std::size_t>(topNumMoves, scoredMoves.size())));
                        for (std::size_t moveRankIndex = 0; moveRankIndex < std::min(topNumMoves, scoredMoves.size()); ++moveRankIndex) {
                            bestMoves.push_back(scoredMoves[moveRankIndex].move);
                        }
                        std::uint64_t key = ZobristHasher::instance().getHash(currentState);
                        openingBook.add(key, bestMoves);
                        positionsProcessed++;
                        currentState.applyMove(scoredMoves.front().move);
                    }
                    std::cout << " done\n";
                }
            }
        }

        const std::string bookPath = "opening_book.bin";
        if (!openingBook.save(bookPath)) {
            std::cerr << "Failed to save opening book to " << bookPath << "\n";
        } else {
            std::cout << "Opening book generated for " << positionsProcessed << " positions and saved to " << bookPath << "\n";
        }
        Bot::setUseOpeningBook(true);
    }
}


