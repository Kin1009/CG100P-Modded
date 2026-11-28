/* CGOS: shared definitions. The real OS draws 384 x 216; the panel is
   396 x 224, so everything is drawn at an offset with a black border. */
#ifndef CGOS_H
#define CGOS_H

#include "cg.h"

/* System > CG100+ > Full Screen (CG100+ option, off by default): the OS draws
   384 x 216 in the middle of the 396 x 224 panel with a black band around
   it; with this on, every screen's edge pixels are carried out to the
   panel's edges at each update, so nothing moves but the band goes. */
extern bool os_full_screen;
/* Backlight Level in CG100+: 0 = the OS setting, else fine level 1..34 (lib/backlight.h) */
extern int os_backlight;
extern bool os_dimmed;      /* set by popup_dim() for the next os_present() */
void os_present(void);
#ifndef OS_PRESENT_IMPL
#define dupdate() os_present()
#endif

#define OS_W   384
#define OS_H   216
#define OS_X   ((DWIDTH - OS_W) / 2)
#define OS_Y   ((DHEIGHT - OS_H) / 2)
#define OS_WHITE 0xffff
#define OS_BLACK 0x0000

/* The 21 apps of the HOME screen, in the OS's order. */
#define APP_COUNT 21
extern char const *const app_names[APP_COUNT];

typedef enum { GO_HOME, GO_QUIT } os_next_t;

/* What the HOME screen asks main() to do */
#define HOME_EXIT      -2      /* leave CG100+, back to the add-in list */
#define HOME_ADDIN     1000    /* + n: start add-in n of MPM's list */

/* HOME screen. Returns the index of the app to open. */
int home_run(void);
/* The OS's list popup over the screen that behind() draws (without dupdate).
   Returns the item picked, or -1 (BACK). */
int popup_menu(char const *title, char const *const *items, int n, void (*behind)(void));
/* The general list popup: values right-aligned, chevrons, checks, toggles;
   scrolls past 5 items. sel = item selected at first. */
enum { POP_CHEVRON = 1, POP_CHECK = 2, POP_CHECK_ANY = 4, POP_TOGGLE_ON = 8, POP_TOGGLE_OFF = 16,
       POP_VALUE = 32,         /* an editable value: underlined; badges grey on it */
       POP_PILL = 64 };        /* a button row: popup_art draws it, no bar */
typedef struct { char const *label; char const *value; uint8_t flags; } popitem_t;
int popup_list(char const *title, popitem_t const *items, int n, int sel, void (*behind)(void));
void popup_dim(void);
/* A message in the error panel, one or two lines (l2 may be NULL); any key closes it */
void popup_message(char const *l1, char const *l2, void (*behind)(void));
struct expr;
/* The list popups' colour swatches: a label "\x03<n>Name" draws swatch n */
#define POPUP_COLOURS 7
extern uint16_t const popup_colours[POPUP_COLOURS];
void popup_swatch(int x, int y, uint16_t fill, uint16_t edge);   /* 28 x 17 */
/* popup_list with the whole frame (its cut panel's bottom edge breaks over a
   white graph) and the rule under the title; set by Distribution, measured
   there. Off for the other apps, which draw as before. */
extern bool popup_whole_frame;
/* popup_list ended because a key was typed on a POP_VALUE row: the key, else -1 */
extern int popup_typed;
/* the row that was lit when popup_list's last key picked one (a badge key
   picks another row without lighting it first) */
extern int popup_from;
/* popup_ask's title row: 45; Graph&Table's "Delete All?" was measured at 49 */
extern int popup_ask_title_y;
/* the popup as popup_list draws it, without showing it (to put a dialog over it) */
void popup_draw(char const *title, popitem_t const *items, int n, int sel, void (*behind)(void));
/* When set, popup_list calls it after each row: pictures a label cannot hold */
extern void (*popup_art)(int i, int y, bool sel);
/* For popups with their own rows (Distribution's Tail list) */
void popup_frame(int y, int h);
void popup_row(int y, bool sel, bool dotted, bool checked);
void popup_badge(int x, int y, int k, bool sel);
/* "Enter Value": popup_input with the title at the top of a taller panel */
bool popup_value(char const *title, struct expr *e, void (*behind)(void), int first);
/* A question ("Delete All?" OK / Cancel) in the smaller dialog */
int popup_ask(char const *title, char const *const *items, int n, void (*behind)(void));
/* Number entry dialog; e is edited in place (first: a key already typed, or -1); true on EXE */
struct expr;
bool popup_input(char const *label, struct expr *e, void (*behind)(void), int first);
/* Calculate */
os_next_t calc_run(void);
/* Settings saved by Calculate's Settings menu (CG100P.CFG): read at start-up */
void calc_load_settings(void);
/* System (System Manager + the CG100+ page) */
os_next_t sys_run(void);
/* Graph&Table */
os_next_t gt_run(void);
/* Equation */
os_next_t eq_run(void);
/* Distribution */
os_next_t dist_run(void);
/* An app that is not built yet. */
os_next_t app_placeholder(int app);

#endif
