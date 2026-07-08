#include "GameController.hpp"
#include <iostream>
#include <sstream>

std::string GameController::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// פונקציה 3 של איטרציה 1: אימות טוקן בודד
bool GameController::validateToken(const std::string& token) {
    if (validTokens.find(token) == validTokens.end()) {
        std::cout << "ERROR UNKNOWN_TOKEN\n";
        return false;
    }
    return true;
}

// פונקציה 4 של איטרציה 1: אימות מלבניות (רוחב שורה)
bool GameController::validateRowWidth(const std::vector<std::string>& row, const std::vector<std::vector<std::string>>& grid) {
    if (!grid.empty() && row.size() != grid[0].size()) {
        std::cout << "ERROR ROW_WIDTH_MISMATCH\n";
        return false;
    }
    return true;
}

// לוגיקת איטרציה 2 - שמשתמשת באופן פעיל בפונקציות של איטרציה 1!
bool GameController::parseAndLoadBoard() {
    std::string line;
    bool insideBoard = false;
    std::vector<std::vector<std::string>> parsedGrid;

    while (std::getline(std::cin, line)) {
        line = trim(line);
        if (line.empty()) continue;

        if (line == "Board:") {
            insideBoard = true;
            continue;
        }
        if (line == "Commands:") {
            break; 
        }

        if (insideBoard) {
            std::vector<std::string> currentRow;
            std::stringstream ss(line);
            std::string token;

            while (ss >> token) {
                // שימוש בפונקציה של איטרציה 1!
                if (!validateToken(token)) {
                    return false;
                }
                currentRow.push_back(token);
            }

            if (!currentRow.empty()) {
                // שימוש בפונקציה של איטרציה 1!
                if (!validateRowWidth(currentRow, parsedGrid)) {
                    return false;
                }
                parsedGrid.push_back(currentRow);
            }
        }
    }

    if (parsedGrid.empty()) return false;
    
    // מנוע המשחק קורא לפונקציית inferDimensions של איטרציה 1
    engine.setupBoard(parsedGrid); 
    return true;
}

void GameController::startCommandLoop() {
    std::string line;
    while (std::getline(std::cin, line)) {
        line = trim(line);
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string cmdType;
        ss >> cmdType;

        if (cmdType == "click") {
            long long x, y;
            if (ss >> x >> y) {
                long long col = x / 100;
                long long row = y / 100;

                if (row >= 0 && row < (long long)engine.getBoardRows() && 
                    col >= 0 && col < (long long)engine.getBoardCols()) {
                    engine.handleCellClick((size_t)row, (size_t)col);
                }
            }
        } 
        else if (cmdType == "wait") {
            long long ms;
            if (ss >> ms) {
                engine.advanceClock(ms);
            }
        } 
        else if (cmdType == "print") {
            std::string target;
            ss >> target;
            if (target == "board") {
                engine.printCurrentBoard(); // קריאה לפונקציית ההדפסה של איטרציה 1
            }
        }
    }
}