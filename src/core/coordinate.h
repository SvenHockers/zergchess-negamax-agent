//
// Created by Sven Hockers on 04/09/2025.
//

#pragma once

#include <string>
#include <string_view>
#include <array>

namespace ZergChess {

#ifndef ZERGCHESS_NEGAMAX_AGENT_COORDINATE_H
#define ZERGCHESS_NEGAMAX_AGENT_COORDINATE_H
#endif //ZERGCHESS_NEGAMAX_AGENT_COORDINATE_H

struct Coordinate {
    int mRow;
    char mCol;
    
    Coordinate() : mRow(1), mCol('A') {}
    Coordinate(int pRow, char pCol) : mRow(pRow), mCol(pCol) {}
    Coordinate(const std::string& pCoordStr);
    
    bool isValid() const;
    static bool isValidRow(int mRow);
    static bool isValidCol(char mCol);
    
    std::array<int, 2> toArrayIndex() const;
    static Coordinate fromArrayIndex(int mRow, int mCol);
    static Coordinate fromString(std::string_view pCoordStr);
    std::string toString() const;
    std::string toFenSquare() const;
    
    bool operator==(const Coordinate& pOther) const;
    bool operator!=(const Coordinate& pOther) const;
    
    static constexpr int MIN_ROW = 1;
    static constexpr int MAX_ROW = 8;
    static constexpr char MIN_COL = 'A';
    static constexpr char MAX_COL = 'E';
    static constexpr std::array<char, 5> COLUMNS = {'A', 'B', 'C', 'D', 'E'};
};

int colToIndex(char mCol);
char indexToCol(int pIndex);
int rowToIndex(int mRow);
int indexToRow(int pIndex);
}
