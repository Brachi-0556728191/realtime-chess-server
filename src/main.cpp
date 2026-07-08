// #include "GameController.hpp"
// #include <iostream>
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

// את כל שאר הקוד המקורי שיש לך ב-main.cpp מתחת... 
// את יכולה להשאיר כפי שהוא או לסמן בהערה (//) אם יש התנגשויות.

// int main() {
//     // אופטימיזציית מהירות קלט/פלט
//     std::ios_base::sync_with_stdio(false);
//     std::cin.tie(NULL);

//     GameController controller;
    
//     // שלב 1: טעינת הלוח ו-Validation
//     if (controller.parseAndLoadBoard()) {
//         // שלב 2: מעבר ללולאת הפקודות בזמן אמת (click, wait, print)
//         controller.startCommandLoop();
//     }

//     return 0;
// }