/* CG100+: Computer Science (AQA A-level 7517): Database > Computer Science, and Base-N > TOOLS for the number tools.

   A tool is a setup form (rows of what the question gives) and a run function that writes the result: the answer, then the
   working as a mark scheme has it. cs.c has the screens; each topic is a file of its own (x_basen.c, cs_bool.c, cs_prog.c,
   cs_algo.c, cs_theory.c, cs_net.c, cs_facts.c) that ends in a cs_topic_t. To add a tool: a cs_field_t list, a run function
   and a line in its topic; HOME's search finds it by its name and keys. A new topic: also a line in cs.c's list and in compsci.c's.

   Nothing here is needed by any other part of CG100+: the functions under "Called from outside" are the only way in, and what
   a tool works with is on the heap while it is open (static RAM is short). The subject is a part of its own, kept in storage
   (CGCS.CGP, docs/ARCHITECTURE.md); compsci.c is what the core has of it. */
#ifndef CS_H
#define CS_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "parts.h"
/* a tool leaves out what it does not use (no form, no list of words): that is NULL */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

#define CS_NF 8                 /* rows of a form, CF_PROG's lines not counted */
#define CS_VLEN 64              /* a typed row */
#define CS_LINES 40             /* CF_PROG: lines, and their length */
#define CS_LLEN 40
#define CS_LW 37                /* characters a line of working holds */

enum {
    CF_TEXT,                    /* digits, A-F on their Base-N keys, - and . */
    CF_NUM,
    CF_CHOICE,                  /* opts: "one|two|three" */
    CF_WORD,                    /* anything: lists, names, expressions */
    CF_BOOL,                    /* a Boolean expression: A-F on their keys, + - x / for OR NOT AND XOR */
    CF_PROG,                    /* the last field: lines, one more as each is filled */
};
typedef struct { char const *label; uint8_t kind; char const *opts; char const *def; } cs_field_t;
typedef struct {
    char const *name;           /* in the list */
    char const *title;          /* on its screens */
    char const *keys;           /* more words HOME's search finds it by */
    int nf;                     /* 0: a page of facts, no form */
    cs_field_t const *f;
    bool (*run)(void);          /* false: cs_err was called */
    bool (*shown)(int i);       /* NULL: every row */
    char const *(*label)(int i);
    char const *example;        /* TOOLS > Example: the rows' values split by ; (a choice as its number, lines by newlines) */
    char const *words;          /* OK on a typed row: what to pick from, split by | ("shown\ttyped" types another text than it shows; \x1f is a | to type) */
    char const *xtt, *frac;     /* what the x and the fraction key type in CF_WORD and CF_PROG */
    char const *hint;           /* under the title's right end */
} cs_tool_t;
typedef struct { char const *name; int n; cs_tool_t const *t; } cs_topic_t;

/* What a run function reads: row i as typed, the choice of row i, the lines of the CF_PROG row */
char const *cs_txt(int i);
int cs_opt(int i);
int cs_nlines(void);
char const *cs_line(int k);
bool cs_int(char const *s, long *v);                    /* a whole number, all of s */
int cs_list(char const *s, char (*out)[20], int max);   /* "7, 3,12" to its items; -1: too many, or one too long */

/* What it writes. In a text: CS_BAR ... CS_END has a bar over it (NOT); the signs below are drawn */
#define CS_BAR "\x01"
#define CS_END "\x02"
#define CS_XOR "\x03"
#define CS_DOT "\x04"
#define CS_SPC "\x05"            /* the blank of a Turing machine's tape */
#define CS_INF "\x07"            /* infinity */
#define CS_ARROW "\xe6\x91"
#define CS_MINUS "\x87"
#define CS_CUP "\xe6\xc3"
#define CS_CAP "\xe6\xc4"
#define CS_IN "\xe6\xbd"
#define CS_AND "\xe6\xcf"
void cs_num(char *t, int size, double v);                /* six figures; 1.2x10^-5, not 1.2e-05 */
void cs_say(char const *fmt, ...) __attribute__((format(printf, 1, 2)));
void cs_note(char const *fmt, ...) __attribute__((format(printf, 1, 2)));      /* blue */
void cs_answer(char const *fmt, ...) __attribute__((format(printf, 1, 2)));
void cs_working(void);
void cs_put(int kind, char const *s);                   /* one line as it is, not wrapped: 0 black, 1 blue, 2 answer */
void cs_row(char const *lab, char const *bits, int width);
bool cs_err(char const *l1, char const *l2);            /* returns false */
/* A table with its lines drawn: the heads, then every cell from left to right; cs_tab_end sets the widths and writes it */
void cs_tab(int cols);
void cs_cell(char const *fmt, ...) __attribute__((format(printf, 1, 2)));
void cs_tab_end(void);
void *cs_mem(int size);         /* zeroed, freed when the run is over; NULL: no memory (cs_err was called) */

#define CS_APP(s, k, ...) do { if((k) < (int)sizeof(s) - 1) { (k) += snprintf((s) + (k), sizeof(s) - (k), __VA_ARGS__); \
    if((k) > (int)sizeof(s) - 1) (k) = (int)sizeof(s) - 1; } } while(0)

/* cs_bool.c: a typed expression with its bars, for the form */
void cs_bool_show(char const *typed, char *out, int size);

/* The end of a topic's file: its tools' names and key words stay in the core, for the lists and searches */
#define CS_KEEP(topic) PART_KEEP(topic) = { tools, sizeof tools / sizeof *tools, sizeof *tools, .texts = 2, .text = { offsetof(cs_tool_t, name), offsetof(cs_tool_t, keys) } }
extern cs_topic_t const cs_basen, cs_boolean, cs_trace, cs_algo, cs_data, cs_theory, cs_net, cs_facts;

/* Called from outside (the next three are in the core, compsci.c: cs_count is 0 while the part isn't installed) */
int cs_count(void);
char const *cs_name(int i, char const **keys);
bool cs_term(char const *q);                              /* HOME's search: words that mean nothing in A-level Maths (small letters): the tools go first */
bool cs_run(void);                                      /* Database > Computer Science; true: HOME was pressed */
bool cs_open_tool(int i);                               /* HOME's search: the i-th of all the tools */
bool cs_numbers(void (*behind)(void));                  /* Base-N > TOOLS: the number tools as a popup */
bool cs_harness(void);                                  /* tests: SIM_CSTOOL="name" or "name;value;value..." */
#endif
