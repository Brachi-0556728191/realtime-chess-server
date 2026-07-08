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



/**
 * @brief פונקציית הליבה לאימות מהלכים (לב האיטרציה הרביעית).
 * מרכזת את כל חוקי התנועה, החוסמים, ומניעת אכילה עצמית במקום אחד מוגן.
 */
bool GameEngine::canMovePiece(size_t r1, size_t c1, size_t r2, size_t c2) const {
    if (!board.isValidCoordinate(r1, c1) || !board.isValidCoordinate(r2, c2)) return false;
    if (r1 == r2 && c1 == c2) return false; 

    std::string sourceToken = board.getPieceAt(r1, c1);
    std::string destToken = board.getPieceAt(r2, c2);

    if (sourceToken == ".") return false; 

    // 1. האם מדובר בניסיון אכילה (יש כלי אויב ביעד)?
    bool isCaptureAttempt = (destToken != ".");

    // 2. מניעת אכילה עצמית
    if (isCaptureAttempt && getPieceColor(sourceToken) == getPieceColor(destToken)) {
        return false;
    }

    // 3. פולימורפיזם
    Piece* pieceObj = createPiece(sourceToken);
    if (!pieceObj) return false;

    // 4. העברת דגל ה-isCapture Attempt אל תוך חוקי הכלי!
    bool validShape = pieceObj->isValidMove(r1, c1, r2, c2, isCaptureAttempt);

    // 5. בדיקת חוסמים (פרש מדלג, שאר הכלים צריכים מסלול נקי)
    bool clearPath = (pieceObj->getType() == 'N') || isPathClear(r1, c1, r2, c2);

    delete pieceObj;

    return validShape && clearPath;
}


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