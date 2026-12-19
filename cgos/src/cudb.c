/* CG100+ (V1DB): Database > My files: people's own notes, formula sheets,
   tables, pictures and PDFs from \\fls0\CUDB\ (docs/cudb.md, cudb.h).

   - The list: "My files" in blue, one row of 24 px per entry (an icon by its type,
     the title), the lit row a black bar, a scrollbar past 7 rows. OK/EXE/RIGHT
     opens it, BACK goes back to Database's menu. A letter key (as the OS's own
     alphabetical lists: X is A ...) or TOOLS > Search asks for a word: only the
     titles holding it are listed ("My files: WORD"); BACK shows them all again.
     TOOLS > Delete asks "Delete?" and takes the file and its line out of INDEX.TXT.
   - The viewers: the status bar holds the title; UP/DOWN scroll, LEFT/RIGHT or
     PGUP/PGDOWN a page, BACK returns to the list.
     note/sheet: Markdown lines (cudb_md_kind), bold, sheets' maths drawn in 2D.
     table: the headings stay at the top, a cell is lit; TOOLS > Send to List.
     image: fitted to the screen; + zooms in (1:1, 2x, 3x, 4x), - out; arrows move.
     pdf: fitted to the width; the pages follow each other; NEXTTAB/PREVTAB a page.
   Nothing here trusts a file: the readers check every length (cudb_parse.c) and
   whatever cannot be shown says what is wrong in a message. */
#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "vars.h"
#include "theme.h"
#include "cudb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern bopti_image_t img_sys_status;
void db_status(char const *text);           /* database.c: the status bar with text */

#define BLUE    0x001f
#define GREY    0x8410
#define LIGHT   0xce79
#define TOP     23                          /* the first row under the status bar (frame) */
#define VIEW_H  (FR_H - TOP)                /* rows a viewer has */
#define VIEW_W  FR_W

static int pxx(int x) { return FR_X + x; }
static int pxy(int y) { return FR_Y + y; }
static void fill(int x0, int y0, int x1, int y1, uint16_t c) { drect(pxx(x0), pxy(y0), pxx(x1), pxy(y1), c); }

/* a message in the OS's error panel over what is on the screen; any key closes it */
static void say(char const *l1, char const *l2) { popup_message(l1, l2, NULL); }

//--- Files ---------------------------------------------------------------------------

static char *load(char const *name, int max, int *n, int *whole)
{
    char path[32];
    snprintf(path, sizeof path, "CUDB\\%s", name);
    int size = file_size(path);
    if(whole) *whole = size;
    if(size < 0) return NULL;
    int want = size < max ? size : max;
    char *b = malloc(want + 1);
    if(!b) return NULL;
    int got = want ? file_read_part(path, 0, b, want) : 0;
    if(got < 0) got = 0;
    b[got] = 0;
    *n = got;
    return b;
}

//--- The list ------------------------------------------------------------------------

static cudb_entry_t *ent;
static int nent, version_state;            /* version_state: count, or CUDB_NOT_INDEX / CUDB_NEWER */
static int *shown, nshown;
static char word[16];                       /* the search, Casio text ("" none) */
static int sel, top;
static bool go_home;
#define ROWS 7

static void read_index(void)
{
    nent = 0;
    int n = 0;
    char *b = load("INDEX.TXT", CUDB_INDEX_MAX, &n, NULL);
    if(!b) { version_state = 0; return; }
    int r = cudb_index_parse(b, n, ent, CUDB_MAX);
    free(b);
    version_state = r;
    nent = r > 0 ? r : 0;
}

static void filter(void)
{
    nshown = 0;
    for(int i = 0; i < nent; i++) if(cudb_match(ent[i].title, word)) shown[nshown++] = i;
    if(sel >= nshown) sel = nshown - 1;
    if(sel < 0) sel = 0;
}

/* the type icons: 16 x 16, drawn (no OS art for them); "." white, "#" black, "b" blue, "o" orange */
static char const *const icon_art[5][16] = {
    { "  ##########    ", "  #.......#.#   ", "  #.......#..#  ", "  #.......####  ", "  #.bbbbb....#  ",
      "  #.........#   ", "  #.bbbbbbb.#   ", "  #.........#   ", "  #.bbbbbb..#   ", "  #.........#   ",
      "  #.bbbbbbb.#   ", "  #.........#   ", "  #.bbbbb...#   ", "  #.........#   ", "  ###########   ", "                " },
    { "  ##########    ", "  #.......#.#   ", "  #.......#..#  ", "  #.......####  ", "  #.bb.......#  ",
      "  #b..b.......# ", "  #.bb..b.b...# ", "  #.....bb....# ", "  #.....bb....# ", "  #....b..b...# ",
      "  #.bbbbbbbb..# ", "  #..........# ", "  #.....b....# ", "  #...bbbbb..# ", "  ############  ", "                " },
    { "################", "#bbbbbbbbbbbbbb#", "#bbbbbbbbbbbbbb#", "################", "#....#....#....#",
      "#....#....#....#", "################", "#....#....#....#", "#....#....#....#", "################",
      "#....#....#....#", "#....#....#....#", "################", "                ", "                ", "                " },
    { "################", "#..............#", "#..oo..........#", "#..oo......b...#", "#.........bbb..#",
      "#........bbbbb.#", "#...b...bbbbbb.#", "#..bbb.bbbbbbb.#", "#.bbbbbbbbbbbb.#", "#bbbbbbbbbbbbbb#",
      "################", "                ", "                ", "                ", "                ", "                " },
    { "  ##########    ", "  #.......#.#   ", "  #.......#..#  ", "  #.......####  ", "  #..........#  ",
      "  #.bbbbbbbb.#  ", "  #..........#  ", "  #.bbbbbb...#  ", "  #..........#  ", "  #ooooooooo.#  ",
      "  #ooooooooo.#  ", "  #ooooooooo.#  ", "  #..........#  ", "  #..........#  ", "  ############  ", "                " },
};

static void icon(int type, int x, int y, bool lit)
{
    if(type > CT_PDF) type = CT_NOTE;
    for(int r = 0; r < 16; r++) {
        char const *s = icon_art[type][r];
        for(int c = 0; c < 16 && s[c]; c++) {
            uint16_t col;
            switch(s[c]) {
            case '#': col = lit ? OS_WHITE : OS_BLACK; break;
            case '.': col = lit ? OS_BLACK : OS_WHITE; break;
            case 'b': col = lit ? 0x7d7f : BLUE; break;
            case 'o': col = 0xfb20; break;
            default: continue;
            }
            dpixel(pxx(x + c), pxy(y + r), col);
        }
    }
}

static void scrollbar(int n, int first, int vis, int y0, int h)
{
    if(n <= vis) return;
    int t = y0 + h * first / n, b = y0 + h * (first + vis) / n - 1, x = LIST_SB_X;
    /* (at least 8 rows long: a 999-row table's thumb is still seen) */
    if(b - t < 7) { t = y0 + (h - 8) * first / (n - vis); b = t + 7; }
    fill(x, t, x, b, OS_BLACK);
    fill(x - 1, t + 1, x - 1, b - 1, OS_BLACK);
    fill(x + 1, t + 1, x + 1, b - 1, OS_BLACK);
}

static void draw_list(void)
{
    os_clear();
    os_status(&img_sys_status);
    char t[48];
    if(word[0]) snprintf(t, sizeof t, "My files: %s", word);
    else snprintf(t, sizeof t, "My files");
    os_text(pxx(0), pxy(24), OSF_MATH, BLUE, t);
    if(version_state == CUDB_NEWER) {
        os_text(pxx(12), pxy(72), OSF_MENU, OS_BLACK, "These files need a newer CG100+.");
        return;
    }
    if(!nent) {
        os_text(pxx(12), pxy(64), OSF_MENU, OS_BLACK, version_state == CUDB_NOT_INDEX
                ? "CUDB\\INDEX.TXT is damaged." : "No files yet.");
        os_text(pxx(12), pxy(88), OSF_MENU, OS_BLACK, "Add notes, sheets, tables, pictures");
        os_text(pxx(12), pxy(106), OSF_MENU, OS_BLACK, "and PDFs with Casio Unlocked on a PC.");
        return;
    }
    if(!nshown) { os_text(pxx(12), pxy(72), OSF_MENU, OS_BLACK, "No title has this."); return; }
    if(sel < top) top = sel;
    if(sel >= top + ROWS) top = sel - ROWS + 1;
    for(int r = 0; r < ROWS && top + r < nshown; r++) {
        int i = shown[top + r], y = 48 + 24 * r;
        bool lit = top + r == sel;
        if(lit) {
            fill(0, y, list_end(nshown > ROWS), y + 23, OS_BLACK);         /* V101FIX */
            theme_sel_rect(pxx(0), pxy(y), pxx(list_end(nshown > ROWS)), pxy(y + 23));
        }
        icon(ent[i].type, 4, y + 4, lit);
        os_text(pxx(28), pxy(y + 3), OSF_MENU, lit ? OS_WHITE : OS_BLACK, ent[i].title);
    }
    scrollbar(nshown, top, ROWS, 48, 168 + FR_DB);
}

static void redraw_list(void) { draw_list(); }

static char key_letter(int k)
{
    static int const keys[26] = { K_XTT, K_FRAC, K_SQRT, K_POW, K_SQUARE, K_EXP, K_COMMA, K_SIN, K_COS,
        K_TAN, K_LPAR, K_RPAR, K_7, K_8, K_9, K_4, K_5, K_6, K_MUL, K_DIV, K_1, K_2, K_3, K_PLUS, K_MINUS, K_0 };
    for(int i = 0; i < 26; i++) if(keys[i] == k) return (char)('A' + i);
    return 0;
}

static void search(char first)
{
    char w[16] = { 0 };
    if(first) w[0] = first;
    /* (popup_filename starts empty: a first letter is typed for it) */
    if(!popup_filename("Search:", w, 12, redraw_list)) return;
    snprintf(word, sizeof word, "%s", w);
    sel = top = 0;
    filter();
}

static bool delete_entry(cudb_entry_t const *e)
{
    int n = 0;
    char *b = load("INDEX.TXT", CUDB_INDEX_MAX, &n, NULL);
    if(!b) return false;
    char *out = malloc(n + 1);
    if(!out) { free(b); return false; }
    int m = cudb_index_drop(b, n, e->line, out);
    file_write_exact("CUDB\\INDEX.TXT", out, m);
    free(out);
    free(b);
    char path[32];
    snprintf(path, sizeof path, "CUDB\\%s", e->file);
    /* the file goes unless another entry names it too */
    int uses = 0;
    for(int i = 0; i < nent; i++) if(!strcmp(ent[i].file, e->file)) uses++;
    if(uses <= 1) file_delete(path);
    return true;
}

static void tools(void)
{
    static char const *const t[2] = { "Search", "Delete" };
    popitem_t it[2] = { { t[0], NULL, 0 }, { t[1], NULL, 0 } };
    int r = popup_list("Tools", it, nshown ? 2 : 1, 0, redraw_list);
    if(r == 0) search(0);
    if(r == 1 && nshown) {
        static char const *const ok[2] = { "OK", "Cancel" };
        if(popup_ask("Delete?", ok, 2, redraw_list) == 0) {
            delete_entry(&ent[shown[sel]]);
            read_index();
            filter();
        }
    }
}

static void view(cudb_entry_t const *e);

/* true: HOME was pressed (go to HOME) */
bool cudb_run(void)
{
    key_wait_release();
    go_home = false;
    ent = malloc(CUDB_MAX * sizeof *ent);
    shown = malloc(CUDB_MAX * sizeof *shown);
    if(!ent || !shown) { free(ent); free(shown); ent = NULL; shown = NULL; return false; }
    word[0] = 0;
    sel = top = 0;
    read_index();
    filter();
    while(1) {
        draw_list();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { go_home = true; break; }
        if(k == K_BACK) {
            if(word[0]) { word[0] = 0; filter(); continue; }
            break;
        }
        if(k == K_UP && nshown) sel = (sel + nshown - 1) % nshown;
        if(k == K_DOWN && nshown) sel = (sel + 1) % nshown;
        if((k == K_OK || k == K_EXE || k == K_RIGHT) && nshown) {
            view(&ent[shown[sel]]);
            if(go_home) break;
        }
        if(k == K_TOOLS && nent) tools();
        char c = key_letter(k);
        if(c && nent) search(c);
    }
    free(ent);
    free(shown);
    ent = NULL;
    shown = NULL;
    return go_home;
}

//--- Viewers: shared -----------------------------------------------------------------

static char const *vtitle;
static void status_title(char const *more)
{
    char t[96];
    if(more && more[0]) snprintf(t, sizeof t, "%s  %s", vtitle, more);
    else snprintf(t, sizeof t, "%s", vtitle);
    db_status(t);
}

static int view_key(void)
{
    int k = key_wait();
    if(k == K_HOME) go_home = true;
    return k;
}

//--- note / sheet --------------------------------------------------------------------

typedef struct { int32_t at; int16_t len; uint8_t kind; uint8_t font; int16_t w; int16_t math; } atom_t;
enum { F_TEXT, F_BOLD, F_MATH };
typedef struct { int32_t a0; int16_t na; uint8_t kind; uint8_t first; int16_t h; int32_t y; } vrow_t;

static char *nb;                    /* the text */
static int nn;
static atom_t *atoms;
static int natoms, cap_atoms;
static vrow_t *vrows;
static int nvrows, cap_vrows;
static expr_t **maths;
static int nmaths, cap_maths;

static bool grow(void **p, int *cap, int n, int size)
{
    if(n < *cap) return true;
    int c = *cap ? *cap * 2 : 256;
    void *q = realloc(*p, (size_t)c * size);
    if(!q) return false;
    *p = q;
    *cap = c;
    return true;
}

/* bold: the menu font drawn twice, a pixel apart (OSF_BOLD has no space or brackets) */
static int text_w(char const *casio, int font)
{
    return os_text_width(OSF_MENU, casio) + (font == F_BOLD);
}
static void text_bold(int x, int y, uint16_t col, char const *s)
{
    os_text(x, y, OSF_MENU, col, s);
    os_text(x + 1, y, OSF_MENU, col, s);
}

/* the Casio text of bytes [at, at+len) of the note */
static void casio_of(int at, int len, char *out, int size)
{
    cudb_text(nb + at, len, out, size);
}

static int indent_of(int kind) { return kind == ML_BULLET ? 20 : kind == ML_QUOTE ? 14 : kind == ML_NUMBER ? 4 : 4; }
static int row_h(int kind) { return kind == ML_H1 ? 24 : kind == ML_H2 ? 22 : kind == ML_GAP ? 8 : kind == ML_RULE ? 10 : 20; }

static bool add_row(int a0, int na, int kind, bool first, int h)
{
    if(!grow((void **)&vrows, &cap_vrows, nvrows, sizeof *vrows)) return false;
    vrow_t *r = &vrows[nvrows];
    r->a0 = a0; r->na = (int16_t)na; r->kind = (uint8_t)kind; r->first = first; r->h = (int16_t)h;
    r->y = nvrows ? vrows[nvrows - 1].y + vrows[nvrows - 1].h : 0;
    nvrows++;
    return true;
}

static bool add_atom(int at, int len, int font, int w, int math)
{
    if(!grow((void **)&atoms, &cap_atoms, natoms, sizeof *atoms)) return false;
    atoms[natoms++] = (atom_t){ at, (int16_t)len, 0, (uint8_t)font, (int16_t)w, (int16_t)math };
    return true;
}

/* one source line's atoms: words (a word with the spaces after it) and maths */
static void line_atoms(int at, int n, bool sheet, int kind)
{
    cudb_run_t runs[64];
    int nr = cudb_runs(nb + at, n, sheet, runs, 64);
    bool heading = kind == ML_H1 || kind == ML_H2;
    for(int r = 0; r < nr; r++) {
        int s = at + runs[r].at, e = s + runs[r].len;
        if(runs[r].kind == RUN_MATH) {
            expr_t *x = runs[r].len <= CUDB_MATH_MAX ? cudb_math(nb + s, runs[r].len) : NULL;
            if(x && grow((void **)&maths, &cap_maths, nmaths, sizeof *maths)) {
                int w, up, down;
                m2_measure(x, &w, &up, &down);
                maths[nmaths] = x;
                add_atom(s, runs[r].len, F_MATH, (int16_t)(w + 4), nmaths++);
                continue;
            }
            if(x) m2_free(x);
            s--, e++;                       /* not maths: the text, dollars and all */
        }
        int font = runs[r].kind == RUN_BOLD || heading ? F_BOLD : F_TEXT;
        while(s < e) {
            int w0 = s;
            while(s < e && nb[s] != ' ') s++;
            while(s < e && nb[s] == ' ') s++;
            char t[160];
            casio_of(w0, s - w0, t, sizeof t);
            add_atom(w0, s - w0, font, text_w(t, font), -1);
        }
    }
}

static void note_free(void)
{
    for(int i = 0; i < nmaths; i++) m2_free(maths[i]);
    free(maths); free(atoms); free(vrows); free(nb);
    maths = NULL; atoms = NULL; vrows = NULL; nb = NULL;
    nmaths = natoms = nvrows = cap_maths = cap_atoms = cap_vrows = 0;
}

/* lay out the whole text: atoms, then rows of at most the width */
static bool note_layout(bool sheet, bool cut)
{
    int at = 0;
    int width = VIEW_W - 10;
    while(at <= nn) {
        int e = at;
        while(e < nn && nb[e] != '\n' && nb[e] != '\r') e++;
        int body, kind = cudb_md_kind(nb + at, e - at, sheet, &body);
        if(kind == ML_GAP || kind == ML_RULE) { if(!add_row(natoms, 0, kind, true, row_h(kind))) return false; }
        else if(kind == ML_MATH) {
            int a0 = natoms, end = e;
            while(end > at && nb[end - 1] != '$') end--;
            int s = at + body, len = end - 2 - s;
            expr_t *x = len > 0 && len <= CUDB_MATH_MAX ? cudb_math(nb + s, len) : NULL;
            if(x && grow((void **)&maths, &cap_maths, nmaths, sizeof *maths)) {
                int w, up, down;
                m2_measure(x, &w, &up, &down);
                maths[nmaths] = x;
                add_atom(s, len, F_MATH, w, nmaths++);
                if(!add_row(a0, 1, ML_MATH, true, up + down + 6)) return false;
            }
            else {
                if(x) m2_free(x);
                kind = ML_TEXT;
                body = 0;
                goto text;
            }
        }
        else {
text:;
            int a0 = natoms;
            line_atoms(at + body, e - at - body, sheet, kind);
            int indent = indent_of(kind), x = indent, start = a0, h = row_h(kind);
            bool first = true;
            if(natoms == a0) { if(!add_row(a0, 0, kind, true, h)) return false; }
            for(int i = a0; i < natoms; i++) {
                int w = atoms[i].w;
                if(atoms[i].font == F_MATH) {
                    int ww, up, down;
                    m2_measure(maths[atoms[i].math], &ww, &up, &down);
                    if(up + down + 2 > h) h = up + down + 2;
                }
                if(x + w > width && i > start) {
                    if(!add_row(start, i - start, kind, first, h)) return false;
                    first = false;
                    start = i;
                    x = indent;
                    h = row_h(kind);
                }
                x += w;
            }
            if(natoms > start) { if(!add_row(start, natoms - start, kind, first, h)) return false; }
        }
        if(e >= nn) break;
        at = e + (e + 1 < nn && nb[e] == '\r' && nb[e + 1] == '\n' ? 2 : 1);
        if(nvrows > 20000) break;
    }
    if(cut) {
        static char const note[] = "(cut: over 64 KB)";
        (void)note;
        add_row(natoms, 0, ML_GAP, true, 20);
    }
    return true;
}

static void draw_note(int scroll, bool cut)
{
    os_clear();
    status_title(NULL);
    int width = VIEW_W - 10;
    /* the first row on screen */
    int lo = 0, hi = nvrows - 1;
    while(lo < hi) { int m = (lo + hi + 1) / 2; if(vrows[m].y <= scroll) lo = m; else hi = m - 1; }
    m2_clip(pxy(TOP), pxy(FR_H - 1));
    for(int r = lo; r < nvrows; r++) {
        vrow_t const *v = &vrows[r];
        int y = TOP + v->y - scroll;
        if(y >= FR_H) break;
        if(y + v->h <= TOP) continue;
        int x = indent_of(v->kind);
        if(v->kind == ML_RULE) { if(y + 5 >= TOP) fill(4, y + 5, width, y + 5, GREY); continue; }
        if(v->kind == ML_QUOTE) fill(4, y < TOP ? TOP : y, 5, y + v->h - 1, LIGHT);
        if(v->kind == ML_BULLET && v->first && y + 8 >= TOP) fill(8, y + 8, 11, y + 11, OS_BLACK);
        if(v->kind == ML_MATH && v->na == 1) {
            atom_t const *a = &atoms[v->a0];
            int w, up, down;
            m2_measure(maths[a->math], &w, &up, &down);
            m2_draw(maths[a->math], (VIEW_W - w) / 2, y + 3 + up, NULL);
            continue;
        }
        /* the row's baseline for maths: as tall as its tallest */
        int up_max = 0;
        for(int i = 0; i < v->na; i++) {
            atom_t const *a = &atoms[v->a0 + i];
            if(a->font == F_MATH) { int w, up, down; m2_measure(maths[a->math], &w, &up, &down); if(up > up_max) up_max = up; }
        }
        int ty = y + (up_max > 0 ? up_max + 3 : 1);
        for(int i = 0; i < v->na; i++) {
            atom_t const *a = &atoms[v->a0 + i];
            if(a->font == F_MATH) {
                m2_draw(maths[a->math], x + 2, ty, NULL);
                x += a->w;
                continue;
            }
            if(ty < TOP) { x += a->w; continue; }
            char t[160];
            casio_of(a->at, a->len, t, sizeof t);
            uint16_t col = v->kind == ML_H1 ? BLUE : OS_BLACK;
            /* a word wider than the screen: cut where it must */
            int yy = pxy(ty + (up_max > 0 ? 3 : 0));
            if(a->font == F_BOLD) text_bold(pxx(x), yy, col, t);
            else os_text(pxx(x), yy, OSF_MENU, col, t);
            x += a->w;
        }
    }
    if(cut && nvrows) {
        int y = TOP + vrows[nvrows - 1].y - scroll;
        if(y >= TOP && y < FR_H) os_text(pxx(4), pxy(y + 1), OSF_MENU, GREY, "(cut: over 64 KB)");
    }
    m2_clip(0, DHEIGHT - 1);
    int total = nvrows ? vrows[nvrows - 1].y + vrows[nvrows - 1].h : 0;
    if(total > VIEW_H) scrollbar(total, scroll, VIEW_H, TOP + 2, VIEW_H - 4);
}

static void view_note(cudb_entry_t const *e)
{
    int whole;
    nb = load(e->file, CUDB_NOTE_MAX, &nn, &whole);
    if(!nb) { say("File missing", NULL); return; }
    bool cut = whole > CUDB_NOTE_MAX;
    if(!note_layout(e->type == CT_SHEET, cut)) { note_free(); say("Not enough memory", NULL); return; }
    int scroll = 0, total = nvrows ? vrows[nvrows - 1].y + vrows[nvrows - 1].h : 0;
    int maxs = total > VIEW_H ? total - VIEW_H : 0;
    while(1) {
        draw_note(scroll, cut);
        dupdate();
        int k = view_key();
        if(k == K_HOME || k == K_BACK || k == K_AC) break;
        if(k == K_DOWN) scroll += 20;
        if(k == K_UP) scroll -= 20;
        if(k == K_RIGHT || k == K_PGDOWN) scroll += VIEW_H - 20;
        if(k == K_LEFT || k == K_PGUP) scroll -= VIEW_H - 20;
        if(scroll > maxs) scroll = maxs;
        if(scroll < 0) scroll = 0;
    }
    note_free();
}

//--- table ---------------------------------------------------------------------------

#define CELL_W  (CUDB_CELL * 8 + 10)        /* the widest a column gets */

static void cell_text(char const *b, int n, cudb_csv_t const *t, int r, int c, char *out, int size)
{
    char raw[CUDB_CELL * 4 + 8];
    cudb_csv_cell(b, n, t, r, c, raw, sizeof raw);
    char tmp[CUDB_CELL * 2 + 8];
    cudb_text(raw, (int)strlen(raw), tmp, sizeof tmp);
    /* at most CUDB_CELL characters */
    int k = 0, i = 0;
    while(tmp[i] && k < CUDB_CELL) { i += cudb_char_len(tmp + i); k++; }
    if(i >= size) i = size - 1;
    memcpy(out, tmp, i);
    out[i] = 0;
}

static bool send_column(char const *b, int n, cudb_csv_t const *t, int c)
{
    static char const *const lists[6] = { "List 1", "List 2", "List 3", "List 4", "List 5", "List 6" };
    popitem_t it[6];
    for(int i = 0; i < 6; i++) it[i] = (popitem_t){ lists[i], NULL, 0 };
    int l = popup_list("Send to List", it, 6, 0, NULL);
    if(l < 0) return false;
    int rows = t->rows - 1;
    double *v = malloc(sizeof *v * (rows > 0 ? rows : 1));
    if(!v) return false;
    int m = 0;
    for(int r = 1; r < t->rows; r++) {
        char raw[64];
        cudb_csv_cell(b, n, t, r, c, raw, sizeof raw);
        double x;
        if(!raw[0] && r == t->rows - 1) break;
        if(!cudb_number(raw, &x)) {
            char l2[32];
            snprintf(l2, sizeof l2, "in row %d", r + 1);
            say("Not a number", l2);
            free(v);
            return false;
        }
        v[m++] = x;
    }
    vars_list_store(l, v, m);
    vars_touch();
    free(v);
    char l1[32];
    snprintf(l1, sizeof l1, "%d numbers", m);
    popup_complete("Complete!", NULL);
    (void)l1;
    return true;
}

static void view_table(cudb_entry_t const *e)
{
    int n, whole;
    char *b = load(e->file, CUDB_CSV_MAX, &n, &whole);
    if(!b) { say("File missing", NULL); return; }
    cudb_csv_t t;
    if(!cudb_csv_scan(b, n, &t)) { free(b); say("File damaged", "no rows"); return; }
    if(whole > CUDB_CSV_MAX) t.cut = true;
    /* column widths from the cells (at most CUDB_CELL characters) */
    int w[CUDB_COLS];
    for(int c = 0; c < t.cols; c++) {
        w[c] = 30;
        int longest = 0;
        for(int r = 0; r < t.rows; r++) {
            char s[CUDB_CELL * 2 + 8];
            cell_text(b, n, &t, r, c, s, sizeof s);
            /* (every row: a long number far down must fit too; only the longest are measured) */
            int len = (int)strlen(s);
            if(len + 2 < longest) continue;
            if(len > longest) longest = len;
            int k = os_text_width(OSF_MENU, s) + 10 + !r;
            if(k > w[c]) w[c] = k;
        }
        if(w[c] > CELL_W) w[c] = CELL_W;
    }
    int cr = 1 < t.rows ? 1 : 0, cc = 0, r0 = 1, c0 = 0;
    int vis = (VIEW_H - 22) / 20;
    while(1) {
        if(cr < r0) r0 = cr;
        if(cr >= r0 + vis) r0 = cr - vis + 1;
        if(r0 < 1) r0 = 1;
        if(cc < c0) c0 = cc;
        while(1) {             /* the lit column on the screen */
            int x = 0;
            for(int c = c0; c <= cc; c++) x += w[c];
            if(x <= VIEW_W - 6 || c0 == cc) break;
            c0++;
        }
        os_clear();
        char more[24];
        snprintf(more, sizeof more, t.cut ? "(cut)" : "");
        status_title(more);
        int x = 0;
        for(int c = c0; c < t.cols && x < VIEW_W; c++) {
            char s[CUDB_CELL * 2 + 8];
            /* the headings */
            fill(x, TOP, x + w[c] - 1, TOP + 21, LIGHT);
            cell_text(b, n, &t, 0, c, s, sizeof s);
            text_bold(pxx(x + 4), pxy(TOP + 2), OS_BLACK, s);
            for(int k = 0; k < vis && r0 + k < t.rows; k++) {
                int r = r0 + k, y = TOP + 22 + 20 * k;
                bool lit = r == cr && c == cc;
                if(lit) fill(x, y, x + w[c] - 1, y + 19, OS_BLACK);
                cell_text(b, n, &t, r, c, s, sizeof s);
                for(int m = (int)strlen(s); m > 0 && os_text_width(OSF_MENU, s) > w[c] - 8; ) s[--m] = 0;   /* (never over the next column) */
                double v;
                int tx = x + 4;
                if(cudb_number(s, &v)) tx = x + w[c] - 6 - os_text_width(OSF_MENU, s);
                os_text(pxx(tx), pxy(y + 1), OSF_MENU, lit ? OS_WHITE : OS_BLACK, s);
            }
            x += w[c];
            fill(x - 1, TOP, x - 1, FR_H - 1, LIGHT);
        }
        fill(0, TOP + 21, VIEW_W - 1, TOP + 21, GREY);
        if(t.rows - 1 > vis) scrollbar(t.rows - 1, r0 - 1, vis, TOP + 24, VIEW_H - 26);
        dupdate();
        int k = view_key();
        if(k == K_HOME || k == K_BACK || k == K_AC) break;
        if(k == K_DOWN && cr < t.rows - 1) cr++;
        if(k == K_UP && cr > 1) cr--;
        if(k == K_RIGHT && cc < t.cols - 1) cc++;
        if(k == K_LEFT && cc > 0) cc--;
        if(k == K_PGDOWN) { cr += vis; if(cr > t.rows - 1) cr = t.rows - 1; }
        if(k == K_PGUP) { cr -= vis; if(cr < 1) cr = 1; }
        if(cr < 1 && t.rows > 1) cr = 1;
        if(k == K_TOOLS && t.rows > 1) {
            popitem_t it[1] = { { "Send to List", NULL, 0 } };
            if(popup_list("Tools", it, 1, 0, NULL) == 0) send_column(b, n, &t, cc);
        }
    }
    cudb_csv_free(&t);
    free(b);
}

//--- pictures ------------------------------------------------------------------------

typedef struct {
    char path[32];
    uint32_t size;
    int pages;
    uint32_t *off;
} pic_t;

static bool page_load(pic_t *p, int k, cudb_page_t *pg, char *err, int esize)
{
    uint8_t h[8];
    if(k < 0 || k >= p->pages) return false;
    uint32_t at = p->off[k];
    if(at > p->size || file_read_part(p->path, at, h, 8) != 8) { snprintf(err, esize, "page %d outside the file", k + 1); return false; }
    char e2[48];
    if(!cudb_page_head(h, p->size - at, pg, e2, sizeof e2)) { snprintf(err, esize, "page %d: %s", k + 1, e2); return false; }
    uint32_t bytes = 4u * pg->h + pg->len;
    pg->data = malloc(bytes ? bytes : 1);
    if(!pg->data) { snprintf(err, esize, "not enough memory"); return false; }
    /* (read in pieces: the storage takes at most so much at once) */
    uint32_t got = 0;
    while(got < bytes) {
        int piece = bytes - got > 32768 ? 32768 : (int)(bytes - got);
        if(file_read_part(p->path, at + 8 + got, pg->data + got, piece) != piece) break;
        got += piece;
    }
    if(got != bytes) { free(pg->data); pg->data = NULL; snprintf(err, esize, "page %d cut short", k + 1); return false; }
    if(!cudb_page_check(pg, e2, sizeof e2)) { free(pg->data); pg->data = NULL; snprintf(err, esize, "page %d: %s", k + 1, e2); return false; }
    return true;
}

/* the page scaled by s/16 (16 = 1:1), its pixel (sx, sy) at the frame's (0, TOP) */
static uint16_t *page_row;         /* (heap: a row of the widest page) */
static void draw_page(cudb_page_t const *pg, int s16, int sx, int sy, int y0, int h)
{
    if(!page_row) page_row = malloc(2 * CUDB_PAGE_W);
    if(!page_row) return;
    uint16_t *row = page_row;
    int w = VIEW_W;
    uint16_t *vram = gint_vram;
    int last = -1;
    for(int y = 0; y < h; y++) {
        int py = (sy + y) * 16 / s16;
        uint16_t *d = vram + DWIDTH * (FR_Y + y0 + y) + FR_X;
        if(py < 0 || py >= pg->h) { for(int x = 0; x < w; x++) d[x] = 0xc618; continue; }
        if(py != last) {
            int x0 = sx * 16 / s16;
            if(x0 < 0) x0 = 0;
            int x1 = (sx + w) * 16 / s16 + 1;
            if(x1 > pg->w) x1 = pg->w;
            if(x0 < x1) cudb_row(pg, py, 0, x1, row);
            last = py;
        }
        for(int x = 0; x < w; x++) {
            int px = (sx + x) * 16 / s16;
            d[x] = px >= 0 && px < pg->w ? row[px] : 0xc618;
        }
    }
}

static void view_pic(cudb_entry_t const *e)
{
    pic_t p;
    memset(&p, 0, sizeof p);
    snprintf(p.path, sizeof p.path, "CUDB\\%s", e->file);
    int size = file_size(p.path);
    if(size < 0) { say("File missing", NULL); return; }
    p.size = (uint32_t)size;
    uint8_t h[8];
    char err[64] = "";
    if(file_read_part(p.path, 0, h, 8) != 8) { say("File damaged", "not a picture file"); return; }
    p.pages = cudb_cui_pages(h, 8, p.size, err, sizeof err);
    if(p.pages < 0) { say("File damaged", err); return; }
    uint8_t *tb = malloc(4 * p.pages);
    p.off = malloc(sizeof *p.off * p.pages);
    if(!tb || !p.off || file_read_part(p.path, 8, tb, 4 * p.pages) != 4 * p.pages) {
        free(tb); free(p.off); say("File damaged", "page table cut short"); return;
    }
    for(int i = 0; i < p.pages; i++) p.off[i] = (uint32_t)tb[4 * i] << 24 | tb[4 * i + 1] << 16 | tb[4 * i + 2] << 8 | tb[4 * i + 3];
    free(tb);
    bool pdf = e->type == CT_PDF;
    int k = 0, zoom = 0, sx = 0, sy = 0;   /* zoom 0: fitted; 1-4: 1:1 .. 4x */
    cudb_page_t pg = { 0 };
    bool loaded = false;
    while(1) {
        if(!loaded) {
            free(pg.data);
            pg.data = NULL;
            if(!page_load(&p, k, &pg, err, sizeof err)) { say("File damaged", err); break; }
            loaded = true;
        }
        /* the scale, in 16ths */
        int fit = pdf ? VIEW_W * 16 / pg.w : (VIEW_W * 16 / pg.w < VIEW_H * 16 / pg.h ? VIEW_W * 16 / pg.w : VIEW_H * 16 / pg.h);
        if(fit < 1) fit = 1;
        if(!pdf && fit > 16 * 4) fit = 64;
        int s16 = zoom ? 16 * zoom : fit;
        int pw = pg.w * s16 / 16, ph = pg.h * s16 / 16;
        int maxx = pw > VIEW_W ? pw - VIEW_W : 0, maxy = ph > VIEW_H ? ph - VIEW_H : 0;
        if(sx > maxx) sx = maxx;
        if(sy > maxy) sy = maxy;
        if(sx < 0) sx = 0;
        if(sy < 0) sy = 0;
        /* centred when smaller than the screen */
        int ox = pw < VIEW_W ? -(VIEW_W - pw) / 2 : sx, oy = ph < VIEW_H ? -(VIEW_H - ph) / 2 : sy;
        os_clear();
        char more[40];
        if(pdf) snprintf(more, sizeof more, "%d/%d", k + 1, p.pages);
        else if(zoom) snprintf(more, sizeof more, "x%d", zoom);
        else more[0] = 0;
        status_title(more);
        draw_page(&pg, s16, ox, oy, TOP, VIEW_H);
        if(ph > VIEW_H) scrollbar(ph, sy, VIEW_H, TOP + 2, VIEW_H - 4);
        dupdate();
        int key = view_key();
        if(key == K_HOME || key == K_BACK || key == K_AC) break;
        int step = VIEW_H / 4;
        if(key == K_PLUS && zoom < 4) {
            /* zoom round the middle of the screen */
            int cx = (ox + VIEW_W / 2) * 16 / s16, cy = (oy + VIEW_H / 2) * 16 / s16;
            zoom = zoom ? zoom + 1 : (fit >= 16 ? fit / 16 + 1 : 1);
            if(zoom > 4) zoom = 4;
            sx = cx * zoom - VIEW_W / 2;
            sy = cy * zoom - VIEW_H / 2;
        }
        else if(key == K_MINUS && zoom) {
            int cx = (ox + VIEW_W / 2) * 16 / s16, cy = (oy + VIEW_H / 2) * 16 / s16;
            zoom--;
            if(zoom && 16 * zoom <= fit) zoom = 0;
            int s = zoom ? 16 * zoom : fit;
            sx = cx * s / 16 - VIEW_W / 2;
            sy = cy * s / 16 - VIEW_H / 2;
        }
        else if(key == K_DOWN) {
            if(sy < maxy) sy += step;
            else if(pdf && k + 1 < p.pages) { k++; loaded = false; sy = 0; }
        }
        else if(key == K_UP) {
            if(sy > 0) sy -= step;
            else if(pdf && k > 0) { k--; loaded = false; sy = 1 << 20; }
        }
        else if(key == K_RIGHT) { if(sx < maxx) sx += VIEW_W / 4; else if(pdf && k + 1 < p.pages) { k++; loaded = false; sy = 0; } }
        else if(key == K_LEFT) { if(sx > 0) sx -= VIEW_W / 4; else if(pdf && k > 0) { k--; loaded = false; sy = 0; } }
        else if((key == K_NEXTTAB || key == K_PGDOWN) && pdf && k + 1 < p.pages) { k++; loaded = false; sy = 0; }
        else if((key == K_PREVTAB || key == K_PGUP) && pdf && k > 0) { k--; loaded = false; sy = 0; }
        else if(key == K_PGDOWN) sy += VIEW_H - 20;
        else if(key == K_PGUP) sy -= VIEW_H - 20;
    }
    free(pg.data);
    free(p.off);
    free(page_row);
    page_row = NULL;
}

static void view(cudb_entry_t const *e)
{
    vtitle = e->title;
    switch(e->type) {
    case CT_NOTE:
    case CT_SHEET: view_note(e); break;
    case CT_TABLE: view_table(e); break;
    case CT_IMAGE:
    case CT_PDF:   view_pic(e); break;
    default:       say("Needs a newer CG100+", NULL); break;
    }
    key_wait_release();
}

//--- Maths of a sheet ----------------------------------------------------------------

/* CG100+'s line form (docs/cudb.md) -> a 2D expression. Recursive descent over the
   text; templates are filled from expressions built apart (m2_insert_expr). */
typedef struct { char const *s, *e; int depth; bool bad; } mp_t;

static void skip(mp_t *p) { while(p->s < p->e && *p->s == ' ') p->s++; }
static bool at(mp_t *p, char const *w)
{
    int n = (int)strlen(w);
    return p->e - p->s >= n && !memcmp(p->s, w, n);
}

static expr_t *seq(mp_t *p, char stop);

static void put(expr_t *e, uint16_t code) { cursor_t c = { e, e->n }; m2_insert_char(&c, code); }
static void put_expr(expr_t *dst, expr_t const *src) { cursor_t c = { dst, dst->n }; m2_insert_expr(&c, src); }

/* a template of kind at the end of e, its slots filled from a..d (NULL: empty) */
static void put_tpl(expr_t *e, int kind, expr_t *a, expr_t *b, expr_t *c, expr_t *d)
{
    cursor_t cu = { e, e->n };
    int pos = e->n;
    m2_insert_template(&cu, kind);
    if(pos >= e->n) return;
    item_t *it = &e->it[pos];
    if(a && it->a) put_expr(it->a, a);
    if(b && it->b) put_expr(it->b, b);
    if(c && it->c) put_expr(it->c, c);
    if(d && it->d) put_expr(it->d, d);
}

/* the arguments of name( ... ) after the '(' : up to 4, separated by ',' */
static int args(mp_t *p, expr_t **out, int max)
{
    int n = 0;
    while(n < max) {
        out[n++] = seq(p, ',');
        if(p->bad) return n;
        skip(p);
        if(p->s < p->e && *p->s == ',') { p->s++; continue; }
        break;
    }
    if(p->s < p->e && *p->s == ')') p->s++;
    else p->bad = true;
    return n;
}

static void free_all(expr_t **v, int n) { for(int i = 0; i < n; i++) if(v[i]) m2_free(v[i]); }

/* one operand into e: a number, a name, a function, a bracket; returns false at none */
static bool operand(mp_t *p, expr_t *e, bool *group)
{
    skip(p);
    *group = false;
    if(p->s >= p->e) return false;
    char c = *p->s;
    if(c >= '0' && c <= '9') {
        while(p->s < p->e && ((*p->s >= '0' && *p->s <= '9') || *p->s == '.')) put(e, (uint8_t)*p->s++);
        return true;
    }
    if(c == '(') {
        p->s++;
        expr_t *in = seq(p, ')');
        if(p->bad || p->s >= p->e || *p->s != ')') { if(in) m2_free(in); p->bad = true; return false; }
        p->s++;
        put(e, '(');
        put_expr(e, in);
        put(e, ')');
        m2_free(in);
        *group = true;
        return true;
    }
    static struct { char const *name; int tok; } const fns[] = {
        { "asin(", TOK_ASIN }, { "acos(", TOK_ACOS }, { "atan(", TOK_ATAN }, { "sin(", TOK_SIN }, { "cos(", TOK_COS },
        { "tan(", TOK_TAN }, { "ln(", TOK_LN },
    };
    for(unsigned i = 0; i < sizeof fns / sizeof *fns; i++) if(at(p, fns[i].name)) {
        p->s += strlen(fns[i].name);
        expr_t *in = seq(p, ')');
        if(p->bad || p->s >= p->e || *p->s != ')') { if(in) m2_free(in); p->bad = true; return false; }
        p->s++;
        put(e, (uint16_t)fns[i].tok);
        put_expr(e, in);
        put(e, ')');
        m2_free(in);
        return true;
    }
    static struct { char const *name; int kind, n; } const tpls[] = {
        { "sqrt(", IT_SQRT, 1 }, { "root(", IT_NROOT, 2 }, { "abs(", IT_ABS, 1 }, { "log(", IT_LOGB, 2 },
        { "int(", IT_INTEG, 3 }, { "sum(", IT_SUM, 4 },
    };
    for(unsigned i = 0; i < sizeof tpls / sizeof *tpls; i++) if(at(p, tpls[i].name)) {
        p->s += strlen(tpls[i].name);
        expr_t *v[4] = { 0 };
        int n = args(p, v, 4);
        if(p->bad) { free_all(v, n); return false; }
        int kind = tpls[i].kind;
        if(kind == IT_LOGB && n == 1) {            /* log(x): the token */
            put(e, TOK_LOG);
            put_expr(e, v[0]);
            put(e, ')');
        }
        else if(n != tpls[i].n) { free_all(v, n); p->bad = true; return false; }
        else put_tpl(e, kind, v[0], v[1], v[2], v[3]);
        free_all(v, n);
        return true;
    }
    if(at(p, "pi")) { p->s += 2; put(e, 0xE64F); return true; }
    if(at(p, "theta")) { p->s += 5; put(e, 0xE647); return true; }
    if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
        p->s++;
        put(e, c == 'x' ? 0x90 : (uint8_t)c);
        return true;
    }
    return false;
}

/* a run of operands with no operator between them (2x, 3sin(x)), each with its ^ */
static expr_t *term(mp_t *p)
{
    expr_t *t = m2_new(NULL, 0, false);
    if(!t) { p->bad = true; return NULL; }
    while(!p->bad) {
        char const *back = p->s;
        expr_t *f = m2_new(NULL, 0, false);
        bool group;
        if(!f || !operand(p, f, &group)) { if(f) m2_free(f); p->s = back; break; }
        skip(p);
        while(p->s < p->e && *p->s == '^') {
            p->s++;
            expr_t *x = m2_new(NULL, 0, false);
            bool g2;
            if(!x || !operand(p, x, &g2)) { if(x) m2_free(x); p->bad = true; break; }
            if(g2 && x->n >= 2) {                      /* (n+1) -> n+1 */
                expr_t *in = m2_copy_range(x, 1, x->n - 1);
                m2_free(x);
                x = in;
            }
            put_expr(t, f);
            m2_clear(f);
            cursor_t c = { t, t->n };
            int pos = t->n;
            m2_insert_pow(&c, NULL);
            if(pos < t->n && t->it[pos].a) put_expr(t->it[pos].a, x);
            m2_free(x);
            skip(p);
        }
        put_expr(t, f);
        m2_free(f);
        if(t->n > 400) { p->bad = true; break; }
    }
    return t;
}

static expr_t *strip(expr_t *x)
{
    if(x && x->n >= 2 && x->it[0].kind == IT_CHAR && x->it[0].code == '(' && x->it[x->n - 1].kind == IT_CHAR
       && x->it[x->n - 1].code == ')') {
        /* only when the brackets are one pair round it all */
        int depth = 0;
        for(int i = 0; i < x->n - 1; i++) {
            if(x->it[i].kind != IT_CHAR) continue;
            if(x->it[i].code == '(') depth++;
            if(x->it[i].code == ')' && --depth == 0) return x;
        }
        expr_t *in = m2_copy_range(x, 1, x->n - 1);
        m2_free(x);
        return in;
    }
    return x;
}

static expr_t *seq(mp_t *p, char stop)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(!e || ++p->depth > 16) { p->bad = true; if(e) m2_free(e); return NULL; }
    while(!p->bad) {
        skip(p);
        if(p->s >= p->e || *p->s == stop || *p->s == ')' || *p->s == ',') break;
        expr_t *t = term(p);
        if(p->bad) { if(t) m2_free(t); break; }
        skip(p);
        while(t && p->s < p->e && *p->s == '/' && !p->bad) {
            p->s++;
            expr_t *d = term(p);
            if(p->bad || !d || !d->n) { if(d) m2_free(d); p->bad = true; break; }
            expr_t *f = m2_new(NULL, 0, false);
            t = strip(t);
            d = strip(d);
            put_tpl(f, IT_FRAC, t, d, NULL, NULL);
            m2_free(t);
            m2_free(d);
            t = f;
            skip(p);
        }
        if(t) { if(t->n) put_expr(e, t); m2_free(t); }
        if(p->bad) break;
        skip(p);
        if(p->s >= p->e || *p->s == stop || *p->s == ')' || *p->s == ',') break;
        /* an operator */
        static struct { char const *w; uint16_t code; } const ops[] = {
            { "<=", 0x10 }, { ">=", 0x12 }, { "<>", 0x11 }, { "+", '+' }, { "-", '-' }, { "*", 0xA9 },
            { "=", '=' }, { "<", '<' }, { ">", '>' }, { "!", '!' }, { ".", '.' },
        };
        bool found = false;
        for(unsigned i = 0; i < sizeof ops / sizeof *ops; i++) if(at(p, ops[i].w)) {
            uint16_t code = ops[i].code;
            p->s += strlen(ops[i].w);
            /* '*' is drawn x only between two numbers (2*3); 2*pi*r is 2πr, as written by hand */
            if(code == 0xA9) {
                skip(p);
                bool digit_before = e->n && e->it[e->n - 1].kind == IT_CHAR && e->it[e->n - 1].code >= '0'
                    && e->it[e->n - 1].code <= '9';
                bool digit_after = p->s < p->e && ((*p->s >= '0' && *p->s <= '9') || *p->s == '.');
                if(!(digit_before && digit_after)) { found = true; break; }
            }
            put(e, code);
            found = true;
            break;
        }
        if(!found) p->bad = true;
    }
    p->depth--;
    return e;
}

expr_t *cudb_math(char const *s, int n)
{
    if(n <= 0 || n > CUDB_MATH_MAX) return NULL;
    mp_t p = { s, s + n, 0, false };
    expr_t *e = seq(&p, 0);
    if(e && (p.bad || p.s != p.e || !e->n)) { m2_free(e); return NULL; }
    if(!e) return NULL;
    return e;
}

//--- Fuzz test (simulator only: sim --cudb-fuzz SEED N; tests/v1dbtest.py builds it with ASan) -----

#ifdef M2_HOST
static uint32_t rs;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

static int mutate(uint8_t *b, int n, int cap)
{
    int k = 1 + rnd() % 8;
    while(k--) {
        int op = rnd() % 7, i = n ? (int)(rnd() % n) : 0;
        static uint8_t const hot[] = { 0, 0xff, 0x7f, 0x80, '\n', '\r', '\t', '$', '*', '"', ',', ';', '(', ')', '/',
            '^', '#', '-', '>', 0xc3, 0xe2, 0xef, 0xf0, '1', 'x' };
        if(op == 0 && n) b[i] ^= (uint8_t)(1 << (rnd() % 8));
        else if(op == 1 && n) b[i] = hot[rnd() % sizeof hot];
        else if(op == 2 && n < cap) { memmove(b + i + 1, b + i, n - i); b[i] = (uint8_t)rnd(); n++; }
        else if(op == 3 && n) { memmove(b + i, b + i + 1, n - i - 1); n--; }
        else if(op == 4) n = n ? (int)(rnd() % n) : 0;                        /* cut short */
        else if(op == 5 && n >= 4) { int j = (int)(rnd() % (n - 3)); b[j] = 0xff; b[j + 1] = (uint8_t)rnd(); }
        else if(op == 6 && n && n < cap) {                                    /* repeat a piece */
            int len = 1 + rnd() % 64, at = (int)(rnd() % n);
            if(at + len > n) len = n - at;
            if(n + len <= cap) { memmove(b + i + len, b + i, n - i); memmove(b + i, b + (at >= i ? at + len : at), len); n += len; }
        }
    }
    return n;
}

static int fuzz_cui(uint8_t *b, int cap)
{
    /* two pages, 37 x 9 and 5 x 300, with both kinds of packet */
    int n = 0;
    memcpy(b, "CUIM\x01\x00\x00\x02", 8);
    n = 16;
    for(int p = 0; p < 2; p++) {
        int w = p ? 5 : 37, h = p ? 300 : 9;
        uint32_t at = (uint32_t)n;
        b[8 + 4 * p] = (uint8_t)(at >> 24); b[9 + 4 * p] = (uint8_t)(at >> 16); b[10 + 4 * p] = (uint8_t)(at >> 8); b[11 + 4 * p] = (uint8_t)at;
        int head = n;
        n += 8 + 4 * h;
        int data = n;
        for(int y = 0; y < h; y++) {
            uint32_t o = (uint32_t)(n - data);
            b[head + 8 + 4 * y] = (uint8_t)(o >> 24); b[head + 9 + 4 * y] = (uint8_t)(o >> 16);
            b[head + 10 + 4 * y] = (uint8_t)(o >> 8); b[head + 11 + 4 * y] = (uint8_t)o;
            b[n++] = 0x80 + 2; b[n++] = 0xf8; b[n++] = 0x00;                    /* 3 red */
            b[n++] = 1; b[n++] = 0x07; b[n++] = 0xe0; b[n++] = 0x00; b[n++] = 0x1f;
            if(w > 5) { b[n++] = 0x80 + (uint8_t)(w - 6); b[n++] = 0xff; b[n++] = 0xff; }
        }
        uint32_t L = (uint32_t)(n - data);
        b[head] = 0; b[head + 1] = (uint8_t)w; b[head + 2] = (uint8_t)(h >> 8); b[head + 3] = (uint8_t)h;
        b[head + 4] = (uint8_t)(L >> 24); b[head + 5] = (uint8_t)(L >> 16); b[head + 6] = (uint8_t)(L >> 8); b[head + 7] = (uint8_t)L;
    }
    (void)cap;
    return n;
}

/* Every reader and every drawing path of the viewers on n broken files: crashes,
   reads or writes outside a buffer and undefined behaviour are what ASan and
   UBSan catch; the counts printed say that each path ran. */
int cudb_fuzz(uint32_t seed, int count)
{
    static char const *const seeds[4] = {
        "CUDB 1\n# a comment\nnote\tTRIG.MD\tTrig identit\xc3\xa9s \xcf\x80\nsheet\tC.MD\tCircles\ntable\tH.CSV\tHeights\n"
        "image\tP.CUI\tA picture\npdf\tB.CUI\tBook\nfoo\tX.BIN\tLater\n",
        "# Head\n## Sub\n- item **bold** text\n1. one\n> quote\n---\n\nplain \\$ text\n"
        "Area $A=pi*r^2$ and $$x=(-b+sqrt(b^2-4*a*c))/(2*a)$$\n$$int(x^2,0,1)+sum(k,k,1,n)-root(3,x)/abs(y)$$\n"
        "$sin(x)^2+cos(theta)<=log(2,x)*ln(e^(2x))$ $((((((x))))))$ $1/2/3/4$ $x^$ $/$\n",
        "Name,Height (cm),\"Mass, kg\"\r\nAmy,162,55.2\r\n\"Bo \"\"B\"\"\",175,\r\nCy\r\n,,,,,,\r\n1e5,-2.5e-3,x\r\n",
        NULL,
    };
    rs = seed ? seed : 1;
    enum { CAP = 20000 };
    uint8_t *b = malloc(CAP + 1);
    cudb_entry_t *e = malloc(CUDB_MAX * sizeof *e);
    char *out = malloc(CAP + 64);
    uint16_t *row = malloc(2 * CUDB_PAGE_W);
    int ran[8] = { 0 };
    if(!b || !e || !out || !row) return 1;
    file_mkdir("CUDB");
    for(int it = 0; it < count; it++) {
        int kind = it % 4, n;
        if(kind < 3) { n = (int)strlen(seeds[kind]); memcpy(b, seeds[kind], n); }
        else n = fuzz_cui(b, CAP);
        if(it >= 4) n = mutate(b, n, CAP);
        b[n] = 0;
        char const *s = (char const *)b;
        if(kind == 0) {
            int k = cudb_index_parse(s, n, e, CUDB_MAX);
            for(int i = 0; i < k; i++) { cudb_index_drop(s, n, e[i].line, out); cudb_match(e[i].title, "IT"); }
            cudb_text(s, n, out, CAP);
            ran[0]++;
        }
        else if(kind == 1) {
            int32_t st[512];
            int lines;
            cudb_lines(s, n, st, 512, &lines);
            for(int i = 0; i < lines; i++) {
                int len = (i + 1 < lines ? st[i + 1] : n) - st[i], body;
                cudb_md_kind(s + st[i], len, true, &body);
                cudb_run_t runs[64];
                int nr = cudb_runs(s + st[i], len, true, runs, 64);
                for(int r = 0; r < nr; r++) if(runs[r].kind == RUN_MATH) {
                    expr_t *x = cudb_math(s + st[i] + runs[r].at, runs[r].len);
                    if(x) { int w, up, down; m2_measure(x, &w, &up, &down); m2_draw(x, 0, 100, NULL); m2_free(x); ran[2]++; }
                }
            }
            /* the viewer itself: layout and three screens */
            file_write_exact("CUDB\\F.MD", b, n);
            nb = load("F.MD", CUDB_NOTE_MAX, &nn, NULL);
            vtitle = "fuzz";
            if(nb && note_layout(true, false)) {
                int total = nvrows ? vrows[nvrows - 1].y + vrows[nvrows - 1].h : 0;
                draw_note(0, false);
                draw_note(total / 2, true);
                draw_note(total > VIEW_H ? total - VIEW_H : 0, false);
            }
            note_free();
            ran[1]++;
        }
        else if(kind == 2) {
            cudb_csv_t t;
            if(cudb_csv_scan(s, n, &t)) {
                for(int r = 0; r < t.rows && r < 40; r++) for(int c = 0; c < t.cols; c++) {
                    char cell[64];
                    double v;
                    cell_text(s, n, &t, r, c, cell, sizeof cell);
                    cudb_csv_cell(s, n, &t, r, c, cell, sizeof cell);
                    cudb_number(cell, &v);
                }
                cudb_csv_free(&t);
            }
            ran[3]++;
        }
        else {
            char err[64];
            file_write_exact("CUDB\\F.CUI", b, n);
            pic_t p;
            memset(&p, 0, sizeof p);
            snprintf(p.path, sizeof p.path, "CUDB\\F.CUI");
            p.size = (uint32_t)n;
            p.pages = cudb_cui_pages(b, n, p.size, err, sizeof err);
            if(p.pages > 0 && 8 + 4 * p.pages <= n) {
                p.off = malloc(sizeof *p.off * p.pages);
                for(int i = 0; i < p.pages; i++) p.off[i] = (uint32_t)b[8 + 4 * i] << 24 | b[9 + 4 * i] << 16 | b[10 + 4 * i] << 8 | b[11 + 4 * i];
                for(int k = 0; k < p.pages && k < 3; k++) {
                    cudb_page_t pg;
                    if(!page_load(&p, k, &pg, err, sizeof err)) continue;
                    draw_page(&pg, 16, 0, 0, TOP, VIEW_H);
                    draw_page(&pg, 64, 10, 3, TOP, VIEW_H);
                    draw_page(&pg, 3, 0, 0, TOP, VIEW_H);
                    for(int y = -1; y <= pg.h; y += 7) cudb_row(&pg, y, 2, 40, row);
                    free(pg.data);
                    ran[5]++;
                }
                free(p.off);
            }
            ran[4]++;
        }
    }
    printf("cudb-fuzz %u %d: index %d, notes %d (maths drawn %d), tables %d, pictures %d (pages drawn %d)\n",
           seed, count, ran[0], ran[1], ran[2], ran[3], ran[4], ran[5]);
    free(b); free(e); free(out); free(row);
    return 0;
}
#endif
