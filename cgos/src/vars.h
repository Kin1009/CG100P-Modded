/* CG100+: the shared variables, Casio's Main Memory (package P2).

   ONE store for every app:
     Alpha A-Z, r, theta and Ans   live in eval.c (ev_vars[], ev_ans); the
                                   accessors below name them the OS's way
     List 1-26 in files 1-6, List Ans  (with each list's SUB name)
     Vct A-Z + Vct Ans, Mat A-Z + Mat Ans
     the function memories y1-y20 (type y=, r=, Xt/Yt, X=, inequalities)

   Memory comes from malloc when a variable gets a value; an empty variable
   costs one NULL pointer. Limits as the manual gives them: 999 elements in
   a list, 999 x 999 in a matrix, a vector 999 x 1 or 1 x 999.

   Persistence: everything is in one storage file, CG100P.VAR (a versioned
   header and a checksum: a short, corrupt or foreign file is ignored). It is
   read the first time the store is used and written by vars_save_if_dirty(),
   which main.c calls when an app is left (never from a key handler). */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "math2d.h"
#include "eval.h"

#define VARS_FILE      "CG100P.VAR"
#define VARS_LISTS     26          /* List 1-26 */
#define VARS_FILES     6           /* list files 1-6 */
#define VARS_ANS       26          /* the index of List Ans / Vct Ans / Mat Ans */
#define VARS_LIST_MAX  999
#define VARS_MAT_MAX   999
#define VARS_SUB_MAX   8           /* a SUB name's characters (Casio-coded bytes: 16) */
#define VARS_FUNCS     20          /* y1-y20 */

/* Loads the store from storage the first time (later calls do nothing).
   Every accessor calls it; an app may call it at start. */
void vars_init(void);
/* The first call loads the store; each later one writes CG100P.VAR if
   anything changed since it was read or last written (USB link dropped and
   restarted around the OS call, as for settings). main.c calls it at the top
   of its loop: before the first app, and each time an app has been left. */
void vars_save_if_dirty(void);
/* An app that changed values through a pointer from here (vars_list_data)
   says so; the setters below do it themselves. */
void vars_touch(void);

/* ---- Alpha memory: i = 0..25 for A-Z, VA_R, VA_THETA, VA_ANS ---- */
enum { VA_R = 26, VA_THETA = 27, VA_ANS = 28,
       VA_X = 29,        /* the x key's variable (not in the VARIABLE menu) */
       VA_COUNT = 30 };
value_t vars_alpha(int i);
void vars_set_alpha(int i, value_t v);
double vars_alpha_d(int i);
void vars_set_alpha_d(int i, double d);

/* ---- Lists. list = 0..25 (List 1-26) or VARS_ANS; file 0..5 = File 1-6
   (the current file is the one the OS works on: vars_list_file) ---- */
extern int vars_list_file;
int vars_list_len(int list);                    /* 0: empty */
double vars_list_get(int list, int i);          /* element i (0-based); 0 if past the end */
/* Sets the length (elements kept, new ones 0); false when out of memory.
   n = 0 empties the list (its SUB name stays). */
bool vars_list_resize(int list, int n);
bool vars_list_set(int list, int i, double v); /* grows the list to i + 1 if needed */
bool vars_list_store(int list, double const *v, int n);    /* replaces the whole list */
/* The elements themselves (NULL when empty): for loops over a list. Call
   vars_touch() after writing through it. */
double *vars_list_data(int list);
/* SUB name: Casio-coded text, up to VARS_SUB_MAX characters ("" none) */
char const *vars_list_sub(int list);
void vars_set_list_sub(int list, char const *sub);
/* The same in a given file (Memory app, list file switches) */
int vars_list_len_in(int file, int list);
double *vars_list_data_in(int file, int list);

/* ---- Vectors and matrices: m = 0..25 (A-Z) or VARS_ANS ---- */
typedef struct { uint16_t rows, cols; double v[]; } vars_mat_t;   /* row by row */
vars_mat_t const *vars_mat(int m);              /* NULL: empty */
vars_mat_t const *vars_vct(int m);
/* Replaces it (rows x cols values row by row; v NULL: zeros); false when out
   of memory or past the limits. rows = 0 deletes it. */
bool vars_set_mat(int m, int rows, int cols, double const *v);
bool vars_set_vct(int m, int rows, int cols, double const *v);
/* One element (0-based): */
double vars_mat_get(int m, int r, int c);
bool vars_mat_put(int m, int r, int c, double v);
bool vars_vct_put(int m, int i, double v);

/* ---- Function memory y1-y20 (Graph&Table's list; f = 0..19) ---- */
/* The values are gt.h's: type GT_Y, GT_R, GT_PARAM, GT_X; rel indexes
   gt_rel_text (= > < >= <=, on y= and X= rows); style and colour as func_t */
enum { VF_Y, VF_R, VF_PARAM, VF_X, VF_EQ };      /* VF_EQ (CG100+): an equation in x and Y, typed whole */
typedef struct { uint8_t type, rel, style, colour, on; } vars_fnattr_t;
vars_fnattr_t vars_fn_attr(int f);              /* all 0 when empty */
void vars_set_fn_attr(int f, vars_fnattr_t a);  /* of a stored function */
bool vars_fn_empty(int f);
/* Stores a copy of e (and e2, the Yt of a parametric pair; else NULL). Both
   empty: the memory is cleared. false when out of memory. */
bool vars_set_fn(int f, vars_fnattr_t a, expr_t const *e, expr_t const *e2);
void vars_clear_fn(int f);
/* A new expression from the memory (part 0, or 1 = Yt), for editing or
   drawing; the caller m2_free()s it. NULL when empty. */
expr_t *vars_fn_expr(int f, int part);
/* The function as text: line form (Casio-coded, for menus: VARIABLE >
   Function) or the evaluator's ASCII (m2_to_ascii). "" when empty. */
void vars_fn_text(int f, int part, char *out, int size);
void vars_fn_ascii(int f, int part, char *out, int size);

/* ---- Expressions to bytes and back (the function memory's own format,
   also for apps that keep expressions in files) ---- */
int vars_pack_expr(expr_t const *e, uint8_t *out, int size);   /* bytes used, or -1 if it does not fit */
expr_t *vars_unpack_expr(uint8_t const *in, int size);         /* NULL if damaged */

/* ---- The VARIABLE key's menu (varmenu.c): Alpha, Function, Vector,
   Matrix, List; the chosen name is inserted at the cursor. draw_behind
   redraws the screen under the popup. */
void varmenu_run(cursor_t *c, void (*draw_behind)(void));
/* Statistics sets this: its OS frames dim the whole frame (popup_whole_frame)
   behind this popup too (2 pixels by the tab bar) */
extern bool varmenu_whole_frame;
/* A value as the Variable menu shows it in the Alpha list: at most 10
   characters, "x10" and the exponent as the OS's small glyphs (Casio-coded) */
void vars_value_text(double v, char *out, int size);
/* A list element or matrix entry in line form: at most 6 characters, the
   exponent after a small capital E */
void vars_element_text(double v, char *out, int size);

/* HIST1: Calculate's history as one packed record of CG100P.VAR (calc.c: hist_save / hist_load).
   vars_set_hist copies len bytes (NULL or 0: none); vars_hist returns what was loaded or set. */
void vars_set_hist(uint8_t const *d, uint32_t len);
uint8_t const *vars_hist(uint32_t *len);
