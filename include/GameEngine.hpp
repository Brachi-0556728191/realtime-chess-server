#pragma once
#include "Board.hpp"

class GameEngine {
private:
    Board board;
    long long gameClockMs = 0;

    // ניהול מצב הבחירה
    bool hasSelection = false;
    size_t selectedRow = 0;
    size_t selectedCol = 0;

    char getPieceColor(const std::string& piece) const;

    // להוסיף בתוך ה-private של class GameEngine ב-GameEngine.hpp:
    bool isPathClear(size_t r1, size_t c1, size_t r2, size_t c2) const;

    // פונקציית האימות המרכזית החדשה של איטרציה 4 
    bool canMovePiece(size_t r1, size_t c1, size_t r2, size_t c2) const;

public:
    GameEngine() = default;

    void setupBoard(const std::vector<std::vector<std::string>>& grid);
    void advanceClock(long long ms);
    void handleCellClick(size_t row, size_t col);
    void printCurrentBoard() const;
    
    bool isBoardLoaded() const { return !board.isEmpty(); }
    size_t getBoardRows() const { return board.getRows(); }
    size_t getBoardCols() const { return board.getCols(); }
};