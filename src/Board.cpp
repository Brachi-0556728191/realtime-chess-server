#include "Board.hpp"
#include <iostream>

// פונקציה 1 של איטרציה 1: הסקת הממדים ושמירתם
void Board::inferDimensions(const std::vector<std::vector<std::string>>& newGrid) {
    grid = newGrid;
    rows = newGrid.size();
    cols = newGrid.empty() ? 0 : newGrid[0].size();
}

// פונקציה 2 של איטרציה 1: הדפסה קנונית של הלוח
void Board::print() const {
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            std::cout << grid[i][j];
            if (j < cols - 1) std::cout << " ";
        }
        std::cout << "\n";
    }
}

bool Board::isValidCoordinate(size_t r, size_t c) const {
    return (r < rows && c < cols);
}

std::string Board::getPieceAt(size_t r, size_t c) const {
    if (!isValidCoordinate(r, c)) return ".";
    return grid[r][c];
}

void Board::setPieceAt(size_t r, size_t c, const std::string& piece) {
    if (isValidCoordinate(r, c)) {
        grid[r][c] = piece;
    }
}