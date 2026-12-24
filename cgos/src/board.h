/* CG100+ (V110EDEXCEL): the exam board (Calculate > SETTINGS > Exam Board, the welcome tour) and what follows it.
   One table, a row per board: a new board is a row in board.c, its name in BOARD_LIST and its sheets in
   tools/sheets.c. AQA, the default, is CG100+ as it was. AQA and Edexcel are the A-levels; GCSE is GCSE Higher
   with either board (AQA 8300, Edexcel 1MA1): as AQA, but for what asks board_gcse() or board_fixes(). */
#ifndef BOARD_H
#define BOARD_H
#include <stdbool.h>
#include <stdint.h>

enum { BOARD_AQA, BOARD_EDEXCEL, BOARD_GCSE, NBOARDS };     /* (saved: the numbers stay) */
#define BOARD_LIST "AQA\nEdexcel\nGCSE"          /* the names, in that order (settings.c's list) */

/* tools/sheets.c's texts, in its order */
enum { SH_AQA_BOOK, SH_KNOW, SH_GCSE, SH_EDX_BOOK, /* (3 tables) */ SH_LDS = 7, SH_WORDS, SH_GCSE_KNOW };

typedef struct {
    char const *name;
    char const *formulae;           /* Database > Formulae's title */
    char const *title[3];           /* its Booklet, Must Know and GCSE pages' titles; NULL: the row's own name */
    uint8_t sheet[3];               /* ... and their texts (SH_*) */
    uint8_t nrow, row[7];           /* Formulae's rows: dblearn.c's items, in this order */
    bool tables;                    /* the booklet has statistical tables */
    bool edx;                       /* answers as Pearson's mark schemes want them, and the types only it asks (x_solve.c) */
    char const *help;               /* Help's line about Formulae */
} board_t;

extern board_t const boards[NBOARDS];
board_t const *board(void);         /* the chosen one (AQA with the extras off, or a value that is none) */
bool board_there(int b);            /* it can be chosen: GCSE needs its part (parts.h) */
int board_count(void);              /* how many can (the last ones are those that may be missing) */
bool board_gcse(void);              /* GCSE Higher is chosen (false with the extras off) */
bool board_fixes(void);             /* Edexcel or GCSE: right where AQA's screens, pinned as they are, mislead */
#endif
