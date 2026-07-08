#pragma once
#include "GameEngine.hpp"
#include <string>
#include <set>

class GameController {
private:
    GameEngine engine;
    const std::set<std::string> validTokens = {
        ".", "wK", "wQ", "wR", "wB", "wN", "wP", 
             "bK", "bQ", "bR", "bB", "bN", "bP"
    };

    std::string trim(const std::string& str);

public:
    GameController() = default;
    
   // פונקציות איטרציה 1 (אימות וסריקה)
    bool validateToken(const std::string& token);                                      // פונקציה 3: בדיקת טוקן בודד
    bool validateRowWidth(const std::vector<std::string>& row, const std::vector<std::vector<std::string>>& grid); // פונקציה 4: בדיקת מלבניות

    // פונקציות איטרציה 2 (ניהול הזרימה הכללית שמשתמשת באיטרציה 1)
    bool parseAndLoadBoard();
    void startCommandLoop();
};