#include "GameEngine.hpp"
#include "pieces/Piece.hpp"
#include <iostream>


Piece* createPiece(const std::string& token);

// לזהות האם כלי הוא לבן או שחור.
// איך זה עובד: אם המחרוזת ריקה או שווה ל-".", מחזירה תו רווח ' '.
// אחרת, היא מחזירה את התו הראשון במחרוזת piece[0] (שהוא תמיד 'w' או 'b').
char GameEngine::getPieceColor(const std::string& piece) const {
    if (piece.empty() || piece == ".") return ' ';
    return piece[0];
}

void GameEngine::setupBoard(const std::vector<std::vector<std::string>>& grid) {
    board.inferDimensions(grid); // קריאה לפונקציה 1 של איטרציה 1
}

// קישור ותפעול פשוט של הלוח והשעון
//  מקדמת את שעון המשחק על ידי הוספת ה-ms
//  שהתקבל בפקודת wait.
void GameEngine::advanceClock(long long ms) {
    gameClockMs += ms;
}

// פונקציית עזר: בודקת האם המסלול בין (r1,c1) ל-(r2,c2) חסום על ידי כלים אחרים
bool GameEngine::isPathClear(size_t r1, size_t c1, size_t r2, size_t c2) const {
    long long dr = (long long)r2 - (long long)r1;
    long long dc = (long long)c2 - (long long)c1;
    
    long long stepR = (dr == 0) ? 0 : (dr > 0 ? 1 : -1);
    long long stepC = (dc == 0) ? 0 : (dc > 0 ? 1 : -1);

    long long currR = (long long)r1 + stepR;
    long long currC = (long long)c1 + stepC;

    while (currR != (long long)r2 || currC != (long long)c2) {
        if (board.getPieceAt(currR, currC) != ".") {
            return false; // נמצא חוסם בנתיב!
        }
        currR += stepR;
        currC += stepC;
    }
    return true;
}

// ניהול מכונת המצבים של לחיצה על משבצת
// void GameEngine::handleCellClick(size_t row, size_t col) {
//     if (!board.isValidCoordinate(row, col)) return;

//     std::string clickedPiece = board.getPieceAt(row, col);

//     if (clickedPiece != ".") {
//         if (hasSelection) {
//             std::string selectedPiece = board.getPieceAt(selectedRow, selectedCol);
//             if (getPieceColor(selectedPiece) == getPieceColor(clickedPiece)) {
//                 // החלפת בחירה לכלי ידידותי אחר
//                 selectedRow = row;
//                 selectedCol = col;
//             } else {
//                 // מהלך אכילה של כלי יריב
//                 board.setPieceAt(row, col, selectedPiece);
//                 board.setPieceAt(selectedRow, selectedCol, ".");
//                 hasSelection = false;
//             }
//         } else {
//             // בחירה ראשונית של כלי
//             hasSelection = true;
//             selectedRow = row;
//             selectedCol = col;
//         }
//     } else {
//         // משבצת ריקה
//         if (hasSelection) {
//             std::string selectedPiece = board.getPieceAt(selectedRow, selectedCol);
//             board.setPieceAt(row, col, selectedPiece);
//             board.setPieceAt(selectedRow, selectedCol, ".");
//             hasSelection = false;
//         }
//         // אם אין כלי נבחר – הקוד פשוט מתעלם ולא עושה דבר
//     }
// }

// void GameEngine::handleCellClick(size_t row, size_t col) {
//     if (!board.isValidCoordinate(row, col)) return;

//     std::string clickedPiece = board.getPieceAt(row, col);

//     if (clickedPiece != ".") {
//         if (hasSelection) {
//             std::string selectedPieceToken = board.getPieceAt(selectedRow, selectedCol);
            
//             if (getPieceColor(selectedPieceToken) == getPieceColor(clickedPiece)) {
//                 // לחיצה על כלי ידידותי -> החלפת בחירה (תמיד מותר)
//                 selectedRow = row;
//                 selectedCol = col;
//             } else {
//                 // ניסיון אכילת כלי יריב -> נדרש אימות מהלך!
//                 Piece* pieceObj = createPiece(selectedPieceToken);
//                 if (pieceObj) {
//                     bool validShape = pieceObj->isValidMove(selectedRow, selectedCol, row, col);
//                     // פרש (N) יכול לקפוץ, שאר הכלים צריכים נתיב פנוי
//                     bool clearPath = (pieceObj->getType() == 'N') || isPathClear(selectedRow, selectedCol, row, col);
                    
//                     if (validShape && clearPath) {
//                         board.setPieceAt(row, col, selectedPieceToken);
//                         board.setPieceAt(selectedRow, selectedCol, ".");
//                         hasSelection = false;
//                     }
//                     delete pieceObj; // מניעת זליגת זיכרון
//                 }
//             }
//         } else {
//             // בחירה ראשונית
//             hasSelection = true;
//             selectedRow = row;
//             selectedCol = col;
//         }
//     } else {
//         // ניסיון תנועה למשבצת ריקה -> נדרש אימות מהלך!
//         if (hasSelection) {
//             std::string selectedPieceToken = board.getPieceAt(selectedRow, selectedCol);
//             Piece* pieceObj = createPiece(selectedPieceToken);
            
//             if (pieceObj) {
//                 bool validShape = pieceObj->isValidMove(selectedRow, selectedCol, row, col);
//                 bool clearPath = (pieceObj->getType() == 'N') || isPathClear(selectedRow, selectedCol, row, col);
                
//                 if (validShape && clearPath) {
//                     board.setPieceAt(row, col, selectedPieceToken);
//                     board.setPieceAt(selectedRow, selectedCol, ".");
//                     hasSelection = false;
//                 }
//                 delete pieceObj; // מניעת זליגת זיכרון
//             }
//         }
//     }
// }

/**
 * @brief פונקציית הליבה לאימות מהלכים (לב האיטרציה הרביעית).
 * מרכזת את כל חוקי התנועה, החוסמים, ומניעת אכילה עצמית במקום אחד מוגן.
 */
bool GameEngine::canMovePiece(size_t r1, size_t c1, size_t r2, size_t c2) const {
    // 1. הגנת גבולות בסיסית
    if (!board.isValidCoordinate(r1, c1) || !board.isValidCoordinate(r2, c2)) return false;
    if (r1 == r2 && c1 == c2) return false; // אין תנועה בפועל

    std::string sourceToken = board.getPieceAt(r1, c1);
    std::string destToken = board.getPieceAt(r2, c2);

    if (sourceToken == ".") return false; // אין כלי במקור שניתן להזיז

    // 2. אכיפת דרישה: כלי אינו יכול לאכול כלי מאותו הצבע שלו (חוסם ידידותי ביעד)
    if (destToken != "." && getPieceColor(sourceToken) == getPieceColor(destToken)) {
        return false;
    }

    // 3. יצירת אובייקט פולימורפי לבדיקת צורת התנועה
    Piece* pieceObj = createPiece(sourceToken);
    if (!pieceObj) return false;

    // 4. בדיקת צורת התנועה הגיאומטרית של הכלי (איטרציה 3)
    bool validShape = pieceObj->isValidMove(r1, c1, r2, c2);

    // 5. אכיפת דרישה: צריח ורץ לא עוברים דרך חוסמים, פרש (N) מדלג מעליהם בהצלחה
    bool clearPath = (pieceObj->getType() == 'N') || isPathClear(r1, c1, r2, c2);

    // שחרור זיכרון האובייקט הזמני
    delete pieceObj;

    // המהלך מאושר רק אם גם הצורה חוקית וגם הנתיב פנוי (או שהכלי הוא פרש)
    return validShape && clearPath;
}

/**
 * @brief ניהול לולאת ה-Click. נקייה לחלוטין מכפילויות קוד, ומסתמכת על canMovePiece.
 */
void GameEngine::handleCellClick(size_t row, size_t col) {
    if (!board.isValidCoordinate(row, col)) return;

    std::string clickedPiece = board.getPieceAt(row, col);

    if (clickedPiece != ".") {
        if (hasSelection) {
            std::string selectedPieceToken = board.getPieceAt(selectedRow, selectedCol);
            
            if (getPieceColor(selectedPieceToken) == getPieceColor(clickedPiece)) {
                // לחיצה על כלי ידידותי -> החלפת בחירה (מותר תמיד)
                selectedRow = row;
                selectedCol = col;
            } else {
                // ניסיון אכילת אויב -> שליחה לפונקציית האימות המרכזית
                if (canMovePiece(selectedRow, selectedCol, row, col)) {
                    board.setPieceAt(row, col, selectedPieceToken);
                    board.setPieceAt(selectedRow, selectedCol, ".");
                    hasSelection = false; // איפוס מצב בחירה
                }
                // אם המהלך לא חוקי - הוא פשוט זוכה להתעלמות (Ignored) לפי דרישות המשימה
            }
        } else {
            // בחירה ראשונית של כלי
            hasSelection = true;
            selectedRow = row;
            selectedCol = col;
        }
    } else {
        // ניסיון תנועה למשבצת ריקה -> שליחה לפונקציית האימות המרכזית
        if (hasSelection) {
            std::string selectedPieceToken = board.getPieceAt(selectedRow, selectedCol);
            
            if (canMovePiece(selectedRow, selectedCol, row, col)) {
                board.setPieceAt(row, col, selectedPieceToken);
                board.setPieceAt(selectedRow, selectedCol, ".");
                hasSelection = false; // איפוס מצב בחירה
            }
        }
    }
}

void GameEngine::printCurrentBoard() const {
    board.print(); // קריאה לפונקציה 2 של איטרציה 1
}