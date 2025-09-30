//
// Created by Sven Hockers on 29/09/2025.
//

#pragma once

#include <cstdint>
#include <unordered_map>
#include <string>
#include "core/move.h"

namespace Tables {
    // Bound type for TT entries
    enum class Bound { VALID, LOWER, UPPER };

    // Unified TT entry type
    struct TTEntry {
        int depth { -1 };
        int score { 0 };
        Bound flag { Bound::VALID };
        Core::Move bestMove {};
    };

    class TranspositionTable {
    public:
        explicit TranspositionTable(std::uint64_t /*bytes*/ = 64ULL * 1024ULL * 1024ULL) {}

        void clear() { mMap.clear(); }

        bool retrieve(std::uint64_t key, int& depth, int& score, Bound& flag, Core::Move& best) const {
            auto it = mMap.find(key);
            if (it == mMap.end()) return false;
            depth = it->second.depth; score = it->second.score; flag = it->second.flag; best = it->second.bestMove;
            return true;
        }

        void store(std::uint64_t key, int depth, int score, Bound flag, const Core::Move& best) {
            auto& r = mMap[key];
            if (depth >= r.depth) { r.depth = depth; r.score = score; r.flag = flag; r.bestMove = best; }
        }

        bool save(const std::string& /*path*/) const { return true; }
        bool load(const std::string& /*path*/) { return true; }

    private:
        std::unordered_map<std::uint64_t, TTEntry> mMap;
    };
}


