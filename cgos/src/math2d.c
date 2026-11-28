/* CG100+: 2D maths input, laid out like Calculate's Math I/O on OS 02.20.

   Geometry measured on the emulator and checked pixel for pixel with the
   reference model ~/dev/cg100/emu/layout2d.py (laptop):
   - big maths cells 24 x 24 (advance 18), small cells 16 x 18 for exponents;
   - fraction (top T = L - 14): numerator at T + 1, 2 px bar at T + 25 from
     x + 1, as wide as the wider part + 7, denominator at T + 30; parts centred;
   - square root: radical bitmap at x, rows L-5..L+21, bar from x + 12 to
     x + 15 + argument width + 3, argument at x + 15;
   - power: exponent in the small font at x + 1, L - 6;
   - empty slot: 16 x 20 outline at (x + 1, L + 1); small: 10 x 14 at (x, L + 1).
   Stacking of tall lines and some spacing inside nested templates are still
   approximations (see CG100-KNOWLEDGE.md section 22). */
#include "math2d.h"
#include "os.h"
#include "osfont.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define BIG_ADV   18
#define SMALL_ADV 12
#define AXIS      15      /* fraction top to the main line of the text around it */

/* Radical sign of height H (rows from the top of its bar): a 2-row bar, a
   3 px stroke whose left column runs straight from 12.5 down to 7.5,
   col = floor(12.5 - 5 r / (H - 1)), and a fixed tick 10..3 rows above the
   bottom. Fitted to the OS's sign at heights 27, 31 and 35 (all rows exact). */
static uint16_t const radical_tick[8] = {
    0x0600, 0x0e00, 0x1f00, 0x3700, 0x2380, 0x0380, 0x0180, 0x0100 };

//--- Pixels -----------------------------------------------------------------

#ifdef M2_HOST
extern uint8_t const *m2_os;      /* host test: the OS image, file offset = address - 0x80000000 */
static inline uint8_t rd8(uint32_t a) { return m2_os[a - 0x80000000u]; }
#else
static inline uint8_t rd8(uint32_t a) { return *(uint8_t const *)a; }
#endif

static void px(int x, int y)
{
    x += OS_X; y += OS_Y;
    if((unsigned)x < DWIDTH && (unsigned)y < DHEIGHT)
        gint_vram[DWIDTH * y + x] = OS_BLACK;
}

static void hline(int x0, int x1, int y) { for(int x = x0; x <= x1; x++) px(x, y); }
static void vline(int x, int y0, int y1) { for(int y = y0; y <= y1; y++) px(x, y); }

static void outline(int x, int y, int w, int h)
{
    hline(x, x + w - 1, y); hline(x, x + w - 1, y + h - 1);
    vline(x, y, y + h - 1); vline(x + w - 1, y, y + h - 1);
}

static void glyph(int x, int y, uint16_t code, bool small)
{
    unsigned char s[3] = { (unsigned char)(code >> 8), (unsigned char)code, 0 };
    int len, cell;
    if(code < 0x100) { s[0] = code; s[1] = 0; }
    cell = math_cell(s, &len);
    if(cell < 0)
        return;
    if(!small) {
        uint32_t g = 0x8049b184u + 72 * cell;
        for(int r = 0; r < 24; r++) {
            uint32_t b = (rd8(g + 3 * r) << 16) | (rd8(g + 3 * r + 1) << 8) | rd8(g + 3 * r + 2);
            for(int i = 0; b && i < 24; i++)
                if((b >> (23 - i)) & 1) px(x + i, y + r);
        }
    }
    else {
        /* small maths font: one-byte codes only for now */
        if(code > 0xD8) return;
        uint32_t g = 0x804ae804u + 36 * code;
        for(int r = 0; r < 18; r++) {
            unsigned b = (rd8(g + 2 * r) << 8) | rd8(g + 2 * r + 1);
            for(int i = 0; b && i < 16; i++)
                if((b >> (15 - i)) & 1) px(x + i, y + r);
        }
    }
}

//--- Tree -------------------------------------------------------------------

expr_t *m2_new(expr_t *parent, int parent_item, bool small)
{
    expr_t *e = calloc(1, sizeof *e);
    if(!e) return NULL;
    e->parent = parent;
    e->parent_item = parent_item;
    e->small = small;
    return e;
}

static void free_item(item_t *it)
{
    if(it->a) m2_free(it->a);
    if(it->b) m2_free(it->b);
    it->a = it->b = NULL;
}

void m2_clear(expr_t *e)
{
    for(int i = 0; i < e->n; i++)
        free_item(&e->it[i]);
    e->n = 0;
}

void m2_free(expr_t *e)
{
    if(!e) return;
    m2_clear(e);
    free(e->it);
    free(e);
}

bool m2_empty(expr_t const *e)
{
    return e->n == 0;
}

/* Children remember their index in the parent: fix after a shift */
static void renumber(expr_t *e, int from)
{
    for(int i = from; i < e->n; i++) {
        if(e->it[i].a) e->it[i].a->parent_item = i;
        if(e->it[i].b) e->it[i].b->parent_item = i;
    }
}

static item_t *insert_item(cursor_t *c)
{
    expr_t *e = c->e;
    if(e->n == e->cap) {
        int cap = e->cap ? 2 * e->cap : 8;
        item_t *p = realloc(e->it, cap * sizeof *p);
        if(!p) return NULL;
        e->it = p;
        e->cap = cap;
    }
    memmove(&e->it[c->pos + 1], &e->it[c->pos], (e->n - c->pos) * sizeof *e->it);
    e->n++;
    memset(&e->it[c->pos], 0, sizeof *e->it);
    renumber(e, c->pos + 1);
    return &e->it[c->pos];
}

void m2_insert_char(cursor_t *c, uint16_t code)
{
    item_t *it = insert_item(c);
    if(!it) return;
    it->kind = IT_CHAR;
    it->code = code;
    c->pos++;
}

void m2_insert_string(cursor_t *c, char const *s)
{
    while(*s) {
        int len;
        math_cell((unsigned char const *)s, &len);
        uint16_t code = (len == 2) ? (((uint8_t)s[0] << 8) | (uint8_t)s[1]) : (uint8_t)s[0];
        m2_insert_char(c, code);
        s += len;
    }
}

static void insert_template(cursor_t *c, int kind, bool two)
{
    int at = c->pos;
    item_t *it = insert_item(c);
    if(!it) return;
    it->kind = kind;
    bool small = c->e->small || kind == IT_POW;
    it->a = m2_new(c->e, at, small);
    if(two) it->b = m2_new(c->e, at, small);
    c->e = it->a;
    c->pos = 0;
}

void m2_insert_frac(cursor_t *c) { insert_template(c, IT_FRAC, true); }
void m2_insert_sqrt(cursor_t *c) { insert_template(c, IT_SQRT, false); }

void m2_insert_pow(cursor_t *c, char const *exp)
{
    insert_template(c, IT_POW, false);
    if(exp) {
        m2_insert_string(c, exp);
        m2_right(c);                       /* leave the exponent */
    }
}

static void exit_after(cursor_t *c)
{
    expr_t *e = c->e;
    c->pos = e->parent_item + 1;
    c->e = e->parent;
}

static void exit_before(cursor_t *c)
{
    expr_t *e = c->e;
    c->pos = e->parent_item;
    c->e = e->parent;
}

void m2_right(cursor_t *c)
{
    expr_t *e = c->e;
    if(c->pos < e->n) {
        item_t *it = &e->it[c->pos];
        if(it->kind == IT_CHAR) c->pos++;
        else { c->e = it->a; c->pos = 0; }
        return;
    }
    if(!e->parent) return;
    item_t *t = &e->parent->it[e->parent_item];
    if(t->kind == IT_FRAC && e == t->a) { c->e = t->b; c->pos = 0; }
    else exit_after(c);
}

void m2_left(cursor_t *c)
{
    expr_t *e = c->e;
    if(c->pos > 0) {
        item_t *it = &e->it[c->pos - 1];
        if(it->kind == IT_CHAR) c->pos--;
        else {
            expr_t *slot = (it->kind == IT_FRAC) ? it->b : it->a;
            c->e = slot;
            c->pos = slot->n;
        }
        return;
    }
    if(!e->parent) return;
    item_t *t = &e->parent->it[e->parent_item];
    if(t->kind == IT_FRAC && e == t->b) { c->e = t->a; c->pos = t->a->n; }
    else exit_before(c);
}

static bool vertical(cursor_t *c, bool down)
{
    for(expr_t *e = c->e; e && e->parent; e = e->parent) {
        item_t *t = &e->parent->it[e->parent_item];
        if(t->kind != IT_FRAC) continue;
        expr_t *to = down ? t->b : t->a;
        if(to == e) continue;
        c->e = to;
        c->pos = (c->pos < to->n) ? c->pos : to->n;
        return true;
    }
    return false;
}

bool m2_up(cursor_t *c) { return vertical(c, false); }
bool m2_down(cursor_t *c) { return vertical(c, true); }

void m2_delete(cursor_t *c)
{
    expr_t *e = c->e;
    if(c->pos > 0) {
        free_item(&e->it[c->pos - 1]);
        memmove(&e->it[c->pos - 1], &e->it[c->pos], (e->n - c->pos) * sizeof *e->it);
        e->n--;
        c->pos--;
        renumber(e, c->pos);
        return;
    }
    if(!e->parent) return;
    /* At the start of a slot: remove the template if it is all empty */
    expr_t *p = e->parent;
    int i = e->parent_item;
    item_t *t = &p->it[i];
    if((t->a && t->a->n) || (t->b && t->b->n)) { m2_left(c); return; }
    free_item(t);
    memmove(&p->it[i], &p->it[i + 1], (p->n - i - 1) * sizeof *p->it);
    p->n--;
    renumber(p, i);
    c->e = p;
    c->pos = i;
}

//--- Layout -----------------------------------------------------------------

/* Rows a slot reaches above its main line, as fraction spacing counts them:
   the top row of a template's border sits in the gap (measured with √). */
static int inner_up(int up) { return up > 0 ? up - 1 : up; }

static void measure_item(item_t const *it, bool small, int *w, int *up, int *down)
{
    int aw, au, ad, bw, bu, bd;
    switch(it->kind) {
    case IT_CHAR:
        *w = small ? SMALL_ADV : BIG_ADV; *up = 0; *down = small ? 17 : 21;
        break;
    case IT_FRAC: {
        m2_measure(it->a, &aw, &au, &ad);
        m2_measure(it->b, &bw, &bu, &bd);
        int barw = (aw > bw ? aw : bw) + 7;
        int t_num = 1 + inner_up(au), t_bar = t_num + ad + 3, t_den = t_bar + 5 + inner_up(bu);
        *w = barw + 1; *up = AXIS; *down = t_den + bd - AXIS;
        break; }
    case IT_SQRT:
        m2_measure(it->a, &aw, &au, &ad);
        *w = aw + 21; *up = inner_up(au) + 5; *down = ad;
        break;
    case IT_POW:
        m2_measure(it->a, &aw, &au, &ad);
        *w = aw + 3; *up = au + 6; *down = 21;     /* exponent at x+1, 2 px after it */
        break;
    }
}

void m2_measure(expr_t const *e, int *w, int *up, int *down)
{
    int W = 0, U = 0, D = e->small ? 17 : 21;
    if(e->n == 0)
        W = e->small ? SMALL_ADV : BIG_ADV;
    for(int i = 0; i < e->n; i++) {
        int iw, iu, id;
        measure_item(&e->it[i], e->small, &iw, &iu, &id);
        W += iw;
        if(iu > U) U = iu;
        if(id > D) D = id;
    }
    *w = W; *up = U; *down = D;
}

/* The cursor is as tall as the item to its left (or, at the start, the item
   to its right): a plain character gives L..L+21, a fraction its whole
   height, a root or power its raised top. Measured on the emulator. */
static void draw_cursor(expr_t const *e, int pos, int x, int L)
{
    int up = 0, down = e->small ? 17 : 21, w;
    int at = (pos > 0) ? pos - 1 : pos;
    if(at < e->n)
        measure_item(&e->it[at], e->small, &w, &up, &down);
    int cw = e->small ? 2 : 3;
    for(int i = 0; i < cw; i++)
        vline(x + i, L - up, L + down);
}

void m2_draw(expr_t const *e, int x, int L, cursor_t const *c)
{
    if(e->n == 0) {
        if(e->small) outline(x, L + 1, 10, 14);
        else         outline(x + 1, L + 1, 16, 20);
        if(c && c->e == e) draw_cursor(e, 0, x, L);
        return;
    }
    for(int i = 0; i <= e->n; i++) {
        if(c && c->e == e && c->pos == i)
            draw_cursor(e, i, x, L);
        if(i == e->n)
            break;
        item_t const *it = &e->it[i];
        int w, up, down;
        measure_item(it, e->small, &w, &up, &down);
        switch(it->kind) {
        case IT_CHAR:
            glyph(x, L, it->code, e->small);
            break;
        case IT_FRAC: {
            int aw, au, ad, bw, bu, bd;
            m2_measure(it->a, &aw, &au, &ad);
            m2_measure(it->b, &bw, &bu, &bd);
            int barw = (aw > bw ? aw : bw) + 7, T = L - AXIS;
            int t_num = 1 + inner_up(au), t_bar = t_num + ad + 3, t_den = t_bar + 5 + inner_up(bu);
            m2_draw(it->a, x + 1 + (barw - aw - 1) / 2, T + t_num, c);
            hline(x + 1, x + barw, T + t_bar);
            hline(x + 1, x + barw, T + t_bar + 1);
            m2_draw(it->b, x + 1 + (barw - bw - 1) / 2, T + t_den, c);
            break; }
        case IT_SQRT: {
            int aw, au, ad;
            m2_measure(it->a, &aw, &au, &ad);
            int top = L - 5 - inner_up(au), H = (L + ad) - top + 1;
            hline(x + 12, x + 15 + aw + 3, top);
            hline(x + 12, x + 15 + aw + 3, top + 1);
            for(int r = 0; r < H; r++) {
                int col = (25 * (H - 1) - 10 * r) / (2 * (H - 1));
                hline(x + col, x + col + 2, top + r);
            }
            for(int r = 0; r < 8; r++)
                for(int b = 0; b < 15; b++)
                    if((radical_tick[r] >> (14 - b)) & 1) px(x + b, top + H - 10 + r);
            m2_draw(it->a, x + 15, L, c);
            break; }
        case IT_POW:
            m2_draw(it->a, x + 1, L - 6, c);
            break;
        }
        x += w;
    }
}

//--- Text form --------------------------------------------------------------

static int put(char *out, int n, int size, char const *s)
{
    while(*s && n + 1 < size) out[n++] = *s++;
    out[n] = 0;
    return n;
}

static int ascii_expr(expr_t const *e, char *out, int n, int size)
{
    static struct { uint16_t code; char const *ascii; } const map[] = {
        { 0xA9, "*" }, { 0xB9, "/" }, { 0x86, "sqrt" }, { 0x87, "-" }, { 0x0F, "*10^" },
        { 0xE64F, "pi" }, { 0xE5C2, "^2" }, { 0xE5CA, "^(-1)" },
    };
    for(int i = 0; i < e->n; i++) {
        item_t const *it = &e->it[i];
        switch(it->kind) {
        case IT_CHAR: {
            char const *s = NULL;
            for(unsigned k = 0; k < sizeof map / sizeof *map; k++)
                if(map[k].code == it->code) s = map[k].ascii;
            if(s) n = put(out, n, size, s);
            else if(it->code < 0x80) { char t[2] = { (char)it->code, 0 }; n = put(out, n, size, t); }
            else n = put(out, n, size, "?");
            break; }
        case IT_FRAC:
            n = put(out, n, size, "((");
            n = ascii_expr(it->a, out, n, size);
            n = put(out, n, size, ")/(");
            n = ascii_expr(it->b, out, n, size);
            n = put(out, n, size, "))");
            break;
        case IT_SQRT:
            n = put(out, n, size, "sqrt(");
            n = ascii_expr(it->a, out, n, size);
            n = put(out, n, size, ")");
            break;
        case IT_POW:
            n = put(out, n, size, "^(");
            n = ascii_expr(it->a, out, n, size);
            n = put(out, n, size, ")");
            break;
        }
    }
    return n;
}

void m2_to_ascii(expr_t const *e, char *out, int size)
{
    out[0] = 0;
    ascii_expr(e, out, 0, size);
}
