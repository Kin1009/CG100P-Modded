/* CG100+ (V110PYTHON): the Python app (HOME badge D). python.c: the Editor, the Shell's screen, the menus and the
   files; py_text.c: the coloured text, Casio's Catalog table and what the Variable list takes from a file; py_run.c:
   the interpreter (cgos/mpy, MicroPython 1.9.4) on a stack of its own, and the drawing screen. All of it is in the
   build only with CG_PYTHON (the giac build, run from flash, and the simulator): python.c says so otherwise. */
#ifndef PYTHON_H
#define PYTHON_H
#include "os.h"

#ifndef CG_PYTHON
#define CG_PYTHON 0
#endif

#define PY_COL    10                    /* a character's width */
#define PY_ROW    18
#define PY_TOP    24                    /* the first row */
#define PY_ROWS   9                     /* whole rows in view */
#define PY_LINE   255                   /* a line's most characters (measured) */
#define PY_LINES  300                   /* a file's most lines (measured) */

//--- py_text.c ------------------------------------------------------------------------------
/* The colours of one line, s[0..n), into col (a palette_t's index); state: 0, or the string an earlier line left
   open. Returns the state after it */
enum { PC_TEXT, PC_WORD, PC_CLASS, PC_NUMBER, PC_OP, PC_COMMENT, PC_STRING, PC_TRIPLE };
extern uint16_t const py_ink[];
int py_colour(char const *s, int n, int state, uint8_t *col);
void py_char(int x, int y, uint16_t c, unsigned ch);     /* frame coordinates */
/* Casio's table (Catalog and the suggestions), read from the OS in flash; 0: another OS, no table */
typedef struct { char const *pre, *post, *label, *all; uint32_t mask; } py_word_t;
enum { PW_BUILTIN = 1, PW_MATH = 2, PW_SYMBOL = 4, PW_RANDOM = 8, PW_CASIOPLOT = 0x10, PW_PYPLOT = 0x20, PW_TURTLE = 0x40,
       PW_ALL = 0x100, PW_HIDDEN = 0x200 };
int py_words(void);
bool py_word(int i, py_word_t *w);
/* turtle.py, matplotlib\pyplot.py: Casio's own text of them, in the OS (NULL: not there) */
char const *py_rom_file(char const *name, int *n);
/* the names a file's text sets, for VARIABLE: the i-th into out ("f(,)"); false: no more */
int py_names(char const *s, int n, char (*out)[40], int max);

//--- py_run.c -------------------------------------------------------------------------------
enum { PY_DONE, PY_INPUT };
bool py_start(void);                    /* a fresh interpreter; false: no memory */
void py_stop(void);
bool py_live(void);
/* a line of the Shell; PY_INPUT: input() waits for py_answer (NULL: AC) */
int py_run_line(char const *line);
int py_answer(char const *s);
bool py_syntax_ok(char const *s, int n);
extern bool py_waiting;                 /* between PY_INPUT and py_answer */
extern bool py_drawn;                   /* the drawing screen is what is shown */
void py_draw_screen(void);              /* the drawing screen, no dupdate */
void py_busy(void);

//--- python.c, for py_run.c -----------------------------------------------------------------
void py_shell_out(char const *s, int n, bool error);
char *py_file_text(char const *name, int *n);
void py_status(bool names);
void py_shell_behind(void);
#endif
