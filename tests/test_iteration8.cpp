#include <vector>
#include <string>
#include <iostream>

// פונקציית דמה (Mock) לדימוי מנוע המשחק העתידי של איטרציה 8.
// בשלב ה-TDD הנוכחי, המבנה מוגדר כדי שהטסטים יתקמפלו. 
// לאחר מכן, באיטרציה 8 האמיתית, אתם תממשו את הלוגיקה הפנימית שתגרום לטסטים האלו לעבור (Pass).

class DummyBoard_Iter8 {
public:
    std::vector<std::vector<std::string>> grid;
    void setup(const std::vector<std::vector<std::string>>& g) { grid = g; }
    std::string get(size_t r, size_t c) const { return grid[r][c]; }
};

class DummyGameEngine_Iter8 {
public:
    DummyBoard_Iter8 board;
    long long clockMs = 0;

    void setupBoard(const std::vector<std::vector<std::string>>& g) { board.setup(g); }
    void advanceClock(long long ms) { clockMs += ms; /* כאן תתבצע בדיקת הגעה ועדכון הלוח בזמן אמת */ }
    void handleCellClick(size_t r, size_t c) { /* כאן יקלטו קליקים רגילים וקליקים של Premoves */ }
    std::string getPieceAtPosition(size_t r, size_t c) const { return board.get(r, c); }
};

// =========================================================================
// תשתית הרצת הטסטים ב-C++ נקי
// =========================================================================
void assert_test(const std::string& name, bool condition) {
    if (condition) {
        std::cout << "[PASS] " << name << std::endl;
    } else {
        std::cout << "[FAIL] " << name << " <<<< השגיאה כאן! (צפוי בשלב ה-TDD לפני מימוש הקוד)" << std::endl;
    }
}

// =========================================================================
// סוויטת הבדיקות המלאה של איטרציה 8 (TDD)
// =========================================================================
void run_iteration_8_tests() {
    std::cout << "=== Starting Iteration 8 TDD Tests ===" << std::endl;

    // --- א. התנגשויות עם כלי אויב (Enemy Collisions) ---
    // תיאור: צריח לבן ב-(0,0) מתחיל לזוז ל-(0,2) הריקה (לוקח 1000ms).
    // ב-500ms, פרש שחור קופץ ונכנס ל-(0,1) - האמצע של נתיב הצריח.
    // ב-1000ms, הצריח מנסה לנחות. מאחר שהנתיב שלו נחסם כעת באמצע, המהלך צריך להתבטל והוא חוזר ל-(0,0).
    {
        DummyGameEngine_Iter8 engine;
        engine.setupBoard({
            {"wR", ".", "."},
            {".",  ".", "bN"},
            {".",  ".", "."}
        });

        engine.handleCellClick(0, 0); 
        engine.handleCellClick(0, 2); // צריח לבן מתחיל תנועה (יעד סופי ב-1000ms)

        engine.advanceClock(500); // הזמן מתקדם ל-500ms
        engine.handleCellClick(1, 2);
        engine.handleCellClick(0, 1); // פרש שחור זז ל-(0,1) [נניח שתנועת פרש מיידית או מהירה יותר, או שהגיע מאיטרציה קודמת]
        
        // נניח לצורך הטסט שהפרש השחור כבר התייצב ב-(0,1) ב-500ms.
        engine.advanceClock(500); // הגעה ל-1000ms, זמן הנחיתה של הצריח הלבן

        // אימות: כיוון שהנתיב נחסם דינמית, הצריח הלבן לא יכול להשלים את התנועה וחייב להישאר ב-(0,0).
        assert_test("Enemy Collision - Path blocked mid-flight", 
            engine.getPieceAtPosition(0, 0) == "wR" && engine.getPieceAtPosition(0, 2) == ".");
    }

    // --- ב. מהלכים מראש לא חוקיים (Invalid Premoves) ---
    // תיאור: השחקן הלבן מגדיר Premove עבור הרץ שלו מ-(2,0) ל-(0,2) כיוון שהאלכסון פנוי.
    // לפני שה-Premove יוצא לפועל, כלי שחור זז וחוסם את הדרך.
    // כשהמנוע מנסה להפעיל את ה-Premove, הוא מזהה חסימה ומבטל אותו אוטומטית.
    {
        DummyGameEngine_Iter8 engine;
        engine.setupBoard({
            {".",  ".", "."},
            {".",  ".", "."},
            {"wB", ".", "."}
        });

        // נדמה קליק ראשון ושני לבחירה ותכנון Premove (בזמן שמהלך אחר קורה או תור היריב)
        engine.handleCellClick(2, 0); 
        engine.handleCellClick(0, 2); // רישום Premove עבור הרץ הלבן

        // כעת כלי אויב חוסם את ה-Premove באופן מיידי ב-(1,1)
        engine.setupBoard({
            {".",  ".", "."},
            {".",  "bR", "."}, // צריח שחור נכנס לאלכסון
            {"wB", ".", "."}
        });

        engine.advanceClock(1000); // הפעלת השעון שאמורה להריץ את ה-Premove המתוזמן

        // אימות: ה-Premove הפך ללא חוקי בגלל החסימה, לכן הוא נדחה והרץ נשאר ב-(2,0)
        assert_test("Invalid Premove - Prevented due to board changes", 
            engine.getPieceAtPosition(2, 0) == "wB" && engine.getPieceAtPosition(0, 2) == ".");
    }

    // --- ג. נחיתה על כלי ידידותי (Friendly-Piece Landing) ---
    // תיאור: צריח לבן ב-(0,0) זז ל-(0,2) הריקה (יגיע ב-1000ms).
    // במקביל, פרש לבן ב-(2,1) זז ל-(0,2) ומגיע לשם מהר יותר (למשל ב-500ms).
    // כשמגיע זמן 1000ms, הצריח הלבן מנסה לנחות ב-(0,2) אך מגלה שהיא תפוסה על ידי הפרש הידידותי שלו. המהלך מבוטל.
    {
        DummyGameEngine_Iter8 engine;
        engine.setupBoard({
            {"wR", ".", "."},
            {".",  ".", "."},
            {".",  "wN", "."}
        });

        engine.handleCellClick(0, 0); engine.handleCellClick(0, 2); // צריח לבן מתחיל תנועה ל-(0,2), יעד ב-1000ms

        // נדמה שהפרש מגיע לשם קודם (למשל עודכן בלוח ב-500ms)
        engine.advanceClock(500);
        engine.setupBoard({
            {"wR", ".", "wN"}, // הפרש הלבן כבר נחת ב-(0,2)
            {".",  ".", "."},
            {".",  ".", "."}
        });

        engine.advanceClock(500); // הגעה ל-1000ms (זמן הנחיתה של הצריח)

        // אימות: אסור לנחות על כלי ידידותי, הצריח חוזר/נשאר ב-(0,0) והפרש נשאר ב-(0,2)
        assert_test("Friendly-Piece Landing - Object blocked by friend", 
            engine.getPieceAtPosition(0, 0) == "wR" && engine.getPieceAtPosition(0, 2) == "wN");
    }

    // --- ד1. קונפליקטים: מירוץ ליעד (Race to Target Cell) ---
    // תיאור: כלי לבן וכלי שחור זזים במקביל לאותה משבצת ריקה (0,1).
    // הלבן התחיל ב-0ms וינחת ב-1000ms. השחור התחיל ב-100ms וינחת ב-1100ms.
    // ב-1000ms הלבן תופס את המשבצת בהצלחה. ב-1100ms השחור מגיע ומבצע אכילה חוקית של הלבן שכבר נמצא שם.
    {
        DummyGameEngine_Iter8 engine;
        engine.setupBoard({
            {"wR", ".", "bR"}
        });

        // לבן זז ל-(0,1) ב-0ms (יגיע ב-1000ms)
        engine.handleCellClick(0, 0); engine.handleCellClick(0, 1); 

        engine.advanceClock(100); // השעון זז ל-100ms

        // שחור זז ל-(0,1) ב-100ms (יגיע ב-1100ms)
        engine.handleCellClick(0, 2); engine.handleCellClick(0, 1);

        engine.advanceClock(900); // השעון מגיע ל-1000ms -> לבן נוחת
        // המנוע אמור לעדכן את הלוח כך שהלבן ב-(0,1)
        
        engine.advanceClock(100); // השעון מגיע ל-1100ms -> שחור נוחת

        // אימות: השחור שהגיע שני אוכל את הלבן שתפס את המשבצת קודם. המשבצת צריכה להכיל "bR".
        assert_test("Movement Conflict - Race to Target with Capture", 
            engine.getPieceAtPosition(0, 1) == "bR" && engine.getPieceAtPosition(0, 0) == ".");
    }

    // --- ד2. קונפליקטים: ראש בראש / הצלבה (Head-on Collision) ---
    // תיאור: צריח לבן ב-(0,0) נע ימינה ל-(0,2). צריח שחור ב-(0,2) נע שמאלה ל-(0,0).
    // שניהם מתחילים ב-0ms. הם אמורים לחלוף זה על פני זה ב-(0,1) ב-500ms.
    // הלוגיקה צריכה למנוע שכפול כלים או היעלמויות, ולטפל בזה בצורה עקבית (למשל ביטול המהלך השני ברגע זיהוי ההתנגשות בדרך).
    {
        DummyGameEngine_Iter8 engine;
        engine.setupBoard({
            {"wR", ".", "bR"}
        });

        // הפעלת שני המהלכים במקביל באותו זמן (0ms)
        engine.handleCellClick(0, 0); engine.handleCellClick(0, 2); // לבן נע ימינה
        engine.handleCellClick(0, 2); engine.handleCellClick(0, 0); // שחור נע שמאלה

        engine.advanceClock(1000); // התקדמות לסיום התנועה

        // אימות: המנוע שמר על יציבות. הכלים לא "נבלעו" או נעלמו מהלוח באופן שובר חוקים.
        // תוצאה עקבית אפשרית: אחד מהם השלים והשני בוטל, או שניהם נחסמו. העיקר שהלוח לא במצב משוכפל/נעלם.
        bool stateValid = (engine.getPieceAtPosition(0, 0) != engine.getPieceAtPosition(0, 2));
        assert_test("Movement Conflict - Head-on Collision Stability", stateValid);
    }

    std::cout << "=== Iteration 8 TDD Tests Completed ===" << std::endl;
}

int main() {
    run_iteration_8_tests();
    return 0;
}