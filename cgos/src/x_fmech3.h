/* V110FMMECH: more Further Maths mechanics, part of x_solve.c between x_fmech.h (its helpers) and x_fmech2.h:
   a rod held by a peg or string, two particles that meet in the air, circles on a cone or a table, a string that breaks. */

/* A rod AB from the ground or a hinge at A. 0 A's end, 1 angle, 2 length, 3 weight, 4 G, 5 load, 6 where, 7 held by, 8 the string's angle to it, 9 where, 10 the peg's height, 11 mu */
static bool t_mpeg(A, uint8_t const *ch)
{
    bool ok = true, hinge = ch[0] == 1;
    int by = ch[7];                         /* 0 peg, 1 string at an angle to the rod, 2 level string, 3 upright string */
    cx L = fe(a, 2, &ok), W = fe(a, 3, &ok), G = fe(a, 4, &ok), Q = fe(a, 5, &ok), dq = fe(a, 6, &ok), D = fe(a, 9, &ok), H = fe(a, 10, &ok), mu = fe(a, 11, &ok);
    ang_t g, f;
    bool hg = ang_of(a, 1, THETA, &g, &ok), hf = ang_of(a, 8, AL, &f, &ok);
    m_gt = false; m_g = c_rat(49, 5);
    if(!ok) return false;
    if(!hg) return fail("Missing Value", "Fill in the rod's angle with\nthe horizontal", 1);
    if(!L && !(G && (D || H))) return fail("Missing Value", "Fill in the rod's length", 2);
    if(!W) W = c_sym(22);
    if(Q && !dq && !L) return fail("Missing Value", "Fill in where the load is", 6);
    if(Q && !dq) dq = L;
    if(!G) G = sm(c_div(L, c_int(2)));
    char const *N = by ? "T" : "N";
    char t[200];
    if(H && !D) {
        head(by ? "Where the string is tied" : "Where the peg is");
        D = sm(c_div(H, g.s));
        snprintf(t, sizeof t, "From A: height\xb9sin %s = " R0 "\xb9sin %s = " R1, g.txt, g.txt);
        fw(t, dn(H), dn(D));
        av(by ? "String from A=" : "Peg from A=", D, "m");
        next_part();
    }
    if(!D) D = L;
    if(L && isnumv(D) && isnumv(L) && fval(D) > fval(L) + 1e-9) return fail("Math ERROR", "That is past the end of the rod", H ? 10 : 9);
    cx sp = by == 1 && hf ? f.s : by == 2 ? g.s : by == 3 ? g.c : c_int(1), cp = by == 1 && hf ? f.c : by == 2 ? g.c : by == 3 ? c_neg(g.s) : c_int(0);
    cx bk = sm(c_add(c_mul(g.c, cp), c_mul(g.s, sp))), up = sm(c_sub(c_mul(g.c, sp), c_mul(g.s, cp)));    /* its parts: back towards A, up */
    head("Moments about A");
    fl("Each force" TMS "its distance from A at right angles:");
    char wh[60];
    if(by == 0 || (by == 1 && !hf)) snprintf(wh, sizeof wh, "%s" TMS R0, N);
    else snprintf(wh, sizeof wh, by == 3 ? "%s" TMS R0 " cos %s" : "%s" TMS R0 " sin %s", N, by == 1 ? f.txt : g.txt);
    if(Q) snprintf(t, sizeof t, "%s = " R1 TMS R2 " cos %s+" R3 TMS R4 " cos %s", wh, g.txt, g.txt);
    else snprintf(t, sizeof t, "%s = " R1 TMS R2 " cos %s", wh, g.txt);
    fw(t, dn(D), dn(W), dn(G), Q ? dn(Q) : c_int(0), Q ? dn(dq) : c_int(0));
    cx mo = c_mul(W, G);
    if(Q) mo = c_add(mo, c_mul(Q, dq));
    cx n = sm(c_div(c_mul(mo, g.c), c_mul(D, sp)));
    snprintf(t, sizeof t, "%s = " R0 " N", N);
    fw(t, gd(n));
    av(by ? "Tension=" : "Force at the peg=", n, "N");
    next_part();
    head(hinge ? "Force at the hinge: resolve" : "Forces at A: resolve");
    cx F = sm(c_mul(n, bk)), T_ = Q ? sm(c_add(W, Q)) : W, R = sm(c_sub(T_, c_mul(n, up)));
    char const *fh = hinge ? "X" : "F", *fv = hinge ? "Y" : "R";
    if(by == 2) snprintf(t, sizeof t, "Across: %s = T = " R0, fh);
    else if(by == 3) snprintf(t, sizeof t, "Across: %s = 0", fh);
    else if(by == 1 && hf) snprintf(t, sizeof t, "Across: %s = T cos(%s-%s) = " R0, fh, f.txt, g.txt);
    else snprintf(t, sizeof t, "Across: %s = %s sin %s = " R0, fh, N, g.txt);
    fw(t, gd(F));
    if(by == 2) snprintf(t, sizeof t, "Up: %s = weight = " R1, fv);
    else if(by == 3) snprintf(t, sizeof t, "Up: %s+T = " R0 ", %s = " R1, fv, fv);
    else if(by == 1 && hf) snprintf(t, sizeof t, "Up: %s+T sin(%s-%s) = " R0 ", %s = " R1, fv, f.txt, g.txt, fv);
    else snprintf(t, sizeof t, "Up: %s+%s cos %s = " R0 ", %s = " R1, fv, N, g.txt, fv);
    fw(t, dn(T_), gd(R));
    av(hinge ? "X (across)=" : "Friction F=", F, "N");
    av(hinge ? "Y (up)=" : "Normal force R=", R, "N");
    if(hinge) {
        cx S_ = rt(xp(c_add(c_mul(F, F), c_mul(R, R))));
        fw("Size = " RT("X" SQ "+Y" SQ) " = " R0, gd(S_));
        av("Force at the hinge=", S_, "N");
        double x = fval(gf(F)), y = fval(gf(R));
        if(isfinite(x) && isfinite(y)) {
            fw("tan = " R0 "\xb9" R1, dn(c_flt(fabs(y))), dn(c_flt(fabs(x))));
            ans_num(y < 0 ? "below the horizontal by " : "above the horizontal by ", dg(atan2(fabs(y), fabs(x))), DEG);
        }
        return !cas_error;
    }
    next_part();
    head("It does not slip: F " LE " " MU "R");
    cx q = sm(c_div(gf(F), gf(R)));
    fw(MU " " GE " F\xb9R = " R0, dn(q));
    fa(plab(""), MU " " GE " " R0, dn(q));
    if(mu && isnumv(q) && isnumv(mu)) {
        bool st = fval(mu) >= fval(q) - 1e-12;
        fw(st ? R0 " is enough: it rests there" : R0 " is not enough: it slips", dn(mu));
        answer_text(plab(st ? "It stays in equilibrium" : "It slips"));
    }
    return !cas_error;
}

/* Two particles in one upright line that meet in the air. 0 mP, 1 P's speed up, 2 mQ, 3 how far Q is above P, 4 Q's speed up, 5 P's start above the ground, 6 e */
static bool t_mair(A)
{
    bool ok = true;
    cx m = fe(a, 0, &ok), u = fe(a, 1, &ok), M = fe(a, 2, &ok), h = fe(a, 3, &ok), w = fe(a, 4, &ok), p0 = fe(a, 5, &ok), e = fe(a, 6, &ok);
    g_of(a[7], 7, &ok);
    if(!ok) return false;
    if(!w) w = c_int(0);
    if(!p0) p0 = c_int(0);
    double g = fval(m_g), ud = fval(u), wd = fval(w), hd = fval(h), pd = fval(p0);
    if(!isfinite(g) || !isfinite(ud) || !isfinite(wd) || !isfinite(hd) || !isfinite(pd)) return fail("Missing Value", "Numbers for the speeds and\nheights", 1);
    if(ud - wd <= 0) return fail("Math ERROR", "They never meet", 1);
    cx T = sm(c_div(h, c_sub(u, w))), hg = c_mul(c_rat(1, 2), c_mul(m_g, c_mul(T, T))), y = sm(c_sub(c_add(p0, c_mul(u, T)), hg)), v1 = sm(c_sub(u, c_mul(m_g, T))), v2 = sm(c_sub(w, c_mul(m_g, T)));
    if(fval(y) <= 0) return fail("Math ERROR", "One reaches the ground before\nthey meet", 1);
    head("When and where they meet (up is +)");
    fw("P: " R0 "t-" HALF "gt" SQ ". Q: " R1 "t-" HALF "gt" SQ ", from " R2 " above P", dn(u), dn(w), dn(h));
    fw("Together they cover " R0 " m: " R1 "t = " R0 ", t = " R2, dn(h), dn(sm(c_sub(u, w))), dn(T));
    fw("Height above the ground = " R0, dn(y));
    av("They meet at t=", T, "s"); av("Height then=", y, "m");
    next_part();
    head("Speeds just before: v = u+at");
    fw("P: " R0 "-g" TMS R1 " = " R2, dn(u), dn(T), dn(v1));
    fw("Q: " R0 "-g" TMS R1 " = " R2, dn(w), dn(T), dn(v2));
    av("P before=", v1, "m/s"); av("Q before=", v2, "m/s");
    if(!m || !M || !e) return !cas_error;
    next_part();
    head("The collision (A: P, B: Q)");
    col_t c = { { m, M }, { v1, v2 }, { 0, 0 }, e };
    if(!col_solve(&c)) return false;
    av("P after=", c.v[0], "m/s"); av("Q after=", c.v[1], "m/s");
    for(int k = 0; k < 2; k++) {
        double v = fval(c.v[k]), yd = fval(y), t = (v + sqrt(v * v + 2 * g * yd)) / g;
        if(!isfinite(t)) return false;
        next_part();
        head(k ? "Q down to the ground" : "P down to the ground");
        fw("s = ut+" HALF "at" SQ ": -" R0 " = " R1 "t-" HALF "gt" SQ, dn(y), dn(c.v[k]));
        fw("t = " R0 " after they collide", dn(c_flt(t)));
        ans_num(k ? "Q: time to the ground=" : "P: time to the ground=", t, "s");
    }
    return !cas_error;
}

/* on the smooth outside of a cone (its top up), held by a string from the top: T along it, R out of it */
static bool mhc_cone(cx m, ang_t const *g, cx w, cx r, cx l, cx h, cx T, char const *al)
{
    char t[200];
    cx mg = c_mul(m, G_());
    if(!r) r = l ? sm(c_mul(l, g->s)) : sm(c_mul(h ? h : c_sym(7), g->t));
    if(!w) w = c_sym(22);
    cx mw = sm(c_mul(m, c_mul(w, w)));
    head("Forces: T along the cone, R at right angles to it");
    snprintf(t, sizeof t, "Vertically: T cos %s+R sin %s = " R0, al, al); fw(t, gd(mg));
    snprintf(t, sizeof t, "Towards the axis: T sin %s-R cos %s = mr" OMEGA SQ, al, al); fl(t);
    if(l) snprintf(t, sizeof t, "r = l sin %s = " R0, al); else snprintf(t, sizeof t, "r = depth" TMS "tan %s = " R0, al);
    fw(t, r);
    next_part();
    head("Take R out");
    snprintf(t, sizeof t, "First" TMS "cos %s+second" TMS "sin %s:", al, al); fl(t);
    snprintf(t, sizeof t, "T = " R0 " cos %s+" R1 TMS R2 TMS "sin %s", al, al);
    fw(t, gd(mg), dn(mw), dn(r));
    cx TT = sm(c_add(c_mul(mg, g->c), c_mul(mw, c_mul(r, g->s)))), RR = sm(c_sub(c_mul(mg, g->s), c_mul(mw, c_mul(r, g->c))));
    if(!T) {
        fw("T = " R0, gd(TT)); av("Tension=", TT, "N");
        fw("R = " R0, gd(RR)); av("Contact force=", RR, "N");
        next_part();
        head("It stays on the cone while R " GE " 0");
        cx lim = sm(c_div(c_mul(G_(), g->t), r));
        fw(OMEGA SQ " " LE " g tan " AL "\xb9r = " R0, gd(lim));
        av("Leaves at " OMEGA "=", rt(lim), "rad/s");
        return !cas_error;
    }
    cx Tg = gf(T);
    fw("and T = " R0, gd(T));
    if(!l && h && !isnumv(h)) {             /* k1 h sin^2 + k2 cos^2 = k3 cos: whole numbers */
        double k[3] = { fval(gf(mw)), fval(gf(mg)), fval(Tg) };
        snprintf(t, sizeof t, "Times cos %s:", al); fl(t);
        for(int d = 1; d <= 10000 && isfinite(k[0] + k[1] + k[2]); d *= 10) {
            int64_t z[3];
            bool all = true;
            for(int i = 0; i < 3; i++) { z[i] = llround(k[i] * d); all &= fabs(k[i] * d - (double)z[i]) < 1e-6 && z[i] > 0; }
            if(!all) continue;
            int64_t p = z[0];
            for(int i = 1; i < 3; i++) { int64_t q = z[i]; while(q) { int64_t s = p % q; p = q; q = s; } }
            snprintf(t, sizeof t, R0 "sin" SQ "%s+" R1 "cos" SQ "%s=" R2 "cos %s", al, al, al);
            cx c0 = sm(c_mul(c_int((int)(z[0] / p)), h)), c1 = c_int((int)(z[1] / p)), c2 = c_int((int)(z[2] / p));
            fw(t, c0, c1, c2);
            fa(plab(""), t, c0, c1, c2);
            break;
        }
    }
    else {
        int s = only_letter(c_sub(TT, T));
        cx z = s >= 0 ? root1(gf(c_sub(TT, T)), s) : 0;
        if(z) { fw(R0 " = " R1, c_sym(s), dn(z)); snprintf(t, sizeof t, s == 22 ? OMEGA "=" : s == 7 ? "Depth=" : "="); av(t, z, s == 22 ? "rad/s" : "m"); }
        cas_error = 0;
    }
    next_part();
    head("Just in contact: R = 0");
    cx ca = sm(c_div(mg, T)), hm = sm(c_div(c_mul(T, ca), mw));
    snprintf(t, sizeof t, "T cos %s = mg: cos %s = " R0, al, al); fw(t, gd(ca));
    snprintf(t, sizeof t, "T sin %s = m" TMS "depth" TMS "tan %s" TMS OMEGA SQ, al, al); fl(t);
    fw("depth = T cos " AL "\xb9(m" OMEGA SQ ") = " R0, gd(hm));
    av("Greatest depth in contact=", hm, "m");
    return !cas_error;
}
/* level on a smooth table: T alone holds it in */
static bool mhc_table(cx m, cx r, cx w, cx v, cx T)
{
    enum { TT, MM, RR, WW };
    static char const *const nm[] = { "T", "m", "r", OMEGA }, *const lb[] = { "Tension=", "Mass=", "r=", OMEGA "=" }, *const un[] = { "N", "kg", "m", "rad/s" };
    head("On a smooth table: only T pulls it in");
    fl("Up: the table's force = mg");
    slots(nm, 4);
    if(v && !w && r) { w = sm(c_div(v, r)); fw(OMEGA " = v\xb9r = " R0, dn(w)); }
    cx q[4] = { T, m, r, w }, x[4];
    int s = -1;
    for(int i = 0; i < 4; i++) { x[i] = q[i] ? q[i] : c_sym(S_F0 + i); if(!q[i]) { if(s >= 0) return fail("Missing Value", "Leave one of them empty", 6); s = i; } }
    fl("Towards the centre: T = mr" OMEGA SQ);
    fw(R0 " = " R1 TMS R2 TMS R3, gd(x[0]), dn(x[1]), dn(x[2]), q[3] ? sq(x[3]) : c_mul(x[3], x[3]));
    if(s >= 0) {
        cx z = root1(c_sub(x[0], c_mul(x[1], c_mul(x[2], c_mul(x[3], x[3])))), S_F0 + s);
        if(!z) return fail("Math ERROR", "No answer: check the values", -1);
        char t[40];
        snprintf(t, sizeof t, "%s = " R0, nm[s]);
        fw(t, gd(z)); av(lb[s], z, un[s]); q[s] = z;
    }
    cx V = sm(c_mul(q[RR], q[WW]));
    fw("v = r" OMEGA " = " R0, gd(V));
    av("v=", V, "m/s"); av("Period=", c_div(c_mul(c_int(2), Pi()), q[WW]), "s");
    return !cas_error;
}

/* the string breaks (or it leaves the surface) at th from the downward vertical with v2 = v^2, O being H above the floor: down to it */
static bool mvc_fall(cx r, cx H, double cth, double v2, bool down)
{
    double R = fval(r), h = fval(H), g = fval(m_g), sth = sqrt(1 - cth * cth), v = sqrt(v2), dr = h - R * cth, V = sqrt(v2 + 2 * g * dr), vy = down ? v * sth : -v * sth, vx = fabs(v * cth);
    if(!isfinite(V) || !isfinite(R)) return fail("Missing Value", "Numbers are needed after it\nbreaks", 11);
    next_part();
    head("Then down to the floor: energy");
    fw("Height to fall = " R0 "-" R1 TMS R2 " = " R3, dn(H), dn(r), dn(c_flt(cth)), dn(c_flt(dr)));
    fw(HALF "V" SQ " = " HALF TMS R0 "+g" TMS R1, dn(c_flt(v2)), dn(c_flt(dr)));
    fw("V = " R0, dn(c_flt(V)));
    ans_num("Speed at the floor=", V, "m/s");
    next_part();
    head("Where it lands");
    double t = (-vy + sqrt(vy * vy + 2 * g * dr)) / g, X = vx * t, off = R * sth;
    fw("It leaves at " R0 ": down " R1 ", across " R2, dn(c_flt(v)), dn(c_flt(vy)), dn(c_flt(vx)));
    fw("Down: " R0 " = " R1 "t+" HALF "gt" SQ ", t = " R2, dn(c_flt(dr)), dn(c_flt(vy)), dn(c_flt(t)));
    fw("Across: " R0 TMS R1 " = " R2, dn(c_flt(vx)), dn(c_flt(t)), dn(c_flt(X)));
    fw("O is r sin " THETA " = " R0 " across from there", dn(c_flt(off)));
    ans_num("Time to the floor=", t, "s"); ans_num("Distance across=", X, "m");
    double d = down ? off - X : off + X;
    bool under = fabs(d) < 0.02 * off;
    fw(under ? "Nearly the same: it lands almost straight below O" : "It lands " R0 " from straight below O", dn(c_flt(fabs(d))));
    ans_num("From straight below O=", fabs(d), "m");
    return true;
}
