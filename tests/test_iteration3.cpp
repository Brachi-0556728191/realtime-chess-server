// --- טסט 1: מלך (King) - תנועה חוקית לעומת לא חוקית ---
// בודק שהמלך זז צעד אחד לכל כיוון, אך נחסם ומבוטל אם מנסים להזיז אותו 2 צעדים.
TEST_CASE("Iteration 3: King - Valid 1-step vs Invalid 2-steps") {
    GameEngine engine;
    engine.setupBoard({
        {"wK", ".", "."},
        {".", ".", "."},
        {".", ".", "."}
    });

    // מהלך לא חוקי: ניסיון להזיז את המלך 2 משבצות ימינה ל-(0,2)
    engine.handleCellClick(0, 0); // בחירת המלך
    engine.handleCellClick(0, 2); // פקודת הזזה לא חוקית
    CHECK(engine.getPieceAtPosition(0, 0) == "wK"); // המלך לא אמור לזוז!

    // מהלך חוקי: הזזת המלך משבצת אחת באלכסון ל-(1,1)
    engine.handleCellClick(0, 0); // בחירה מחדש (כי הבחירה נשארת עליו)
    engine.handleCellClick(1, 1); // פקודת הזזה חוקית
    CHECK(engine.getPieceAtPosition(0, 0) == ".");
    CHECK(engine.getPieceAtPosition(1, 1) == "wK");
}

// --- טסט 2: צריח - מנסה ללכת לא בקו ישר ---
// בודק שהצריח דוחה מהלכים אלכסוניים או עקומים ונשאר במשבצת שלו.
TEST_CASE("Iteration 3: Rook - Try moving non-straight (Diagonally)") {
    GameEngine engine;
    engine.setupBoard({
        {"wR", ".", "."},
        {".",  ".", "."},
        {".",  ".", "."}
    });

    engine.handleCellClick(0, 0); // בחירת הצריח
    engine.handleCellClick(1, 1); // ניסיון תנועה באלכסון ל-(1,1)

    // אימות: המהלך לא חוקי עבור צריח, לכן הוא חייב להישאר ב-(0,0) והיעד יישאר ריק
    CHECK(engine.getPieceAtPosition(0, 0) == "wR");
    CHECK(engine.getPieceAtPosition(1, 1) == ".");
}

// --- טסט 3: צריח (Rook) - נתיב פנוי לעומת נתיב חסום ---
// בודק שהצריח נע בחופשיות בקו ישר, אך נכשל לחלוטין אם יש כלי ידידותי/אויב בנתיב שלו.
TEST_CASE("Iteration 3: Rook - Straight Path Blocked") {
    GameEngine engine;
    engine.setupBoard({
        {"wR", ".", "bK"}, // יש מלך שחור בדרך של הטור/שורה
        {".",  ".", "."},
        {".",  ".", "."}
    });

    // ניסיון לעקוף את המלך השחור החוסם ולזוז ישירות ל-(0,2)
    engine.handleCellClick(0, 0); // בחירת הצריח
    engine.handleCellClick(0, 2); // ניסיון מעבר דרך משבצת חסומה
    CHECK(engine.getPieceAtPosition(0, 0) == "wR"); // המהלך נדחה, הצריח נשאר במקום!
}

// --- טסט 4: רץ (Bishop) - תנועה גאומטרית אלכסונית בלבד ---
// מוודא שהרץ זז רק באלכסונים מושלמים ומתעלם מכל תנועה אופקית או אנכית.
TEST_CASE("Iteration 3: Bishop - Geometry Validation") {
    GameEngine engine;
    engine.setupBoard({
        {"wB", ".", "."},
        {".",  ".", "."},
        {".",  ".", "."}
    });

    // מהלך לא חוקי גאומטרית: ניסיון להזיז את הרץ משבצת אחת ימינה ל-(0,1)
    engine.handleCellClick(0, 0);
    engine.handleCellClick(0, 1);
    CHECK(engine.getPieceAtPosition(0, 0) == "wB"); // נדחה

    // מהלך חוקי: אלכסון מושלם ל-(2,2)
    engine.handleCellClick(0, 0);
    engine.handleCellClick(2, 2);
    CHECK(engine.getPieceAtPosition(2, 2) == "wB"); // הצליח
}

// --- טסט 5: רץ - מנסה ללכת באלכסון אבל דרך כלי חוסם ---
// בודק שהרץ מזהה חסימות בדרך האלכסונית שלו ודוחה את המהלך.
TEST_CASE("Iteration 3: Bishop - Try moving diagonally but path is blocked") {
    GameEngine engine;
    engine.setupBoard({
        {"wB", ".",  "."},
        {".",  "bK", "."}, // המלך השחור חוסם את משבצת האמצע באלכסון
        {".",  ".",  "."}
    });

    engine.handleCellClick(0, 0); // בחירת הרץ
    engine.handleCellClick(2, 2); // ניסיון לדלג מעל החסימה ל-(2,2)

    // אימות: למרות שהצורה אלכסונית, הנתיב חסום (isPathClear יחזיר false), המהלך נדחה
    CHECK(engine.getPieceAtPosition(0, 0) == "wB");
    CHECK(engine.getPieceAtPosition(2, 2) == ".");
}

// --- טסט 6: מלכה (Queen) - שילוב של ישר ואלכסון ---
// בודק שהמלכה מסוגלת לבצע תנועה ישרה (כמו צריח) ותנועה אלכסונית (כמו רץ).
TEST_CASE("Iteration 3: Queen - Multi-directional Movement") {
    GameEngine engine;
    engine.setupBoard({
        {"wQ", ".", "."},
        {".",  ".", "."},
        {".",  ".", "."}
    });

    // מהלך ישר חוקי (כמו צריח) ל-(2,0)
    engine.handleCellClick(0, 0);
    engine.handleCellClick(2, 0);
    CHECK(engine.getPieceAtPosition(2, 0) == "wQ");

    // מהלך אלכסוני חוקי (כמו רץ) ל-(0,2)
    engine.handleCellClick(2, 0);
    engine.handleCellClick(0, 2);
    CHECK(engine.getPieceAtPosition(0, 2) == "wQ");
}

// --- טסט 7: מלכה - מנסה ללכת מהלך לא חוקי ---
// בודק שהמלכה דוחה תנועות עקומות שאינן קו ישר או אלכסון (כמו תנועת L של פרש).
TEST_CASE("Iteration 3: Queen - Try making an invalid shape move") {
    GameEngine engine;
    engine.setupBoard({
        {"wQ", ".", "."},
        {".",  ".", "."},
        {".",  ".", "."}
    });

    engine.handleCellClick(0, 0); // בחירת המלכה
    engine.handleCellClick(2, 1); // ניסיון לזוז בתנועת L ל-(2,1)

    // אימות: המהלך נדחה גאומטרית כיוון שהוא לא ישר ולא אלכסוני
    CHECK(engine.getPieceAtPosition(0, 0) == "wQ");
    CHECK(engine.getPieceAtPosition(2, 1) == ".");
}

// --- טסט 8: מלכה - מנסה ללכת מהלך חוקי אבל דרך כלי חוסם ---
// בודק שהמלכה לא יכולה לקפוץ מעל כלים, גם כשהכיוון הגאומטרי שלה נכון (למשל, בקו ישר).
TEST_CASE("Iteration 3: Queen - Valid shape but path is blocked") {
    GameEngine engine;
    engine.setupBoard({
        {"wQ", "bP", "."}, // רגלי שחור חוסם את השורה ב-(0,1)
        {".",  ".",  "."},
        {".",  ".",  "."}
    });

    engine.handleCellClick(0, 0); // בחירת המלכה
    engine.handleCellClick(0, 2); // ניסיון לזוז ישר ל-(0,2) מעבר לחסימה

    // אימות: השורה ישרה (חוקי למלכה), אך חסומה. המהלך חייב להידחות.
    CHECK(engine.getPieceAtPosition(0, 0) == "wQ");
    CHECK(engine.getPieceAtPosition(0, 2) == ".");
}

// --- טסט 9: פרש (Knight) - יכולת דילוג מעל כלים (Jump Over) ---
// מקרה הקצה החשוב ביותר: מוודא שהפרש מצליח לבצע תנועת L גם כשהמסלול מלא פיזית בכלים חוסמים.
TEST_CASE("Iteration 3: Knight - Jumping Capability Over Obstacles") {
    GameEngine engine;
    engine.setupBoard({
        {"wN", "bK", "."}, // המלך bK חוסם את הדרך הישירה החוצה
        {"wR", ".",  "."}, // הצריח wR חוסם את הדרך למטה
        {".",  ".",  "."}
    });

    // תנועת L חוקית של פרש ל-(2,1) (שתי שורות למטה, עמודה אחת ימינה)
    engine.handleCellClick(0, 0); // בחירת הפרש
    engine.handleCellClick(2, 1); // ביצוע הדילוג
    
    // בגלל שלפרש מותר לקפוץ, ה-isPathClear לא אמור לחסום אותו!
    CHECK(engine.getPieceAtPosition(0, 0) == ".");
    CHECK(engine.getPieceAtPosition(2, 1) == "wN");
}


// --- טסט 10: פרש - מנסה ללכת מהלך לא חוקי עבורו ---
// מוודא שהפרש מוגבל אך ורק לתנועת ה-L שלו, ודוחה תנועות ישרות או אלכסוניות רגילות.
TEST_CASE("Iteration 3: Knight - Try making an invalid shape move (Straight)") {
    GameEngine engine;
    engine.setupBoard({
        {"wN", ".", "."},
        {".",  ".", "."},
        {".",  ".", "."}
    });

    engine.handleCellClick(0, 0); // בחירת הפרש
    engine.handleCellClick(0, 2); // ניסיון ללכת ישר שתי משבצות ל-(0,2)

    // אימות: תנועה ישרה אינה חוקית לפרש (הוא זז רק ב-L), לכן המהלך נדחה
    CHECK(engine.getPieceAtPosition(0, 0) == "wN");
    CHECK(engine.getPieceAtPosition(0, 2) == ".");
}