#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "GameEngine.hpp"
#include "GameController.hpp"

// ==========================================
// טסטים עבור איטרציה 1 + 2: בדיקת בסיס של הלוח
// ==========================================
TEST_CASE("Iteration 1 & 2: Grid dimension deduction") {
    GameEngine engine;
    
    // ניצור לוח דמיוני קטן בגודל 2x3 לבדיקה
    std::vector<std::vector<std::string>> mockGrid = {
        {"wR", ".", "bK"},
        {".", "wP", "."}
    };
    
    engine.setupBoard(mockGrid);
    
    // בדיקות שהממדים נקלטו נכון
    CHECK(engine.getBoardRows() == 2);
    CHECK(engine.getBoardCols() == 3);
    
    // בדיקה שהכלים נמצאים במקומם
    // (הערה: אם הפונקציה getPieceAt נמצאת רק בתוך Board ולא ב-GameEngine, 
    // נצטרך לוודא שיש לנו דרך לגשת אליה, או שנבדוק אותה דרך מתודות של המשחק)
}

TEST_CASE("Iteration 1: Token Validation") {
    GameController controller;
    
    // בדיקת מקרי קצה של טוקנים חוקיים ולא חוקיים
    CHECK(controller.validateToken("wR") == true);
    CHECK(controller.validateToken(".") == true);
    CHECK(controller.validateToken("wX") == false);  // כלי שלא קיים
    CHECK(controller.validateToken("bQQ") == false); // פורמט שגוי
}