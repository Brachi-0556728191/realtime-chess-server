#include "pieces/Piece.hpp"
#include <cstdlib>
#include <algorithm>

// --- 1. צריח (Rook) ---
class Rook : public Piece {
public:
    Rook(char color) : Piece(color, 'R') {}
    bool isValidMove(size_t r1, size_t c1, size_t r2, size_t c2, bool) const override {
        // צריח זז רק באותו טור או באותה שורה
        return (r1 == r2 || c1 == c2);
    }
};

// --- 2. רץ (Bishop) ---
class Bishop : public Piece {
public:
    Bishop(char color) : Piece(color, 'B') {}
    bool isValidMove(size_t r1, size_t c1, size_t r2, size_t c2, bool) const override {
        // רץ זז באלכסון: הפרש השורות שווה להפרש העמודות בערך מוחלט
        return std::abs((long long)r1 - (long long)r2) == std::abs((long long)c1 - (long long)c2);
    }
};

// --- 3. פרש / סוס (Knight) ---
class Knight : public Piece {
public:
    Knight(char color) : Piece(color, 'N') {}
    bool isValidMove(size_t r1, size_t c1, size_t r2, size_t c2, bool) const override {
        long long dr = std::abs((long long)r1 - (long long)r2);
        long long dc = std::abs((long long)c1 - (long long)c2);
        // פרש זז בצורת L (2 ו-1 או 1 ו-2) ונשעו לא צריך לבדוק נתיב פנוי כי הוא קופץ
        return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
    }
};

// --- 4. מלכה (Queen) ---
class Queen : public Piece {
public:
    Queen(char color) : Piece(color, 'Q') {}
    bool isValidMove(size_t r1, size_t c1, size_t r2, size_t c2, bool) const override {
        // מלכה היא שילוב של צריח (ישר) ורץ (אלכסון)
        bool isStraight = (r1 == r2 || c1 == c2);
        bool isDiagonal = std::abs((long long)r1 - (long long)r2) == std::abs((long long)c1 - (long long)c2);
        return isStraight || isDiagonal;
    }
};

// --- 5. מלך (King) ---
class King : public Piece {
public:
    King(char color) : Piece(color, 'K') {}
    bool isValidMove(size_t r1, size_t c1, size_t r2, size_t c2, bool) const override {
        long long dr = std::abs((long long)r1 - (long long)r2);
        long long dc = std::abs((long long)c1 - (long long)c2);
        // מלך זז לכל כיוון אבל רק משבצת אחת לכל היותר
        return (dr <= 1 && dc <= 1);
    }
};

// --- 6. רגלי (Pawn) ---
class Pawn : public Piece {
public:
    Pawn(char color) : Piece(color, 'P') {}
    
    bool isValidMove(size_t r1, size_t c1, size_t r2, size_t c2, bool isCapture) const override {
        long long dr = (long long)r2 - (long long)r1;
        long long dc = (long long)c2 - (long long)c1;
        
        // קביעת כיוון התנועה החוקי על בסיס הצבע
        // לבן נע למעלה (שורות קטנות, dr = -1), שחור נע למטה (שורות גדלות, dr = 1)
        long long requiredDirection = (color == 'w') ? -1 : 1;

        if (isCapture) {
            // מהלך אכילה: חייב להיות בדיוק צעד אחד בכיוון הנכון ובדיוק משבצת אחת הצידה (אלכסון)
            return (dr == requiredDirection) && (std::abs(dc) == 1);
        } else {
            // מהלך צעידה רגיל: משבצת אחת קדימה באותו טור בלבד (אסור לזוז הצידה, dc = 0)
            return (dr == requiredDirection) && (dc == 0);
        }
    }
};

// פונקציית מפעל (Factory) לייצור כלי על סמך מחרוזת הטוקן (למשל "wK")
Piece* createPiece(const std::string& token) {
    if (token.size() < 2 || token == ".") return nullptr;
    char color = token[0];
    char type = token[1];

    if (type == 'R') return new Rook(color);
    if (type == 'B') return new Bishop(color);
    if (type == 'N') return new Knight(color);
    if (type == 'Q') return new Queen(color);
    if (type == 'K') return new King(color);
    if (type == 'P') return new Pawn(color); 
    return nullptr;
}