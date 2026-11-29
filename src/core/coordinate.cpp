//
// Created by Sven Hockers on 04/09/2025.
//

#include "core/headers/coordinate.h"
#include <stdexcept>
#include <sstream>
#include <cctype>

namespace Core {

Coordinate::Coordinate(const std::string& pCoordStr) {
    *this = fromString(pCoordStr);
}

bool Coordinate::isValid() const {
    return isValidRow(mRow) && isValidCol(mCol);
}

bool Coordinate::isValidRow(int mRow) {
    return mRow >= MIN_ROW && mRow <= MAX_ROW;
}

bool Coordinate::isValidCol(char mCol) {
    return mCol >= MIN_COL && mCol <= MAX_COL;
}

std::array<int, 2> Coordinate::toArrayIndex() const {
    return {mRow - 1, colToIndex(mCol)};
}

Coordinate Coordinate::fromArrayIndex(int mRow, int mCol) {
    return Coordinate(mRow + 1, indexToCol(mCol));
}

Coordinate Coordinate::fromString(std::string_view pCoordStr) {
    if (pCoordStr.length() != 2) {
        throw std::invalid_argument("Invalid coordinate format");
    }
    
    char mCol = static_cast<char>(std::toupper(pCoordStr[0]));
    int mRow = pCoordStr[1] - '0';
    
    if (!isValidCol(mCol) || !isValidRow(mRow)) {
        throw std::invalid_argument("Invalid coordinate values");
    }
    
    return Coordinate(mRow, mCol);
}

std::string Coordinate::toString() const {
    return std::string(1, mCol) + std::to_string(mRow);
}

std::string Coordinate::toFenSquare() const {
    return toString();
}

bool Coordinate::operator==(const Coordinate& pOther) const {
    return mRow == pOther.mRow && mCol == pOther.mCol;
}

bool Coordinate::operator!=(const Coordinate& pOther) const {
    return !(*this == pOther);
}

// Utility functions
int colToIndex(char mCol) {
    return std::toupper(mCol) - 'A';
}

char indexToCol(int index) {
    if (index < 0 || index >= 5) {
        throw std::invalid_argument("Invalid column index");
    }
    return static_cast<char>('A' + index);
}

int rowToIndex(int mRow) {
    return mRow - 1;
}

int indexToRow(int index) {
    return index + 1;
}

}
