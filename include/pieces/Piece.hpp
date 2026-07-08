#pragma once
#include <string>
#include <cmath>

class Piece {
protected:
    char color; // 'w' או 'b'
    char type;  // 'K', 'Q', 'R', 'B', 'N'

public:
    Piece(char color, char type) : color(color), type(type) {}
    virtual ~Piece() = default;

    char getColor() const { return color; }
    char getType() const { return type; }

    // פונקציה וירטואלית טהורה: כל כלי חייב לממש את חוק התנועה שלו
    // r1, c1: מיקום נוכחי | r2, c2: מיקום יעד
    // isCapture כדי שהרגלי ידע אם הוא מנסה לצעוד או לאכול
    virtual bool isValidMove(size_t r1, size_t c1, size_t r2, size_t c2, bool isCapture = false) const = 0;
};