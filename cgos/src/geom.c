/* CG100+ (V110GEOM, 1.1.0): Geometry (HOME badge G), built as CG100+'s other apps are (Prob Sim,
   Memory): its own screen, Casio's popups, TOOLS and Settings, its drawing kept in CG100P.VAR.

   Measured on OS 02.20 (scrape "Geometry/...", 130 frames; cgemu --os, 21 Dec 2026):
   - One drawing screen, white, under the status bar ("Deg" / "Rad" from Geometry's own Angle, or the
     selection's measurement in white from x 40). The pointer is a pink arrow, its tip at (191, 120) on
     opening: that is (0, 0), 25 px a unit, y up. An arrow moves it 3 px; held, after the first repeat,
     12 px a step (about 0.4 px a ms). With nothing drawn "Press [TOOLS]" and the TOOLS key's picture
     sit at the bottom right.
   - TOOLS: Draw, Draw Special, Option, Properties, File, View, Edit, Construct, Transformations,
     Animate (badge 0), Key Help (badge A); each submenu "Tools > ...", the lit tool's picture in a tab at
     the top right (and on the screen while that tool is on). Settings: Angle, Angle Unit, Length Unit,
     Grid, Grid Space, Axes, x10 Key, Show Option Numbers.
   - Keys (Key Help): 0 Key Help, ALPHA Select Figure, XTT Grasp, AC Deselect All, VARIABLE Measurement
     Box, x Undo/Redo, 1-9 Move Cursor, . Scroll, + Zoom In, - Zoom Out, FORMAT Zoom to Fit.
   - A tool takes its points with OK: a point under the pointer is used (it shows a box), a curve gives a
     point on it, else a new point. The first point shows as a small cross until the figure is done;
     points are lettered A, B, C... as they are made. Triangle, Isosceles Triangle, Rectangle and Square
     put a fixed figure on the screen at once (tick marks on the equal sides).
   - With no tool, OK on something selects it (thick, with handles; a point: a black box); OK on nothing
     keeps the selection; AC clears it. The status bar shows the selection's measurement, 9 significant
     digits cut (not rounded: 2 x pi x 1.2 shows 7.53982236).
   - VARIABLE: the measurement box at the bottom (its kind's picture in a tab, "^" for the kinds, the
     value, a lock, "^"); the value can be typed: the figure moves to fit it (with the lock: kept). */
#include "apps.h"
#include "settings.h"
#include "osfont.h"
#include "math2d.h"
#include "theme.h"
#include "vars.h"
#include "eval.h"
#include "gt.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern bopti_image_t img_ps_status, img_calc_status, img_calc_status_deg, img_geom_icons, img_geom_kinds;
bool keypad_type(cursor_t *c, int k);

#define PINK   0xf81f
#define BLUE   0x001f
#define YELLOW 0xffe0
#define CYAN   0x07ff
#define OX 191          /* the screen point of (0, 0) at the start, and the pointer's */
#define OY 120
#define TOP 23          /* the drawing's first row (under the status bar) */

//--- Pixels -------------------------------------------------------------------------------------

static void px(int x, int y, uint16_t c)
{
    if(x >= 0 && x < FR_W && y >= TOP && y < FR_H)
        gint_vram[DWIDTH * (FR_Y + y) + FR_X + x] = c;
}
static uint16_t getpx(int x, int y)
{
    return (x >= 0 && x < FR_W && y >= 0 && y < FR_H) ? gint_vram[DWIDTH * (FR_Y + y) + FR_X + x] : 0;
}
static void bar(int x0, int y0, int x1, int y1, uint16_t c) { drect(FR_X + x0, FR_Y + y0, FR_X + x1, FR_Y + y1, c); }
static int put(int x, int y, osfont_t f, uint16_t c, char const *s) { return os_text(FR_X + x, FR_Y + y, f, c, s) - FR_X; }
static void bits16(int x, int y, uint16_t const *r, int h, uint16_t c)
{
    for(int j = 0; j < h; j++)
        for(int i = 0; i < 16; i++)
            if((r[j] >> (15 - i)) & 1) px(x + i, y + j, c);
}

//--- The figure -----------------------------------------------------------------------------------

/* Kinds. Points first (pt_kind), then the straight ones (x, y)-(x2, y2), then the round ones. */
enum { GK_PT, GK_ON, GK_MID, GK_INT, GK_XPT,                 /* free, on a curve (t), midpoint, crossing (c: which), moved by a transformation (b) */
       GK_SEG, GK_LINE, GK_RAY, GK_VEC, GK_PBIS, GK_PERP, GK_PAR, GK_ABIS, GK_TAN,
       GK_CIRC, GK_ARC, GK_SEMI, GK_POLY, GK_XF, GK_TEXT, GK_FUNC, GK_NK };    /* TEXT, FUNC: at (t, u) / y=f(x), string c */
enum { F_SEL = 1, F_HIDE = 2, F_BAD = 4, F_LOCK = 8, F_DEAD = 16, F_AUTO = 32 };   /* F_AUTO: a point a figure tool made */
/* GK_XF (not drawn): a transformation, n = its kind; a, b the objects it uses; t, u its numbers */
enum { XF_REFL, XF_TRV, XF_TRS, XF_ROT, XF_DIL, XF_PREF };

typedef struct {
    uint8_t k, fl, n, mk;       /* kind, flags, polygon corners / transformation kind, measurement kind */
    int8_t z;                   /* Properties: 1 to the front, -1 to the back */
    uint16_t sq;                /* when it was selected (the order a tool reads them in) */
    int16_t a, b, c, lab;       /* parents (polygon: a = its first corner in vtx); lab: point letter + 1 */
    double t, u;                /* free point: x, y; on a curve: where; a lock's value */
    double x, y, x2, y2, r;     /* worked out: a point (x, y); a line through (x, y), (x2, y2); a circle (x, y) r;
                                   an arc's angles in x2, y2 */
} gob_t;

enum { M_NONE, M_XY, M_LEN, M_SLOPE, M_EQN, M_RAD, M_CIRC, M_AREA, M_ANGLE, M_PERIM, M_ARC, M_VEC, M_LABEL,
       M_SUPP, M_CONG, M_ON };
/* each kind's picture in geom_kinds.png (tools/geom_kinds.py) */

#define GMAX 200
#define VMAX 600
#define SMAX 16                 /* texts and functions */
typedef struct {
    int n, nv, nlab;
    gob_t o[GMAX];
    int16_t v[VMAX];
    char s[SMAX][32];
} gfig_t;
static gfig_t *G, *U;           /* the figure, and the one Undo goes back to */
static bool undo_there;

static bool pt_kind(int k) { return k <= GK_XPT; }
static bool str_kind(int k) { return k == GK_TEXT || k == GK_FUNC; }
static bool ln_kind(int k) { return k >= GK_SEG && k <= GK_TAN; }
static bool rd_kind(int k) { return k >= GK_CIRC && k <= GK_SEMI; }

static void remember(void)      /* before a change: what Undo goes back to */
{
    if(!U) U = malloc(sizeof *U);
    if(U) { memcpy(U, G, sizeof *G); undo_there = true; }
}

static int add(int k, int a, int b, int c, double t, double u)
{
    if(G->n >= GMAX) return -1;
    gob_t *o = &G->o[G->n];
    memset(o, 0, sizeof *o);
    o->k = k; o->a = a; o->b = b; o->c = c; o->t = t; o->u = u;
    if(pt_kind(k)) o->lab = ++G->nlab;
    return G->n++;
}

static int add_poly(int16_t const *vs, int n)
{
    if(G->nv + n > VMAX || n < 2) return -1;
    int i = add(GK_POLY, G->nv, -1, -1, 0, 0);
    if(i < 0) return -1;
    memcpy(&G->v[G->nv], vs, n * sizeof *vs);
    G->nv += n;
    G->o[i].n = n;
    return i;
}

static double dist(double x0, double y0, double x1, double y1) { return hypot(x1 - x0, y1 - y0); }

/* V110GEOM: a polygon a tool draws has its sides as segments too, each picked on its own (cgemu: a
   triangle's side measures as a segment; ALPHA takes the whole figure) */
static int add_poly_sides(int16_t const *vs, int n)
{
    int i = add_poly(vs, n);
    if(i >= 0) for(int j = 0; j < n; j++) add(GK_SEG, vs[j], vs[(j + 1) % n], -1, 0, 0);
    return i;
}

/* where an object's t puts a point on it */
static void on_at(gob_t const *c, double t, double *x, double *y)
{
    if(ln_kind(c->k)) { *x = c->x + t * (c->x2 - c->x); *y = c->y + t * (c->y2 - c->y); }
    else if(c->k == GK_POLY) {
        int n = c->n, i = (int)floor(t) % n;
        if(i < 0) i += n;
        gob_t const *p = &G->o[G->v[c->a + i]], *q = &G->o[G->v[c->a + (i + 1) % n]];
        double f = t - floor(t);
        *x = p->x + f * (q->x - p->x); *y = p->y + f * (q->y - p->y);
    }
    else { *x = c->x + c->r * cos(t); *y = c->y + c->r * sin(t); }
}

/* the t of the place on c nearest (x, y) */
static double on_t(gob_t const *c, double x, double y)
{
    if(ln_kind(c->k)) {
        double dx = c->x2 - c->x, dy = c->y2 - c->y, l = dx * dx + dy * dy;
        double t = l > 0 ? ((x - c->x) * dx + (y - c->y) * dy) / l : 0;
        if(c->k != GK_LINE && c->k < GK_PBIS && t < 0) t = 0;
        if((c->k == GK_SEG || c->k == GK_VEC) && t > 1) t = 1;
        return t;
    }
    if(c->k == GK_POLY) {
        double best = 1e300, bt = 0;
        for(int i = 0; i < c->n; i++) {
            gob_t const *p = &G->o[G->v[c->a + i]], *q = &G->o[G->v[c->a + (i + 1) % c->n]];
            double dx = q->x - p->x, dy = q->y - p->y, l = dx * dx + dy * dy;
            double f = l > 0 ? ((x - p->x) * dx + (y - p->y) * dy) / l : 0;
            if(f < 0) f = 0;
            if(f > 1) f = 1;
            double d = dist(x, y, p->x + f * dx, p->y + f * dy);
            if(d < best) { best = d; bt = i + f; }
        }
        return bt;
    }
    return atan2(y - c->y, x - c->x);
}

/* where a line (or a circle) and another meet: up to two places */
static int meet(gob_t const *p, gob_t const *q, double *xs, double *ys)
{
    if(rd_kind(p->k) && ln_kind(q->k)) { gob_t const *s = p; p = q; q = s; }
    int n = 0;
    if(ln_kind(p->k) && ln_kind(q->k)) {
        double ax = p->x2 - p->x, ay = p->y2 - p->y, bx = q->x2 - q->x, by = q->y2 - q->y;
        double d = ax * by - ay * bx;
        if(fabs(d) < 1e-12) return 0;
        double s = ((q->x - p->x) * by - (q->y - p->y) * bx) / d;
        xs[0] = p->x + s * ax; ys[0] = p->y + s * ay;
        n = 1;
    }
    else if(ln_kind(p->k) && rd_kind(q->k)) {
        double dx = p->x2 - p->x, dy = p->y2 - p->y, l = hypot(dx, dy);
        if(l == 0) return 0;
        dx /= l; dy /= l;
        double fx = p->x - q->x, fy = p->y - q->y, b = fx * dx + fy * dy, c = fx * fx + fy * fy - q->r * q->r;
        double disc = b * b - c;
        if(disc < 0) return 0;
        double s = sqrt(disc);
        for(int i = 0; i < 2; i++) {
            double t = -b + (i ? s : -s);
            xs[n] = p->x + t * dx; ys[n] = p->y + t * dy; n++;
        }
    }
    else if(rd_kind(p->k) && rd_kind(q->k)) {
        double d = dist(p->x, p->y, q->x, q->y);
        if(d == 0 || d > p->r + q->r || d < fabs(p->r - q->r)) return 0;
        double a = (p->r * p->r - q->r * q->r + d * d) / (2 * d), h = sqrt(fmax(0, p->r * p->r - a * a));
        double mx = p->x + a * (q->x - p->x) / d, my = p->y + a * (q->y - p->y) / d;
        for(int i = 0; i < 2; i++) {
            double s = i ? -h : h;
            xs[n] = mx - s * (q->y - p->y) / d; ys[n] = my + s * (q->x - p->x) / d; n++;
        }
    }
    return n;
}

/* a transformation of a point */
static bool xf_apply(gob_t const *f, double *x, double *y)
{
    gob_t const *a = f->a >= 0 ? &G->o[f->a] : NULL, *b = f->b >= 0 ? &G->o[f->b] : NULL;
    if((a && (a->fl & F_BAD)) || (b && (b->fl & F_BAD))) return false;
    double X = *x, Y = *y;
    switch(f->n) {
    case XF_REFL: {         /* in line a */
        double dx = a->x2 - a->x, dy = a->y2 - a->y, l = dx * dx + dy * dy;
        if(l == 0) return false;
        double t = ((X - a->x) * dx + (Y - a->y) * dy) / l, fx = a->x + t * dx, fy = a->y + t * dy;
        *x = 2 * fx - X; *y = 2 * fy - Y;
        break;
    }
    case XF_TRV: *x = X + a->x2 - a->x; *y = Y + a->y2 - a->y; break;      /* by vector a */
    case XF_TRS: *x = X + f->t; *y = Y + f->u; break;                       /* by (t, u) */
    case XF_ROT: {          /* about point a by t radians */
        double c = cos(f->t), s = sin(f->t);
        *x = a->x + c * (X - a->x) - s * (Y - a->y); *y = a->y + s * (X - a->x) + c * (Y - a->y);
        break;
    }
    case XF_DIL: *x = a->x + f->t * (X - a->x); *y = a->y + f->t * (Y - a->y); break;
    case XF_PREF: *x = 2 * a->x - X; *y = 2 * a->y - Y; break;
    }
    return true;
}

/* work out every object from its parents (parents come first) */
static void eval_all(void)
{
    static bool nested;
    bool again = false;
    for(int i = 0; i < G->n; i++) {
        gob_t *o = &G->o[i];
        gob_t *A = o->a >= 0 && o->k != GK_POLY && o->a < i ? &G->o[o->a] : NULL;
        gob_t *B = o->b >= 0 && o->b < i ? &G->o[o->b] : NULL;
        gob_t *C = o->c >= 0 && o->c < i && o->k == GK_ABIS ? &G->o[o->c] : NULL;
        o->fl &= ~F_BAD;
        if((A && (A->fl & F_BAD)) || (B && (B->fl & F_BAD)) || (C && (C->fl & F_BAD))) { o->fl |= F_BAD; continue; }
        switch(o->k) {
        case GK_PT: o->x = o->t; o->y = o->u; break;
        case GK_ON: on_at(A, o->t, &o->x, &o->y); break;
        case GK_MID: o->x = (A->x + B->x) / 2; o->y = (A->y + B->y) / 2; break;
        case GK_INT: {
            double xs[2], ys[2];
            int m = meet(A, B, xs, ys);
            if(m <= o->c) { o->fl |= F_BAD; break; }
            o->x = xs[o->c]; o->y = ys[o->c];
            break;
        }
        case GK_XPT: o->x = A->x; o->y = A->y; if(!xf_apply(B, &o->x, &o->y)) o->fl |= F_BAD; break;
        case GK_SEG: case GK_LINE: case GK_RAY: case GK_VEC:
            if((o->fl & F_LOCK) && o->mk == M_LEN && o->t > 0 && B->k == GK_PT && !(B->fl & F_LOCK)) {
                /* a locked length: the end point keeps to it (V110GEOM) */
                double d = dist(A->x, A->y, B->x, B->y);
                if(d > 0 && fabs(d - o->t) > 1e-12) {
                    B->t = B->x = A->x + (B->x - A->x) * o->t / d; B->u = B->y = A->y + (B->y - A->y) * o->t / d;
                    again = true;
                }
            }
            o->x = A->x; o->y = A->y; o->x2 = B->x; o->y2 = B->y;
            break;
        case GK_PBIS:
            o->x = (A->x + B->x) / 2; o->y = (A->y + B->y) / 2;
            o->x2 = o->x - (B->y - A->y); o->y2 = o->y + (B->x - A->x);
            break;
        case GK_PERP: case GK_PAR: {     /* through point A, to line B */
            double dx = B->x2 - B->x, dy = B->y2 - B->y;
            o->x = A->x; o->y = A->y;
            if(o->k == GK_PERP) { o->x2 = A->x - dy; o->y2 = A->y + dx; }
            else { o->x2 = A->x + dx; o->y2 = A->y + dy; }
            break;
        }
        case GK_ABIS: {                 /* the angle A B C, at B */
            double a1 = atan2(A->y - B->y, A->x - B->x), a2 = atan2(C->y - B->y, C->x - B->x);
            double d = a2 - a1;
            while(d < 0) d += 2 * M_PI;
            double m = a1 + d / 2;
            o->x = B->x; o->y = B->y; o->x2 = B->x + cos(m); o->y2 = B->y + sin(m);
            break;
        }
        case GK_TAN: {                  /* to circle A at point B */
            o->x = B->x; o->y = B->y;
            o->x2 = B->x - (B->y - A->y); o->y2 = B->y + (B->x - A->x);
            break;
        }
        case GK_CIRC:
            o->x = A->x; o->y = A->y;
            o->r = (o->fl & F_LOCK) && (o->mk == M_RAD || o->mk == M_CIRC || o->mk == M_AREA) ? o->t : dist(A->x, A->y, B->x, B->y);
            break;
        case GK_ARC: {                  /* centre A, from B to C anticlockwise */
            gob_t *Cc = &G->o[o->c];
            if(Cc->fl & F_BAD) { o->fl |= F_BAD; break; }
            o->x = A->x; o->y = A->y; o->r = dist(A->x, A->y, B->x, B->y);
            o->x2 = atan2(B->y - A->y, B->x - A->x); o->y2 = atan2(Cc->y - A->y, Cc->x - A->x);
            while(o->y2 <= o->x2) o->y2 += 2 * M_PI;
            break;
        }
        case GK_SEMI:
            o->x = (A->x + B->x) / 2; o->y = (A->y + B->y) / 2; o->r = dist(A->x, A->y, B->x, B->y) / 2;
            o->x2 = atan2(A->y - o->y, A->x - o->x); o->y2 = o->x2 + M_PI;
            break;
        case GK_POLY:
            for(int j = 0; j < o->n; j++) if(G->o[G->v[o->a + j]].fl & F_BAD) o->fl |= F_BAD;
            break;
        }
    }
    if(again && !nested) { nested = true; eval_all(); nested = false; }
}

/* every object that uses object i, i too: mark F_DEAD; then the figure without them */
static bool uses(gob_t const *o, int i)
{
    if(o->k == GK_POLY) {
        for(int j = 0; j < o->n; j++) if(G->v[o->a + j] == i) return true;
        return o->b == i;
    }
    return o->a == i || o->b == i || ((o->k == GK_ARC || o->k == GK_ABIS) && o->c == i);
}

static void sweep(void)
{
    for(int i = 0; i < G->n; i++)
        if(G->o[i].fl & F_DEAD)
            for(int j = i + 1; j < G->n; j++) if(!(G->o[j].fl & F_DEAD) && uses(&G->o[j], i)) G->o[j].fl |= F_DEAD;
    /* (cgemu) a figure's own points go with it: one a tool made that nothing left uses */
    for(int i = 0; i < G->n; i++) {
        if(!(G->o[i].fl & F_AUTO) || (G->o[i].fl & F_DEAD)) continue;
        bool used = false, was = false;
        for(int j = i + 1; j < G->n; j++) if(uses(&G->o[j], i)) { if(G->o[j].fl & F_DEAD) was = true; else used = true; }
        if(was && !used) G->o[i].fl |= F_DEAD;
    }
    static int16_t map[GMAX];
    int m = 0, nv = 0;
    static int16_t v2[VMAX];
    for(int i = 0; i < G->n; i++) {
        if(G->o[i].fl & F_DEAD) { map[i] = -1; continue; }
        map[i] = m;
        gob_t o = G->o[i];
        if(o.a >= 0 && o.k != GK_POLY) o.a = map[o.a];
        if(o.b >= 0) o.b = map[o.b];
        if(o.c >= 0 && (o.k == GK_ARC || o.k == GK_ABIS)) o.c = map[o.c];
        if(o.k == GK_POLY) {
            for(int j = 0; j < o.n; j++) v2[nv + j] = map[G->v[o.a + j]];
            o.a = nv; nv += o.n;
        }
        G->o[m++] = o;
    }
    memcpy(G->v, v2, nv * sizeof *v2);
    G->n = m; G->nv = nv;
}

//--- The view ------------------------------------------------------------------------------------

static double vcx, vcy, vs = 25;      /* the place at (OX, OY), pixels a unit */
static int mx = OX, my = OY;          /* the pointer's tip */

static int yoff;                /* the measurement box has the keys: the drawing 14 px higher (cgemu) */
static void w2s(double x, double y, double *sx, double *sy) { *sx = OX + (x - vcx) * vs; *sy = OY - (y - vcy) * vs - yoff; }
static double s2wx(double sx) { return vcx + (sx - OX) / vs; }
static double s2wy(double sy) { return vcy - (sy + yoff - OY) / vs; }

//--- Drawing ----------------------------------------------------------------------------------------

static void seg_px(int x0, int y0, int x1, int y1, uint16_t c)
{
    int dx = abs(x1 - x0), dy = -abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, e = dx + dy;
    while(1) {
        px(x0, y0, c);
        if(x0 == x1 && y0 == y1) break;
        int e2 = 2 * e;
        if(e2 >= dy) { e += dy; x0 += sx; }
        if(e2 <= dx) { e += dx; y0 += sy; }
    }
}

/* the part of (x0, y0) + t (dx, dy), t in [t0, t1], on the screen (screen coordinates) */
static bool clip(double x0, double y0, double dx, double dy, double *t0, double *t1)
{
    double p[4] = { -dx, dx, -dy, dy }, q[4] = { x0 + 2, FR_W + 1 - x0, y0 - (TOP - yoff) + 2, FR_H - yoff + 1 - y0 };
    for(int i = 0; i < 4; i++) {
        if(p[i] == 0) { if(q[i] < 0) return false; continue; }
        double r = q[i] / p[i];
        if(p[i] < 0) { if(r > *t1) return false; if(r > *t0) *t0 = r; }
        else { if(r < *t0) return false; if(r < *t1) *t1 = r; }
    }
    return true;
}

/* a line object on the screen: its two ends in screen pixels */
static bool line_ends(gob_t const *o, int *xa, int *ya, int *xb, int *yb)
{
    double sx0, sy0, sx1, sy1;
    w2s(o->x, o->y, &sx0, &sy0); w2s(o->x2, o->y2, &sx1, &sy1);
    double dx = sx1 - sx0, dy = sy1 - sy0;
    if(dx == 0 && dy == 0) return false;
    double t0 = (o->k == GK_SEG || o->k == GK_VEC || o->k == GK_RAY) ? 0 : -1e9, t1 = (o->k == GK_SEG || o->k == GK_VEC) ? 1 : 1e9;
    if(!clip(sx0, sy0, dx, dy, &t0, &t1)) return false;
    *xa = (int)floor(sx0 + t0 * dx + 0.5); *ya = (int)floor(sy0 + t0 * dy + 0.5);
    *xb = (int)floor(sx0 + t1 * dx + 0.5); *yb = (int)floor(sy0 + t1 * dy + 0.5);
    return true;
}

static void thick_seg(int x0, int y0, int x1, int y1, int w, uint16_t c)
{
    if(w == 1) {
        /* (cgemu) a selected line: four lines a pixel apart across it (from 1 above or left to 2 below or
           right), three if it is level or upright */
        bool steep = abs(y1 - y0) > abs(x1 - x0), axis = x0 == x1 || y0 == y1;
        for(int i = -1; i <= (axis ? 1 : 2); i++) {
            if(steep) seg_px(x0 + i, y0, x1 + i, y1, c);
            else seg_px(x0, y0 + i, x1, y1 + i, c);
        }
        return;
    }
    w--;                        /* 2: a round one's pieces, a diamond 3 across */
    for(int i = -w; i <= w; i++)
        for(int j = -w; j <= w; j++)
            if(abs(i) + abs(j) <= w) seg_px(x0 + i, y0 + j, x1 + i, y1 + j, c);
}

/* a circle or an arc (angles a0..a1 anticlockwise, world) of radius r pixels round (cx, cy) */
static void round_px(double cx, double cy, double r, double a0, double a1, bool whole, int w, uint16_t c)
{
    if(r <= 0 || r > 20000) return;
    int n = (int)(r * 2 * M_PI / 2) + 8;
    if(n > 4000) n = 4000;
    double span = whole ? 2 * M_PI : a1 - a0;
    int m = (int)(n * span / (2 * M_PI)) + 2;
    int lx = 0, ly = 0;
    for(int i = 0; i <= m; i++) {
        double a = a0 + span * i / m;
        int x = (int)floor(cx + r * cos(a) + 0.5), y = (int)floor(cy - r * sin(a) + 0.5);
        if(i) { if(w) thick_seg(lx, ly, x, y, w + 1, c); else seg_px(lx, ly, x, y, c); }
        lx = x; ly = y;
    }
}

/* the small diamond of a point */
static void dot(int x, int y, uint16_t c)
{
    for(int j = -2; j <= 2; j++)
        for(int i = -2 + abs(j); i <= 2 - abs(j); i++) px(x + i, y + j, c);
}

static void label_text(gob_t const *o, char *s)
{
    int L = (o->lab & 0xfff) - 1, p = o->lab >> 12;
    s[0] = 'A' + L % 26;
    if(L >= 26) sprintf(s + 1, "%d", L / 26);
    else s[1] = 0;
    s += strlen(s);
    for(int k = 0; k < p && k < 3; k++) *s++ = '\'';
    *s = 0;
}

//--- Measurements -------------------------------------------------------------------------------

/* kinds, in the order of the measurement box's list */
static int8_t const m_icon[] = { -1, 4, 0, 1, 2, 5, 6, 7, 9, 8, 6, 2, 3, 10, 11, 12 };

/* 9 significant digits, cut (the OS's: 2 x pi x 1.2 is 7.53982236) */
double nf_round15(double v);
static void num(double v, char *s)
{
    v = nf_round15(v);
    if(v == 0) { strcpy(s, "0"); return; }
    if(v < 0) { *s++ = '-'; v = -v; }
    int e = (int)floor(log10(v));
    double m = v / pow(10, e - 8);
    if(m >= 999999999.5) { e++; m /= 10; }
    long d = (long)(m + 1e-6);
    char dg[12];
    for(int i = 8; i >= 0; i--) { dg[i] = '0' + d % 10; d /= 10; }
    dg[9] = 0;
    int last = 8;
    while(last > 0 && dg[last] == '0') last--;
    if(e > 9 || e < -9) {
        *s++ = dg[0];
        if(last > 0) { *s++ = '.'; for(int i = 1; i <= last; i++) *s++ = dg[i]; }
        sprintf(s, "E%+03d", e);
        return;
    }
    if(e < 0) {
        *s++ = '0'; *s++ = '.';
        for(int i = -1; i > e; i--) *s++ = '0';
        for(int i = 0; i <= last; i++) *s++ = dg[i];
    }
    else {
        for(int i = 0; i <= (e > last ? e : last); i++) {
            *s++ = i <= 8 ? dg[i] : '0';
            if(i == e && i < last) *s++ = '.';
        }
    }
    *s = 0;
}

static int sel_list(int *s, int max)
{
    int n = 0;
    for(int i = 0; i < G->n; i++) if((G->o[i].fl & F_SEL) && G->o[i].k != GK_XF) { if(n < max) s[n] = i; n++; }
    return n;
}

static double poly_area(gob_t const *o)
{
    double a = 0;
    for(int j = 0; j < o->n; j++) {
        gob_t const *p = &G->o[G->v[o->a + j]], *q = &G->o[G->v[o->a + (j + 1) % o->n]];
        a += p->x * q->y - q->x * p->y;
    }
    return fabs(a) / 2;
}
static double poly_perim(gob_t const *o)
{
    double l = 0;
    for(int j = 0; j < o->n; j++) {
        gob_t const *p = &G->o[G->v[o->a + j]], *q = &G->o[G->v[o->a + (j + 1) % o->n]];
        l += dist(p->x, p->y, q->x, q->y);
    }
    return l;
}

static int angle_unit(void) { return set_get(SI_GEO_ANGLE); }    /* 0 Degree, 1 Radian */
static double ang_out(double rad) { return angle_unit() ? rad : rad * 180 / M_PI; }

/* V110GEOM: a figure picked whole (ALPHA, Select Figure: a polygon with its corners and sides, a
   semicircle or an arc with its points) measures as that figure (cgemu: a triangle's area) */
static bool m_part(gob_t const *f, int j)
{
    gob_t const *o = &G->o[j];
    int16_t ps[16];
    int np = 0;
    if(f->k == GK_POLY) for(int i = 0; i < f->n && np < 16; i++) ps[np++] = G->v[f->a + i];
    else { ps[np++] = f->a; ps[np++] = f->b; if(f->k == GK_ARC) ps[np++] = f->c; }
    bool a = false, b = false;
    for(int i = 0; i < np; i++) { if(ps[i] == j) return true; a |= ps[i] == o->a; b |= ps[i] == o->b; }
    return o->k == GK_SEG && a && b;
}
static int m_reduce(int *s, int ns, bool *fig)
{
    *fig = false;
    if(ns < 2) return ns;
    for(int i = 0; i < ns; i++) {
        gob_t const *f = &G->o[s[i]];
        if(f->k != GK_POLY && !rd_kind(f->k)) continue;
        bool all = true;
        for(int j = 0; j < ns && all; j++) if(j != i && !m_part(f, s[j])) all = false;
        if(all) { s[0] = s[i]; *fig = true; return 1; }
    }
    return ns;
}

/* the kinds a selection can show in the palette's order (cgemu), how many, and the one shown first */
static int m_kinds(int *s, int ns, int *k, int *def)
{
    int n = 0;
    bool fig;
    *def = 0;
    ns = m_reduce(s, ns, &fig);
    if(ns == 1) {
        gob_t const *o = &G->o[s[0]];
        if(pt_kind(o->k)) { k[n++] = M_XY; k[n++] = M_LABEL; }
        else if(o->k == GK_SEG) { k[n++] = M_LEN; k[n++] = M_SLOPE; k[n++] = M_EQN; k[n++] = M_LABEL; }
        else if(o->k == GK_VEC) { k[n++] = M_LEN; k[n++] = M_SLOPE; k[n++] = M_VEC; k[n++] = M_LABEL; *def = 2; }
        else if(ln_kind(o->k)) { k[n++] = M_SLOPE; k[n++] = M_EQN; k[n++] = M_LABEL; *def = 1; }
        else if(o->k == GK_POLY || (fig && o->k == GK_SEMI)) { k[n++] = M_PERIM; k[n++] = M_AREA; *def = 1; }
        else if(fig && o->k == GK_ARC) n = 0;
        else if(rd_kind(o->k)) { k[n++] = M_RAD; k[n++] = M_CIRC; k[n++] = M_AREA; k[n++] = M_EQN; k[n++] = M_LABEL; }
    }
    else if(ns == 2) {
        gob_t const *a = &G->o[s[0]], *b = &G->o[s[1]];
        if(pt_kind(a->k) && pt_kind(b->k)) k[n++] = M_LEN;
        else if(ln_kind(a->k) && ln_kind(b->k)) { k[n++] = M_ANGLE; k[n++] = M_SUPP; k[n++] = M_CONG; k[n++] = M_LEN; }
        else if((pt_kind(a->k) && ln_kind(b->k)) || (ln_kind(a->k) && pt_kind(b->k))) { k[n++] = M_LEN; k[n++] = M_ON; }
    }
    else if(ns == 3) {
        int p = 0;
        for(int i = 0; i < 3; i++) p += pt_kind(G->o[s[i]].k);
        if(p == 3) { k[n++] = M_PERIM; k[n++] = M_AREA; *def = 1; }
    }
    return n;
}

static int mkind = -1;          /* the measurement box's kind: an index into the selection's kinds, -1 its first */
#define MSEL 40
/* the selection as the measurement box reads it: its kinds (nk), the one shown (*m, an index in *ki) */
static int m_now(int *s, int *ns, int *k, int *nk, int *ki)
{
    int def, n = sel_list(s, MSEL);
    if(n > MSEL) n = 0;
    bool fig;
    *nk = n ? m_kinds(s, n, k, &def) : 0;
    *ns = n ? m_reduce(s, n, &fig) : 0;
    *ki = mkind >= 0 && mkind < *nk ? mkind : def;
    return *nk ? k[*ki] : M_NONE;
}

static double line_slope(gob_t const *o) { return (o->y2 - o->y) / (o->x2 - o->x); }
static bool seg_like(int k) { return k == GK_SEG || k == GK_VEC; }

/* how far (x, y) is from line object o (a segment: from its nearest point) */
static double pt_line_d(gob_t const *o, double x, double y)
{
    double dx = o->x2 - o->x, dy = o->y2 - o->y, l = dx * dx + dy * dy;
    if(l == 0) return dist(x, y, o->x, o->y);
    double t = ((x - o->x) * dx + (y - o->y) * dy) / l;
    if(seg_like(o->k) || o->k == GK_RAY) { if(t < 0) t = 0; }
    if(seg_like(o->k) && t > 1) t = 1;
    return dist(x, y, o->x + t * dx, o->y + t * dy);
}
static double ln_angle(gob_t const *o) { return atan2(o->y2 - o->y, o->x2 - o->x); }

/* the angle between two line objects (radians): at a shared end, the one between them; else 0..pi/2 */
static double two_angle(gob_t const *o, gob_t const *p)
{
    double ax = o->x, ay = o->y, bx = o->x2, by = o->y2, cx = p->x, cy = p->y, dx = p->x2, dy = p->y2;
    double vx0, vy0, vx1, vy1;
    bool shared = true;
    if(ax == cx && ay == cy) { vx0 = bx - ax; vy0 = by - ay; vx1 = dx - cx; vy1 = dy - cy; }
    else if(ax == dx && ay == dy) { vx0 = bx - ax; vy0 = by - ay; vx1 = cx - dx; vy1 = cy - dy; }
    else if(bx == cx && by == cy) { vx0 = ax - bx; vy0 = ay - by; vx1 = dx - cx; vy1 = dy - cy; }
    else if(bx == dx && by == dy) { vx0 = ax - bx; vy0 = ay - by; vx1 = cx - dx; vy1 = cy - dy; }
    else { shared = false; vx0 = bx - ax; vy0 = by - ay; vx1 = dx - cx; vy1 = dy - cy; }
    double t = fabs(atan2(vx0 * vy1 - vy0 * vx1, vx0 * vx1 + vy0 * vy1));
    if(!shared && t > M_PI / 2) t = M_PI - t;
    return t;
}

/* a point's coordinate: 4 decimals, cut (cgemu: 3.57770876 is 3.5777; with -0.89442719 the pair
   is cut to 13 characters, "3.5777,-0.894") */
static void xy_num(double v, char *s)
{
    v = nf_round15(v);
    double a = floor(fabs(v) * 1e4 + 1e-6);
    if(a == 0) { strcpy(s, "0"); return; }
    if(a >= 1e14) { num(v, s); return; }
    long long w = (long long)(a / 1e4), f = (long long)(a - (double)w * 1e4);
    sprintf(s, "%s%lld", v < 0 ? "-" : "", w);
    if(f) {
        char d[8];
        sprintf(d, "%04lld", f);
        for(int i = 3; i > 0 && d[i] == '0'; i--) d[i] = 0;
        sprintf(s + strlen(s), ".%s", d);
    }
}

static void eq_term(char *out, double v, char const *x)
{
    char a[24];
    if(nf_round15(v) == 0) return;
    num(fabs(v), a);
    sprintf(out + strlen(out), "%s%s%s", v < 0 ? "-" : "+", strcmp(a, "1") || !*x ? a : "", x);
}

/* the value of kind m for the selection, as text (false: none) */
static bool m_text(int *s, int ns, int m, char *out)
{
    char a[24], b[24];
    gob_t const *o = &G->o[s[0]], *p = ns > 1 ? &G->o[s[1]] : NULL;
    out[0] = 0;
    switch(m) {
    case M_XY: xy_num(o->x, a); xy_num(o->y, b); sprintf(out, "%s,%s", a, b); out[13] = 0; return true;
    case M_LEN:
        if(ns == 1) { num(dist(o->x, o->y, o->x2, o->y2), out); return true; }
        if(pt_kind(o->k) && pt_kind(p->k)) { num(dist(o->x, o->y, p->x, p->y), out); return true; }
        if(ln_kind(o->k) && ln_kind(p->k)) {
            /* (cgemu: two sides of a triangle, 0) the nearest two points */
            double xs[2], ys[2], d;
            if(meet(o, p, xs, ys) && pt_line_d(o, xs[0], ys[0]) < 1e-9 && pt_line_d(p, xs[0], ys[0]) < 1e-9) d = 0;
            else {
                d = fmin(fmin(pt_line_d(o, p->x, p->y), pt_line_d(o, p->x2, p->y2)),
                         fmin(pt_line_d(p, o->x, o->y), pt_line_d(p, o->x2, o->y2)));
                if(!seg_like(o->k) || !seg_like(p->k)) {
                    double c = fabs(sin(two_angle(o, p)));
                    if(c > 1e-12) d = 0;
                }
            }
            num(d, out);
            return true;
        }
        if(ln_kind(o->k)) { gob_t const *t = o; o = p; p = t; }
        num(pt_line_d(p, o->x, o->y), out);
        return true;
    case M_ON:
        if(ln_kind(o->k)) { gob_t const *t = o; o = p; p = t; }
        strcpy(out, pt_line_d(p, o->x, o->y) < 1e-9 ? "Yes" : "No");
        return true;
    case M_CONG:
        strcpy(out, fabs(dist(o->x, o->y, o->x2, o->y2) - dist(p->x, p->y, p->x2, p->y2)) < 1e-9 ? "Yes" : "No");
        return true;
    case M_SLOPE:
        if(o->x2 == o->x) return true;
        num(line_slope(o), out); return true;
    case M_EQN:
        if(rd_kind(o->k)) {
            /* (cgemu) X²+Y²-1.44=0 */
            strcpy(out, "X\xE5\xC2+Y\xE5\xC2");
            eq_term(out, -2 * o->x, "X"); eq_term(out, -2 * o->y, "Y");
            eq_term(out, o->x * o->x + o->y * o->y - o->r * o->r, "");
            strcat(out, "=0");
            return true;
        }
        if(fabs(o->x2 - o->x) < 1e-12) { num(o->x, a); sprintf(out, "X=%s", a); return true; }
        {
            /* (cgemu) Y=-0.5X+2.4 */
            double k = line_slope(o), c = o->y - k * o->x;
            strcpy(out, "Y=");
            if(nf_round15(k) != 0) { num(k, a); sprintf(out + 2, "%sX", strcmp(a, "1") ? strcmp(a, "-1") ? a : "-" : ""); }
            if(nf_round15(k) == 0) num(c, out + 2);
            else eq_term(out, c, "");
            return true;
        }
    case M_RAD: num(o->r, out); return true;
    case M_CIRC: num(o->k == GK_CIRC ? 2 * M_PI * o->r : o->r * (o->y2 - o->x2), out); return true;
    case M_ARC: num(o->r * (o->y2 - o->x2), out); return true;
    case M_AREA:
        if(ns == 3) {
            gob_t const *q = &G->o[s[2]];
            num(fabs((p->x - o->x) * (q->y - o->y) - (q->x - o->x) * (p->y - o->y)) / 2, out);
            return true;
        }
        if(o->k == GK_POLY) num(poly_area(o), out);
        else num(o->k == GK_CIRC ? M_PI * o->r * o->r : o->r * o->r * (o->y2 - o->x2) / 2, out);
        return true;
    case M_PERIM:
        if(ns == 3) {
            gob_t const *q = &G->o[s[2]];
            num(dist(o->x, o->y, p->x, p->y) + dist(p->x, p->y, q->x, q->y) + dist(q->x, q->y, o->x, o->y), out);
            return true;
        }
        num(o->k == GK_POLY ? poly_perim(o) : o->r * (o->y2 - o->x2) + 2 * o->r, out);
        return true;
    case M_VEC: num(o->x2 - o->x, a); num(o->y2 - o->y, b); sprintf(out, "%s,%s", a, b); return true;
    case M_ANGLE: case M_SUPP: {
        double t;
        if(ns == 1) t = o->y2 - o->x2;
        else t = two_angle(o, p);
        if(m == M_SUPP) t = M_PI - t;
        num(ang_out(t), out);
        return true;
    }
    case M_LABEL:
        if(pt_kind(o->k)) label_text(o, out);
        return true;
    }
    return false;
}

//--- The screen ---------------------------------------------------------------------------------------

/* tools (Draw 1-8, Draw Special 1-7, View 2-7, Construct 1-8, Transformations 1-6): picture tool - 1 */
enum { T_NONE, T_POINT, T_SEG, T_LINE, T_RAY, T_VEC, T_CIRC, T_ARC, T_SEMI,
       T_TRI, T_ISO, T_RECT, T_SQ, T_POLY, T_NGON, T_FUNC,
       T_ZBOX, T_PAN, T_SCROLL, T_ZIN, T_ZOUT, T_ZFIT,
       T_PBIS, T_PERP, T_MID, T_INT, T_ABIS, T_PAR, T_TAN, T_ATT,
       T_REFL, T_TRV, T_TRS, T_ROT, T_DIL, T_PREF, T_N };

static int tool;                /* on now (its picture in the tab) */
static int npick;               /* points or objects taken so far for it */
static int pick[16];            /* each: an object, or -1: a new place */
static double pkx[16], pky[16];
static int ngon_n = 5;
static int hv = -1;             /* under the pointer */
static bool mbox;               /* the measurement box is up */
static bool mraise, mjust;
static bool mdeg;               /* (cgemu) UP out of the box: the status bar keeps "Deg" (BACK out of it, or the
                                   box shut, shows the measurement again) */      /* (cgemu) the drawing 14 px up for the box, from VARIABLE until the box shuts,
                                   or a BACK straight after the VARIABLE that opened it */
static int mfocus;              /* 0 the drawing, 1 the kinds' "^", 2 the value, 3 the lock, 4 the right "^" */
static bool grasp;              /* XTT: the selection moves with the pointer */
static bool go_home;
static char msg[40];            /* a word in the status bar for one key */

static uint16_t const arrow[24] = { 0x8000, 0xc000, 0xe000, 0xf000, 0xf800, 0xfc00, 0xfe00, 0xff00, 0xff80, 0xffc0,
    0xffe0, 0xfff0, 0xfff8, 0xfff0, 0xffc0, 0xff00, 0xff80, 0xf380, 0xc1c0, 0x01c0, 0x00e0, 0x00e0, 0x0070, 0x0060 };

/* the TOOLS key's picture (17 x 17, measured at 359, 189) */
static void tools_key(int x, int y)
{
    static uint8_t const w[17] = { 5, 9, 13, 13, 15, 15, 17, 17, 17, 17, 17, 15, 15, 13, 13, 9, 5 };
    for(int j = 0; j < 17; j++) {
        int h = w[j] / 2;
        for(int i = 8 - h; i <= 8 + h; i++) {
            bool hole = j >= 7 && j <= 9 && (i == 2 || i == 3 || i == 4 || i == 7 || i == 8 || i == 9 || i == 12 || i == 13 || i == 14);
            if(!hole) px(x + i, y + j, OS_BLACK);
        }
    }
}

/* the tool's tab at the top right (rows 24-65; its left edge rounded) */
static void tool_tab(int icon)
{
    static int8_t const e0[42] = { 5, 3, 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 5 };
    static int8_t const e1[42] = { 44, 5, 3, 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 5, 44 };
    int x0 = at_right(339);
    for(int j = 0; j < 42; j++) {
        int y = 24 + j;
        int a = e0[j], b = j == 0 || j == 41 ? FR_W - 1 - x0 : e1[j];
        for(int i = a; i <= b; i++) px(x0 + i, y, OS_BLACK);
        if(j > 0 && j < 41) {
            for(int i = b + 1; i < FR_W - x0; i++) px(x0 + i, y, OS_WHITE);
            if(j >= 1 && j <= 40)
                dsubimage(FR_X + x0 + b + 1, FR_Y + y, &img_geom_icons, b + 1 - 1, (icon * 40) + j - 1, 44 - b, 1, DIMAGE_NONE);
        }
    }
}

static bool no_word;            /* the status bar without its angle word (under Settings) */
/* what a tool asks for, in the status bar (cgemu) */
static char const *tool_prompt(void)
{
    switch(tool) {
    case T_REFL: return "Select Axis";
    case T_TRS: return "Select Vector";
    case T_ROT: return "Select Center of Rotation";
    case T_DIL: return "Select Center of Dilation";
    case T_PREF: return "Select Center Point";
    case T_TAN: return "Select Curve";
    }
    return NULL;
}
static void status_bar(void)
{
    os_status(&img_ps_status);
    if(no_word) return;
    int s[MSEL], ns, k[8], nk, ki, m = m_now(s, &ns, k, &nk, &ki);
    char t[48];
    char const *p = msg[0] ? msg : tool_prompt();
    if(p) put(39, 3, OSF_MENU, OS_WHITE, p);
    else if(!(mbox && mfocus) && !mdeg && !grasp && m && m_text(s, ns, m, t) && t[0])
        put(39, 3, OSF_MENU, OS_WHITE, t);
    else
        dsubimage(FR_X + 77, FR_Y, angle_unit() ? &img_calc_status : &img_calc_status_deg, 77, 0, 25, 23, DIMAGE_NONE);
}

static void grid_axes(void)
{
    int gr = set_get(SI_GEO_GRID), ax = set_get(SI_GEO_AXES);
    double sp = set_gridspace / 100.0;
    if(gr != 1 && sp > 0 && sp * vs >= 4) {
        double x0 = floor(s2wx(0) / sp) * sp, y0 = floor(s2wy(FR_H) / sp) * sp;
        for(double x = x0; x <= s2wx(FR_W) + sp; x += sp) {
            double sx, sy;
            w2s(x, 0, &sx, &sy);
            int X = (int)floor(sx + 0.5);
            if(gr == 2) for(int y = TOP; y < FR_H; y++) px(X, y, 0xc618);
            else for(double y = y0; y <= s2wy(TOP) + sp; y += sp) { w2s(x, y, &sx, &sy); px(X, (int)floor(sy + 0.5), 0x8410); }
        }
        if(gr == 2) for(double y = y0; y <= s2wy(TOP) + sp; y += sp) {
            double sx, sy;
            w2s(0, y, &sx, &sy);
            int Y = (int)floor(sy + 0.5);
            for(int x = 0; x < FR_W; x++) px(x, Y, 0xc618);
        }
    }
    if(ax != 1) {
        double sx, sy;
        w2s(0, 0, &sx, &sy);
        int X = (int)floor(sx + 0.5), Y = (int)floor(sy + 0.5);
        for(int x = 0; x < FR_W; x++) px(x, Y, OS_BLACK);
        for(int y = TOP; y < FR_H; y++) px(X, y, OS_BLACK);
        if(ax == 2 && sp > 0 && sp * vs >= 4) {
            for(double x = floor(s2wx(0) / sp) * sp; x <= s2wx(FR_W); x += sp) { w2s(x, 0, &sx, &sy); px((int)floor(sx + .5), Y - 1, OS_BLACK); px((int)floor(sx + .5), Y + 1, OS_BLACK); }
            for(double y = floor(s2wy(FR_H) / sp) * sp; y <= s2wy(TOP); y += sp) { w2s(0, y, &sx, &sy); px(X - 1, (int)floor(sy + .5), OS_BLACK); px(X + 1, (int)floor(sy + .5), OS_BLACK); }
        }
    }
}

static void spt_xy(double x, double y, int *X, int *Y)
{
    double sx, sy;
    w2s(x, y, &sx, &sy);
    *X = (int)floor(sx + 0.5); *Y = (int)floor(sy + 0.5);
}
static void spt(gob_t const *o, int *x, int *y) { spt_xy(o->x, o->y, x, y); }

/* the marks on an object (measured, cgemu): under the pointer, hollow squares 20 px across with a 4 px
   edge; selected, filled squares 13 px across; both inverting what is under them */
static void xbox(int cx, int cy, bool hollow)
{
    int a = hollow ? -9 : -6, b = hollow ? 10 : 6;
    for(int j = a; j <= b; j++)
        for(int i = a; i <= b; i++)
            if(!hollow || j < a + 4 || j > b - 4 || i < a + 4 || i > b - 4)
                px(cx + i, cy + j, getpx(cx + i, cy + j) == OS_BLACK ? OS_WHITE : OS_BLACK);
}
static void handle(int x, int y, int style) { if(style) xbox(x, y, style == 1); }

/* the equal sides' tick marks (fixed figures): count across the middle of p-q */
static void ticks(int x0, int y0, int x1, int y1, int n)
{
    double dx = x1 - x0, dy = y1 - y0, l = hypot(dx, dy);
    if(l < 1) return;
    dx /= l; dy /= l;
    for(int k = 0; k < n; k++) {
        double o = (k - (n - 1) / 2.0) * 6, cx = (x0 + x1) / 2.0 + o * dx, cy = (y0 + y1) / 2.0 + o * dy;
        seg_px((int)floor(cx - 9 * dy + .5), (int)floor(cy + 9 * dx + .5), (int)floor(cx + 9 * dy + .5), (int)floor(cy - 9 * dx + .5), OS_BLACK);
    }
}

static double fval(gob_t const *o, double x, bool *ok);
static void draw_curve(gob_t const *o, int style)      /* 0 plain, 1 under the pointer, 2 selected */
{
    uint16_t c = style == 1 ? YELLOW : OS_BLACK;
    int w = style == 2 ? 1 : 0;
    if(o->k == GK_TEXT) {
        int x, y;
        spt_xy(o->t, o->u, &x, &y);
        int r = put(x, y, OSF_MENU, OS_BLACK, G->s[o->c]);
        if(style) for(int j = y; j < y + 18; j++) for(int i = x; i < r; i++) px(i, j, getpx(i, j) == OS_BLACK ? OS_WHITE : OS_BLACK);
        return;
    }
    if(o->k == GK_FUNC) {
        bool had = false;
        int ly = 0;
        for(int x = 0; x < FR_W; x++) {
            bool ok;
            double y = fval(o, s2wx(x), &ok), sx, sy;
            w2s(0, y, &sx, &sy);
            if(ok && fabs(sy) < 30000) {
                int Y = (int)floor(sy + .5);
                if(had && abs(Y - ly) < FR_H) { if(w) thick_seg(x - 1, ly, x, Y, 1, OS_BLACK); else seg_px(x - 1, ly, x, Y, c); }
                ly = Y; had = true;
            }
            else had = false;
        }
        return;
    }
    if(ln_kind(o->k)) {
        int xa, ya, xb, yb;
        if(!line_ends(o, &xa, &ya, &xb, &yb)) return;
        if(w) thick_seg(xa, ya, xb, yb, 1, OS_BLACK); else seg_px(xa, ya, xb, yb, c);
        if(o->k == GK_SEG || o->k == GK_VEC || o->k == GK_RAY) {      /* the marks a third of the way from each end (a ray: of A B, cgemu) */
            int ax, ay, bx, by;
            spt_xy(o->x, o->y, &ax, &ay); spt_xy(o->x2, o->y2, &bx, &by);
            xa = ax; ya = ay; xb = bx; yb = by;
        }
        if(o->k == GK_VEC) {
            double sx0, sy0, sx1, sy1;
            w2s(o->x, o->y, &sx0, &sy0); w2s(o->x2, o->y2, &sx1, &sy1);
            double a = atan2(sy1 - sy0, sx1 - sx0);
            for(int s = -1; s <= 1; s += 2) {
                double b = a + M_PI + s * 0.45;
                seg_px((int)floor(sx1 + .5), (int)floor(sy1 + .5), (int)floor(sx1 + 8 * cos(b) + .5), (int)floor(sy1 + 8 * sin(b) + .5), c);
            }
        }
        handle((xa * 2 + xb + 1) / 3, (ya * 2 + yb + 1) / 3, style); handle((xa + xb * 2 + 1) / 3, (ya + yb * 2 + 1) / 3, style);
    }
    else if(rd_kind(o->k)) {
        double cx, cy;
        w2s(o->x, o->y, &cx, &cy);
        round_px(cx, cy, o->r * vs, o->x2, o->y2, o->k == GK_CIRC, w, c);
        if(o->k == GK_CIRC) {
            int r = (int)(o->r * vs * 0.7071 + 0.5), X = (int)floor(cx + .5), Y = (int)floor(cy + .5);
            handle(X - r, Y - r, style); handle(X + r, Y - r, style); handle(X - r, Y + r, style); handle(X + r, Y + r, style);
        }
    }
    else if(o->k == GK_POLY) {
        for(int j = 0; j < o->n; j++) {
            int x0, y0, x1, y1;
            spt(&G->o[G->v[o->a + j]], &x0, &y0); spt(&G->o[G->v[o->a + (j + 1) % o->n]], &x1, &y1);
            if(w) thick_seg(x0, y0, x1, y1, 1, OS_BLACK); else seg_px(x0, y0, x1, y1, c);
            int nt = (o->c >> (2 * j)) & 3;
            if(nt && style != 1 && j < 8) ticks(x0, y0, x1, y1, nt);
        }
    }
}

static void draw_point(int i, int style)
{
    gob_t const *o = &G->o[i];
    int x, y;
    spt(o, &x, &y);
    if(style == 2) {
        /* selected: a black box with a white hole */
        for(int j = -6; j <= 6; j++) for(int k = -6; k <= 6; k++)
            px(x + k, y + j, k * k + j * j <= 13 ? OS_WHITE : OS_BLACK);
        px(x, y, OS_BLACK);
    }
    else if(style == 1) {
        /* under the pointer: a yellow dot in a black ring 19 px across, 4 thick */
        for(int j = -9; j <= 9; j++) for(int k = -9; k <= 9; k++)       /* inverting what is there */
            if(abs(j) >= 6 || abs(k) >= 6) px(x + k, y + j, getpx(x + k, y + j) == OS_BLACK ? OS_WHITE : OS_BLACK);
        dot(x, y, YELLOW);
    }
    else dot(x, y, OS_BLACK);
}

/* a point's letter: away from the lines that meet there */
static void draw_label(int i)
{
    gob_t const *o = &G->o[i];
    if(!o->lab) return;
    int x, y;
    spt(o, &x, &y);
    /* the OS's side: away from the middle of the screen as opened, world (0, 0) (seen in 7 figures:
       right of it right, else left; above it up, else down) */
    double dx = o->x, dy = -o->y;
    char s[8];
    label_text(o, s);
    int w = os_text_width(OSF_MENU, s);
    int lx = dx > 0 ? x + 2 : x - w;
    int ly = dy < 0 ? y - 14 : y + 2;
    put(lx, ly, OSF_MENU, OS_BLACK, s);
}

/* the first point of a figure being drawn: a small cross */
static void cross(int x, int y)
{
    for(int k = -2; k <= 2; k++) { px(x + k, y, OS_BLACK); px(x, y + k, OS_BLACK); }
}

static void rubber(void);
static void box_figure(void);
static int gx0, gy0;
static bool gpan;
static void grasp_box(int *x0, int *y0, int *x1, int *y1);
static void bits32(int x, int y, uint32_t const *r, int h, int w, uint16_t c);
static int imin(int a, int b) { return a < b ? a : b; }
static int imax(int a, int b) { return a > b ? a : b; }
/* Grasp's pointer (cgemu: XTT), its top left at the pointer */
static uint32_t const hand[23] = { 0x00f78000, 0x1fffc000, 0x3f8ce000, 0x71c66000, 0xe0e33000, 0xc4713000, 0xce381800, 0xcf101800,
    0xfb800c00, 0x71800c00, 0x01c00c00, 0x78c00c00, 0xfcc00c00, 0xcec00c00, 0xc7c00600, 0xe1800600, 0x70000300, 0x38000300,
    0x1e000000, 0x07c00000, 0x00f80000, 0x003f0000, 0x00070000 };
static void set_tool(int t);
static void mbox_draw(void);

static void draw_screen(void)
{
    yoff = mbox && mraise ? 14 : 0;
    os_clear();
    bar(0, TOP, FR_W - 1, FR_H - 1, OS_WHITE);
    grid_axes();
    for(int z = -1; z <= 1; z++)
        for(int pass = 0; pass < 2; pass++)
            for(int i = 0; i < G->n; i++) {
                gob_t const *o = &G->o[i];
                if((o->fl & (F_HIDE | F_BAD)) || pt_kind(o->k) || o->k == GK_XF || o->z != z) continue;
                bool s = o->fl & F_SEL;
                if(pass == (s || i == hv)) draw_curve(o, s ? 2 : i == hv ? 1 : 0);
            }
    for(int i = 0; i < G->n; i++) {
        gob_t const *o = &G->o[i];
        if((o->fl & (F_HIDE | F_BAD)) || !pt_kind(o->k)) continue;
        draw_point(i, (o->fl & F_SEL) ? 2 : 0);
    }
    if(hv >= 0 && pt_kind(G->o[hv].k) && !(G->o[hv].fl & (F_SEL | F_HIDE | F_BAD))) draw_point(hv, 1);
    for(int i = 0; i < G->n; i++)
        if(!(G->o[i].fl & (F_HIDE | F_BAD)) && pt_kind(G->o[i].k)) draw_label(i);
    rubber();
    if(G->n == 0 && !mbox) {
        put(at_right(236), at_bottom(189), OSF_MENU, OS_BLACK, "Press [TOOLS]");
        tools_key(at_right(359), at_bottom(189));
    }
    if(grasp && tool != T_PAN) tool_tab(35);
    else if(tool && tool <= T_PREF) tool_tab(tool - 1);
    if(grasp && !gpan) {           /* where the selection goes */
        int x0, y0, x1, y1, dx = mx - gx0, dy = my - gy0;
        grasp_box(&x0, &y0, &x1, &y1);
        for(int x = x0; x <= x1; x++) { px(x + dx, y0 + dy, OS_BLACK); px(x + dx, y1 + dy, OS_BLACK); }
        for(int y = y0; y <= y1; y++) { px(x0 + dx, y + dy, OS_BLACK); px(x1 + dx, y + dy, OS_BLACK); }
    }
    if(tool == T_ZBOX && npick) {   /* the zoom box (pink) */
        int ax, ay;
        spt_xy(pkx[0], pky[0], &ax, &ay);
        for(int x = imin(ax, mx); x <= imax(ax, mx); x++) { px(x, ay, PINK); px(x, my, PINK); }
        for(int y = imin(ay, my); y <= imax(ay, my); y++) { px(ax, y, PINK); px(mx, y, PINK); }
    }
    yoff = 0;
    status_bar();
    if(mbox) mbox_draw();
    if(grasp || tool == T_PAN) bits32(mx, my, hand, 23, 24, PINK);
    else if(!(mbox && mfocus) && tool != T_SCROLL) bits16(mx, my, arrow, 24, PINK);
}

//--- What is under the pointer ---------------------------------------------------------------------

static double seg_d(double px_, double py_, double x0, double y0, double x1, double y1)
{
    double dx = x1 - x0, dy = y1 - y0, l = dx * dx + dy * dy;
    double t = l > 0 ? ((px_ - x0) * dx + (py_ - y0) * dy) / l : 0;
    if(t < 0) t = 0;
    if(t > 1) t = 1;
    return hypot(px_ - x0 - t * dx, py_ - y0 - t * dy);
}

static double curve_d(gob_t const *o, int x, int y)
{
    if(ln_kind(o->k)) {
        int xa, ya, xb, yb;
        if(!line_ends(o, &xa, &ya, &xb, &yb)) return 1e9;
        return seg_d(x, y, xa, ya, xb, yb);
    }
    if(rd_kind(o->k)) {
        double cx, cy;
        w2s(o->x, o->y, &cx, &cy);
        double d = fabs(hypot(x - cx, y - cy) - o->r * vs);
        if(o->k != GK_CIRC) {
            double a = atan2(cy - y, x - cx);
            while(a < o->x2) a += 2 * M_PI;
            if(a > o->y2 + 1e-9) return 1e9;
        }
        return d;
    }
    if(o->k == GK_POLY) {
        double best = 1e9;
        for(int j = 0; j < o->n; j++) {
            int x0, y0, x1, y1;
            spt(&G->o[G->v[o->a + j]], &x0, &y0); spt(&G->o[G->v[o->a + (j + 1) % o->n]], &x1, &y1);
            double d = seg_d(x, y, x0, y0, x1, y1);
            if(d < best) best = d;
        }
        return best;
    }
    if(o->k == GK_TEXT) {
        int X, Y;
        spt_xy(o->t, o->u, &X, &Y);
        return x >= X && x < X + os_text_width(OSF_MENU, G->s[o->c]) && y >= Y && y < Y + 18 ? 0 : 1e9;
    }
    if(o->k == GK_FUNC) {
        bool ok;
        double v = fval(o, s2wx(x), &ok), sx, sy;
        w2s(0, v, &sx, &sy);
        return ok ? fabs(sy - y) : 1e9;
    }
    return 1e9;
}

/* the point under the pointer (6 px), else the nearest curve (4 px), else -1 */
static int under(bool points_only)
{
    int best = -1;
    double bd = 1e9;
    for(int i = 0; i < G->n; i++) {
        gob_t const *o = &G->o[i];
        if((o->fl & (F_HIDE | F_BAD)) || !pt_kind(o->k)) continue;
        int x, y;
        spt(o, &x, &y);
        if(abs(x - mx) <= 6 && abs(y - my) <= 6) {
            double d = hypot(x - mx, y - my);
            if(d < bd) { bd = d; best = i; }
        }
    }
    if(best >= 0 || points_only) return best;
    for(int pass = 0; pass < 2 && best < 0; pass++)     /* a polygon only where none of its sides is */
        for(int i = 0; i < G->n; i++) {
            gob_t const *o = &G->o[i];
            if((o->fl & (F_HIDE | F_BAD)) || pt_kind(o->k) || o->k == GK_XF || (o->k == GK_POLY) != pass) continue;
            double d = curve_d(o, mx, my);
            if(d <= 4 && d < bd) { bd = d; best = i; }
        }
    return best;
}

//--- Selecting --------------------------------------------------------------------------------------

static uint16_t sel_seq;
static void select_one(int i, bool on)
{
    gob_t *o = &G->o[i];
    if(on) { o->fl |= F_SEL; o->sq = ++sel_seq; }
    else o->fl &= ~F_SEL;
    mkind = -1;
}
static void deselect_all(void) { for(int i = 0; i < G->n; i++) G->o[i].fl &= ~F_SEL; mkind = -1; }
static void select_all(void) { for(int i = 0; i < G->n; i++) if(!(G->o[i].fl & (F_HIDE | F_BAD)) && G->o[i].k != GK_XF) select_one(i, true); }

/* the selection in the order it was made */
static int sel_ordered(int *s, int max)
{
    int n = sel_list(s, max);
    if(n > max) return n;
    for(int i = 1; i < n; i++)
        for(int j = i; j > 0 && G->o[s[j]].sq < G->o[s[j - 1]].sq; j--) { int t = s[j]; s[j] = s[j - 1]; s[j - 1] = t; }
    return n;
}

/* ALPHA, Edit > Select Figure: what is under the pointer and everything joined to it */
static void select_figure(void)
{
    int i = hv >= 0 ? hv : under(false);
    if(i < 0) return;
    select_one(i, true);
    for(bool more = true; more; ) {
        more = false;
        for(int j = 0; j < G->n; j++) {
            gob_t *o = &G->o[j];
            if((o->fl & (F_HIDE | F_BAD)) || o->k == GK_XF) continue;
            bool sel = o->fl & F_SEL;
            /* a selected figure takes its points; a figure on a selected point comes too */
            for(int m = 0; m < G->n; m++) {
                gob_t *p = &G->o[m];
                if(m == j || !(p->fl & F_SEL)) continue;
                bool link = uses(o, m) || uses(p, j);
                if(link && !sel) { select_one(j, true); sel = more = true; }
            }
        }
    }
}

//--- Tools ---------------------------------------------------------------------------------------

/* points a tool takes (0: it works on the selection) */
static int tool_points(int t)
{
    switch(t) {
    case T_POINT: return 1;
    case T_SEG: case T_LINE: case T_RAY: case T_VEC: case T_CIRC: case T_SEMI: case T_NGON: return 2;
    case T_TRI: case T_ISO: case T_RECT: case T_SQ: return 2;          /* a box's corners */
    case T_ARC: return 3;
    case T_POLY: return 99;
    }
    return 0;
}

/* a pick made into a point object (a new one as needed) */
static int pick_point(int k)
{
    int p = pick[k];
    if(p >= 0) return p;
    if(p <= -1000) {
        gob_t const *c = &G->o[-1000 - p];
        return add(GK_ON, -1000 - p, -1, -1, on_t(c, pkx[k], pky[k]), 0);
    }
    int i = add(GK_PT, -1, -1, -1, pkx[k], pky[k]);
    if(i >= 0 && tool != T_POINT) G->o[i].fl |= F_AUTO;
    return i;
}

static void figure_done(void)
{
    remember();
    int n = npick, p[16];
    if(tool == T_POLY && n >= 2 && pick[n - 1] == pick[0] && pick[0] >= 0) n--;
    if(tool >= T_TRI && tool <= T_SQ) { box_figure(); npick = 0; eval_all(); set_tool(T_NONE); return; }
    for(int k = 0; k < n; k++) p[k] = pick_point(k);
    switch(tool) {
    case T_SEG: add(GK_SEG, p[0], p[1], -1, 0, 0); break;
    case T_LINE: add(GK_LINE, p[0], p[1], -1, 0, 0); break;
    case T_RAY: add(GK_RAY, p[0], p[1], -1, 0, 0); break;
    case T_VEC: add(GK_VEC, p[0], p[1], -1, 0, 0); break;
    case T_CIRC: add(GK_CIRC, p[0], p[1], -1, 0, 0); break;
    case T_ARC: add(GK_ARC, p[0], p[1], p[2], 0, 0); break;
    case T_SEMI: add(GK_SEMI, p[0], p[1], -1, 0, 0); break;
    case T_POLY: { int16_t v[16]; for(int k = 0; k < n; k++) v[k] = p[k]; add_poly_sides(v, n); break; }
    case T_NGON: {
        /* the centre and a corner: the rest round it (A on the corner taken) */
        gob_t const *c = &G->o[p[0]], *a = &G->o[p[1]];
        int16_t v[12];
        v[0] = p[1];
        for(int k = 1; k < ngon_n; k++) {
            int f = add(GK_XF, p[0], -1, -1, 2 * M_PI * k / ngon_n, 0);
            if(f < 0) break;
            G->o[f].n = XF_ROT;
            v[k] = add(GK_XPT, p[1], f, -1, 0, 0);
            if(v[k] < 0) break;
        }
        (void)c; (void)a;
        add_poly_sides(v, ngon_n);
        break;
    }
    }
    npick = 0;
    eval_all();
}

static void tool_ok(void)
{
    if(!tool_points(tool)) return;
    int i = under(false);
    double wx = s2wx(mx), wy = s2wy(my);
    int p = -1;
    if(tool >= T_TRI && tool <= T_SQ) i = -1;
    if(i >= 0 && pt_kind(G->o[i].k)) p = i;
    else if(i >= 0 && tool != T_NGON) p = -1000 - i;
    if(tool == T_POINT) {
        if(p >= 0) return;
        remember();
        pick[0] = p; pkx[0] = wx; pky[0] = wy;
        pick_point(0);
        eval_all();
        return;
    }
    /* the same place twice: nothing (a polygon closes on its first point) */
    if(npick && p >= 0 && p == pick[npick - 1]) return;
    pick[npick] = p; pkx[npick] = wx; pky[npick] = wy;
    npick++;
    if(tool == T_POLY) {
        if((npick >= 3 && p >= 0 && p == pick[0]) || npick >= 16) figure_done();
        else if(npick >= 3 && pick[0] < 0 && hypot((s2wx(mx) - pkx[0]) * vs, (s2wy(my) - pky[0]) * vs) <= 6) { pick[npick - 1] = pick[0] = pick_point(0); figure_done(); }
        return;
    }
    if(npick >= tool_points(tool)) figure_done();
}

/* the figure so far, to the pointer */
/* the rubber band's lines: inverting, from the pixel after (x0, y0) (cgemu: over the first place's cross
   they leave white) */
static void xseg(int x0, int y0, int x1, int y1)
{
    int dx = x1 - x0, dy = y1 - y0, n = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    for(int i = 1; i <= n; i++) {
        int x = x0 + (int)ceil((double)dx * i / n - .5), y = y0 + (int)ceil((double)dy * i / n - .5);
        px(x, y, getpx(x, y) == OS_BLACK ? OS_WHITE : OS_BLACK);
    }
}

static void rubber(void)
{
    if(!npick) return;
    int x[16], y[16];
    for(int k = 0; k < npick; k++) {
        double sx, sy;
        if(pick[k] >= 0) w2s(G->o[pick[k]].x, G->o[pick[k]].y, &sx, &sy);
        else w2s(pkx[k], pky[k], &sx, &sy);
        x[k] = (int)floor(sx + .5); y[k] = (int)floor(sy + .5);
        if(pick[k] < 0) cross(x[k], y[k]);
    }
    if(tool >= T_TRI && tool <= T_SQ) {
        xseg(x[0], y[0], mx, y[0]); xseg(mx, y[0], mx, my);
        xseg(mx, my, x[0], my); if(my != y[0]) xseg(x[0], my, x[0], y[0] + (my > y[0] ? 1 : -1));
    }
    else if(tool == T_CIRC || tool == T_NGON) round_px(x[0], y[0], hypot(mx - x[0], my - y[0]), 0, 0, true, 0, OS_BLACK);
    else if(tool == T_ARC && npick == 2) {
        double r = hypot(x[1] - x[0], y[1] - y[0]), a0 = atan2(y[0] - y[1], x[1] - x[0]), a1 = atan2(y[0] - my, mx - x[0]);
        while(a1 <= a0) a1 += 2 * M_PI;
        round_px(x[0], y[0], r, a0, a1, false, 0, OS_BLACK);
    }
    else if(tool == T_ARC) seg_px(x[0], y[0], mx, my, OS_BLACK);
    else if(tool == T_SEMI) {
        double cx = (x[0] + mx) / 2.0, cy = (y[0] + my) / 2.0, a0 = atan2(cy - y[0], x[0] - cx);
        round_px(cx, cy, hypot(mx - x[0], my - y[0]) / 2, a0, a0 + M_PI, false, 0, OS_BLACK);
    }
    else {
        for(int k = 1; k < npick; k++) xseg(x[k - 1], y[k - 1], x[k], y[k]);
        xseg(x[npick - 1], y[npick - 1], mx, my);
    }
}

/* Draw Special 1-4: the figure in the box of the two places taken (cgemu: Triangle's B 0.7 of the way
   across, Isosceles' half way; a Square as tall as the box's short side, in its middle). A box with no
   width or height gives the screen-as-opened one: Triangle A(30,185) B(256,54) C(353,185) and so on. */
static void box_figure(void)
{
    static uint8_t const tk[4] = { 0, 0x05, 0x66, 0x55 };   /* tick marks per side, 2 bits each */
    double sx0, sy0, sx1, sy1;
    w2s(pkx[0], pky[0], &sx0, &sy0); w2s(pkx[1], pky[1], &sx1, &sy1);
    int x0 = (int)floor(fmin(sx0, sx1) + .5), x1 = (int)floor(fmax(sx0, sx1) + .5);
    int y0 = (int)floor(fmin(sy0, sy1) + .5), y1 = (int)floor(fmax(sy0, sy1) + .5);
    if(x0 == x1 || y0 == y1) { x0 = 30; x1 = 353; y0 = 54; y1 = 185; }
    int w = x1 - x0, h = y1 - y0, n = 4;
    double f[8];
    switch(tool) {
    case T_TRI: case T_ISO: {
        double bx = x0 + w * (tool == T_TRI ? 0.7 : 0.5);      /* (cgemu: AB 10.4523459, not on a pixel) */
        double t[6] = { x0, y1, bx, y0, x1, y1 };
        memcpy(f, t, sizeof t); n = 3;
        break;
    }
    case T_RECT: { double t[8] = { x0, y1, x0, y0, x1, y0, x1, y1 }; memcpy(f, t, sizeof t); break; }
    default: {
        int s = w < h ? w : h, l = x0 + (w - s) / 2, t0 = y0 + (h - s) / 2;
        double t[8] = { l, t0 + s, l, t0, l + s, t0, l + s, t0 + s };
        memcpy(f, t, sizeof t);
    }
    }
    int16_t v[4];
    for(int k = 0; k < n; k++) { v[k] = add(GK_PT, -1, -1, -1, s2wx(f[2 * k]), s2wy(f[2 * k + 1])); if(v[k] >= 0) G->o[v[k]].fl |= F_AUTO; }
    int i = add_poly_sides(v, n);
    if(i >= 0) G->o[i].c = tk[tool - T_TRI];
}

//--- Construct and Transformations: on the selection ------------------------------------------------

static bool is_line(int i) { return i >= 0 && ln_kind(G->o[i].k); }
static bool is_pt(int i) { return i >= 0 && pt_kind(G->o[i].k); }
static bool is_round(int i) { return i >= 0 && rd_kind(G->o[i].k); }

/* the selection fits the construction: make it (true) */
static bool construct(int t)
{
    int s[8], n = sel_ordered(s, 8);
    if(n > 8 || n == 0) return false;
    int a = -1, b = -1, made = -1;
    switch(t) {
    case T_PBIS: case T_MID:
        if(n == 1 && G->o[s[0]].k == GK_SEG) { a = G->o[s[0]].a; b = G->o[s[0]].b; }
        else if(n == 2 && is_pt(s[0]) && is_pt(s[1])) { a = s[0]; b = s[1]; }
        else return false;
        remember();
        made = add(t == T_MID ? GK_MID : GK_PBIS, a, b, -1, 0, 0);
        break;
    case T_PERP: case T_PAR:
        if(n != 2) return false;
        if(is_pt(s[0]) && is_line(s[1])) { a = s[0]; b = s[1]; }
        else if(is_line(s[0]) && is_pt(s[1])) { a = s[1]; b = s[0]; }
        else return false;
        remember();
        made = add(t == T_PERP ? GK_PERP : GK_PAR, a, b, -1, 0, 0);
        break;
    case T_INT: {
        if(n != 2 || pt_kind(G->o[s[0]].k) || pt_kind(G->o[s[1]].k) || G->o[s[0]].k == GK_POLY || G->o[s[1]].k == GK_POLY) return false;
        double xs[2], ys[2];
        int m = meet(&G->o[s[0]], &G->o[s[1]], xs, ys);
        if(!m) return false;
        remember();
        for(int k = 0; k < m; k++) made = add(GK_INT, s[0], s[1], k, 0, 0);
        break;
    }
    case T_ABIS:
        if(n == 3 && is_pt(s[0]) && is_pt(s[1]) && is_pt(s[2])) { remember(); made = add(GK_ABIS, s[0], s[1], s[2], 0, 0); break; }
        if(n == 2 && G->o[s[0]].k == GK_SEG && G->o[s[1]].k == GK_SEG) {
            gob_t const *p = &G->o[s[0]], *q = &G->o[s[1]];
            int v = p->a == q->a || p->a == q->b ? p->a : p->b == q->a || p->b == q->b ? p->b : -1;
            if(v < 0) return false;
            remember();
            made = add(GK_ABIS, p->a == v ? p->b : p->a, v, q->a == v ? q->b : q->a, 0, 0);
            break;
        }
        return false;
    case T_TAN:
        if(n != 2) return false;
        if(is_round(s[1]) && is_pt(s[0])) { a = s[1]; b = s[0]; }
        else if(is_round(s[0]) && is_pt(s[1])) { a = s[0]; b = s[1]; }
        else return false;
        if(G->o[b].k != GK_ON || G->o[b].a != a) return false;
        remember();
        made = add(GK_TAN, a, b, -1, 0, 0);
        break;
    default:
        return false;
    }
    if(made < 0) return false;
    eval_all();
    return true;
}

static int16_t xmemo[GMAX];
static int xmap(int i, int f)
{
    if(xmemo[i] >= 0) return xmemo[i];
    gob_t o = G->o[i];
    int r;
    if(pt_kind(o.k)) {
        r = add(GK_XPT, i, f, -1, 0, 0);
        if(r >= 0 && o.lab) { G->nlab--; G->o[r].lab = o.lab + 0x1000; }     /* (cgemu) B -> B' */
    }
    else if(o.k == GK_POLY) {
        int16_t v[16];
        for(int k = 0; k < o.n && k < 16; k++) v[k] = xmap(G->v[o.a + k], f);
        r = add_poly(v, o.n);
    }
    else {
        int a = o.a >= 0 ? xmap(o.a, f) : -1, b = o.b >= 0 ? xmap(o.b, f) : -1;
        int c = (o.k == GK_ARC || o.k == GK_ABIS) && o.c >= 0 ? xmap(o.c, f) : o.c;
        r = add(o.k, a, b, c, o.t, o.u);
    }
    if(r < 0) return i;
    xmemo[i] = r;
    return r;
}

/* the selection's figures moved by a transformation using object use (a line, a vector, a centre; -1:
   Translation by (v1, v2)). False: nothing to move. */
static bool transform(int t, int use, double v1, double v2)
{
    static int s[GMAX];
    int n = sel_ordered(s, GMAX);
    if(n == 0 || (n == 1 && s[0] == use)) return false;
    static uint8_t const xk[6] = { XF_REFL, XF_TRS, XF_TRV, XF_ROT, XF_DIL, XF_PREF };
    int f = add(GK_XF, use, -1, -1, v1, v2);
    if(f < 0) return false;
    G->o[f].n = xk[t - T_REFL];
    G->o[f].lab = 0;
    for(int k = 0; k < G->n; k++) xmemo[k] = -1;
    for(int k = 0; k < n; k++) if(s[k] != use) xmap(s[k], f);
    eval_all();
    return true;
}

//--- Popups --------------------------------------------------------------------------------------

static bool in_popup;
static void behind(void) { in_popup = true; draw_screen(); in_popup = false; }

static int art_icon0 = -1;      /* the submenu's first item's picture (-1: none) */
static int art_nicons, art_from;
static void art_tab(int i, int y, bool sel)
{
    (void)y;
    if(sel && art_icon0 >= 0 && i >= art_from && i < art_nicons) tool_tab(art_icon0 + i);
}

/* a Tools list (the rule under the title; chevron rows by mask; pictures from icon0) */
static int menu_at(char const *title, char const *const *items, int n, unsigned chev, int icon0, int nicons, int sel)
{
    popitem_t it[12];
    for(int i = 0; i < n; i++) it[i] = (popitem_t){ items[i], NULL, (chev >> i) & 1 ? POP_CHEVRON : 0 };
    bool whole = popup_whole_frame, aw = popup_art_whole;
    void (*art)(int, int, bool) = popup_art;
    popup_whole_frame = true;
    art_icon0 = icon0; art_nicons = nicons;
    if(icon0 >= 0) { popup_art = art_tab; popup_art_whole = true; }
    int top = 0;
    int r = popup_list_top(title, it, n, sel, &top, behind);
    popup_whole_frame = whole; popup_art = art; popup_art_whole = aw;
    if(r < 0 && popup_exit_key == K_HOME) go_home = true;
    return r;
}
static int menu(char const *title, char const *const *items, int n, unsigned chev, int icon0, int nicons)
{
    return menu_at(title, items, n, chev, icon0, nicons, 0);
}

static void say(char const *s) { strncpy(msg, s, sizeof msg - 1); }

static void settings(void)
{
    int n;
    uint8_t const *items = settings_items(SA_GEOM, &n);
    no_word = true;
    settings_run(items, n, behind);
    no_word = false;
}

/* Key Help (measured: the OS's list, five lines in view, "1 OK" under them) */
/* (Casio's codes, as the OS: the variable x 0x90, theta E6 47, times A9; cgemu glyph match) */
static char const *const help_keys[] = { "[0]", "[ALPHA]", "[\x90,\xE6\x47,T,Y]", "[AC]", "[VARIABLE]", "[\xA9]", "[1]-[9]", "[.]", "[+]", "[-]", "[FORMAT]" };
static char const *const help_does[] = { "Key Help", "Select Figure", "Grasp", "Deselect All", "Measurement Box", "Undo/Redo",
    "Move Cursor", "Scroll", "Zoom In", "Zoom Out", "Zoom to Fit" };
#define HELP_N 11
static void key_help(void)
{
    int top = 0;
    bool first = true;
    no_word = true;                 /* (cgemu: no "Deg" under Key Help) */
    key_wait_release();
    while(1) {
        popup_under(behind, &first);
        popup_frame(35, 169);
        int tw = os_text_width(OSF_MENU, "Key Help");
        os_text(OS_X + 191 - tw / 2, OS_Y + 45, OSF_MENU, OS_BLACK, "Key Help");
        for(int x = 32; x <= 344; x += 2) gint_vram[DWIDTH * (OS_Y + 68) + OS_X + x] = OS_BLACK;
        for(int r = 0; r < 5; r++) {
            int i = top + r, y = OS_Y + 74 + 18 * r;
            os_text(OS_X + 43, y, OSF_MENU, OS_BLACK, help_keys[i]);
            os_text(OS_X + 161, y, OSF_MENU, OS_BLACK, ":");
            os_text(OS_X + 172, y, OSF_MENU, OS_BLACK, help_does[i]);
        }
        /* the scroll bar */
        int t0 = 74, h = 89, y0 = t0 + h * top / HELP_N, y1 = t0 + h * (top + 5) / HELP_N - 1;
        for(int y = y0; y <= y1; y++)
            for(int x = 350; x <= 352; x++)
                if(x == 351 || (y != y0 && y != y1)) gint_vram[DWIDTH * (OS_Y + y) + OS_X + x] = OS_BLACK;
        /* the OK bar: as a list's lit row, but ending at 346 */
        for(int r = 169; r <= 194; r++)
            for(int x = r == 169 || r == 194 ? 32 : 31; x <= (r == 169 || r == 194 ? 345 : 346); x++)
                gint_vram[DWIDTH * (OS_Y + r) + OS_X + x] = OS_BLACK;
        popup_badge(40, 171, 0, true);
        os_text(OS_X + 67, OS_Y + 173, OSF_MENU, OS_WHITE, "OK");
        dupdate();
        int k = key_wait();
        if(k == K_UP && top > 0) top--;
        else if(k == K_DOWN && top < HELP_N - 5) top++;
        else if(k == K_OK || k == K_EXE || k == K_1 || k == K_BACK || k == K_AC) break;
        else if(k == K_HOME) { go_home = true; break; }
    }
    no_word = false;
    key_wait_release();
}

/* the OS's one-value dialog (measured, cgemu: Number of Sides, Rotation, Dilation, Function): the title,
   a dotted rule at 108, the label, the value over a 2 px underline at 168 (short: Number of Sides', on
   296-326, the value right-aligned). False: BACK. */
static bool ask(char const *title, char const *label, expr_t *e, bool shrt)
{
    cursor_t c = { e, e->n };
    bool first = true;
    key_wait_release();
    while(1) {
        popup_under(behind, &first);
        popup_frame(53, 132);
        os_text(OS_X + 48, OS_Y + 67, OSF_MENU, OS_BLACK, title);
        for(int x = 32; x <= 344; x += 2) gint_vram[DWIDTH * (OS_Y + 108) + OS_X + x] = OS_BLACK;
        os_text(OS_X + 48, OS_Y + 115, OSF_MENU, OS_BLACK, label);
        int w, up, dn, x0 = shrt ? 288 : 54;
        m2_measure(e, &w, &up, &dn);
        bool nb = m2_no_box;
        m2_no_box = true;           /* (cgemu) an empty value shows only the cursor */
        m2_draw(e, at_mid_x(shrt ? 326 - (w < 30 ? 30 : w) : 54), at_mid_y(144), &c);
        m2_no_box = nb;
        for(int x = x0; x <= 326; x++) for(int y = 168; y <= 169; y++) gint_vram[DWIDTH * (OS_Y + y) + OS_X + x] = OS_BLACK;
        dupdate();
        int k = key_wait();
        if(k == K_EXE || k == K_OK) { key_wait_release(); return true; }
        if(k == K_BACK || k == K_HOME) { if(k == K_HOME) go_home = true; key_wait_release(); return false; }
        if(k == K_AC) { m2_clear(e); c.e = e; c.pos = 0; continue; }
        keypad_type(&c, k);
    }
}

/* a number from ask(); out of [lo, hi] (or not whole): the OS's error, asked again */
static bool ask_value(char const *title, char const *range, double *v, double lo, double hi, bool whole)
{
    expr_t *e = m2_new(NULL, 0, false);
    bool ok = false;
    while(e && ask(title, range, e, whole)) {
        char a[64];
        double x;
        m2_to_ascii(e, a, sizeof a);
        if(!a[0]) continue;
        if(ev_value(a, &x) && fabs(x) >= lo && fabs(x) <= hi && (!whole || x == floor(x))) { *v = x; ok = true; break; }
        popup_message(ev_value(a, &x) ? "Range ERROR" : "Syntax ERROR", NULL, behind);
    }
    m2_free(e);
    return ok;
}

static void zoom(double f, int cx, int cy)
{
    double wx = s2wx(cx), wy = s2wy(cy);
    vs *= f;
    if(vs < 1e-6) vs = 1e-6;
    if(vs > 1e7) vs = 1e7;
    vcx = wx - (cx - OX) / vs; vcy = wy + (cy - OY) / vs;
}

/* View > Zoom to Fit, FORMAT: everything in view */
static void zoom_fit(void)
{
    double x0 = 1e300, x1 = -1e300, y0 = 1e300, y1 = -1e300;
    for(int i = 0; i < G->n; i++) {
        gob_t const *o = &G->o[i];
        if((o->fl & (F_HIDE | F_BAD)) || o->k == GK_XF) continue;
        double r = rd_kind(o->k) ? o->r : 0;
        if(pt_kind(o->k) || rd_kind(o->k)) {
            x0 = fmin(x0, o->x - r); x1 = fmax(x1, o->x + r); y0 = fmin(y0, o->y - r); y1 = fmax(y1, o->y + r);
        }
    }
    if(x0 > x1) return;
    double w = fmax(x1 - x0, 1e-3), h = fmax(y1 - y0, 1e-3);
    vs = fmin((FR_W - 40) / w, (FR_H - TOP - 40) / h);
    vcx = (x0 + x1) / 2 - (FR_W / 2.0 - OX) / vs; vcy = (y0 + y1) / 2 + (TOP + (FR_H - TOP) / 2.0 - OY) / vs;
}

static void clear_all(void) { remember(); G->n = G->nv = G->nlab = 0; tool = npick = 0; }

static void delete_sel(void)
{
    int s[1];
    if(!sel_list(s, 1)) return;
    remember();
    for(int i = 0; i < G->n; i++) if(G->o[i].fl & F_SEL) G->o[i].fl |= F_DEAD;
    sweep();
    eval_all();
}

static void undo(void)
{
    if(!undo_there || !U) return;
    gfig_t *t = malloc(sizeof *t);
    if(!t) return;
    memcpy(t, G, sizeof *G); memcpy(G, U, sizeof *G); memcpy(U, t, sizeof *G);
    free(t);
    tool = npick = 0;
    eval_all();
}

static void set_tool(int t)
{
    tool = t; npick = 0;
}


static void need(char const *a, char const *b) { popup_message(a, b, behind); }
static void coming(void) { popup_message("Coming in a", "future update.", behind); }
static bool ask_ok(char const *q)
{
    static char const *const it[2] = { "OK", "Cancel" };
    return popup_ask(q, it, 2, behind) == 0;
}

/* a free string for a text or a function (-1: all in use) */
static int new_str(void)
{
    for(int j = 0; j < SMAX; j++) {
        bool used = false;
        for(int i = 0; i < G->n; i++) if(str_kind(G->o[i].k) && G->o[i].c == j) used = true;
        if(!used) return j;
    }
    return -1;
}

/* Option > Text (cgemu: "Text:" with the alpha lock on, 31 characters): at the pointer */
static void add_text(void)
{
    char t[32] = "";
    popup_filename_title = NULL;
    popup_filename_foot = "[CATALOG]: Input Symbol";
    bool ok = popup_filename("Text:", t, 31, behind);
    popup_filename_foot = NULL;
    if(!ok || !t[0]) return;
    int j = new_str();
    if(j < 0) { need("Memory ERROR", NULL); return; }
    remember();
    strcpy(G->s[j], t);
    add(GK_TEXT, -1, -1, j, s2wx(mx), s2wy(my));
}

/* Draw Special > Function f(x) (always in radians: "Angle unit is Rad." while it is asked) */
static void add_func(void)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(!e) return;
    say("Angle unit is Rad.");
    while(ask("Function", "f(\x90)=", e, false)) {
        char a[32];
        m2_to_ascii(e, a, sizeof a);
        int j = a[0] ? new_str() : -1;
        if(j < 0) { if(a[0]) need("Memory ERROR", NULL); continue; }
        remember();
        strcpy(G->s[j], a);
        add(GK_FUNC, -1, -1, j, 0, 0);
        break;
    }
    msg[0] = 0;
    m2_free(e);
}

/* f(x) at x, in radians (Geometry's own; x and the angle unit are put back) */
static double fval(gob_t const *o, double x, bool *ok)
{
    value_t keep = ev_vars[26];
    int ang = ev_angle;
    ev_vars[26].d = x; ev_vars[26].exact = false; ev_vars[26].n = 0; ev_vars[26].im = 0;
    ev_angle = ANGLE_RAD;
    double r;
    *ok = ev_value(G->s[o->c], &r) && !isnan(r) && fabs(r) < 1e9;
    ev_vars[26] = keep;
    ev_angle = ang;
    return r;
}

/* Properties: to the front, to the back, All Text (to the front) */
static void layer(int s)
{
    remember();
    for(int i = 0; i < G->n; i++)
        if(s == 2 ? G->o[i].k == GK_TEXT : (G->o[i].fl & F_SEL) != 0) G->o[i].z = s == 1 ? -1 : 1;
}

/* Transformations > Translation (Enter Vector): the OS's form (cgemu): "Translation" in blue, the
   vector's two values in brackets, Execute; the value being typed at the bottom right */
static bool trans_form(double *vx, double *vy)
{
    double v[2] = { 0, 0 };
    int row = 0;
    expr_t *e = m2_new(NULL, 0, false);
    if(!e) return false;
    cursor_t c = { e, 0 };
    bool typing = false, done = false;
    key_wait_release();
    while(1) {
        os_clear();
        os_status(&img_ps_status);
        os_text(OS_X + 2, OS_Y + 22, OSF_MATH, BLUE, "Translation");
        for(int j = 0; j < 2; j++) {
            int y = 60 + 21 * j;
            char t[24];
            num(v[j], t);
            if(row == j) bar(36, y, 107, y + 19, OS_BLACK);
            os_text(OS_X + 107 - os_text_width(OSF_MENU, t), OS_Y + y + 1, OSF_MENU, row == j ? OS_WHITE : OS_BLACK, t);
        }
        for(int y = 63; y <= 99; y++) { px(18, y, OS_BLACK); px(119, y, OS_BLACK); }
        for(int x = 18; x <= 22; x++) { px(x, 63, OS_BLACK); px(x, 99, OS_BLACK); px(x + 97, 63, OS_BLACK); px(x + 97, 99, OS_BLACK); }
        int ew = os_text_width(OSF_MENU, "Execute");
        uint16_t pb = row == 2 ? OS_BLACK : OS_WHITE, pf = row == 2 ? OS_WHITE : OS_BLACK;
        bar(290, 146, 376, 167, pb);
        for(int x = 292; x <= 374; x++) { px(x, 146, OS_BLACK); px(x, 167, OS_BLACK); }
        for(int y = 148; y <= 165; y++) { px(288, y, OS_BLACK); px(378, y, OS_BLACK); }
        os_text(OS_X + 333 - ew / 2, OS_Y + 148, OSF_MENU, pf, "Execute");
        if(row < 2) {
            if(typing) { int w, up, dn; m2_measure(e, &w, &up, &dn); m2_draw(e, at_mid_x(376 - w), at_mid_y(192), &c); }
            else { char t[24]; num(v[row], t); os_text(OS_X + 376 - os_text_width(OSF_MATH, t), OS_Y + 180, OSF_MATH, OS_BLACK, t); }
        }
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { go_home = true; break; }
        if(k == K_BACK && !typing) break;
        if((k == K_EXE || k == K_OK) && row == 2) { *vx = v[0]; *vy = v[1]; done = true; break; }
        if(k == K_EXE || k == K_OK || ((k == K_UP || k == K_DOWN) && typing)) {
            if(typing) {
                char a[64];
                double x;
                m2_to_ascii(e, a, sizeof a);
                if(a[0] && !ev_value(a, &x)) { popup_message("Syntax ERROR", NULL, NULL); continue; }
                if(a[0]) v[row] = x;
                typing = false;
            }
            if(k == K_UP && row > 0) row--;
            else if(k != K_UP && row < 2) row++;
            continue;
        }
        if(k == K_BACK) { typing = false; continue; }
        if(k == K_UP) { if(row > 0) row--; continue; }
        if(k == K_DOWN) { if(row < 2) row++; continue; }
        if(row < 2 && k != K_LEFT && k != K_RIGHT) {
            if(!typing) { m2_clear(e); c.e = e; c.pos = 0; typing = true; }
            if(k == K_AC) { m2_clear(e); c.e = e; c.pos = 0; }
            else keypad_type(&c, k);
        }
    }
    m2_free(e);
    key_wait_release();
    return done;
}


//--- View > View Window (cgemu, OS 02.20) -----------------------------------------------------------

/* the Confirm button, row 5 (cgemu: 89 x 23 at 259, 169; lit black) */
static uint32_t const pill_c[2][23][3] = { {
    0x00ffffff, 0xffffffff, 0xffff0000,
    0x03000000, 0x00000000, 0x0000c000,
    0x0c000000, 0x00000000, 0x00003000,
    0x18000000, 0x00000000, 0x00001800,
    0x30000000, 0x00000000, 0x00000c00,
    0x2007c000, 0x000f0c00, 0x00000400,
    0x400fe000, 0x001f0c00, 0x00000200,
    0x401c6000, 0x00180c00, 0x00000200,
    0x80180000, 0x00180000, 0x00000100,
    0x801803f1, 0xbc7f3c37, 0x97700100,
    0x801807f9, 0xfe7f3c3f, 0x9ff80100,
    0x80180619, 0xc6180c38, 0x19980100,
    0x80180619, 0x86180c30, 0x19980100,
    0x80180619, 0x86180c30, 0x19980100,
    0x80180619, 0x86180c30, 0x19980100,
    0x401c6619, 0x86180c30, 0x19980200,
    0x400fe7f9, 0x86183f30, 0x19980200,
    0x2007c3f1, 0x86183f30, 0x19980400,
    0x30000000, 0x00000000, 0x00000c00,
    0x18000000, 0x00000000, 0x00001800,
    0x0c000000, 0x00000000, 0x00003000,
    0x03000000, 0x00000000, 0x0000c000,
    0x00ffffff, 0xffffffff, 0xffff0000 }, {
    0x00ffffff, 0xffffffff, 0xffff0000,
    0x03ffffff, 0xffffffff, 0xffffc000,
    0x0fffffff, 0xffffffff, 0xfffff000,
    0x1fffffff, 0xffffffff, 0xfffff800,
    0x3fffffff, 0xffffffff, 0xfffffc00,
    0x3ff83fff, 0xfff0f3ff, 0xfffffc00,
    0x7ff01fff, 0xffe0f3ff, 0xfffffe00,
    0x7fe39fff, 0xffe7f3ff, 0xfffffe00,
    0xffe7ffff, 0xffe7ffff, 0xffffff00,
    0xffe7fc0e, 0x4380c3c8, 0x688fff00,
    0xffe7f806, 0x0180c3c0, 0x6007ff00,
    0xffe7f9e6, 0x39e7f3c7, 0xe667ff00,
    0xffe7f9e6, 0x79e7f3cf, 0xe667ff00,
    0xffe7f9e6, 0x79e7f3cf, 0xe667ff00,
    0xffe7f9e6, 0x79e7f3cf, 0xe667ff00,
    0x7fe399e6, 0x79e7f3cf, 0xe667fe00,
    0x7ff01806, 0x79e7c0cf, 0xe667fe00,
    0x3ff83c0e, 0x79e7c0cf, 0xe667fc00,
    0x3fffffff, 0xffffffff, 0xfffffc00,
    0x1fffffff, 0xffffffff, 0xfffff800,
    0x0fffffff, 0xffffffff, 0xfffff000,
    0x03ffffff, 0xffffffff, 0xffffc000,
    0x00ffffff, 0xffffffff, 0xffff0000 } };
static int vw_pill_dy = -3;
static void vw_art(int i, int y, bool sel)
{
    if(i != 4) return;
    for(int r = 0; r < 23; r++) {
        int first = -1, last = -1;
        for(int c = 0; c < 89; c++) if((pill_c[sel][r][c / 32] >> (31 - c % 32)) & 1) { if(first < 0) first = c; last = c; }
        for(int c = first; c >= 0 && c <= last; c++)
            px(259 + c, y + vw_pill_dy + r, (pill_c[sel][r][c / 32] >> (31 - c % 32)) & 1 ? OS_BLACK : OS_WHITE);
    }
}

static popitem_t vw_it[5];
static int vw_sel;
static void vw_behind(void)
{
    popup_art = vw_art;
    popup_bar_short = true;
    popup_draw("View Window", vw_it, 5, vw_sel, draw_screen);
    popup_art = NULL;
    popup_bar_short = false;
}

/* a row's value typed (as Graph&Table's View Window: the old value to edit, or the key typed) */
static bool vw_edit(char const *label, double *v)
{
    int first = popup_typed;
    expr_t *e = m2_new(NULL, 0, false);
    if(first < 0) {
        cursor_t c = { e, 0 };
        char old[24];
        ev_num_text(*v, 13, (char)0x87, old, sizeof old);
        m2_insert_string(&c, old);
        first = -2;
    }
    bool ok;
    while((ok = popup_input(label, e, vw_behind, first))) {
        char ascii[128];
        double val;
        m2_to_ascii(e, ascii, sizeof ascii);
        if(ev_value(ascii, &val)) { *v = val; break; }
        popup_message("Syntax ERROR", NULL, vw_behind);
        first = -1;
    }
    m2_free(e);
    return ok;
}

static void view_window(void)
{
    static char v[3][24];
    double w[3] = { s2wx(0), s2wx(FR_W - 1), s2wy((TOP + FR_H) / 2.0) };
    static char const *const names[3] = { "\x90 Minimum", "\x90 Maximum", "\xE6\xF0 Middle" };
    vw_sel = 0;
    no_word = true;
    while(1) {
        for(int q = 0; q < 3; q++) gt_value_text(w[q], v[q], 24);
        vw_it[0] = (popitem_t){ "Pre-set Windows", NULL, POP_CHEVRON };
        for(int q = 0; q < 3; q++) vw_it[q + 1] = (popitem_t){ names[q], v[q], POP_VALUE };
        vw_it[4] = (popitem_t){ "", NULL, POP_PILL };
        popup_art = vw_art;
        popup_bar_short = true;
        int s = popup_list("View Window", vw_it, 5, vw_sel, draw_screen);
        popup_art = NULL;
        popup_bar_short = false;
        if(s < 0) break;
        vw_sel = s;
        if(s == 0) {
            static popitem_t const pre[1] = { { "Initialize", NULL, 0 } };
            popup_bar_short = true;
            int p = popup_list("View Window > Pre-set Windows", pre, 1, 0, draw_screen);
            popup_bar_short = false;
            if(p == 0) {
                /* the start's window: (0, 0) at (191, 120), 25 pixels a unit */
                w[0] = -OX / 25.0; w[1] = (FR_W - 1 - OX) / 25.0; w[2] = -((TOP + FR_H) / 2.0 - OY) / 25.0;
            }
            continue;
        }
        if(s == 4) {
            if(!(w[1] > w[0])) { popup_message("Range ERROR", NULL, vw_behind); continue; }
            vs = (FR_W - 1) / (w[1] - w[0]);
            vcx = w[0] + OX / vs;
            vcy = w[2] + ((TOP + FR_H) / 2.0 - OY) / vs;
            break;
        }
        char label[32];
        snprintf(label, sizeof label, "%s:", names[s - 1]);
        if(vw_edit(label, &w[s - 1]) && vw_sel < 4) vw_sel++;
    }
    no_word = false;
}

static void tools_menu(void)
{
    static char const *const top[11] = { "Draw", "Draw Special", "Option", "Properties", "File", "View", "Edit",
        "Construct", "Transformations", "Animate", "Key Help" };
    static int last;
    int r, s = -1;
again:
    r = menu_at("Tools", top, 11, 0x3ff, -1, 0, last);
    if(r < 0) return;
    last = r;
    s = -1;
    switch(r) {
    case 0: {
        static char const *const it[8] = { "Point", "Line Segment", "Line", "Ray", "Vector", "Circle", "Arc", "Semicircle, by Diameter" };
        s = menu("Tools > Draw", it, 8, 0, 0, 8);
        if(s >= 0) set_tool(T_POINT + s);
        break;
    }
    case 1: {
        static char const *const it[7] = { "Triangle", "Isosceles Triangle", "Rectangle", "Square", "Polygon", "Regular n-gon", "Function f(\x90)" };
        s = menu("Tools > Draw Special", it, 7, 0, 8, 7);
        if(s < 0) break;
        if(s <= 4) set_tool(T_TRI + s);
        else if(s == 5) {
            double v = ngon_n;
            if(ask_value("Number of Sides", "[3~12]:", &v, 3, 12, true)) { ngon_n = (int)v; set_tool(T_NGON); }
        }
        else add_func();
        break;
    }
    case 2: {
        static char const *const it[7] = { "Text", "Expression", "Number Format", "Clear Constraint", "Show All", "Hide", "Area Calc" };
        s = menu("Tools > Option", it, 7, 0, -1, 0);
        if(s == 0) add_text();
        else if(s == 1 || s == 6) coming();
        else if(s == 3) { remember(); for(int i = 0; i < G->n; i++) if(G->o[i].fl & F_SEL) G->o[i].fl &= ~F_LOCK; }
        else if(s == 4) { for(int i = 0; i < G->n; i++) G->o[i].fl &= ~F_HIDE; }
        else if(s == 5) { remember(); for(int i = 0; i < G->n; i++) if(G->o[i].fl & F_SEL) G->o[i].fl = (G->o[i].fl & ~F_SEL) | F_HIDE; }
        break;
    }
    case 3: {
        static char const *const it[3] = { "to the front", "to the back", "All Text" };
        s = menu("Tools > Properties", it, 3, 0, -1, 0);
        if(s >= 0) layer(s);
        break;
    }
    case 4: {
        static char const *const it[4] = { "New", "Open", "Save As", "Delete" };
        s = menu("Tools > File", it, 4, 0x0a, -1, 0);
        if(s == 0) { if(ask_ok("Clear current image?")) { clear_all(); vcx = vcy = 0; vs = 25; } }
        else if(s > 0) coming();
        break;
    }
    case 5: {
        static char const *const it[7] = { "View Window", "Zoom Box", "Pan", "Scroll", "Zoom In", "Zoom Out", "Zoom to Fit" };
        art_from = 1;
        s = menu("Tools > View", it, 7, 0, 14, 7);
        art_from = 0;
        if(s == 0) view_window();
        else if(s == 4) zoom(2, OX, OY);
        else if(s == 5) zoom(0.5, OX, OY);
        else if(s == 6) zoom_fit();
        else if(s >= 1) set_tool(T_ZBOX + s - 1);
        break;
    }
    case 6: {
        static char const *const it[6] = { "Undo/Redo", "Select All", "Deselect All", "Select Figure", "Delete", "Clear All" };
        s = menu("Tools > Edit", it, 6, 0, -1, 0);
        if(s == 0) undo();
        else if(s == 1) select_all();
        else if(s == 2) deselect_all();
        else if(s == 3) select_figure();
        else if(s == 4) delete_sel();
        else if(s == 5 && ask_ok("Clear All?")) clear_all();
        break;
    }
    case 7: {
        static char const *const it[8] = { "Perpendicular Bisector", "Perpendicular Line", "Midpoint", "Intersection Point",
            "Angle Bisector", "Parallel Line", "Tangent", "Attached Angle" };
        s = menu("Tools > Construct", it, 8, 0, 21, 8);
        if(s < 0) break;
        if(T_PBIS + s == T_TAN) { set_tool(T_TAN); break; }
        if(T_PBIS + s == T_ATT) { int q[3]; if(sel_list(q, 3) == 2 && G->o[q[0]].k == GK_SEG && G->o[q[1]].k == GK_SEG) coming(); else need("First select 2 segments.", NULL); break; }
        if(!construct(T_PBIS + s)) {
            static char const *const why[6][2] = { { "First select a segment.", NULL }, { "First select a line and point.", NULL },
                { "First select", "2 points or a segment." }, { "First select", "the applicable figure." },
                { "First select 2 segments.", NULL }, { "First select a line and point.", NULL } };
            need(why[s][0], why[s][1]);
        }
        break;
    }
    case 8: {
        static char const *const it[6] = { "Reflection", "Translation (Enter Vector)", "Translation (Select Vector)", "Rotation",
            "Dilation", "Point Reflection" };
        s = menu("Tools > Transformations", it, 6, 0, 29, 6);
        if(s < 0) break;
        int t = T_REFL + s, q[1];
        if(!sel_list(q, 1)) { need("Condition ERROR", NULL); break; }
        double a = 0, b = 0;
        if(t == T_TRV) { if(trans_form(&a, &b)) { remember(); transform(t, -1, a, b); } }
        else set_tool(t);
        break;
    }
    case 9: {
        static char const *const it[8] = { "Add Animation", "Replace Animation", "Trace", "Edit Animation", "Go (once)",
            "Go (repeat)", "Add Table", "Display Table" };
        s = menu("Tools > Animate", it, 8, 0, -1, 0);
        int q[1], np = 0;
        for(int i = 0; i < G->n; i++) np += (G->o[i].fl & F_SEL) && pt_kind(G->o[i].k);
        /* (cgemu) with nothing set up, the OS's own messages; the rest is for a later version */
        if(s == 0 || s == 1) { if(sel_list(q, 1)) coming(); else need("First select", "the applicable figure."); }
        else if(s == 2) { if(np) coming(); else need("First select point(s).", NULL); }
        else if(s == 3) coming();
        else if(s >= 4 && s <= 6) need("First configure", "animation settings.");
        else if(s == 7) popup_message3("First configure", "animation settings and", "create a table.", behind);
        break;
    }
    case 10: key_help(); break;
    }
    if(r < 10 && s < 0 && popup_exit_key == K_BACK && !go_home) goto again;
}

//--- The measurement box ------------------------------------------------------------------------------

static uint32_t const lock_open[21] = { 0x03f80000, 0x0ffe0000, 0x0ffe0000, 0x1e0f0000, 0x1c070000, 0x00070000, 0x00070000,
    0x00070000, 0x00070000, 0xffffe000, 0xffffe000, 0xffffe000, 0xff1fe000, 0xfe0fe000, 0xfe0fe000, 0xff1fe000, 0xffbfe000,
    0xffbfe000, 0xffffe000, 0xffffe000, 0xffffe000 };
static uint16_t const caret[6] = { 0x0c00, 0x1e00, 0x3f00, 0x7380, 0xe1c0, 0xc0c0 };

static void bits32(int x, int y, uint32_t const *r, int h, int w, uint16_t c)
{
    for(int j = 0; j < h; j++)
        for(int i = 0; i < w; i++)
            if((r[j] >> (31 - i)) & 1) px(x + i, y + j, c);
}

static uint32_t const lock_shut[21] = { 0x03f80000, 0x0ffe0000, 0x0ffe0000, 0x1e0f0000, 0x1c070000, 0x1c070000, 0x1c070000,
    0x1c070000, 0x1c070000, 0xffffe000, 0xffffe000, 0xffffe000, 0xff1fe000, 0xfe0fe000, 0xfe0fe000, 0xff1fe000, 0xffbfe000,
    0xffbfe000, 0xffffe000, 0xffffe000, 0xffffe000 };

static int mpal = -1;           /* the kinds' palette (LEFT to "^", OK): its lit cell; -1 shut */
static bool medit;              /* the value being typed (black on white, a cursor) */
static char mtx[32];
static int mcur;

/* a kind's picture (44 x 40); lit: black and white swapped, blue cyan (cgemu) */
static void kind_icon(int x, int y, int icon, bool lit)
{
    if(icon < 0) return;
    dsubimage(FR_X + x, FR_Y + y, &img_geom_kinds, 0, icon * 40, 44, 40, DIMAGE_NONE);
    if(lit)
        for(int j = 0; j < 40; j++)
            for(int i = 0; i < 44; i++) {
                uint16_t c = getpx(x + i, y + j);
                px(x + i, y + j, c == OS_WHITE ? OS_BLACK : c == OS_BLACK ? OS_WHITE : c == BLUE ? CYAN : c);
            }
}

/* the palette over the drawing: up to 3 a row, the last row at the bottom, a round frame thicker
   right and below (cgemu, OS 02.20) */
static void kind_palette(int const *k, int nk, int lit)
{
    int cols = nk < 3 ? nk : 3, rows = (nk + 2) / 3, b = at_bottom(0);
    int gt = b + 159 - 41 * rows, L = 4, T = gt - 7, Rr = 11 + 45 * cols + 9, B = b + 168;
    static int8_t const top[8][4] = { { 6, -8, 0, 0 }, { 4, -6, 0, 0 }, { 3, 6, -8, -5 }, { 2, 4, -6, -4 },
        { 1, 3, -5, -3 }, { 1, 2, -4, -3 }, { 0, 2, -4, -2 }, { 0, 1, -3, -1 } };
    static int8_t const bot[9][4] = { { 0, 2, -4, 0 }, { 1, 2, -4, 0 }, { 1, 3, -5, -1 }, { 2, 4, -6, -1 },
        { 3, 6, -8, -2 }, { 4, -3, 0, 0 }, { 5, -4, 0, 0 }, { 6, -5, 0, 0 }, { 7, -7, 0, 0 } };
    for(int y = T; y <= B; y++) {
        int8_t const *r = y - T < 8 ? top[y - T] : y >= B - 8 ? bot[y - (B - 8)] : (int8_t const[4]){ 0, 1, -3, 0 };
        if(r[2] == 0 && r[3] == 0) { for(int x = L + r[0]; x <= Rr + r[1]; x++) px(x, y, OS_BLACK); continue; }
        for(int x = L + r[0]; x <= L + r[1]; x++) px(x, y, OS_BLACK);
        for(int x = L + r[1] + 1; x < Rr + r[2]; x++) px(x, y, OS_WHITE);
        for(int x = Rr + r[2]; x <= Rr + r[3]; x++) px(x, y, OS_BLACK);
    }
    for(int i = 0; i < nk; i++) {
        int x = 11 + 45 * (i % 3), y = gt + 41 * (i / 3);
        for(int t = 0; t <= 45; t++) { px(x + t, y, OS_BLACK); px(x + t, y + 41, OS_BLACK); }
        for(int t = 0; t <= 41; t++) { px(x, y + t, OS_BLACK); px(x + 45, y + t, OS_BLACK); }
        kind_icon(x + 1, y + 1, m_icon[k[i]], i == lit);
    }
}

static bool m_locked(int const *s, int m) { gob_t const *o = &G->o[s[0]]; return (o->fl & F_LOCK) && o->mk == m; }

static void mbox_draw(void)
{
    int mf = in_popup ? 0 : mfocus;
    int y0 = at_bottom(188), R = at_right(383), b = at_bottom(0);
    int s[MSEL], ns, k[8], nk, ki, m = m_now(s, &ns, k, &nk, &ki);
    /* the kind's tab */
    for(int x = 4; x <= 43; x++) px(x, b + 173, OS_BLACK);
    static int8_t const l[5][4] = { { 2, 4, 43, 45 }, { 1, 2, 45, 46 }, { 0, 1, 46, 47 }, { 0, 0, 47, 47 }, { 0, 0, 47, 48 } };
    for(int r = 0; r < 5; r++) {
        for(int x = l[r][0]; x <= l[r][1]; x++) px(x, b + 174 + r, OS_BLACK);
        for(int x = l[r][2]; x <= l[r][3]; x++) px(x, b + 174 + r, OS_BLACK);
    }
    for(int y = b + 179; y < FR_H; y++) px(48, y, OS_BLACK);
    /* under the tab and the bar: white over the drawing */
    for(int r = 0; r < 5; r++) for(int x = l[r][1] + 1; x < l[r][2]; x++) px(x, b + 174 + r, OS_WHITE);
    bar(0, b + 179, 47, FR_H - 1, OS_WHITE);
    bar(49, y0 + 1, R - 1, FR_H - 1, OS_WHITE);
    if(m) kind_icon(2, b + 176, m_icon[m], false);
    /* the bar: its top, the round end on the right */
    for(int x = 48; x <= R - 4; x++) px(x, y0, OS_BLACK);
    static int8_t const re[6][2] = { { 4, 2 }, { 2, 1 }, { 1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    for(int r = 0; r < 5; r++) for(int x = R - re[r][0]; x <= R - re[r][1]; x++) px(x, y0 + 1 + r, OS_BLACK);
    for(int y = y0 + 1; y < FR_H; y++) { px(70, y, OS_BLACK); px(R - 49, y, OS_BLACK); px(R - 21, y, OS_BLACK); }
    if(mf == 1) bar(48, y0, 70, FR_H - 1, OS_BLACK);
    if(mf == 2 && !medit) bar(70, y0 + 1, R - 49, FR_H - 1, OS_BLACK);
    if(mf == 3) bar(R - 48, y0 + 1, R - 22, FR_H - 1, OS_BLACK);
    if(mf == 4) {
        bar(R - 20, y0 + 1, R, FR_H - 1, OS_BLACK);
        for(int r = 0; r < 4; r++) for(int x = R - (r == 0 ? 3 : r == 1 ? 1 : 0); x <= R; x++) if(r < 3) px(x, y0 + 1 + r, OS_WHITE);
    }
    bits16(55, y0 + 11, caret, 6, mf == 1 ? OS_WHITE : OS_BLACK);
    bits16(R - 15, y0 + 11, caret, 6, mf == 4 ? OS_WHITE : OS_BLACK);
    bits32(R - 44, y0 + 4, m && m_locked(s, m) ? lock_shut : lock_open, 21, 19, mf == 3 ? OS_WHITE : OS_BLACK);
    if(medit) {
        char pre[32];
        memcpy(pre, mtx, mcur); pre[mcur] = 0;
        put(72, y0 + 4, OSF_MATH, OS_BLACK, mtx);
        int x = 72 + (mcur ? os_text_width(OSF_MATH, pre) : 0);
        bar(x, y0 + 4, x + 2, y0 + 25, OS_BLACK);
    }
    else {
        char t[48];
        if(m && m_text(s, ns, m, t)) put(72, y0 + 4, OSF_MATH, mf == 2 ? YELLOW : BLUE, t);
    }
    /* in a theme: the box is on the drawing's page (no tab bar), its black part a black page */
    theme_no_tabbar();
    if(mf == 1) theme_black_page(FR_X + 48, FR_Y + y0, FR_X + 70, FR_Y + FR_H - 1);
    if(mf == 2 && !medit) theme_black_page(FR_X + 70, FR_Y + y0 + 1, FR_X + R - 49, FR_Y + FR_H - 1);
    if(mf == 3) theme_black_page(FR_X + R - 48, FR_Y + y0 + 1, FR_X + R - 22, FR_Y + FR_H - 1);
    if(mf == 4) theme_black_page(FR_X + R - 20, FR_Y + y0 + 1, FR_X + R, FR_Y + FR_H - 1);
    if(mpal >= 0 && nk) kind_palette(k, nk, mpal);
}

/* a typed value: the figure moves to fit it, and the value is locked (cgemu: EXE shuts the lock) */
static bool two_nums(char const *t, double *v, double *w)
{
    char a[32];
    char const *c = strchr(t, ',');
    if(!c || c - t >= 31) return false;
    memcpy(a, t, c - t); a[c - t] = 0;
    return ev_value(a, v) && ev_value(c + 1, w);
}
static bool free_pt(int i) { return i >= 0 && G->o[i].k == GK_PT && !(G->o[i].fl & F_LOCK); }
/* point b moved along from point a to be l away */
static bool set_dist(int a, int b, double l)
{
    gob_t const *A = &G->o[a];
    if(!free_pt(b)) { if(!free_pt(a)) return false; int t = a; a = b; b = t; A = &G->o[a]; }
    gob_t *B = &G->o[b];
    double d = dist(A->x, A->y, B->x, B->y), ux = d > 0 ? (B->x - A->x) / d : 1, uy = d > 0 ? (B->y - A->y) / d : 0;
    B->t = A->x + ux * l; B->u = A->y + uy * l;
    return true;
}
static bool set_dir(int a, int b, double ang, double l)
{
    if(!free_pt(b)) return false;
    gob_t const *A = &G->o[a];
    G->o[b].t = A->x + l * cos(ang); G->o[b].u = A->y + l * sin(ang);
    return true;
}
/* (cgemu) a length typed with nothing else locked: the whole drawing grows about (0, 0) and the view
   with it, so the screen stays as it was (BC 1.34164078 set to 2: A (0, 2.4) is (0, 3.5777)) */
static bool scale_all(int sel, double f)
{
    if(!(f > 0) || !isfinite(f)) return false;
    for(int i = 0; i < G->n; i++) {
        gob_t const *o = &G->o[i];
        if(i != sel && !pt_kind(o->k) && (o->fl & F_LOCK)) return false;
        if(o->k == GK_FUNC) return false;
    }
    for(int i = 0; i < G->n; i++) {
        gob_t *o = &G->o[i];
        if(o->k == GK_PT || o->k == GK_TEXT) { o->t *= f; o->u *= f; }
        else if(o->k == GK_XF && o->n == XF_TRV) { o->t *= f; o->u *= f; }
    }
    vcx *= f; vcy *= f; vs /= f;
    return true;
}

static void m_set(int *s, int ns, int m, char const *t)
{
    double v = 0, w = 0;
    bool two = m == M_XY || m == M_VEC;
    if(m == M_LABEL || m == M_EQN || m == M_ON || m == M_CONG) return;
    if(two ? !two_nums(t, &v, &w) : !ev_value(t, &v)) { popup_message("Syntax ERROR", NULL, NULL); return; }
    gob_t *o = &G->o[s[0]];
    remember();
    bool ok = false;
    double vr = angle_unit() ? v : v * M_PI / 180;
    switch(m) {
    case M_XY: if(o->k == GK_PT) { o->t = v; o->u = w; ok = true; } break;
    case M_VEC: ok = set_dir(o->a, o->b, atan2(w, v), hypot(v, w)); break;
    case M_LEN:
        if(ns == 1 && seg_like(o->k)) ok = v > 0 && (scale_all(s[0], v / dist(o->x, o->y, o->x2, o->y2)) || set_dist(o->a, o->b, v));
        else if(ns == 2 && pt_kind(o->k) && pt_kind(G->o[s[1]].k))
            ok = v > 0 && (scale_all(-1, v / dist(o->x, o->y, G->o[s[1]].x, G->o[s[1]].y)) || set_dist(s[0], s[1], v));
        break;
    case M_PERIM:
        if(o->k == GK_POLY) ok = v > 0 && scale_all(s[0], v / poly_perim(o));
        break;
    case M_SLOPE:
        if(ns == 1 && ln_kind(o->k) && o->a >= 0 && o->b >= 0 && o->k <= GK_VEC) {
            double l = dist(o->x, o->y, o->x2, o->y2), a = atan(v);
            if(o->x2 < o->x) a += M_PI;
            ok = set_dir(o->a, o->b, a, l);
        }
        break;
    case M_RAD: case M_CIRC: case M_AREA:
        if(ns == 1 && rd_kind(o->k)) {
            double r = m == M_RAD ? v : m == M_CIRC ? v / (2 * M_PI) : sqrt(v / M_PI);
            if(o->k == GK_CIRC && v > 0 && o->r > 0 && scale_all(s[0], r / o->r)) ok = true;
            else if(o->k == GK_CIRC && v > 0) { o->t = r; ok = true; }
            else if(v > 0 && o->k == GK_ARC) ok = set_dist(o->a, o->b, r);
        }
        else if(o->k == GK_POLY && m == M_AREA && v > 0 && scale_all(s[0], sqrt(v / poly_area(o)))) ok = true;
        else if(o->k == GK_POLY && m == M_AREA && v > 0) {
            /* every corner from the centre by the same factor */
            double f = sqrt(v / poly_area(o)), cx = 0, cy = 0;
            for(int j = 0; j < o->n; j++) { cx += G->o[G->v[o->a + j]].x / o->n; cy += G->o[G->v[o->a + j]].y / o->n; }
            ok = true;
            for(int j = 0; j < o->n; j++) if(!free_pt(G->v[o->a + j])) ok = false;
            if(ok) for(int j = 0; j < o->n; j++) {
                gob_t *p = &G->o[G->v[o->a + j]];
                p->t = cx + (p->x - cx) * f; p->u = cy + (p->y - cy) * f;
            }
        }
        break;
    case M_ANGLE: case M_SUPP:
        if(ns == 2 && seg_like(o->k) && seg_like(G->o[s[1]].k)) {
            /* the second turns round the end it shares with the first */
            gob_t const *p = &G->o[s[1]];
            int at = p->a == o->a || p->a == o->b ? p->a : p->b == o->a || p->b == o->b ? p->b : -1;
            if(at < 0) break;
            int far = at == p->a ? p->b : p->a, mine = at == o->a ? o->b : o->a;
            gob_t const *V = &G->o[at], *M = &G->o[mine], *F = &G->o[far];
            double t = m == M_SUPP ? M_PI - vr : vr, a0 = atan2(M->y - V->y, M->x - V->x);
            double now = atan2(F->y - V->y, F->x - V->x) - a0;
            while(now > M_PI) now -= 2 * M_PI;
            while(now < -M_PI) now += 2 * M_PI;
            ok = set_dir(at, far, a0 + (now < 0 ? -t : t), dist(V->x, V->y, F->x, F->y));
        }
        break;
    }
    if(!ok) { if(U) memcpy(G, U, sizeof *G); popup_message("Condition ERROR", NULL, NULL); return; }
    eval_all();
    o = &G->o[s[0]];
    o->fl |= F_LOCK; o->mk = m;
    if(rd_kind(o->k)) o->t = o->r;
    else if(!pt_kind(o->k)) o->t = m == M_LEN ? dist(o->x, o->y, o->x2, o->y2) : v;
}

static char key_char(int k)
{
    static char const d[10] = { K_0, K_1, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9 };
    for(int i = 0; i < 10; i++) if(k == d[i]) return '0' + i;
    switch(k) {
    case K_DOT: return '.';
    case K_MINUS: return '-';
    case K_PLUS: return '+';
    case K_MUL: return '*';
    case K_DIV: return '/';
    case K_EXP10: return 'E';
    case K_COMMA: return ',';
    case K_LPAR: return '(';
    case K_RPAR: return ')';
    }
    return 0;
}

static void canvas_key(int k);
/* a key while the measurement box has the keys (cgemu) */
static void mbox_key(int k)
{
    int s[MSEL], ns, kk[8], nk, ki, m = m_now(s, &ns, kk, &nk, &ki);
    bool just = mjust;
    mjust = false;
    if(k == K_BACK && just && mpal < 0 && !medit) { mraise = false; mfocus = 0; return; }
    if(mpal >= 0) {
        if(k == K_LEFT) { if(mpal > 0) mpal--; }
        else if(k == K_RIGHT) { if(mpal < nk - 1) mpal++; }
        else if(k == K_UP) { if(mpal >= 3) mpal -= 3; }
        else if(k == K_DOWN) { if(mpal + 3 < nk) mpal += 3; }
        else if(k == K_OK || k == K_EXE) { mkind = mpal; mpal = -1; }
        else if(k == K_BACK) mpal = -1;
        return;
    }
    char c = key_char(k);
    int n = strlen(mtx);
    if(medit) {
        if(c && n < 30) { memmove(mtx + mcur + 1, mtx + mcur, n - mcur + 1); mtx[mcur++] = c; }
        else if(k == K_DEL && mcur > 0) { memmove(mtx + mcur - 1, mtx + mcur, n - mcur + 1); mcur--; }
        else if(k == K_LEFT && mcur > 0) mcur--;
        else if(k == K_RIGHT && mcur < n) mcur++;
        else if(k == K_AC) { mtx[0] = 0; mcur = 0; }
        else if(k == K_EXE || k == K_OK) { medit = false; m_set(s, ns, m, mtx); }
        else if(k == K_BACK || k == K_UP) medit = false;
        return;
    }
    if(c && m) { medit = true; mfocus = 2; mtx[0] = c; mtx[1] = 0; mcur = 1; return; }
    if(k == K_UP || k == K_BACK) { mfocus = 0; mdeg = k == K_UP; }
    else if(k == K_LEFT) mfocus = mfocus == 1 ? 4 : mfocus - 1;
    else if(k == K_RIGHT) mfocus = mfocus == 4 ? 1 : mfocus + 1;
    else if(k == K_VARIABLE) mfocus = 2;
    else if(k == K_OK || k == K_EXE) {
        if(mfocus == 1 && nk) mpal = ki;
        else if(mfocus == 2 && m) { medit = true; if(!m_text(s, ns, m, mtx)) mtx[0] = 0; mcur = 0; }
        else if(mfocus == 3 && m) {
            gob_t *o = &G->o[s[0]];
            remember();
            if(m_locked(s, m)) o->fl &= ~F_LOCK;
            else { o->fl |= F_LOCK; o->mk = m; if(rd_kind(o->k)) o->t = o->r; else if(m == M_LEN && !pt_kind(o->k)) o->t = dist(o->x, o->y, o->x2, o->y2); }
        }
    }
    else if(k == K_TOOLS || k == K_SETTINGS || k == K_HOME) canvas_key(k);
}

//--- Keys ------------------------------------------------------------------------------------------

static void move_ptr(int dx, int dy)
{
    int held = key_held_ms(), step = held ? 12 : 3;
    mx += dx * step; my += dy * step;
    if(mx < 0) mx = 0;
    if(mx > FR_W - 2) mx = FR_W - 2;
    if(my < TOP + 1) my = TOP + 1;
    if(my > FR_H - 2) my = FR_H - 2;
}

/* XTT, Grasp (cgemu): the selection (or what is under the pointer) follows the pointer, a box round it
   showing where it goes, until OK; with nothing there the whole drawing moves (Pan) */
static void grasp_box(int *x0, int *y0, int *x1, int *y1)
{
    *x0 = *y0 = 30000; *x1 = *y1 = -30000;
    for(int i = 0; i < G->n; i++) {
        gob_t const *o = &G->o[i];
        if(!(o->fl & F_SEL) || (o->fl & (F_HIDE | F_BAD))) continue;
        double xs[2] = { o->x, o->x2 }, ys[2] = { o->y, o->y2 }, r = rd_kind(o->k) ? o->r : 0;
        int m = ln_kind(o->k) ? 2 : 1;
        if(o->k == GK_TEXT) { xs[0] = o->t; ys[0] = o->u; }
        if(o->k == GK_POLY || o->k == GK_FUNC) continue;
        for(int k = 0; k < m; k++) {
            int X, Y, R = (int)(r * vs + .5);
            spt_xy(xs[k], ys[k], &X, &Y);
            if(X - R < *x0) *x0 = X - R;
            if(X + R > *x1) *x1 = X + R;
            if(Y - R < *y0) *y0 = Y - R;
            if(Y + R > *y1) *y1 = Y + R;
        }
    }
    *x0 -= 3; *y0 -= 3; *x1 += 3; *y1 += 3;
}

/* the free points (and texts) a selection moves: marked F_DEAD for the moment (put back by the caller) */
static void grasp_mark(int i)
{
    gob_t *o = &G->o[i];
    if(o->fl & F_DEAD) return;
    if(o->k == GK_PT || o->k == GK_TEXT || o->k == GK_ON) { o->fl |= F_DEAD; return; }
    if(o->k == GK_POLY) { for(int j = 0; j < o->n; j++) grasp_mark(G->v[o->a + j]); return; }
    if(o->a >= 0) grasp_mark(o->a);
    if(o->b >= 0 && o->k != GK_XPT) grasp_mark(o->b);
    if(o->c >= 0 && (o->k == GK_ARC || o->k == GK_ABIS)) grasp_mark(o->c);
}

static void grasp_done(void)
{
    double dx = (mx - gx0) / vs, dy = -(my - gy0) / vs;
    if(dx || dy) {
        remember();
        for(int i = 0; i < G->n; i++) if(G->o[i].fl & F_SEL) grasp_mark(i);
        for(int i = 0; i < G->n; i++) {
            gob_t *o = &G->o[i];
            if(!(o->fl & F_DEAD)) continue;
            o->fl &= ~F_DEAD;
            if(o->k == GK_ON) o->t = on_t(&G->o[o->a], o->x + dx, o->y + dy);
            else { o->t += dx; o->u += dy; }
        }
        eval_all();
    }
    grasp = false;
}

static void ok_key(void)
{
    if(grasp) { if(!gpan) grasp_done(); grasp = false; return; }
    if(tool && tool_points(tool)) { tool_ok(); return; }
    int i = under(false);
    if(tool == T_ZBOX) {
        if(!npick) { pkx[0] = s2wx(mx); pky[0] = s2wy(my); pick[0] = -1; npick = 1; return; }
        double ax = (pkx[0] - vcx) * vs + OX, ay = OY - (pky[0] - vcy) * vs, w = fabs(mx - ax), h = fabs(my - ay);
        if(w >= 2 && h >= 2) {
            double cx = s2wx((mx + ax) / 2), cy = s2wy((my + ay) / 2);
            vs *= fmin(FR_W / w, (FR_H - TOP) / h);
            vcx = cx - (FR_W / 2.0 - OX) / vs; vcy = cy + (TOP + (FR_H - TOP) / 2.0 - OY) / vs;
        }
        set_tool(T_NONE);
        return;
    }
    if(tool == T_PAN) { gpan = grasp = true; gx0 = mx; gy0 = my; return; }
    if(tool == T_TAN) {
        if(i < 0 || !rd_kind(G->o[i].k)) return;
        remember();
        int p = add(GK_ON, i, -1, -1, on_t(&G->o[i], s2wx(mx), s2wy(my)), 0);
        if(p >= 0) add(GK_TAN, i, p, -1, 0, 0);
        eval_all();
        return;
    }
    if(tool == T_REFL || tool == T_TRS) {
        if(i < 0 || (tool == T_REFL ? !ln_kind(G->o[i].k) : G->o[i].k != GK_VEC)) return;
        remember();
        transform(tool, i, 0, 0);
        set_tool(T_NONE);
        return;
    }
    if(tool == T_ROT || tool == T_DIL || tool == T_PREF) {
        double a = 0;
        int t = tool;
        set_tool(T_NONE);
        if(t == T_ROT && !ask_value("Rotation", "Angle:", &a, 0, 1e99, false)) return;
        if(t == T_DIL && !ask_value("Dilation", "Scale:", &a, 0.1, 10, false)) return;
        if(t == T_ROT && !angle_unit()) a = a * M_PI / 180;
        remember();
        int c = i >= 0 && pt_kind(G->o[i].k) ? i : add(GK_PT, -1, -1, -1, s2wx(mx), s2wy(my));
        eval_all();
        transform(t, c, a, 0);
        set_tool(T_NONE);
        return;
    }
    if(i >= 0) select_one(i, !(G->o[i].fl & F_SEL));
}

static void scroll(int dx, int dy) { vcx += dx * 30 / vs; vcy -= dy * 30 / vs; }

static bool ac_once;
static void canvas_key(int k)
{
    msg[0] = 0;
    bool ac = false;
    int dx = k == K_LEFT ? -1 : k == K_RIGHT ? 1 : 0, dy = k == K_UP ? -1 : k == K_DOWN ? 1 : 0;
    if(dx || dy) {
        if(tool == T_SCROLL) { scroll(dx, dy); return; }
        int ox = mx, oy = my;
        move_ptr(dx, dy);
        if(grasp && gpan) { vcx -= (mx - ox) / vs; vcy += (my - oy) / vs; }
        return;
    }
    if(grasp && k != K_OK && k != K_EXE) { if(k == K_BACK || k == K_AC) grasp = false; return; }
    switch(k) {
    case K_OK: case K_EXE: ok_key(); break;
    case K_BACK: if(npick) npick = 0; else set_tool(T_NONE); break;
    case K_AC:
        /* (manual) AC takes the tool away, else the selection; twice with nothing selected: Clear All */
        if(tool || npick) set_tool(T_NONE);
        else { int s[1]; if(sel_list(s, 1)) deselect_all(); else if(ac_once && G->n) { if(ask_ok("Clear All?")) clear_all(); } else ac = true; }
        break;
    case K_XTT: {
        int s[1];
        if(tool) break;
        gpan = false;
        if(!sel_list(s, 1)) { if(hv >= 0) select_one(hv, true); else gpan = true; }
        grasp = true; gx0 = mx; gy0 = my;
        break;
    }
    case K_DEL: delete_sel(); break;
    case K_ALPHA: os_alpha_off(); select_figure(); break;
    case K_MUL: case K_UNDO: case K_REDO: undo(); break;
    case K_PLUS: zoom(2, OX, OY); break;
    case K_MINUS: zoom(0.5, OX, OY); break;
    case K_FORMAT: zoom_fit(); break;
    case K_DOT: set_tool(T_SCROLL); break;
    case K_0: key_help(); break;
    case K_VARIABLE: mjust = !mbox; mbox = true; mfocus = 2; mraise = true; break;
    case K_TOOLS: tools_menu(); break;
    case K_SETTINGS: settings(); break;
    case K_HOME: go_home = true; break;
    default:
        if(k >= K_1 && k <= K_9) {
            static int8_t const col[9] = { 0, 1, 2, 0, 1, 2, 0, 1, 2 }, row[9] = { 2, 2, 2, 1, 1, 1, 0, 0, 0 };
            int d = k == K_1 ? 0 : k == K_2 ? 1 : k == K_3 ? 2 : k == K_4 ? 3 : k == K_5 ? 4 : k == K_6 ? 5 : k == K_7 ? 6 : k == K_8 ? 7 : 8;
            /* cgemu: the pointer's tip at x 66, 191, 316 and y 60, 120, 180 (rows 7-9, 4-6, 1-3) */
            mx = (66 + 125 * col[d]) * FR_W / 384; my = 60 * (1 + row[d]) * FR_H / 216;
        }
        break;
    }
    ac_once = ac;
}

//--- Saved state (CG100P.VAR) ---------------------------------------------------------------------------

#define GEOM_STATE 2             /* 2: Properties' layer, texts and functions, the box's raise (V110GEOM) */
static void geom_pack(void)
{
    vpack_t w;
    vp_begin(&w, GEOM_STATE);
    vp_d(&w, vcx); vp_d(&w, vcy); vp_d(&w, vs);
    vp_u16(&w, mx); vp_u16(&w, my);
    vp_u8(&w, mbox | mfocus << 1 | mraise << 4);
    vp_u16(&w, G->n); vp_u16(&w, G->nv); vp_u16(&w, G->nlab);
    for(int i = 0; i < G->n; i++) {
        gob_t const *o = &G->o[i];
        uint8_t b[5] = { o->k, o->fl & ~F_SEL, o->n, o->mk, (uint8_t)(o->z + 1) };
        vp_bytes(&w, b, 5);
        vp_u16(&w, o->a + 1); vp_u16(&w, o->b + 1); vp_u16(&w, o->c + 1); vp_u16(&w, o->lab);
        vp_d(&w, o->t); vp_d(&w, o->u);
    }
    for(int i = 0; i < G->nv; i++) vp_u16(&w, G->v[i]);
    for(int i = 0; i < SMAX; i++) { int l = strnlen(G->s[i], 31); vp_u8(&w, l); vp_bytes(&w, (uint8_t const *)G->s[i], l); }
    vp_end(&w, VA_APP_GEOM);
}

/* (into a scratch figure on the heap, checked, then over G: a static one was 16 KB of the giac build's 512 KiB) */
static bool geom_read(gfig_t *Fp, double *cx, double *cy, double *s, int *x, int *y, int *mb);
static void geom_unpack(void)
{
    gfig_t *F = malloc(sizeof *F);
    double cx, cy, s;
    int x, y, mb;
    if(!F) return;
    if(geom_read(F, &cx, &cy, &s, &x, &y, &mb)) {
        memcpy(G, F, sizeof *F);
        vcx = cx; vcy = cy; vs = s; mx = x; my = y;
        mbox = mb & 1; mfocus = (mb >> 1 & 7) % 5; mraise = mbox && (mb & 16);
    }
    free(F);
}
static bool geom_read(gfig_t *Fp, double *cx, double *cy, double *s, int *x, int *y, int *mb)
{
#define F (*Fp)
    vread_t r;
    if(!vr_begin(&r, VA_APP_GEOM, GEOM_STATE)) return false;
    *cx = vr_d(&r); *cy = vr_d(&r); *s = vr_d(&r);
    *x = vr_u16(&r); *y = vr_u16(&r);
    *mb = vr_u8(&r);
    int n = vr_u16(&r), nv = vr_u16(&r), nl = vr_u16(&r);
    if(n > GMAX || nv > VMAX || !(*s > 0)) return false;
    memset(&F, 0, sizeof F);
    F.n = n; F.nv = nv; F.nlab = nl;
    for(int i = 0; i < n; i++) {
        gob_t *o = &F.o[i];
        uint8_t b[5];
        vr_bytes(&r, b, 5);
        o->k = b[0]; o->fl = b[1]; o->n = b[2]; o->mk = b[3]; o->z = (int8_t)(b[4] > 2 ? 0 : b[4] - 1);
        o->a = vr_u16(&r) - 1; o->b = vr_u16(&r) - 1; o->c = vr_u16(&r) - 1; o->lab = vr_u16(&r);
        o->t = vr_d(&r); o->u = vr_d(&r);
        if(o->k >= GK_NK || o->a >= (o->k == GK_POLY ? nv : i) || o->b >= i) return false;
    }
    for(int i = 0; i < nv; i++) { F.v[i] = vr_u16(&r); if(F.v[i] >= n) return false; }
    for(int i = 0; i < SMAX; i++) { int l = vr_u8(&r); if(l > 31) return false; vr_bytes(&r, (uint8_t *)F.s[i], l); F.s[i][l] = 0; }
    return vr_done(&r);
#undef F
}

static bool inited;

/* V110GEOM: Geometry's pictures are unpacked when it first opens (packed_assets.c; the sim has them) */
__attribute__((weak)) int assets_unpack_lazy(void) { return 1; }

os_next_t geom_run(void)
{
    key_wait_release();
    assets_unpack_lazy();
    if(!G) G = malloc(sizeof *G);
    if(!G) { popup_message("Memory ERROR", NULL, NULL); return GO_HOME; }
    if(!inited) { memset(G, 0, sizeof *G); inited = true; geom_unpack(); eval_all(); }
    if(mx < 0 || mx >= FR_W || my <= TOP || my >= FR_H) { mx = OX; my = OY; }
    vars_app_hook(geom_pack);
    go_home = false;
    while(!go_home) {
        hv = mbox && mfocus ? -1 : under(false);
        draw_screen();
        dupdate();
        int k = key_wait();
        if(!mbox) mdeg = false;
        if(mbox && mfocus) { msg[0] = 0; mbox_key(k); continue; }
        if(mbox && k == K_DOWN && !tool) { mfocus = 2; mraise = true; mjust = false; continue; }
        if(mbox && k == K_BACK && !tool && !npick) { mbox = mraise = false; continue; }
        canvas_key(k);
    }
    return GO_HOME;
}
