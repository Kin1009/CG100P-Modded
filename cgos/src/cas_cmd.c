/* CG100+: symbolic commands typed in Calculate (Catalog > Algebra, Calculus).
   A line that starts with a command name is run here instead of by the
   numeric evaluator; letters in it are symbols, whatever the variables hold. */
#include "cas.h"
#include "math2d.h"
#include "eval.h"
#include <string.h>

enum { OP_EXPAND, OP_DIFF, OP_SIMPLIFY, OP_FACTOR, OP_SOLVE, OP_TOGETHER, OP_VALUE };
static struct { char const *name; int op; } const cmds[] = {
    { "expand(", OP_EXPAND }, { "diff(", OP_DIFF }, { "simplify(", OP_SIMPLIFY }, { "factor(", OP_FACTOR },
    { "solve(", OP_SOLVE }, { "together(", OP_TOGETHER },
};

/* The symbol named after a comma (", x)"), or the default */
static int arg_symbol(char const **s, int def)
{
    if(**s != ',') return def;
    (*s)++;
    cx v = cas_parse_arg(s);
    return (v && c_type(v) == C_SYM) ? c_kind(v) : -1;
}

/* Ans as the evaluator left it (a number, exact where it was exact) */
static cx number_ans(void)
{
    value_t const *v = &ev_ans;
    if(v->kind) { cas_error = CAS_MATH; return c_int(0); }
    cx r;
    if(v->exact && v->n > 0) {
        cx t[EV_TERMS];
        for(int i = 0; i < v->n; i++) {
            ev_term_t const *e = &v->t[i];
            t[i] = c_rat(e->p, e->q);
            if(e->s != 1) t[i] = c_mul(t[i], c_sqrt(c_int(e->s)));
            if(e->pi) t[i] = c_mul(t[i], c_powi(c_sym(S_PI), e->pi));
        }
        r = c_sum(t, v->n);
    }
    else r = v->d == 0 ? c_int(0) : c_flt(v->d);
    if(v->im != 0) r = c_add(r, c_mul(c_flt(v->im), c_sym(S_I)));
    return r;
}

bool cas_line(char const *ascii, expr_t *out, int *code)
{
    int op = -1;
    char const *s = ascii;
    for(unsigned i = 0; i < sizeof cmds / sizeof *cmds; i++) {
        size_t n = strlen(cmds[i].name);
        if(!strncmp(ascii, cmds[i].name, n)) { op = cmds[i].op; s = ascii + n; }
    }
    /* after a symbolic answer, any line using Ans is symbolic too */
    if(op < 0 && cas_ans_symbolic() && strstr(ascii, "Ans")) op = OP_VALUE;
    if(op < 0) return false;
    cas_number_ans = number_ans;
    *code = EV_SYNTAX;
    ev_reason = NULL;
    if(!cas_init(0, 0, 0)) { *code = EV_MATH; ev_reason = "Not enough memory for symbolic maths"; return true; }
    cas_reset();
    cx a = cas_parse_arg(&s), r = 0;
    if(a) {
        switch(op) {
        case OP_VALUE: r = a; break;
        case OP_EXPAND: r = cas_expand(a); break;
        case OP_SIMPLIFY: r = cas_simplify(a); break;
        case OP_TOGETHER: r = cas_together(a); break;
        case OP_FACTOR: r = cas_factor(a); break;
        case OP_SOLVE: {
            int v = arg_symbol(&s, cas_main_symbol(a));
            if(v >= 0) r = cas_solve(a, v);
            if(!r && !cas_error) cas_error = CAS_MATH;
            if(r && !cas_error && !ev_complex) {
                /* Real mode: complex roots are left out; none real -> say so */
                cx keep[64];
                int n = c_n(r), k = 0;
                for(int i = 0; i < n && k < 64; i++)
                    if(c_free_of(c_arg(r, i), S_I)) keep[k++] = c_arg(r, i);
                if(n > 0 && k == 0) {
                    cursor_t c = { out, 0 };
                    m2_insert_string(&c, "No Real Roots");
                    *code = EV_OK;
                    return true;
                }
                if(k < n) r = c_list(keep, k);
            }
            break; }
        case OP_DIFF: {
            int v = arg_symbol(&s, S_X);
            if(v >= 0) r = cas_diff(a, v);
            break; }
        }
    }
    if(*s == ')') s++;
    if(!r || *s || cas_error) {
        if(cas_error == CAS_MATH) { *code = EV_MATH; ev_reason = "The expression has no value (for example a division by zero)"; }
        if(cas_error == CAS_MEMORY) { *code = EV_MATH; ev_reason = "The expression is too large to work on"; }
        return true;
    }
    cas_set_ans(r);
    cas_show(r, out);
    *code = EV_OK;
    return true;
}
