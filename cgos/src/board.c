/* CG100+ (V110EDEXCEL): the exam boards (board.h) */
#include "board.h"
#include "os.h"
#include "settings.h"
#include "parts.h"

#define OPENS ", a unit circle and the exact values. OK on a row with an arrow opens the screen that works it out. Exam Board in Calculate's SETTINGS changes the board."
board_t const boards[NBOARDS] = {
    [BOARD_AQA] = { "AQA", "Formulae", { 0 }, { SH_AQA_BOOK, SH_KNOW, SH_GCSE }, 5, { 0, 1, 2, 3, 4 }, false, false,
        "Formulae: AQA's formulae booklet, what you must learn by heart, the GCSE sheet" OPENS },
    /* (what must be known and the GCSE sheet have the same content in both boards' documents: one text) */
    [BOARD_EDEXCEL] = { "Edexcel", "Formulae: Edexcel", { "Edexcel: Booklet", "Edexcel: Must Know", "Edexcel: GCSE" },
        { SH_EDX_BOOK, SH_KNOW, SH_GCSE }, 7, { 0, 1, 2, 3, 4, 5, 6 }, true, true,
        "Formulae: Edexcel's formulae booklet and its statistical tables, what you must learn by heart, the GCSE sheet" OPENS },
    /* the sheet is one text for both boards: AQA's insert (2027) and Pearson's Exam Aid (2026) print the same formulae.
       (its first page is the A-level booklet's place: not listed) */
    [BOARD_GCSE] = { "GCSE", "Formulae: GCSE", { "Formulae Sheet", "Must Know", "Formulae Sheet" },
        { SH_GCSE, SH_GCSE_KNOW, SH_GCSE }, 3, { 2, 1, 4 }, false, false,
        "Formulae: the sheet you get in the GCSE exam, what is not on it, and the exact values of sin, cos and tan. OK on a row with an arrow opens the screen that works it out. GCSE Maths, first in Database, has the exam's question types. Exam Board in Calculate's SETTINGS changes the board." },
};

/* A board whose question types are in a part that isn't installed is not there: not in the lists, and one that was chosen counts as AQA
   until the part is there again (the setting itself stays) */
bool board_there(int b) { return b >= 0 && b < NBOARDS && (b != BOARD_GCSE || (PART_THERE(gcse) && PART_THERE(cas))); }
int board_count(void) { return board_there(BOARD_GCSE) ? NBOARDS : BOARD_GCSE; }
board_t const *board(void) { return &boards[os_extras && board_there(set_v[SI_BOARD]) ? set_v[SI_BOARD] : 0]; }
bool board_gcse(void) { return board() == &boards[BOARD_GCSE]; }
bool board_fixes(void) { return board()->edx || board_gcse(); }
