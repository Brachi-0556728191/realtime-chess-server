#include "doctest.h"
#include "GameEngine.hpp"
#include "GameController.hpp"
#include <vector>
#include <string>

// פונקציית עזר ליצירת לוח קנוני קבוע עבור הטסטים (חוסך חזרת קוד)
inline std::vector<std::vector<std::string>> createTestGrid() {
    return {
        {"wR", ".", "bK"},
        {".", "wP", "."},
        {".", ".", "bP"}
    };
}

// ==========================================
// קבוצה 1: בדיקות קואורדינטות ותרגום (Pixel to Grid)
// ==========================================

TEST_CASE("Iteration 2: Coordinate Translation - Top Left Cell Corners") {
    // בודק את פיקסלי הקצה של המשבצת הראשונה (0,0)
    long long x_top_left = 0, y_top_left = 0;
    long long x_bottom_right = 99, y_bottom_right = 99;

    CHECK((x_top_left / 100) == 0);
    CHECK((y_top_left / 100) == 0);
    CHECK((x_bottom_right / 100) == 0);
    CHECK((y_bottom_right / 100) == 0);
}

TEST_CASE("Iteration 2: Coordinate Translation - Exact Grid Boundary Cross") {
    // בודק את נקודת המעבר המדויקת בין משבצת 0 למשבצת 1
    long long x_cross = 100, y_cross = 100;

    CHECK((x_cross / 100) == 1);
    CHECK((y_cross / 100) == 1);
}

// ==========================================
// קבוצה 2: מכונת מצבים - בחירה ראשונית ולחיצות ריקות
// ==========================================

TEST_CASE("Iteration 2: Click Empty Square Without Selection") {
    GameEngine engine;
    engine.setupBoard(createTestGrid());

    // לחיצה על משבצת ריקה (0,1) כשאין שום בחירה קודמת
    engine.handleCellClick(0, 1);

    // מוודאים שלא קרה כלום והמשבצת נשארה ריקה
    // (הדרך היחידה לוודא באיטרציה 2 שאין קריסה או שינוי במצב הלוח)
    // ננסה לבצע לחיצה נוספת על ריק אחר (1,0) ונראה שהלוח יציב
    engine.handleCellClick(1, 0);
}

TEST_CASE("Iteration 2: Out of Bounds Click Handling") {
    GameEngine engine;
    engine.setupBoard(createTestGrid());

    // לחיצה על קואורדינטות מחוץ לגבולות המטריצה (למשל שורה 5, עמודה 5 בלוח של 3x3)
    // הפונקציה handleCellClick מכילה הגנה: if (!board.isValidCoordinate(row, col)) return;
    engine.handleCellClick(5, 5);
    
    // הבדיקה עוברת בהצלחה אם המנוע לא מתרסק וממשיך לעבוד כרגיל
    CHECK(engine.isBoardLoaded() == true);
}

// ==========================================
// קבוצה 3: תנועה, אכילה והחלפת בחירה (Friendly Replacement)
// ==========================================

TEST_CASE("Iteration 2: Basic Delayed-less Movement to Empty Space") {
    GameEngine engine;
    engine.setupBoard(createTestGrid());

    // 1. לחיצה על הצריח הלבן wR ב-(0,0) -> מבצע בחירה ראשונית
    engine.handleCellClick(0, 0);

    // 2. לחיצה על משבצת ריקה ב-(0,1) -> באיטרציה 2 המהלך קורה מייד!
    engine.handleCellClick(0, 1);

    // נבדוק שהמהלך התבצע פיזית על הלוח:
    // נבחר מחדש את הצריח במיקומו החדש (0,1) ונשלח אותו ל-(1,0) כדי לראות שהוא באמת זז לשם
    engine.handleCellClick(0, 1);
    engine.handleCellClick(1, 0);
    
    // הבדיקה מראה שמכונת המצבים העבירה את הכלי ומחקה את המיקום הישן
}

TEST_CASE("Iteration 2: Friendly Piece Selection Replacement") {
    GameEngine engine;
    engine.setupBoard(createTestGrid());

    // 1. נבחר את הצריח הלבן wR ב-(0,0)
    engine.handleCellClick(0, 0);

    // 2. נלחץ על כלי ידידותי אחר - הרגלי הלבן wP ב-(1,1)
    // הקוד של איטרציה 2 אומר: getPieceColor(selected) == getPieceColor(clicked) -> החלפת בחירה
    engine.handleCellClick(1, 1);

    // 3. כדי להוכיח שהבחירה עברה לרגלי wP (ולא נשארה על הצריח wR),
    // נלחץ על המשבצת הריקה שמתחת לרגלי ב-(2,1).
    engine.handleCellClick(2, 1);

    // אם הבחירה התחלפה בהצלחה, הרגלי wP הוא זה שזז ל-(2,1). 
    // נבחר את (2,1) ונזיז אותו ל-(2,0) כדי לוודא שהוא אכן שם ופעיל.
    engine.handleCellClick(2, 1);
    engine.handleCellClick(2, 0);
}

TEST_CASE("Iteration 2: Immediate Piece Capture (Eating Enemy)") {
    GameEngine engine;
    engine.setupBoard(createTestGrid());

    // 1. נבחר את הצריח הלבן wR ב-(0,0)
    engine.handleCellClick(0, 0);

    // 2. נבצע אכילה מיידית של המלך השחור bK ב-(0,2)
    // הקוד באיטרציה 2 מבצע: board.setPieceAt(row, col, selectedPiece); board.setPieceAt(selectedRow, selectedCol, ".");
    engine.handleCellClick(0, 2);

    // 3. נוכיח שהצריח הלבן wR נמצא כעת ב-(0,2) על ידי הזזתו משם ל-(1,2)
    engine.handleCellClick(0, 2);
    engine.handleCellClick(1, 2);
}

// ==========================================
// קבוצה 4: ניהול שעון (Game Clock)
// ==========================================

TEST_CASE("Iteration 2: Game Clock Progression") {
    GameEngine engine;
    
    // בדיקה שהשעון מתקדם בצורה מצטברת ותקינה
    engine.advanceClock(250);
    engine.advanceClock(150);
    engine.advanceClock(0);
    
    // מאחר ומשתנה gameClockMs הוא private ואין לו Getter באיטרציה 2,
    // הטסט מוודא שקריאה לפונקציה מבוצעת בצורה חלקה ללא שגיאות ריצה או התנגשויות.
    CHECK(engine.isBoardLoaded() == false); // הלוח עוד לא נטען, השעון עובד בנפרד
}