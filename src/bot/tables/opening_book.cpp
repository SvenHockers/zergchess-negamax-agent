//
// Created by Sven Hockers on 29/09/2025.
//

#include "opening_book.h"
#include <fstream>

namespace Tables {
    void OpeningBook::clear() { mKeyToMoves.clear(); }

    void OpeningBook::add(std::uint64_t pKey, const std::vector<Core::Move>& pMoves) {
        mKeyToMoves[pKey] = pMoves;
    }

    bool OpeningBook::find(std::uint64_t pKey, Core::Move& outMove) const {
        auto it = mKeyToMoves.find(pKey);
        if (it == mKeyToMoves.end() || it->second.empty()) return false;
        outMove = it->second.front();
        return true;
    }

    bool OpeningBook::save(const std::string& pPath) const {
        std::ofstream ofs(pPath, std::ios::binary);
        if (!ofs) return false;
        std::uint64_t count = mKeyToMoves.size();
        ofs.write(reinterpret_cast<const char*>(&count), sizeof(count));
        for (const auto& [k, moves] : mKeyToMoves) {
            ofs.write(reinterpret_cast<const char*>(&k), sizeof(k));
            std::uint64_t mcount = moves.size();
            ofs.write(reinterpret_cast<const char*>(&mcount), sizeof(mcount));
            for (const auto& m : moves) {
                std::string s = m.toString();
                std::uint64_t len = s.size();
                ofs.write(reinterpret_cast<const char*>(&len), sizeof(len));
                ofs.write(s.data(), static_cast<std::streamsize>(s.size()));
            }
        }
        return true;
    }

    bool OpeningBook::load(const std::string& pPath) {
        std::ifstream ifs(pPath, std::ios::binary);
        if (!ifs) return false;
        mKeyToMoves.clear();
        std::uint64_t count = 0; ifs.read(reinterpret_cast<char*>(&count), sizeof(count));
        for (std::uint64_t i = 0; i < count; ++i) {
            std::uint64_t key = 0; ifs.read(reinterpret_cast<char*>(&key), sizeof(key));
            std::uint64_t mcount = 0; ifs.read(reinterpret_cast<char*>(&mcount), sizeof(mcount));
            std::vector<Core::Move> moves; moves.reserve(static_cast<size_t>(mcount));
            for (std::uint64_t j = 0; j < mcount; ++j) {
                std::uint64_t len = 0; ifs.read(reinterpret_cast<char*>(&len), sizeof(len));
                std::string s(len, '\0');
                ifs.read(s.data(), static_cast<std::streamsize>(len));
                moves.emplace_back(Core::Move::fromString(s));
            }
            mKeyToMoves.emplace(key, std::move(moves));
        }
        return true;
    }
}


