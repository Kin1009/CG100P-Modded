/* V110SEARCH: HOME's search, the rows only HOME lists (homesearch.h) and how each opens. The scores
   and the order are catalog.c's (search_fill); this file is the data and the doors. */
#include "os.h"
#include "homesearch.h"
#include "apps.h"
#include "distmath.h"
#include "stattests.h"
#include "statmath.h"
#include "x_eqx.h"
#include "x_solve.h"
#include "x_formula.h"
#include "x_freebody.h"
#include "help.h"
#include "catalog.h"
#include "cudb.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Statistics' own numbers (stat.c): ST_CALC, ST_TEST; C_1VAR, C_REG0 */
#define ST_CALC 0
#define ST_TEST 2
#define C_1VAR 0
#define C_REG0 2

/* Each row: "Name  Where" (the part after two spaces says where it is; a row too wide shows its name
   alone), the words that find it besides its name (whole words, their stems, or the start of a word of
   5 letters or more: catalog.c find_in), and its door. The apps that are not built yet are found by
   their name only: their page says they are coming, and no topic word should lead there. Words are
   AQA's (7357 A-level, 8300 GCSE) as the questions print them. */
hs_row_t const hs_rows[] = {
    /* every HOME app (Exam Mode is not CG100+'s to open) */
    { "Calculate", "calculator arithmetic compute fraction percentage index indices surd standard form", HS_APP, 0, 0, 0 },
    { "Equation", "simultaneous polynomial quadratic cubic quartic roots unknowns", HS_APP, 0, 1, 0 },
    { "Distribution", "probability binomial normal", HS_APP, 0, 2, 0 },
    { "Statistics", "stats data list regression scatter correlation mean median mode average quartile "
      "frequency histogram boxplot cumulative sample", HS_APP, 0, 3, 0 },
    { "Graph&Table", "plot plotting sketch draw function curve trace asymptote", HS_APP, 0, 4, 0 },
    { "Num Ineq", "inequality inequalities", HS_APP, 0, 5, 0 },
    { "Recursion", "recurrence sequence nth term", HS_APP, 0, 6, 0 },
    { "Conic Graphs", "conic conics parabola hyperbola ellipse focus foci directrix eccentricity", HS_APP, 0, 7, 0 },
    { "3D Graph", "3d three dimensional dimensions surface", HS_APP, 0, 8, 0 },
    { "Dyna Graph", "dynamic vary varying family coefficient", HS_APP, 0, 9, 0 },
    { "Spreadsheet", "cell sheet excel", HS_APP, 0, 10, 0 },
    { "Database", "periodic elements constants", HS_APP, 0, 11, 0 },
    { "Python", "program programs programming code coding script", HS_APP, 0, 12, 0 },
    { "Base-N", "base binary hexadecimal hex octal denary bits twos complement", HS_APP, 0, 13, 0 },
    { "Financial", "finance", HS_APP, 0, 14, 0 },
    { "Geometry", "construct construction constructions compass ruler bisector perpendicular midpoint locus polygon "
      "transformation transformations reflection rotation enlargement translation", HS_APP, 0, 15, 0 },
    { "Prob Sim", "probability simulation dice die coin spinner card marble", HS_APP, 0, 16, 0 },
    { "Memory", "storage backup", HS_APP, 0, 17, 0 },
    { "System", "settings setup version", HS_APP, 0, 18, 0 },
    { "E-CON5", "econ", HS_APP, 0, 20, 0 },

    /* Database's three doors */
    { "Periodic Table  Database", "element chemistry atomic atom", HS_DB, 0, 0, 0 },
    { "Physical Constants  Database", "constant physics", HS_DB, 0, 1, 0 },
    { "My files  Database", "note document picture photo pdf own revision",
      HS_DB, 0, 2, 0 },

    /* Equation's types: Casio's three, then CG100+'s that no topic row below opens */
    { "Simultaneous  Equation", "linear unknowns", HS_EQN, 0, 0, 0 },
    { "Polynomial  Equation", "quadratic cubic quartic roots", HS_EQN, 0, 1, 0 },
    { "Solver  Equation", "rearrange subject", HS_EQN, 0, 2, 0 },
    { "Simultaneous (Curves)  Equation", "intersection curve meet", HS_XEQ, 0, 1, 0 },
    { "Differential Equation  Equation", "separable separate variables", HS_XEQ, 0, 6, 0 },

    /* Statistics: the tests AQA asks for, and the regression line y = a + bx */
    { "Binomial Test  Statistics", "hypothesis significance critical region", HS_STAT, 0, ST_TEST, SK_BINOM },
    { "1-Sample Z Test  Statistics", "normal mean hypothesis significance", HS_STAT, 0, ST_TEST, SK_Z1 },
    { "Regression  Statistics", "line best fit least squares linear", HS_STAT, 0, ST_CALC, C_REG0 + REG_ABX },

    /* the Formula Solver (Equation > TOOLS): its menu, and the forms no Solve a Question type does (rule 2: the
       SUVAT, projectile, friction, moments, triangle and sector forms are Solve a Question's types, which
       give the working too, so search lists those) */
    { "Formula Solver  Equation TOOLS", "formulas", HS_FMENU, 0, 0, 0 },
    { "Free Body  Formula Solver", "diagram force resolve resolving resultant", HS_FREEBODY, 0, 0, 0 },
    { "Normal: Find x, P, \xe6\x4b or \xe6\x51  Formula Solver", "unknown inverse mean standard deviation",
      HS_FORM, 0, XF_NORMAL1, 0 },
    { "Normal: Find \xe6\x4b and \xe6\x51  Formula Solver", "unknown mean standard deviation", HS_FORM, 0, XF_NORMAL2, 0 },

    /* Calculate > TOOLS forms the topic rows do not open */
    { "R Form  Calculate TOOLS", "rsin rcos harmonic express", HS_CALCF, 0, 2, -1 },
    { "Identity Check  Show That", "identities", HS_CALCF, 0, 2, 1 },
    { "Help  Calculate", "command manual", HS_HELP, 0, 0, 0 },

    /* V110FIN: Financial's calculations (GCSE's compound interest and depreciation too), after every other row */
    { "Compound Interest  Financial", "savings investment invest invested loan mortgage repayment annuity growth decay", HS_FIN, 0, 1, 0 },
    { "Simple Interest  Financial", "savings investment invest invested loan", HS_FIN, 0, 0, 0 },
    { "Amortization  Financial", "amortisation loan mortgage repayment balance", HS_FIN, 0, 3, 0 },
    { "Conversion  Financial", "apr aer effective rate interest", HS_FIN, 0, 4, 0 },
    { "Cost/Sell/Margin  Financial", "cost price sell selling profit margin", HS_FIN, 0, 5, 0 },
    { "Depreciation  Financial", "depreciate depreciates", HS_FIN, 0, 7, 0 },
    { "Days Calculation  Financial", "days between dates date calendar", HS_FIN, 0, 6, 0 },
    { "Cash Flow  Financial", "npv irr net present value payback investment", HS_FIN, 0, 2, 0 },
    { "Bond Calculation  Financial", "bonds yield coupon", HS_FIN, 0, 8, 0 },

    /* catalog.c's topic rows that open their screen from HOME (they say where it is from Calculate) */
    { "Normal  Distribution", "", HS_DIST, HSF_OVERRIDE, D_NORMAL, 0 },
    { "Binomial  Distribution", "", HS_DIST, HSF_OVERRIDE, D_BINOMIAL, 0 },
    { "Discrete  Distribution", "", HS_XDIST, HSF_OVERRIDE, 0, 0 },
    { "Hypothesis Test", "", HS_STAT, HSF_OVERRIDE, ST_TEST, -1 },
    { "Mean, SD, quartiles  1-Variable", "", HS_STAT, HSF_OVERRIDE, ST_CALC, C_1VAR },
    { "1-Variable: frequencies in List 2", "", HS_STAT, HSF_OVERRIDE, ST_CALC, C_1VAR },

    /* V110G3D: 3D Graph's templates (last: a topic's own rows come before them) */
    { "3D Line  3D Graph", "vector", HS_G3D, 0, 0, 0 },
    { "3D Plane  3D Graph", "vector", HS_G3D, 0, 1, 0 },
    { "3D Sphere  3D Graph", "", HS_G3D, 0, 2, 0 },
    { "3D Cylinder  3D Graph", "", HS_G3D, 0, 3, 0 },
    { "3D Cone  3D Graph", "", HS_G3D, 0, 4, 0 },
};
int const hs_nrows = (int)(sizeof hs_rows / sizeof *hs_rows);

int hs_override(char const *label)
{
    for(int i = 0; i < hs_nrows; i++)
        if((hs_rows[i].flags & HSF_OVERRIDE) && !strcmp(hs_rows[i].label, label)) return i;
    return -1;
}

//--- The physical constants (Database > Physical Constants, OS 02.20's order: CODATA 2022) -------------

/* each: its name, then the words that find it besides its name (one string: no table of pointers) */
static char const cdata[] =
    "Speed of light\0c light velocity vacuum\0"
    "Magnetic constant\0mu0 permeability vacuum\0"
    "Electric constant\0epsilon0 permittivity vacuum\0"
    "Impedance of vacuum\0z0\0"
    "Gravitational constant\0g newton\0"
    "Planck constant\0h\0"
    "Reduced Planck constant\0hbar\0"
    "Planck mass\0\0"
    "Planck length\0\0"
    "Planck time\0\0"
    "Elementary charge\0e charge electron proton\0"
    "Magnetic flux quantum\0flux\0"
    "Conductance quantum\0\0"
    "Josephson constant\0\0"
    "Von Klitzing constant\0\0"
    "Bohr magneton\0\0"
    "Nuclear magneton\0\0"
    "Fine-structure constant\0alpha\0"
    "Rydberg constant\0\0"
    "Bohr radius\0\0"
    "Electron mass\0\0"
    "Electron magnetic moment\0\0"
    "Muon mass\0\0"
    "Muon magnetic moment\0\0"
    "Tau mass\0\0"
    "Proton mass\0\0"
    "Proton magnetic moment\0\0"
    "Neutron mass\0\0"
    "Neutron magnetic moment\0\0"
    "Avogadro constant\0na mole\0"
    "Atomic mass constant\0u amu unified\0"
    "Faraday constant\0\0"
    "Molar gas constant\0r gas ideal\0"
    "Boltzmann constant\0k\0"
    "Molar volume of ideal gas\0volume molar\0"
    "Stefan-Boltzmann constant\0sigma radiation\0"
    "Josephson constant (1990)\0\0"
    "Von Klitzing constant (1990)\0\0"
    "Standard gravity\0g gravity acceleration free fall\0";
static char const *cstr(int k) { char const *s = cdata; while(k--) s += strlen(s) + 1; return s; }
char const *hs_const_name(int i) { return i >= 0 && i < HS_NCONST ? cstr(2 * i) : ""; }
char const *hs_const_keys(int i) { return i >= 0 && i < HS_NCONST ? cstr(2 * i + 1) : ""; }

//--- My files: the titles, read once while the search is open --------------------------------------------

static char **ftitle;
static int nfile = -1;
int hs_files(void)
{
    if(nfile < 0) nfile = cudb_search_titles(&ftitle);
    return nfile;
}
char const *hs_file_title(int i) { return i >= 0 && i < nfile && ftitle ? ftitle[i] : ""; }
void hs_files_forget(void)
{
    free(ftitle);                           /* (one block: cudb_search_titles) */
    ftitle = NULL;
    nfile = -1;
}

//--- Words ----------------------------------------------------------------------------------------------

/* AQA's and students' short forms, where the index has the long one (a word is replaced, then searched) */
static struct { char const *w, *to; } const syn[] = {
    { "sd", "standard deviation" }, { "stdev", "standard deviation" }, { "stddev", "standard deviation" },
    { "hcf", "gcd" }, { "gcf", "gcd" }, { "tp", "turning point" }, { "sohcahtoa", "trigonometry" },
    { "pmf", "discrete" }, { "pdf", "pdf" }, { "nth", "nth" },
};
char const *hs_synonym(char const *w)
{
    for(unsigned i = 0; i < sizeof syn / sizeof *syn; i++) if(!strcmp(w, syn[i].w)) return syn[i].to;
    return NULL;
}

//--- Edexcel's questions (9MA0) ---------------------------------------------------------------------------

/* With the board on Edexcel: words its questions use, and the rows that answer them, put first in this order
   (catalog.c edx_first, after everything else is found, so nothing here is seen with AQA). words: each starts a
   word of the search (one letter: that letter alone); a leading '=': and the search has no other word but fillers.
   not: none of these is there. An entry above another wins. Rows: X(a type of Solve a Question), or a row by its
   label. All words here count as known to the misspelling check (typo_text), so write
   them whole. Statistics, pure and mechanics
   use the same words for different things (normal, range, parallel): the rows then hold one of each */
#define X(t) ((int8_t)((t) + 1))
enum { L_SOLVE = 1, L_DIFF, L_INT, L_SIMULT, L_FACTOR, L_SHOW, L_FNRANGE, L_INVERSE, L_COMPSQ, L_CIRCLE, L_LIMIT, L_DEPROP, L_PCART,
    L_PDIFF, L_IMPL, L_NPROOF, L_LINES, L_ARITH, L_GEOM, L_TRAP, L_POLY, L_CURVES, L_SMALL, L_GRAPH, L_KEYPTS, L_LDS, L_WORDS, L_PMCC,
    L_REGR, L_DISCRETE, L_VENN, L_SUMS, L_POPN, L_COMPOUND, L_AMORT, L_PROBSIM, L_VRATIO, L_COSEC, L_SIMPLIFY, L_QUADTP, L_ANGLE,
    L_NEWTON, L_EXPAN, L_STDATA, L_SAMPLING, NLABEL };
char const *const hs_edx_label[NLABEL] = { [L_SOLVE] = "solve()", [L_DIFF] = "diff()", [L_INT] = "integrate()", [L_SIMULT] = "simult()",
    [L_FACTOR] = "factorthm()", [L_SHOW] = "Show That", [L_FNRANGE] = "fnrange()", [L_INVERSE] = "inverse()", [L_COMPSQ] = "compsq()",
    [L_CIRCLE] = "circle()", [L_LIMIT] = "limit()", [L_DEPROP] = "deprop()", [L_PCART] = "pcart()", [L_PDIFF] = "paramdiff()",
    [L_IMPL] = "implicit()", [L_NPROOF] = "nproof()", [L_LINES] = "Lines and Points", [L_ARITH] = "Arithmetic Series",
    [L_GEOM] = "Geometric Series", [L_TRAP] = "Trapezium Rule", [L_POLY] = "Polynomial", [L_CURVES] = "Simultaneous (Curves)",
    [L_SMALL] = "Small Angles", [L_GRAPH] = "Graph&Table", [L_KEYPTS] = "Key Points", [L_LDS] = "Large Data Set",
    [L_WORDS] = "Statistics in Words", [L_PMCC] = "Correlation r (pmcc)", [L_REGR] = "Regression",
    [L_DISCRETE] = "Discrete  Distribution", [L_VENN] = "\xe6\xc4 \xe6\xc3 ' |  Venn symbols", [L_SUMS] = "Mean, SD from sums",
    [L_POPN] = "Population (census", [L_COMPOUND] = "Compound Interest", [L_AMORT] = "Amortization", [L_VRATIO] = "vratio()", [L_PROBSIM] = "Prob Sim",
    [L_COSEC] = "cosec()", [L_SIMPLIFY] = "simplify()", [L_QUADTP] = "quadtp()",
    [L_ANGLE] = "Angle", [L_NEWTON] = "Newton-Raphson", [L_EXPAN] = "Binomial  Expansions", [L_STDATA] = "Mean, SD, quartiles",
    [L_SAMPLING] = "Sampling methods" };
hs_edx_t const hs_edx[] = {
    /* statistics in words, and the data set */
    { "large data", "", { -L_LDS } },
    { "data set", "", { -L_LDS, -L_STDATA } },
    { "clean data", "", { -L_LDS } },
    { "=cleaned", "", { -L_LDS } },
    { "rainfall", "", { -L_LDS } },
    { "rain", "", { -L_LDS, -L_WORDS } },
    { "recorded", "", { -L_LDS } },
    { "incorrect variable", "", { -L_LDS } },
    { "annual mean", "", { -L_LDS } },
    { "=meaning", "", { -L_WORDS } },
    { "interpret", "", { -L_WORDS, X(XS_MODEL), X(XS_WAVE) } },
    { "comment", "belief", { -L_WORDS, X(XS_MODEL) } },
    { "improved", "", { -L_WORDS } },
    { "choose value", "", { -L_WORDS } },
    { "linear relationship", "", { X(XS_MODEL), -L_REGR, -L_WORDS } },
    { "relationship", "", { -L_WORDS, X(XS_CORR), X(XS_MODEL) } },
    { "strong", "acid base alkali", { -L_PMCC, X(XS_CORR), -L_WORDS } },
    { "weak", "acid base alkali", { -L_PMCC, X(XS_CORR), -L_WORDS } },
    { "scatter", "", { -L_PMCC, -L_WORDS, X(XS_CORR) } },
    { "correlation", "", { X(XS_CORR), -L_PMCC, -L_WORDS } },
    { "product moment", "", { X(XS_CORR), -L_PMCC } },
    { "regression", "", { -L_REGR, -L_WORDS, X(XS_CORR) } },
    { "extrapolation", "", { -L_WORDS, X(XS_MODEL) } },
    { "interpolation", "", { -L_WORDS } },
    { "explanatory", "", { -L_WORDS, -L_REGR } },
    { "response", "", { -L_WORDS, -L_REGR } },
    { "best fit", "", { -L_REGR, -L_WORDS, X(XS_MODEL) } },
    { "gradient line", "tangent normal", { -L_LINES, -L_WORDS } },
    { "code data", "", { -L_SUMS, X(XS_MODEL) } },
    /* models: what is wrong with them, and which one */
    { "limitation", "", { X(XS_PROJ), X(XS_MODEL), X(XS_HCURVE) } },
    { "=assume", "", { X(XS_PROOF), X(XS_BOTH), -L_WORDS } },
    { "assumption", "", { X(XS_BOTH), -L_WORDS, X(XS_BDIST) } },
    { "refinement", "", { X(XS_PROJ) } },
    { "refined", "", { X(XS_PROJ) } },
    { "realistic", "", { X(XS_PROJ) } },
    { "air resistance", "", { X(XS_PROJ), X(XS_FMA) } },
    { "=resistance", "", { X(XS_PROJ), X(XS_FMA) } },
    { "new model", "", { X(XS_PROJ), X(XS_LADDER), X(XS_FIT) } },
    { "reliable", "", { X(XS_MODEL), X(XS_FIT), -L_WORDS } },
    { "reliability", "", { X(XS_MODEL), X(XS_FIT), -L_WORDS } },
    { "population", "", { X(XS_MODEL), -L_POPN } },
    { "temperature", "", { X(XS_MODEL), -L_LDS } },
    { "cooling", "", { X(XS_MODEL), X(XS_DE) } },
    { "periodic model", "", { X(XS_WAVE), X(XS_FIT) } },
    { "alternative model", "", { X(XS_WAVE), X(XS_FIT) } },
    { "appropriate", "", { -L_WORDS, X(XS_WAVE) } },
    { "suitable model", "", { -L_WORDS, X(XS_FIT), X(XS_HCURVE) } },
    { "reasonable model", "", { -L_WORDS, X(XS_BDIST) } },
    { "model cos", "", { X(XS_WAVE), X(XS_FIT) } },
    { "model sin", "", { X(XS_WAVE), X(XS_FIT) } },
    { "model equal", "", { -L_SIMULT, -L_SOLVE } },
    { "model predict", "", { X(XS_MODEL), X(XS_DE), X(XS_FIT) } },
    { "model curve", "", { X(XS_FIT), X(XS_HCURVE), X(XS_MODEL) } },
    { "according model", "", { X(XS_MODEL), X(XS_FIT), X(XS_DE) } },
    { "model", "linear exponential regression normal binomial discrete slider", { X(XS_FIT), X(XS_MODEL), X(XS_WAVE) } },
    { "complete equation", "", { X(XS_FIT), X(XS_WAVE), X(XS_MODEL) } },
    { "straight line angle", "", { X(XS_SECTOR) } },
    { "straight line graph", "", { X(XS_MODEL), -L_LINES } },
    { "straight line log", "", { X(XS_MODEL), X(XS_LOGS) } },
    { "gradient log", "", { X(XS_MODEL) } },
    { "intercept log", "", { X(XS_MODEL) } },
    /* differential equations */
    { "initially origin", "", { X(XS_VARACC), X(XS_SUVAT) } },
    { "general solution", "", { X(XS_DE) } },
    { "particular solution", "", { X(XS_DE) } },
    { "boundary condition", "", { X(XS_DE) } },
    { "dating", "", { X(XS_MODEL) } },
    { "growth", "", { X(XS_MODEL), -L_COMPOUND } },
    { "value car", "", { X(XS_MODEL), -L_GEOM } },
    { "bacteria", "", { X(XS_MODEL), X(XS_DE) } },
    { "radioactive", "", { X(XS_MODEL), X(XS_DE) } },
    { "infected", "", { X(XS_MODEL), X(XS_DE) } },
    { "rate volume", "", { X(XS_RATES), X(XS_DE) } },
    { "rate area", "", { X(XS_RATES), X(XS_DE) } },
    { "melt", "", { X(XS_RATES), X(XS_DE) } },
    { "inflate", "", { X(XS_RATES), X(XS_DE) } },
    { "sphere", "", { X(XS_RATES), X(XS_OPT) } },
    { "cone", "", { X(XS_RATES), X(XS_OPT) } },
    { "delay", "", { X(XS_DE) } },
    { "tank", "", { X(XS_DE), X(XS_RATES), X(XS_OPT) } },
    { "leak", "", { X(XS_DE), X(XS_RATES) } },
    { "long term", "", { X(XS_DE), -L_LIMIT } },
    { "upper limit", "confidence integral integrate", { X(XS_DE), -L_LIMIT } },
    { "limit volume", "", { X(XS_DE), -L_LIMIT } },
    { "=limit", "", { -L_LIMIT, X(XS_SEQ), X(XS_DE) } },
    { "limit sum", "sequence infinity", { X(XS_SEQ), -L_INT } },
    { "time taken", "", { X(XS_DE), X(XS_SUVAT), X(XS_MODEL) } },
    { "hour minute", "", { X(XS_DE) } },
    { "=decrease", "", { X(XS_STAT), X(XS_RATES), X(XS_DE) } },
    { "rate per", "", { X(XS_RATES), X(XS_DE) } },
    { "rate increase", "", { X(XS_RATES), X(XS_DE) } },
    { "balloon", "", { X(XS_RATES), X(XS_DE) } },
    { "proportional", "", { -L_DEPROP, X(XS_DE), X(XS_RATES) } },
    { "initial speed", "", { X(XS_PROJ), X(XS_SUVAT) } },
    { "initial velocity", "", { X(XS_PROJ), X(XS_SUVAT) } },
    { "initial", "rest rate", { X(XS_MODEL), X(XS_DE) } },
    { "start", "rest value", { X(XS_MODEL), X(XS_DE), X(XS_WAVE) } },
    /* vectors; shapes made by points */
    { "rhombus", "", { X(XS_VECT) } },
    { "parallelogram", "", { X(XS_VECT) } },
    { "quadrilateral", "", { X(XS_VECT) } },
    { "collinear", "", { X(XS_VECT), -L_LINES } },
    { "lap", "", { X(XS_VECT), X(XS_STAGES) } },
    { "average speed", "", { X(XS_STAGES), X(XS_VECT), X(XS_SUVAT) } },
    { "position time", "", { X(XS_VARACC), X(XS_VECT) } },
    { "possible position", "", { -L_VRATIO, X(XS_VLINE), X(XS_VECT) } },
    { "position vector", "", { X(XS_VECT), X(XS_VARACC), X(XS_VLINE) } },
    { "velocity vector", "", { X(XS_VARACC), X(XS_VECT) } },
    { "unit vector", "", { X(XS_FMA), X(XS_VARACC), X(XS_VECT) } },
    { "parallel vector", "", { X(XS_VECT), X(XS_VLINE), X(XS_VARACC) } },
    { "=vector", "", { X(XS_VECT), X(XS_VARACC), X(XS_FMA) } },
    { "origin", "furthest nearest closest circle", { X(XS_VECT), X(XS_VARACC) } },
    { "furthest", "", { -L_CIRCLE } },
    { "nearest origin", "", { -L_CIRCLE } },
    { "point line", "distinct", { -L_LINES, X(XS_VLINE), X(XS_VECT) } },
    { "straight line", "gradient equation", { -L_LINES, X(XS_VECT), X(XS_MODEL) } },
    /* mechanics */
    { "free fall", "", { X(XS_SUVAT), X(XS_PROJ) } },
    { "cyclist", "", { X(XS_SUVAT), X(XS_STAGES) } },
    { "motorway", "", { X(XS_SUVAT), X(XS_STAGES) } },
    { "total distance", "", { X(XS_STAGES), X(XS_SUVAT), -L_ARITH } },
    { "speed time", "graph taken", { X(XS_VARACC), X(XS_SUVAT), X(XS_STAGES) } },
    { "particle plane", "rough smooth inclined", { X(XS_VARACC), X(XS_SLOPE) } },
    { "crate", "", { X(XS_SLOPE) } },
    { "sledge", "", { X(XS_SLOPE) } },
    { "pulled", "", { X(XS_SLOPE), X(XS_FMA) } },
    { "up plane", "", { X(XS_SLOPE) } },
    { "slope", "gradient", { X(XS_SLOPE) } },
    { "two support", "", { X(XS_MOMENTS) } },
    { "scaffold", "", { X(XS_MOMENTS) } },
    { "arrow", "", { X(XS_PROJ) } },
    { "kicked", "", { X(XS_PROJ) } },
    { "javelin", "", { X(XS_PROJ) } },
    { "hit ground", "", { X(XS_PROJ), X(XS_SUVAT) } },
    { "caravan", "", { X(XS_CONNECT) } },
    { "velocity function", "", { X(XS_VARACC) } },
    { "at rest instantaneous", "", { X(XS_VARACC), X(XS_SUVAT) } },
    { "initially rest", "", { X(XS_SUVAT), X(XS_STAGES), X(XS_VARACC) } },
    { "model particle", "", { X(XS_SLOPE), X(XS_PROJ), X(XS_CONNECT) } },
    { "drop", "", { X(XS_SUVAT), X(XS_PROJ) } },
    { "vertical motion", "", { X(XS_SUVAT), X(XS_PROJ) } },
    { "throw vertical", "", { X(XS_SUVAT), X(XS_PROJ) } },
    { "thrown vertical", "", { X(XS_SUVAT), X(XS_PROJ) } },
    { "stopping", "", { X(XS_SUVAT), X(XS_STAGES) } },
    { "brake", "", { X(XS_SUVAT), X(XS_STAGES) } },
    { "braking", "", { X(XS_SUVAT), X(XS_STAGES) } },
    { "overtake", "", { X(XS_SUVAT), X(XS_STAGES) } },
    { "train", "", { X(XS_STAGES), X(XS_SUVAT) } },
    { "two particle", "", { X(XS_CONNECT), X(XS_SUVAT) } },
    { "lift", "", { X(XS_CONNECT), X(XS_FMA) } },
    { "thrust", "", { X(XS_CONNECT), X(XS_SLOPE) } },
    { "block", "", { X(XS_SLOPE), X(XS_CONNECT) } },
    { "slip", "", { X(XS_SLOPE), X(XS_LADDER) } },
    { "tilt", "", { X(XS_MOMENTS) } },
    { "seesaw", "", { X(XS_MOMENTS) } },
    { "hinge", "", { X(XS_LADDER), X(XS_MOMENTS) } },
    { "newton second", "", { X(XS_FMA), X(XS_SLOPE), X(XS_CONNECT) } },
    { "cliff", "", { X(XS_PROJ), X(XS_SUVAT) } },
    { "time flight", "", { X(XS_PROJ) } },
    { "land", "", { X(XS_PROJ), X(XS_SUVAT) } },
    { "magnitude direction", "", { X(XS_FMA), X(XS_VECT), X(XS_VARACC) } },
    { "moving parallel", "", { X(XS_VARACC) } },
    { "=parallel", "", { -L_LINES, X(XS_VECT), X(XS_VARACC) } },
    { "=perpendicular", "", { -L_LINES, X(XS_VARACC) } },
    { "perpendicular acceleration", "", { X(XS_VARACC) } },
    { "perpendicular velocity", "", { X(XS_VARACC) } },
    { "bearing", "", { X(XS_VARACC), X(XS_FMA), X(XS_TRIANGLE) } },
    { "north", "", { X(XS_VARACC), X(XS_FMA), -L_LDS } },
    { "east", "", { X(XS_VARACC), X(XS_FMA) } },
    { "direction acceleration", "", { X(XS_VARACC), X(XS_FMA) } },
    { "direction accelerating", "", { X(XS_VARACC), X(XS_FMA) } },
    { "direction friction", "", { X(XS_SLOPE), X(XS_LADDER) } },
    { "=direction", "", { X(XS_FMA), X(XS_VARACC) } },
    { "=accelerating", "", { X(XS_SUVAT), X(XS_STAGES), X(XS_VARACC) } },
    { "=speed", "", { X(XS_SUVAT), X(XS_VARACC), X(XS_STAGES) } },
    { "maximum speed", "", { X(XS_STAT), X(XS_STAGES) } },
    { "distance point", "", { -L_LINES, X(XS_VECT) } },
    { "distance travel", "", { X(XS_SUVAT), X(XS_STAGES), X(XS_VARACC) } },
    { "car rest", "", { X(XS_SUVAT), X(XS_STAGES) } },
    { "=athlete", "", { X(XS_STAGES) } },
    { "race", "", { X(XS_STAGES), X(XS_SUVAT) } },
    { "acceleration down", "", { X(XS_SLOPE) } },
    { "acceleration plane", "", { X(XS_SLOPE), X(XS_FMA) } },
    { "slide", "slider sliders", { X(XS_SLOPE) } },
    { "release rest", "", { X(XS_SLOPE), X(XS_SUVAT), X(XS_CONNECT) } },
    { "at rest", "", { X(XS_SLOPE), X(XS_FMA), X(XS_LADDER) } },
    { "normal reaction", "", { X(XS_SLOPE), X(XS_LADDER) } },
    { "limiting equilibrium", "", { X(XS_SLOPE), X(XS_LADDER) } },
    { "=equilibrium", "", { X(XS_SLOPE), X(XS_LADDER), X(XS_FMA) } },
    { "smooth horizontal", "", { X(XS_FMA), X(XS_CONNECT), X(XS_SLOPE) } },
    { "two force", "", { X(XS_FMA), X(XS_SLOPE) } },
    { "vertical force", "", { X(XS_LADDER), X(XS_FMA), X(XS_SLOPE) } },
    { "resultant rod", "", { X(XS_LADDER), X(XS_MOMENTS) } },
    { "resultant", "", { X(XS_FMA), X(XS_LADDER) } },
    { "rod", "metal", { X(XS_LADDER), X(XS_MOMENTS) } },
    { "uniform", "distribution", { X(XS_MOMENTS), X(XS_LADDER) } },
    { "centre mass", "", { X(XS_LADDER), X(XS_MOMENTS) } },
    { "moment", "momentum magnetic", { X(XS_MOMENTS), X(XS_LADDER) } },
    { "angle ground", "", { X(XS_PROJ), X(XS_LADDER) } },
    { "trajectory", "", { X(XS_PROJ) } },
    { "path", "", { X(XS_PROJ), X(XS_FIT) } },
    { "gravity", "specific standard", { X(XS_PROJ), X(XS_SUVAT) } },
    { "projected", "", { X(XS_PROJ) } },
    { "greatest height", "", { X(XS_PROJ), X(XS_FIT), X(XS_PARAM) } },
    { "maximum height", "", { X(XS_PROJ), X(XS_FIT), X(XS_WAVE) } },
    { "vertical height", "", { X(XS_FIT), X(XS_WAVE), X(XS_PROJ) } },
    { "height ground", "", { X(XS_FIT), X(XS_WAVE), X(XS_PROJ) } },
    { "=height", "", { X(XS_PROJ), X(XS_FIT), X(XS_WAVE) } },
    { "tide", "", { X(XS_WAVE), -L_SOLVE } },
    { "tidal", "", { X(XS_WAVE), -L_SOLVE } },
    /* probability and tests */
    { "wind direction", "", { -L_LDS } },
    { "survey", "", { -L_SAMPLING } },
    { "bias", "", { -L_SAMPLING } },
    { "mean mass", "", { X(XS_NTEST), X(XS_NORMAL) } },
    { "probability success", "", { X(XS_BDIST) } },
    { "improvement", "", { X(XS_BTEST), X(XS_NTEST) } },
    { "suspect", "", { X(XS_BTEST), X(XS_NTEST), X(XS_CORR) } },
    { "reduced", "", { X(XS_BTEST), X(XS_NTEST) } },
    { "overlap", "", { X(XS_VENN), X(XS_COND) } },
    { "advantage", "", { -L_SAMPLING } },
    { "random sample", "", { -L_SAMPLING, X(XS_BTEST), X(XS_NTEST) } },
    { "reject", "", { X(XS_BTEST), X(XS_NTEST), X(XS_CORR) } },
    { "mean change", "", { X(XS_NTEST) } },
    { "mean increase", "", { X(XS_NTEST) } },
    { "mean decrease", "", { X(XS_NTEST) } },
    { "proportion change", "", { X(XS_BTEST), X(XS_NTEST) } },
    { "proportion increase", "", { X(XS_BTEST), X(XS_NTEST) } },
    { "proportion decrease", "", { X(XS_BTEST), X(XS_NTEST) } },
    { "proportion different", "", { X(XS_BTEST), X(XS_NTEST) } },
    { "faulty", "", { X(XS_BDIST), X(XS_BTEST) } },
    { "defective", "", { X(XS_BDIST), X(XS_BTEST) } },
    { "germinate", "", { X(XS_BDIST), X(XS_BTEST) } },
    { "coin", "", { X(XS_BDIST), -L_PROBSIM } },
    { "biased", "", { X(XS_BDIST), X(XS_BTEST) } },
    { "tree", "", { X(XS_COND), X(XS_TABLE) } },
    { "percentile", "", { X(XS_NORMAL), -L_STDATA } },
    { "random variable normal", "", { X(XS_NORMAL), X(XS_BOTH) } },
    { "random variable", "discrete", { X(XS_BDIST), -L_DISCRETE, X(XS_NORMAL) } },
    { "probability distribution", "", { -L_DISCRETE, X(XS_JOINT), X(XS_BDIST) } },
    { "expected number", "", { X(XS_BDIST) } },
    { "number day", "", { X(XS_BDIST) } },
    { "least day", "", { X(XS_BDIST) } },
    { "throw", "", { X(XS_BDIST), X(XS_PROJ) } },
    { "roll", "", { X(XS_BDIST), -L_PROBSIM } },
    { "=die", "", { X(XS_BDIST), -L_PROBSIM, -L_DISCRETE } },
    { "=dice", "", { X(XS_BDIST), -L_PROBSIM, -L_DISCRETE } },
    { "aim", "", { X(XS_BDIST), X(XS_NORMAL) } },
    { "accepted", "", { X(XS_BDIST), X(XS_BTEST) } },
    { "condition needed", "", { X(XS_BDIST), -L_WORDS } },
    { "state condition", "conditional", { X(XS_BDIST), -L_WORDS } },
    { "=condition", "conditional", { X(XS_BDIST), X(XS_COND), X(XS_VENN) } },
    { "belief", "", { X(XS_BTEST), X(XS_NTEST), X(XS_CORR) } },
    { "believes", "", { X(XS_BTEST), X(XS_NTEST), X(XS_CORR) } },
    { "tailed", "", { X(XS_BTEST), X(XS_NTEST), X(XS_CORR) } },
    { "p value", "", { X(XS_NTEST), X(XS_BTEST) } },
    { "=test", "", { X(XS_BTEST), X(XS_NTEST), X(XS_CORR) } },
    { "mean height", "", { X(XS_NTEST), X(XS_NORMAL) } },
    { "proportion both", "", { X(XS_BOTH), X(XS_NORMAL) } },
    { "proportion", "proportional proportionality", { X(XS_NORMAL), X(XS_BTEST), X(XS_BOTH) } },
    { "first approximation", "", { X(XS_ROOT), -L_NEWTON } },
    { "second approximation", "", { X(XS_ROOT), -L_NEWTON } },
    { "approximation estimate", "", { X(XS_BINOM), X(XS_NAPPROX) } },
    { "=approximation", "", { X(XS_BINOM), X(XS_NAPPROX), X(XS_ROOT) } },
    { "use normal approximation", "", { X(XS_NAPPROX) } },
    { "associated", "", { X(XS_VENN), X(XS_COND) } },
    { "=event", "", { X(XS_VENN), X(XS_COND), X(XS_TABLE) } },
    { "given event", "", { X(XS_COND), X(XS_VENN), X(XS_TABLE) } },
    { "given not", "", { X(XS_VENN), X(XS_COND) } },
    { "=independent", "", { X(XS_VENN), X(XS_COND), -L_EXPAN } },
    { "greatest probability", "", { X(XS_VENN), X(XS_COND) } },
    { "greatest value", "", { -L_FNRANGE, X(XS_RFORM), X(XS_VENN) } },
    { "curve histogram", "", { X(XS_HCURVE), X(XS_HIST) } },
    { "=histogram", "", { X(XS_HIST), X(XS_HCURVE) } },
    /* functions, equations, inequalities */
    { "twice distance", "", { -L_VRATIO, X(XS_VLINE) } },
    { "twice length", "", { -L_VRATIO, X(XS_VLINE) } },
    { "twice", "terms angle", { X(XS_CROSS) } },
    { "not cross", "", { X(XS_CROSS) } },
    { "circle pass", "", { X(XS_CIRCLE) } },
    { "real root", "", { X(XS_CROSS), -L_POLY } },
    { "not intersect", "", { X(XS_CROSS), -L_LINES } },
    { "touch", "", { X(XS_CROSS), X(XS_CIRCLE), X(XS_TANGENT) } },
    { "log graph", "", { X(XS_MODEL), X(XS_LOGS) } },
    { "take log", "", { X(XS_LOGS), X(XS_MODEL), -L_SOLVE } },
    { "set notation", "", { X(XS_CROSS), -L_SOLVE, -L_VENN } },
    { "distinct", "", { X(XS_CROSS) } },
    { "one point", "", { X(XS_CROSS), X(XS_FIT), -L_LINES } },
    { "real solution", "", { X(XS_CROSS), -L_POLY } },
    { "range fg", "", { X(XS_FUNC) } },
    { "range value", "", { X(XS_CROSS), -L_SOLVE, X(XS_STAT) } },
    { "=range", "", { X(XS_FUNC), -L_FNRANGE, X(XS_CROSS) } },
    { "=function", "", { X(XS_FUNC), -L_INVERSE, X(XS_CROSS) } },
    { "function defined", "", { X(XS_FUNC), -L_INVERSE, -L_FNRANGE } },
    { "quadratic function", "", { X(XS_FIT), -L_COMPSQ } },
    { "pass through", "", { X(XS_FIT), X(XS_STAT), X(XS_VARACC) } },
    { "curve pass", "", { X(XS_FIT), X(XS_STAT) } },
    { "vertex", "parabola hyperbola ellipse conic", { -L_COMPSQ, -L_FNRANGE, -L_QUADTP } },
    { "modulus", "vector complex young", { -L_SOLVE, X(XS_CROSS) } },
    { "coordinate axes", "", { -L_GRAPH, -L_KEYPTS } },
    { "always positive", "", { -L_COMPSQ, -L_FNRANGE } },
    { "positive real", "", { -L_COMPSQ, -L_FNRANGE } },
    { "real value", "", { X(XS_CROSS), -L_COMPSQ } },
    { "all real", "", { -L_COMPSQ, -L_FNRANGE, X(XS_FUNC) } },
    { "=positive", "", { -L_COMPSQ, -L_FNRANGE } },
    { "=solution", "", { -L_SOLVE, -L_POLY, X(XS_TRIG) } },
    { "not solution", "", { -L_SOLVE, -L_POLY } },
    { "solution equation", "", { -L_SOLVE, -L_POLY, X(XS_TRIG) } },
    { "=solve", "solver", { -L_SOLVE, X(XS_TRIG), X(XS_DE) } },
    { "term of a", "sequence series first three", { X(XS_LOGS), X(XS_IMPLICIT) } },
    { "term x y", "", { X(XS_IMPLICIT), -L_IMPL } },
    { "express term", "", { X(XS_LOGS), X(XS_IMPLICIT) } },
    { "=log", "", { X(XS_LOGS), -L_SOLVE } },
    { "estimate log", "", { X(XS_LOGS) } },
    { "simplest form", "", { -L_INT, -L_DIFF, -L_SIMPLIFY } },
    { "value k", "", { X(XS_CROSS), X(XS_TERMS), -L_FACTOR } },
    /* sequences and proof */
    { "saving", "", { -L_ARITH, -L_COMPOUND } },
    { "prize", "", { -L_ARITH, -L_GEOM } },
    { "salary", "", { -L_ARITH, -L_GEOM } },
    { "prime number", "", { X(XS_PROOF), -L_NPROOF } },
    { "exhaustion", "", { -L_NPROOF, X(XS_PROOF) } },
    { "three term", "", { X(XS_TERMS), X(XS_BINOM), -L_ARITH } },
    { "common difference", "", { -L_ARITH, X(XS_TERMS), X(XS_PROOF) } },
    { "=arithmetic series", "", { -L_ARITH, X(XS_TERMS), X(XS_PROOF) } },
    { "show sum", "", { -L_ARITH, X(XS_PROOF), -L_GEOM } },
    { "prove sum", "", { X(XS_PROOF), -L_ARITH, -L_GEOM } },
    { "maximum sum", "", { X(XS_TERMS), -L_ARITH } },
    { "=sequence", "", { -L_ARITH, -L_GEOM, X(XS_RECUR) } },
    { "recurrence relation", "", { X(XS_RECUR), X(XS_SEQ) } },
    { "sequence defined", "", { X(XS_RECUR), X(XS_SEQ) } },
    { "sequence constant", "", { X(XS_RECUR), X(XS_TERMS) } },
    { "save money", "", { -L_ARITH, -L_COMPOUND } },
    { "weekly", "", { -L_ARITH } },
    { "loan", "", { -L_ARITH, -L_COMPOUND, -L_AMORT } },
    { "repay", "", { -L_ARITH, -L_AMORT } },
    { "month", "", { -L_LDS, -L_ARITH } },
    { "=even", "", { X(XS_PROOF), -L_NPROOF } },
    { "integer", "random", { X(XS_PROOF), -L_SHOW } },
    { "complete proof", "", { X(XS_PROOF), -L_SHOW } },
    { "prove k", "", { X(XS_PROOF), X(XS_TERMS), -L_SHOW } },
    { "prove algebra", "", { X(XS_PROOF), -L_NPROOF, -L_SHOW } },
    { "verify", "identity", { X(XS_PROOF), -L_CURVES } },
    /* calculus and trigonometry */
    { "start value", "", { X(XS_ROOT), -L_NEWTON, X(XS_MODEL) } },
    { "gradient zero", "", { X(XS_STAT) } },
    { "least cost", "", { X(XS_OPT) } },
    { "open box", "", { X(XS_OPT) } },
    { "spreading", "", { X(XS_RATES) } },
    { "second derivative", "", { X(XS_STAT), -L_DIFF } },
    { "=period", "periodic", { X(XS_WAVE), X(XS_RECUR) } },
    { "oscillate", "", { X(XS_WAVE) } },
    { "fence", "", { X(XS_OPT), X(XS_STAT) } },
    { "cuboid", "", { X(XS_OPT), X(XS_RATES) } },
    { "ambiguous", "", { X(XS_TRIANGLE) } },
    { "trig identity", "", { -L_SHOW, X(XS_TRIG) } },
    { "turning point", "", { X(XS_STAT), X(XS_FIT) } },
    { "=calculus", "", { X(XS_STAT), -L_DIFF, -L_INT } },
    { "algebraic differentiation", "", { -L_DIFF, X(XS_STAT) } },
    { "further differentiation", "", { X(XS_STAT), -L_DIFF } },
    { "local", "", { X(XS_STAT) } },
    { "maximum number", "", { X(XS_RFORM), X(XS_WAVE), X(XS_STAT) } },
    { "minimum number", "", { X(XS_RFORM), X(XS_WAVE), X(XS_STAT) } },
    { "maximum", "area volume height sum surface perimeter", { X(XS_STAT), X(XS_RFORM), X(XS_OPT) } },
    { "minimum", "area volume height sum surface perimeter", { X(XS_STAT), X(XS_RFORM), X(XS_OPT) } },
    { "meet again", "", { X(XS_IMPLICIT), -L_CURVES, X(XS_CROSS) } },
    { "normal meet", "", { X(XS_IMPLICIT), X(XS_TANGENT) } },
    { "not meet", "", { X(XS_IMPLICIT), X(XS_CROSS) } },
    { "normal equation", "", { X(XS_TANGENT), X(XS_IMPLICIT), X(XS_PARAM) } },
    { "normal curve", "", { X(XS_TANGENT), X(XS_IMPLICIT), X(XS_PARAM) } },
    { "=normal", "", { X(XS_NORMAL), X(XS_TANGENT), X(XS_IMPLICIT) } },
    { "=tangent", "", { X(XS_TANGENT), X(XS_PARAM), X(XS_IMPLICIT) } },
    { "parametric", "", { X(XS_PARAM), -L_PDIFF, -L_PCART } },
    { "all point", "", { X(XS_PARAM), -L_PCART } },
    { "cut axis", "circle", { -L_LINES, X(XS_CIRCLE), X(XS_PARAM) } },
    { "area under", "", { X(XS_AREA), -L_TRAP, X(XS_HCURVE) } },
    { "approximate area", "", { -L_TRAP, X(XS_AREA) } },
    { "estimate integral", "", { X(XS_BINOM), -L_TRAP } },
    { "estimate integration", "", { X(XS_BINOM), -L_TRAP } },
    { "estimate value", "", { X(XS_BINOM), X(XS_MODEL), -L_TRAP } },
    { "overestimate", "", { X(XS_BINOM), -L_TRAP } },
    { "underestimate", "", { X(XS_BINOM), -L_TRAP } },
    { "small angle", "", { -L_SMALL, X(XS_STAT) } },
    { "obtuse", "", { X(XS_TRIG), X(XS_TRIANGLE) } },
    { "size angle", "", { X(XS_TRIANGLE), X(XS_SECTOR), X(XS_VECT) } },
    { "=radians", "", { X(XS_SECTOR), X(XS_TRIG), -L_ANGLE } },
    { "angle radians", "", { X(XS_SECTOR), X(XS_TRIG) } },
    { "=degree", "", { X(XS_TRIG), -L_ANGLE } },
    { "=radius", "", { X(XS_CIRCLE), X(XS_SECTOR), X(XS_RATES) } },
    { "show tan", "", { X(XS_TRIG), -L_SHOW } },
    { "=sin cos", "", { X(XS_TRIG), X(XS_RFORM), -L_SHOW } },
    { "=sin tan", "", { X(XS_TRIG), -L_SHOW } },
    { "=cosec", "", { -L_COSEC, X(XS_TRIG), -L_SHOW } },
    { "constant found", "", { -L_SHOW, X(XS_PFRAC), -L_DIFF } },
    { "show equation", "", { -L_SHOW, X(XS_TRIG), X(XS_TERMS) } },
};
int const hs_nedx = (int)(sizeof hs_edx / sizeof *hs_edx);
#undef X

//--- Doors ----------------------------------------------------------------------------------------------

static int home_of(bool home) { return home ? HS_HOME : HS_BACK; }

/* A Topic row HOME opens as a screen: its facts, as Calculate's search shows them, over that screen as it
   opens (the app's loop asks hs_card_key before its first key) */
static char const *card[3];
void hs_card_set(char const *l1, char const *l2, char const *l3) { card[0] = l1; card[1] = l2; card[2] = l3; }
int hs_card_key(void)
{
    if(!card[0]) return -1;
    char const *l1 = card[0];
    card[0] = NULL;
    popup_message3(l1, card[1], card[2], NULL);
    return os_key_last;
}

int hs_key(void)
{
    int k = hs_card_key();
    return k < 0 ? key_wait() : k == K_BACK || k == K_HOME ? k : -1;
}

static int hs_open1(int r, void (*behind)(void));
int hs_open(int r, void (*behind)(void))
{
    int v = hs_open1(r, behind);
    card[0] = NULL;
    return v;
}
static int hs_open1(int r, void (*behind)(void))
{
    if(r < 0 || r >= hs_nrows) return HS_BACK;
    hs_row_t const *h = &hs_rows[r];
    switch(h->kind) {
    case HS_APP: return home_open_app(h->a);
    case HS_DIST: dist_preset(h->a); return home_open_app(2);
    case HS_XDIST: return home_of(xq_dist(h->a, behind));
    case HS_STAT: stat_preset(h->a, h->b); return home_open_app(3);
    case HS_EQN: eq_preset(h->a); return home_open_app(1);
    case HS_XEQ: return home_of(xq_run(h->a, behind));
    case HS_FORM: return home_of(x_formula_form(h->a));
    case HS_FMENU: return home_of(x_formula_menu(behind));
    case HS_FREEBODY: {
        void xfb_load(void), xfb_save(void);
        xfb_load();
        bool home = x_freebody();
        xfb_save();
        return home_of(home);
    }
    case HS_DB: db_preset(h->a, -1); return home_open_app(11);
    case HS_G3D: g3_preset(h->a); return home_open_app(8);
    case HS_FIN: fin_preset(h->a); return home_open_app(14);
    case HS_HELP: help_run(); return home_of(os_key_last == K_HOME);
    }
    return HS_BACK;
}

int hs_open_elem(int n) { db_preset(0, n); return home_open_app(11); }
int hs_open_const(int i) { db_preset(1, i); return home_open_app(11); }
int hs_open_file(int i)
{
    if(i < 0 || i >= nfile) return HS_BACK;
    /* (the viewer reads the list again: the title, not the place, names the file; the titles stay till the app is left) */
    db_preset(2, 0);
    extern char const *db_preset_title;
    db_preset_title = hs_file_title(i);
    return home_open_app(11);
}
