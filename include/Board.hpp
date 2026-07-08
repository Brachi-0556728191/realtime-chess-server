#pragma once
#include <vector>
#include <string>

class Board {
private:
    std::vector<std::vector<std::string>> grid;
    size_t rows = 0;
    size_t cols = 0;

public:
    Board() = default;
    
    // פונקציות איטרציה 1 (תשתית)
    void inferDimensions(const std::vector<std::vector<std::string>>& newGrid); // פונקציה 1: הסקת ממדים
    void print() const;                                                         // פונקציה 2: הדפסה קנונית
    
    // פונקציות עזר ואיטרציה 2
    bool isValidCoordinate(size_t r, size_t c) const;
    size_t getRows() const { return rows; }
    size_t getCols() const { return cols; }
    bool isEmpty() const { return grid.empty(); }
    std::string getPieceAt(size_t r, size_t c) const;
    void setPieceAt(size_t r, size_t c, const std::string& piece);
};