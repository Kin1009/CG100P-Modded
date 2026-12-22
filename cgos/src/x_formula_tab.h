/* CG100+: the Formula Solver's forms (x_formula.c): fields, equations, the taught equations, notes and
   Input Descriptions. V110G3D: a file of its own, so that the calculator's build can keep it deflated
   (tables.h); the simulator and the tests use the tables as they are written. */
#ifndef X_FORMULA_TAB_H
#define X_FORMULA_TAB_H
#include <stddef.h>
#include "x_formula.h"

#define SQ "\xe5\xc2"                  /* superscript 2 */
#define DEG "\x9c"
#define SN "sin(T*pi/180)"
#define CS "sin((90-T)*pi/180)"         /* cos T, exactly 0 at 90 */
#define SB "sin(B*pi/180)"              /* UX5: the pull's angle alpha (B) above the slope or the motion */
#define CB "sin((90-B)*pi/180)"
#define ALF "\xe6\x40"
#define WEIGHT_F { 'K', XF_GE0, XF_ZERO, "Weight", "N" }
#define WEIGHT_E "!KK-M*G"
#define AP_T 0
#define AP_FR 1
#define AP_TO 2
#define AP_A 3
#define AP_D 4
#define AP_N 5
#define AP_U 6
#define AP_S 7
#define AP_M 8
#define AP_B 9
#define AP_C 10
#define GP_TERM 0
#define GP_FROM 1
#define GP_A 2
#define SIND(L) "sin(" L "*pi/180)"
#define COSD(L) "sin(pi/2-" L "*pi/180)"
#define SI(L) "sin(" L "*pi/180)"
#define CO(L) "sin((90-" L ")*pi/180)"
#define SUB1 "\xe5\xd1"
#define SUB2 "\xe5\xd2"
#define ALPHA_ "\xe6\x40"
#define BETA_ "\xe6\x41"
#define OA "U*" CO("A")
#define OB "W*" CO("B")
#define OP "((M-N*E)*" OA "+N*(1+E)*" OB ")"       /* (m1+m2) v1 along */
#define OQ "((N-M*E)*" OB "+M*(1+E)*" OA ")"
#define FORM(m, t, fs, es) { m, t, sizeof fs / sizeof *fs, sizeof es / sizeof *es, fs, es }
#define WEIGHT_T "Weight|{K} = {M}{G}"
#define PULL_T "\x0e" "{P}{S}\x0f\x0e" "\x05" "P\x05" "S cos {B}\x0f"     /* "Pd cos a", or "Pd", or nothing */
#define SLOPE_F_T "Friction (limiting)|{F} = {Q}\x0e" "\x05" "B(\x0f{M}{G} cos {T}\x0e" " - {P} sin {B})\x0f"
#define TAUGHT(t) { t, sizeof t / sizeof *t }
#define G98 "9.8 unless the question gives another value"
#define WT "weight mg, when it is given instead of m"

typedef struct { char const *const *t; int n; } xf_taught_t;

#ifndef TABLES_PACKED
/* UX5: a weight given instead of the mass ("!K": used only when the field is not a 0 the form started with) */

static xf_field_t const suvat_f[] = {
    { 'S', XF_ANY, XF_EMPTY, "s", "m" },
    { 'U', XF_ANY, XF_EMPTY, "u", "m/s" },
    { 'V', XF_ANY, XF_EMPTY, "v", "m/s" },
    { 'A', XF_ANY, XF_EMPTY, "a", "m/s" SQ },
    { 'T', XF_GE0, XF_EMPTY, "t", "s" },
};
/* t's own equation first: its two roots come out earlier one first */
static char const *const suvat_e[] = {
    "V-U-A*T", "S-U*T-A*T^2/2", "S-V*T+A*T^2/2", "V^2-U^2-2*A*S", "S-U*T/2-V*T/2",
};

/* U, angle T, height A, g, time C, range R, greatest height H, landing speed V */
static xf_field_t const proj_f[] = {
    { 'U', XF_GE0, XF_EMPTY, "U", "m/s" },
    { 'T', XF_ANGLE, XF_EMPTY, "\xe6\x47", DEG },
    { 'A', XF_ANY, XF_ZERO, "h", "m" },
    { 'G', XF_GT0, XF_NINE8, "g", "m/s" SQ },
    { 'C', XF_GT0, XF_EMPTY, "t", "s" },
    { 'R', XF_GE0, XF_EMPTY, "R", "m" },
    { 'H', XF_ANY, XF_EMPTY, "H", "m" },
    { 'V', XF_GE0, XF_EMPTY, "V", "m/s" },
};
static char const *const proj_e[] = {
    "A+U*" SN "*C-G*C^2/2",                             /* vertical, at landing */
    "R-U*" CS "*C",                                     /* horizontal */
    "2*G*H-2*G*A-U^2*" SN "^2",                         /* greatest height */
    "V^2-U^2-2*G*A",                                    /* energy */
    /* with t, and with U, taken out: for when neither of the first two has
       just one unknown */
    "2*U^2*A*" CS "^2+2*U^2*R*" SN "*" CS "-G*R^2",
    "A*" CS "+R*" SN "-G*C^2*" CS "/2",
    /* U sin(angle) taken out of H and the vertical: R and H given. (Squared,
       so it has a false root too, which the vertical then throws out) */
    "G^2*C^4/4+G*A*C^2+A^2-2*G*H*C^2",
};

/* angle T, m, g, mu Q, push P, a, reaction R, friction F */
static xf_field_t const force_f[] = {
    { 'T', XF_ANGLE, XF_EMPTY, "\xe6\x47", DEG },
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'G', XF_GT0, XF_NINE8, "g", "m/s" SQ },
    { 'Q', XF_GE0, XF_EMPTY, "\xe6\x4b", "" },
    { 'P', XF_ANY, XF_EMPTY, "P", "N" },
    { 'A', XF_ANY, XF_EMPTY, "a", "m/s" SQ },
    { 'R', XF_GE0, XF_EMPTY, "R", "N" },
    { 'F', XF_GE0, XF_EMPTY, "F", "N" },
    { 'B', XF_ANGLE, XF_ZERO, ALF, DEG },       /* UX5: P at alpha above the slope */
    WEIGHT_F,
};
/* P and a are up the slope; moving up, friction acts down it */
static char const *const force_up_e[] = {
    "R-M*G*" CS "+P*" SB, "F-Q*R", "P*" CB "-M*G*" SN "-F-M*A",
    "P*" CB "-M*G*" SN "-Q*M*G*" CS "+Q*P*" SB "-M*A", WEIGHT_E,
};
static char const *const force_down_e[] = {
    "R-M*G*" CS "+P*" SB, "F-Q*R", "P*" CB "-M*G*" SN "+F-M*A",
    "P*" CB "-M*G*" SN "+Q*M*G*" CS "-Q*P*" SB "-M*A", WEIGHT_E,
};

/* beam L, W; support X at P from the left end, support Y at Q from the right end (UX5: as questions
   give them); loads M at D, N at E from the left end; reactions R at X, S at Y */
static xf_field_t const moment_f[] = {
    { 'L', XF_GT0, XF_EMPTY, "L", "m" },
    { 'W', XF_GE0, XF_EMPTY, "W", "N" },
    { 'P', XF_GE0, XF_EMPTY, "p", "m" },
    { 'Q', XF_GE0, XF_EMPTY, "q", "m" },
    { 'M', XF_GE0, XF_ZERO, "W\xe5\xd1", "N" },          /* UX9: an optional load starts as 0 (none), as W2 */
    { 'D', XF_GE0, XF_ZERO, "d\xe5\xd1", "m" },
    { 'N', XF_GE0, XF_ZERO, "W\xe5\xd2", "N" },
    { 'E', XF_GE0, XF_ZERO, "d\xe5\xd2", "m" },
    { 'R', XF_ANY, XF_EMPTY, "R\xe5\xd1", "N" },
    { 'S', XF_ANY, XF_EMPTY, "R\xe5\xd2", "N" },
};
static char const *const moment_e[] = {
    "R+S-W-M-N",
    "S*L-S*Q-S*P-W*L/2+W*P-M*D+M*P-N*E+N*P",           /* moments about X */
    "R*L-R*Q-R*P-W*L/2+W*Q-M*L+M*Q+M*D-N*L+N*Q+N*E",   /* about Y: R1 alone */
    /* about a load, which drops out: for two unknown weights */
    "R*P-R*D+S*L-S*Q-S*D-W*L/2+W*D-N*E+N*D",
    "R*P-R*E+S*L-S*Q-S*E-W*L/2+W*E-M*D+M*E",
};

/* Direct impact (FS09): A of mass m1 at u1 hits B (m2, u2); v1, v2 after,
   e, the impulse on B, the kinetic energy lost. The last two of the first
   four give v1 and v2 each on its own */
static xf_field_t const coll_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m\xe5\xd1", "kg" },
    { 'N', XF_GT0, XF_EMPTY, "m\xe5\xd2", "kg" },
    { 'U', XF_ANY, XF_EMPTY, "u\xe5\xd1", "m/s" },
    { 'W', XF_ANY, XF_EMPTY, "u\xe5\xd2", "m/s" },
    { 'V', XF_ANY, XF_EMPTY, "v\xe5\xd1", "m/s" },
    { 'X', XF_ANY, XF_EMPTY, "v\xe5\xd2", "m/s" },
    { 'E', XF_UNIT, XF_EMPTY, "e", "" },
    { 'I', XF_ANY, XF_EMPTY, "I", "Ns" },
    { 'K', XF_GE0, XF_EMPTY, "Loss", "J" },
    /* PG09: the loss as a percentage of the kinetic energy before; the speed of separation */
    { 'L', XF_GE0, XF_EMPTY, "Loss %", "" },
    { 'S', XF_ANY, XF_EMPTY, "v\xe5\xd2-v\xe5\xd1", "m/s" },
};
static char const *const coll_e[] = {
    "M*U+N*W-M*V-N*X", "X-V-E*U+E*W",
    "+M*V+N*V-M*U-N*W+N*E*U-N*E*W", "+M*X+N*X-M*U-N*W-M*E*U+M*E*W",
    "I-N*X+N*W", "2*K-M*U^2-N*W^2+M*V^2+N*X^2",
    "200*K-L*M*U^2-L*N*W^2", "S-X+V",
    /* with v1 and v2 taken out: a loss, an impulse or a separation speed given */
    "~S-E*U+E*W", "~2*K*(M+N)-M*N*(1-E^2)*(U-W)^2", "~I*(M+N)-M*N*(1+E)*(U-W)",
    "~L*(M*U^2+N*W^2)*(M+N)-100*M*N*(1-E^2)*(U-W)^2",
    /* u1, u2 each on its own from v1, v2 and e */
    "~M*E*U+N*E*U-E*M*V-E*N*X-N*X+N*V", "~M*E*W+N*E*W-E*M*V-E*N*X+M*X-M*V",
};

/* Work-energy between two states (FS12): KE + GPE change = work done by the
   driving force - work against a constant resistance */
static xf_field_t const energy_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'G', XF_GT0, XF_NINE8, "g", "m/s" SQ },
    { 'U', XF_GE0, XF_EMPTY, "u", "m/s" },
    { 'V', XF_GE0, XF_EMPTY, "v", "m/s" },
    { 'H', XF_ANY, XF_ZERO, "h", "m" },
    { 'W', XF_ANY, XF_ZERO, "W", "J" },
    { 'R', XF_GE0, XF_ZERO, "R", "N" },
    { 'S', XF_GE0, XF_ZERO, "d", "m" },
    { 'P', XF_ANY, XF_ZERO, "P", "N" },         /* UX5: a pull at alpha above the motion */
    { 'B', XF_ANGLE, XF_ZERO, ALF, DEG },
    WEIGHT_F,
};
static char const *const energy_e[] = { "M*V^2-M*U^2+2*M*G*H-2*W+2*R*S-2*P*S*" CB, WEIGHT_E };

/* Power (FS13): P = Fv; up a slope at angle T against resistance R */
static xf_field_t const power_f[] = {
    { 'P', XF_GE0, XF_EMPTY, "P", "W" },
    { 'F', XF_ANY, XF_EMPTY, "F", "N" },
    { 'V', XF_GT0, XF_EMPTY, "v", "m/s" },
    { 'R', XF_GE0, XF_ZERO, "R", "N" },
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'G', XF_GT0, XF_NINE8, "g", "m/s" SQ },
    { 'T', XF_ANGLE, XF_ZERO, "\xe6\x47", DEG },
    { 'A', XF_ANY, XF_EMPTY, "a", "m/s" SQ },
    WEIGHT_F,
};
static char const *const power_e[] = {
    "P-F*V", "F-R-M*G*" SN "-M*A", "P-R*V-M*G*" SN "*V-M*A*V", WEIGHT_E,
};

/* Uniform circular motion (FS15) */
static xf_field_t const circ_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'R', XF_GT0, XF_EMPTY, "r", "m" },
    { 'V', XF_GE0, XF_EMPTY, "v", "m/s" },
    { 'W', XF_GE0, XF_EMPTY, "\xe6\x58", "rad/s" },
    { 'A', XF_GE0, XF_EMPTY, "a", "m/s" SQ },
    { 'F', XF_GE0, XF_EMPTY, "F", "N" },
    { 'T', XF_GT0, XF_EMPTY, "T", "s" },
};
static char const *const circ_e[] = {
    "V-R*W", "A*R-V^2", "A-R*W^2", "F-M*A", "T*W-2*pi", "T*V-2*pi*R",
};

/* Hooke's law and elastic energy (FS14): modulus L, natural length N */
static xf_field_t const elastic_f[] = {
    { 'L', XF_GT0, XF_EMPTY, "\xe6\x4a", "N" },
    { 'N', XF_GT0, XF_EMPTY, "l", "m" },
    { 'X', XF_ANY, XF_EMPTY, "x", "m" },
    { 'T', XF_ANY, XF_EMPTY, "T", "N" },
    { 'E', XF_GE0, XF_EMPTY, "EPE", "J" },
    { 'K', XF_GT0, XF_EMPTY, "k", "N/m" },
};
static char const *const elastic_e[] = {
    "T*N-L*X", "2*E*N-L*X^2", "K*N-L", "T-K*X", "2*E-K*X^2",
};

/* Simple harmonic motion (FS18): x'' = -w^2 x, amplitude A */
static xf_field_t const shm_f[] = {
    { 'W', XF_GT0, XF_EMPTY, "\xe6\x58", "rad/s" },
    { 'T', XF_GT0, XF_EMPTY, "T", "s" },
    { 'A', XF_GT0, XF_EMPTY, "a", "m" },
    { 'X', XF_ANY, XF_EMPTY, "x", "m" },
    { 'V', XF_GE0, XF_EMPTY, "v", "m/s" },
    { 'M', XF_GE0, XF_EMPTY, "vmax", "m/s" },
    { 'B', XF_GE0, XF_EMPTY, "amax", "m/s" SQ },
};
static char const *const shm_e[] = {
    "T*W-2*pi", "V^2-W^2*A^2+W^2*X^2", "M-A*W", "B-A*W^2",
};

/* Pure (FS21, FS19, FS20). Arithmetic: a, d, n, nth term, sum */
/* NOV4FIX3: a Σ first, as Geometric has it (AQA 7357/1 Jun20 Q10b: Σ from r=10 to 100 of (br+c)): its term, where the
   counter starts and ends; the term's other letters are unknown constants */
static xf_field_t const ap_f[] = {
    { 'E', XF_IN, XF_EMPTY, "\xe5\x51 term", "" },
    { 'F', XF_IN, XF_EMPTY, "\xe5\x51 from", "" },
    { 'G', XF_IN, XF_EMPTY, "\xe5\x51 to", "" },
    { 'A', XF_ANY, XF_EMPTY, "a", "" },
    { 'D', XF_ANY, XF_EMPTY, "d", "" },
    { 'N', XF_GT0, XF_EMPTY, "n", "" },
    { 'U', XF_ANY, XF_EMPTY, "l", "" },         /* NOV0FIX2: l and S, as in S=n/2(a+l) */
    { 'S', XF_ANY, XF_EMPTY, "S", "" },
    { 'M', XF_IN, XF_EMPTY, "m", "" },          /* NOV3FIX1: the sum's own n; the 2nd series' a and d (Q6b: Tₙ = Sₙ) */
    { 'B', XF_IN, XF_EMPTY, "b", "" },
    { 'C', XF_IN, XF_EMPTY, "c", "" },
};
/* NOV0FIX2: S=n/2(a+l) first, used only when the last term was given (AQA 7357/1 Jun24 Q10a) */
static char const *const ap_e[] = { "=U2*S-N*A-N*U", "U-A-N*D+D", "2*S-2*N*A-N^2*D+N*D" };
/* NOV0FIX2: the rows' names in the question's words (the Working keeps the letters) */
/* NOV3FIX1: a fact for each n: the nth term and its n, the sum Sₙ and its n (AQA 7357/1 Jun21 Q6a); a 2nd series (Q6b) */
/* NOV4FIX3: "r from", "r to" (or n, k: the Σ term's counter) */
/* NOV2FIX1: Geometric's first two rows take a printed sum as it is (AQA 7357/1 Jun22 Q12b: the sum of (cos θ)ⁿ from
   n=0): they fill a and r */
/* Geometric: a, r, n, nth term, sum, sum to infinity (|r| < 1) */
static xf_field_t const gp_f[] = {
    { 'E', XF_IN, XF_EMPTY, "\xe5\x51 term", "" },
    { 'F', XF_IN, XF_EMPTY, "n from", "" },
    { 'A', XF_ANY, XF_EMPTY, "a", "" },
    { 'R', XF_ANY, XF_EMPTY, "r", "" },
    { 'N', XF_GT0, XF_EMPTY, "n", "" },
    { 'U', XF_ANY, XF_EMPTY, "Term n", "" },
    { 'S', XF_ANY, XF_EMPTY, "Sum n", "" },
    { 'T', XF_ANY, XF_EMPTY, "S\x7f\x53", "" },
};
static char const *const gp_e[] = { "U-A*R^(N-1)", "S-S*R-A+A*R^N", "T-T*R-A" };
/* Triangle: sides a, b, c opposite angles A, B, C (degrees), area */
static xf_field_t const tri_f[] = {
    { 'A', XF_GT0, XF_EMPTY, "a", "" },
    { 'B', XF_GT0, XF_EMPTY, "b", "" },
    { 'C', XF_GT0, XF_EMPTY, "c", "" },
    { 'P', XF_ANG180, XF_EMPTY, "A", DEG },
    { 'Q', XF_ANG180, XF_EMPTY, "B", DEG },
    { 'R', XF_ANG180, XF_EMPTY, "C", DEG },
    { 'S', XF_GT0, XF_EMPTY, "Area", "" },
};
static char const *const tri_e[] = {
    "P+Q+R-180",
    "A^2-B^2-C^2+2*B*C*" COSD("P"), "B^2-A^2-C^2+2*A*C*" COSD("Q"), "C^2-A^2-B^2+2*A*B*" COSD("R"),
    "A*" SIND("Q") "-B*" SIND("P"), "B*" SIND("R") "-C*" SIND("Q"),
    "2*S-A*B*" SIND("R"),
};
/* Arc and sector: r, angle in radians, arc, sector, segment, chord, perimeter */
static xf_field_t const arc_f[] = {
    { 'R', XF_GT0, XF_EMPTY, "r", "" },
    { 'T', XF_RAD, XF_EMPTY, "\xe6\x47", "rad" },
    { 'L', XF_GE0, XF_EMPTY, "Arc", "" },
    { 'A', XF_GE0, XF_EMPTY, "Sector", "" },
    { 'S', XF_GE0, XF_EMPTY, "Segment", "" },
    { 'C', XF_GE0, XF_EMPTY, "Chord", "" },
    { 'P', XF_GE0, XF_EMPTY, "Perimeter", "" },
};
static char const *const arc_e[] = { "L-R*T", "2*A-R^2*T", "2*S-R^2*T+R^2*sin(T)", "C-2*R*sin(T/2)", "P-2*R-L" };

/* Normal distribution (EXTRAS DIS07): a probability field holds P(X<x) and
   the engine works on its z (Phi(z) = p), so every equation is linear.
   Letters: x A B, p P Q, z C D, mu M, sigma S (Z is the engine's own) */
static xf_field_t const norm1_f[] = {
    { 'A', XF_ANY, XF_EMPTY, "x", "" },
    { 'P', XF_PROB, XF_EMPTY, "P(X<x)", "" },
    { 'C', XF_ANY, XF_EMPTY, "z", "" },
    { 'M', XF_ANY, XF_EMPTY, "\xe6\x4b", "" },
    { 'S', XF_GT0, XF_EMPTY, "\xe6\x51", "" },
};
static char const *const norm1_e[] = { "C-P", "A-M-S*C" };
static xf_field_t const norm2_f[] = {
    { 'A', XF_ANY, XF_EMPTY, "x\xe5\xd1", "" },
    { 'P', XF_PROB, XF_EMPTY, "P(X<x\xe5\xd1)", "" },
    { 'C', XF_ANY, XF_EMPTY, "z\xe5\xd1", "" },
    { 'B', XF_ANY, XF_EMPTY, "x\xe5\xd2", "" },
    { 'Q', XF_PROB, XF_EMPTY, "P(X<x\xe5\xd2)", "" },
    { 'D', XF_ANY, XF_EMPTY, "z\xe5\xd2", "" },
    { 'M', XF_ANY, XF_EMPTY, "\xe6\x4b", "" },
    { 'S', XF_GT0, XF_EMPTY, "\xe6\x51", "" },
};
static char const *const norm2_e[] = {
    "C-P", "D-Q", "A-M-S*C", "B-M-S*D",
    "A-B-S*C+S*D",                                      /* mu taken out: sigma alone */
    "A*D-B*C-M*D+M*C",                                  /* sigma taken out: mu alone */
};

//--- More mechanics (PG09) -----------------------------------------------------------------

/* Oblique impact of two smooth spheres. Angles are from the line of centres
   (the direction A to B), 0..180; P, Q (w1, w2, as the mark schemes call
   them): the velocities along it after */
static xf_field_t const obl_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m" SUB1, "kg" },
    { 'N', XF_GT0, XF_EMPTY, "m" SUB2, "kg" },
    { 'E', XF_UNIT, XF_EMPTY, "e", "" },
    { 'U', XF_GE0, XF_EMPTY, "u" SUB1, "m/s" },
    { 'A', XF_DIR, XF_EMPTY, ALPHA_ SUB1, DEG },
    { 'W', XF_GE0, XF_EMPTY, "u" SUB2, "m/s" },
    { 'B', XF_DIR, XF_EMPTY, ALPHA_ SUB2, DEG },
    { 'P', XF_ANY, XF_EMPTY, "w" SUB1, "m/s" },
    { 'Q', XF_ANY, XF_EMPTY, "w" SUB2, "m/s" },
    { 'V', XF_GE0, XF_EMPTY, "v" SUB1, "m/s" },
    { 'C', XF_DIR, XF_EMPTY, BETA_ SUB1, DEG },
    { 'X', XF_GE0, XF_EMPTY, "v" SUB2, "m/s" },
    { 'D', XF_DIR, XF_EMPTY, BETA_ SUB2, DEG },
    { 'I', XF_ANY, XF_EMPTY, "I", "Ns" },
    { 'K', XF_GE0, XF_EMPTY, "Loss", "J" },
};
static char const *const obl_e[] = {
    "M*" OA "+N*" OB "-M*P-N*Q", "Q-P-E*" OA "+E*" OB,
    "+(M+N)*P-" OP, "+(M+N)*Q-" OQ,
    "V^2-P^2-U^2*" SI("A") "^2", "X^2-Q^2-W^2*" SI("B") "^2",
    "V*" CO("C") "-P", "X*" CO("D") "-Q",
    "P*" SI("C") "-U*" SI("A") "*" CO("C"), "Q*" SI("D") "-W*" SI("B") "*" CO("D"),
    "I-N*Q+N*" OB, "2*K-M*U^2-N*W^2+M*V^2+N*X^2",
    "~2*K*(M+N)-M*N*(1-E^2)*(" OA "-" OB ")^2", "~I*(M+N)-M*N*(1+E)*(" OA "-" OB ")",
    "~(M+N)^2*V^2-(M+N)^2*U^2*" SI("A") "^2-" OP "^2",
    "~(M+N)^2*X^2-(M+N)^2*W^2*" SI("B") "^2-" OQ "^2",
};

/* A smooth sphere and a smooth wall: P along the wall, Q into it; the angles
   A before and B after are between the path and the wall */
static xf_field_t const wall_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'P', XF_GE0, XF_EMPTY, "ux", "m/s" },
    { 'Q', XF_GE0, XF_EMPTY, "uy", "m/s" },
    { 'U', XF_GE0, XF_EMPTY, "u", "m/s" },
    { 'A', XF_ANGLE, XF_EMPTY, ALPHA_, DEG },
    { 'E', XF_UNIT, XF_EMPTY, "e", "" },
    { 'V', XF_GE0, XF_EMPTY, "v", "m/s" },
    { 'B', XF_ANGLE, XF_EMPTY, BETA_, DEG },
    { 'D', XF_DIR, XF_EMPTY, "Turn", DEG },
    { 'I', XF_GE0, XF_EMPTY, "I", "Ns" },
    { 'K', XF_GE0, XF_EMPTY, "Loss", "J" },
    { 'L', XF_GE0, XF_EMPTY, "Loss %", "" },
};
static char const *const wall_e[] = {
    "P-U*" CO("A"), "Q-U*" SI("A"), "U^2-P^2-Q^2",
    "V^2-P^2-E^2*Q^2", "V*" CO("B") "-P", "P*" SI("B") "-E*Q*" CO("B"),
    "D-A-B", "I-M*Q-M*E*Q", "2*K-M*U^2+M*V^2", "200*K-L*M*U^2",
    "~2*K-M*Q^2+M*E^2*Q^2", "~L*P^2+L*Q^2-100*Q^2+100*E^2*Q^2",
};

/* Work and energy on a slope: d along it sets the height h and the work
   against friction and a resistance R; P pulls along the motion */
static xf_field_t const slope_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'G', XF_GT0, XF_NINE8, "g", "m/s" SQ },
    { 'U', XF_GE0, XF_EMPTY, "u", "m/s" },
    { 'V', XF_GE0, XF_EMPTY, "v", "m/s" },
    { 'T', XF_ANGLE, XF_EMPTY, "\xe6\x47", DEG },
    { 'S', XF_GE0, XF_EMPTY, "d", "m" },
    { 'Q', XF_GE0, XF_ZERO, "\xe6\x4b", "" },
    { 'R', XF_GE0, XF_ZERO, "R", "N" },
    { 'P', XF_ANY, XF_ZERO, "P", "N" },
    { 'H', XF_GE0, XF_EMPTY, "h", "m" },
    { 'F', XF_GE0, XF_EMPTY, "F", "N" },
    { 'B', XF_ANGLE, XF_ZERO, ALF, DEG },       /* UX5: P at alpha above the slope */
    WEIGHT_F,
};
static char const *const slope_up_e[] = {
    "F-Q*M*G*" CS "+Q*P*" SB, "H-S*" SN, "M*V^2-M*U^2+2*M*G*H-2*P*S*" CB "+2*F*S+2*R*S",
    "~M*V^2-M*U^2+2*M*G*S*" SN "-2*P*S*" CB "+2*Q*(M*G*" CS "-P*" SB ")*S+2*R*S", WEIGHT_E,
};
static char const *const slope_down_e[] = {
    "F-Q*M*G*" CS "+Q*P*" SB, "H-S*" SN, "M*V^2-M*U^2-2*M*G*H-2*P*S*" CB "+2*F*S+2*R*S",
    "~M*V^2-M*U^2-2*M*G*S*" SN "-2*P*S*" CB "+2*Q*(M*G*" CS "-P*" SB ")*S+2*R*S", WEIGHT_E,
};

/* Vertical circle on a string (or inside a smooth bowl): u at the lowest
   point, the angle from the downward vertical; N the tension (or reaction) */
static xf_field_t const vcirc_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'R', XF_GT0, XF_EMPTY, "r", "m" },
    { 'G', XF_GT0, XF_NINE8, "g", "m/s" SQ },
    { 'U', XF_GE0, XF_EMPTY, "u", "m/s" },
    { 'T', XF_DIR, XF_EMPTY, "\xe6\x47", DEG },
    { 'H', XF_GE0, XF_EMPTY, "h", "m" },
    { 'V', XF_GE0, XF_EMPTY, "v", "m/s" },
    { 'N', XF_ANY, XF_EMPTY, "T", "N" },
    { 'S', XF_GT0, XF_EMPTY, "u min", "m/s" },
    WEIGHT_F,
};
static char const *const vcirc_e[] = {
    "H-R+R*" CS, "V^2-U^2+2*G*H", "N*R-M*G*R*" CS "-M*V^2", "S^2-5*G*R",
    "~N*R-M*U^2+2*M*G*R-3*M*G*R*" CS, "~V^2-U^2+2*G*R-2*G*R*" CS, WEIGHT_E,
};
/* On the outside of a smooth sphere: u at the top, the angle from the upward
   vertical; N the reaction (0: it leaves the surface) */
static xf_field_t const vout_f[] = {
    { 'M', XF_GT0, XF_EMPTY, "m", "kg" },
    { 'R', XF_GT0, XF_EMPTY, "r", "m" },
    { 'G', XF_GT0, XF_NINE8, "g", "m/s" SQ },
    { 'U', XF_GE0, XF_EMPTY, "u", "m/s" },
    { 'T', XF_ANGLE, XF_EMPTY, "\xe6\x47", DEG },
    { 'H', XF_GE0, XF_EMPTY, "h", "m" },
    { 'V', XF_GE0, XF_EMPTY, "v", "m/s" },
    { 'N', XF_GE0, XF_EMPTY, "R", "N" },
    WEIGHT_F,
};
static char const *const vout_e[] = {
    "H-R+R*" CS, "V^2-U^2-2*G*H", "N*R-M*G*R*" CS "+M*V^2",
    "~N*R-3*M*G*R*" CS "+2*M*G*R+M*U^2", "~V^2-U^2-2*G*R+2*G*R*" CS, WEIGHT_E,
};

/* Centre of mass of up to three parts (a part cut out: a negative mass) */
static xf_field_t const com_f[] = {
    { 'M', XF_ANY, XF_EMPTY, "m" SUB1, "" },
    { 'A', XF_ANY, XF_EMPTY, "x" SUB1, "" },
    { 'D', XF_ANY, XF_ZERO, "y" SUB1, "" },
    { 'N', XF_ANY, XF_EMPTY, "m" SUB2, "" },
    { 'B', XF_ANY, XF_EMPTY, "x" SUB2, "" },
    { 'E', XF_ANY, XF_ZERO, "y" SUB2, "" },
    { 'O', XF_ANY, XF_ZERO, "m\xe5\xd3", "" },
    { 'C', XF_ANY, XF_ZERO, "x\xe5\xd3", "" },
    { 'F', XF_ANY, XF_ZERO, "y\xe5\xd3", "" },
    { 'X', XF_ANY, XF_EMPTY, "\xc2", "" },
    { 'Y', XF_ANY, XF_EMPTY, "\xc3", "" },
};
static char const *const com_e[] = {
    "M*X+N*X+O*X-M*A-N*B-O*C", "M*Y+N*Y+O*Y-M*D-N*E-O*F",
};

xf_form_t const xf_forms[XF_NFORMS] = {
    FORM("Constant Acceleration", "Constant Acceleration", suvat_f, suvat_e),
    FORM("Projectile", "Projectile", proj_f, proj_e),
    FORM("Forces & Friction", "Forces & Friction", force_f, force_up_e),
    FORM("Forces & Friction (down)", "Friction (down)", force_f, force_down_e),
    FORM("Moments", "Moments", moment_f, moment_e),
    FORM("Collisions", "Collisions", coll_f, coll_e),
    FORM("Energy & Work", "Energy & Work", energy_f, energy_e),
    FORM("Power", "Power", power_f, power_e),
    FORM("Circular Motion", "Circular Motion", circ_f, circ_e),
    FORM("Elastic Strings", "Elastic Strings", elastic_f, elastic_e),
    FORM("Simple Harmonic", "Simple Harmonic", shm_f, shm_e),
    FORM("Find x, P, \xe6\x4b or \xe6\x51", "Normal", norm1_f, norm1_e),
    FORM("Find \xe6\x4b and \xe6\x51", "Normal: Two Values", norm2_f, norm2_e),
    FORM("Arithmetic Series", "Arithmetic Series", ap_f, ap_e),
    FORM("Geometric Series", "Geometric Series", gp_f, gp_e),
    FORM("Triangle", "Triangle", tri_f, tri_e),
    FORM("Arc & Sector", "Arc & Sector", arc_f, arc_e),
    FORM("Oblique Impact", "Oblique Impact", obl_f, obl_e),
    FORM("Impact with a Wall", "Impact with a Wall", wall_f, wall_e),
    FORM("Energy on a Slope", "Energy on a Slope", slope_f, slope_up_e),
    FORM("Energy on a Slope (down)", "Down a Slope", slope_f, slope_down_e),
    FORM("Vertical Circle", "Vertical Circle", vcirc_f, vcirc_e),
    FORM("Vertical Circle (outside)", "Circle (outside)", vout_f, vout_e),
    FORM("Centre of Mass", "Centre of Mass", com_f, com_e),
};

/* UX4: each equation as it is taught, written once: "name|equation". {X} is field X: its name, or its value in
   the line with the numbers put in. NULL: an equation a student does not write (it is shown worked out instead) */
static char const *const suvat_t[] = {
    "Constant acceleration|{V} = {U} + {A}{T}",
    "Constant acceleration|{S} = {U}{T} + \x01" "1\x02" "2\x03{A}{T}\x04" "2\x03",
    "Constant acceleration|{S} = {V}{T} - \x01" "1\x02" "2\x03{A}{T}\x04" "2\x03",
    "Constant acceleration|{V}\x04" "2\x03 = {U}\x04" "2\x03 + 2{A}{S}",
    "Constant acceleration|{S} = \x01" "1\x02" "2\x03({U} + {V}){T}",
};
static char const *const proj_t[] = {
    "Vertically, s = -h at landing|-{A} = {U} sin {T} \xa9 {C} - \x01" "1\x02" "2\x03{G}{C}\x04" "2\x03",
    "Horizontally|{R} = {U} cos {T} \xa9 {C}",
    "Vertically, v = 0 at the top|({U} sin {T})\x04" "2\x03 = 2{G}({H} - {A})",
    "Energy|{V}\x04" "2\x03 = {U}\x04" "2\x03 + 2{G}{A}",
    NULL,
    NULL,
    NULL,
};
/* UX5: "\x05" "X": field X, not shown, only for the dropping of the part it is in */
static char const *const force_up_t[] = {
    "Resolve perpendicular to the slope|{R}\x0e" " + {P} sin {B}\x0f = {M}{G} cos {T}",
    "Friction (limiting)|{F} = {Q}{R}",
    "Newton II along the slope|{P}\x0e" " cos {B}\x0f - {F} - {M}{G} sin {T} = {M}{A}",
    "Newton II, with F = \xe6KR|{P}\x0e" " cos {B}\x0f - {Q}\x0e" "\x05" "B(\x0f{M}{G} cos {T}\x0e" " - {P} sin {B})\x0f - {M}{G} sin {T} = {M}{A}",
    WEIGHT_T,
};
static char const *const force_down_t[] = {
    "Resolve perpendicular to the slope|{R}\x0e" " + {P} sin {B}\x0f = {M}{G} cos {T}",
    "Friction (limiting)|{F} = {Q}{R}",
    "Newton II along the slope|{P}\x0e" " cos {B}\x0f + {F} - {M}{G} sin {T} = {M}{A}",
    "Newton II, with F = \xe6KR|{P}\x0e" " cos {B}\x0f + {Q}\x0e" "\x05" "B(\x0f{M}{G} cos {T}\x0e" " - {P} sin {B})\x0f - {M}{G} sin {T} = {M}{A}",
    WEIGHT_T,
};
static char const *const moment_t[] = {
    "Resolve vertically|{R} + {S} = {W} + {M}\x0e" " + {N}\x0f",
    "Moments about X|{S}({L} - {P} - {Q}) = {W}(\x01" "1\x02" "2\x03{L} - {P}) + {M}({D} - {P})\x0e" " + {N}({E} - {P})\x0f",
    "Moments about Y|{R}({L} - {P} - {Q}) = {W}(\x01" "1\x02" "2\x03{L} - {Q}) + {M}({L} - {Q} - {D})\x0e" " + {N}({L} - {Q} - {E})\x0f",
    "Moments about W\xe5\xd1|{R}({P} - {D}) + {S}({L} - {Q} - {D}) = {W}(\x01" "1\x02" "2\x03{L} - {D})\x0e" " + {N}({E} - {D})\x0f",
    "Moments about W\xe5\xd2|{R}({P} - {E}) + {S}({L} - {Q} - {E}) = {W}(\x01" "1\x02" "2\x03{L} - {E}) + {M}({D} - {E})",
};
static char const *const coll_t[] = {
    "Momentum|{M}{U} + {N}{W} = {M}{V} + {N}{X}",
    "Restitution|{X} - {V} = {E}({U} - {W})",
    "Momentum and restitution|({M} + {N}){V} = {M}{U} + {N}{W} - {N}{E}({U} - {W})",
    "Momentum and restitution|({M} + {N}){X} = {M}{U} + {N}{W} + {M}{E}({U} - {W})",
    "Impulse on B|{I} = {N}({X} - {W})",
    "Kinetic energy lost|{K} = \x01" "1\x02" "2\x03{M}{U}\x04" "2\x03 + \x01" "1\x02" "2\x03{N}{W}\x04" "2\x03 - \x01" "1\x02" "2\x03{M}{V}\x04" "2\x03 - \x01" "1\x02" "2\x03{N}{X}\x04" "2\x03",
    "Loss as a percentage|{L} = \x01" "100{K}\x02\x01" "1\x02" "2\x03{M}{U}\x04" "2\x03 + \x01" "1\x02" "2\x03{N}{W}\x04" "2\x03\x03",
    "Speed of separation|{S} = {X} - {V}",
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};
static char const *const energy_t[] = {
    "Work-energy|" PULL_T "\x0e" "\x05" "P\x05" "S\x05" "W + \x0f\x0e" "{W}\x0f\x0e" " - {R}{S}\x0f = \x01" "1\x02" "2\x03{M}{V}\x04" "2\x03 - \x01" "1\x02" "2\x03{M}{U}\x04" "2\x03\x0e" " + {M}{G}{H}\x0f",
    WEIGHT_T,
};
static char const *const power_t[] = {
    "Power|{P} = {F}{V}",
    "Newton II along the slope|{F}\x0e" " - {R}\x0f\x0e" " - {M}{G} sin {T}\x0f = {M}{A}",
    "Newton II, with F = P \xb9 v|\x01{P}\x02{V}\x03\x0e" " - {R}\x0f\x0e" " - {M}{G} sin {T}\x0f = {M}{A}",
    WEIGHT_T,
};
static char const *const circ_t[] = {
    "Speed|{V} = {R}{W}",
    "Acceleration towards the centre|{A} = \x01{V}\x04" "2\x03\x02{R}\x03",
    "Acceleration towards the centre|{A} = {R}{W}\x04" "2\x03",
    "Newton II towards the centre|{F} = {M}{A}",
    "Period|{T} = \x01" "2\xe6O\x02{W}\x03",
    "Period|{T} = \x01" "2\xe6O{R}\x02{V}\x03",
};
static char const *const elastic_t[] = {
    "Hooke's law|{T} = \x01{L}{X}\x02{N}\x03",
    "Elastic energy|{E} = \x01{L}{X}\x04" "2\x03\x02" "2{N}\x03",
    "Stiffness|{K} = \x01{L}\x02{N}\x03",
    "Hooke's law|{T} = {K}{X}",
    "Elastic energy|{E} = \x01" "1\x02" "2\x03{K}{X}\x04" "2\x03",
};
static char const *const shm_t[] = {
    "Period|{T} = \x01" "2\xe6O\x02{W}\x03",
    "Speed|{V}\x04" "2\x03 = {W}\x04" "2\x03({A}\x04" "2\x03 - {X}\x04" "2\x03)",
    "Greatest speed|{M} = {A}{W}",
    "Greatest acceleration|{B} = {A}{W}\x04" "2\x03",
};
static char const *const ap_t[] = {
    "Sum of n terms|{S} = \x01{N}\x02" "2\x03({A} + {U})",
    "nth term|{U} = {A} + ({N} - 1){D}",
    "Sum of n terms|{S} = \x01{N}\x02" "2\x03(2{A} + ({N} - 1){D})",
};
static char const *const gp_t[] = {
    "nth term|{U} = {A}{R}\x04{N} - 1\x03",
    "Sum of n terms|{S} = \x01{A}(1 - {R}\x04{N}\x03)\x02" "1 - {R}\x03",
    "Sum to infinity|{T} = \x01{A}\x02" "1 - {R}\x03",
};
static char const *const tri_t[] = {
    "Angles of a triangle|{P} + {Q} + {R} = 180\x9c",
    "Cosine rule|{A}\x04" "2\x03 = {B}\x04" "2\x03 + {C}\x04" "2\x03 - 2{B}{C} cos {P}",
    "Cosine rule|{B}\x04" "2\x03 = {A}\x04" "2\x03 + {C}\x04" "2\x03 - 2{A}{C} cos {Q}",
    "Cosine rule|{C}\x04" "2\x03 = {A}\x04" "2\x03 + {B}\x04" "2\x03 - 2{A}{B} cos {R}",
    "Sine rule|\x01{A}\x02sin {P}\x03 = \x01{B}\x02sin {Q}\x03",
    "Sine rule|\x01{B}\x02sin {Q}\x03 = \x01{C}\x02sin {R}\x03",
    "Area|{S} = \x01" "1\x02" "2\x03{A}{B} sin {R}",
};
static char const *const arc_t[] = {
    "Arc length|{L} = {R}{T}",
    "Sector area|{A} = \x01" "1\x02" "2\x03{R}\x04" "2\x03{T}",
    "Segment area|{S} = \x01" "1\x02" "2\x03{R}\x04" "2\x03({T} - sin {T})",
    "Chord|{C} = 2{R} sin \x01{T}\x02" "2\x03",
    "Perimeter|{P} = 2{R} + {L}",
};
static char const *const obl_t[] = {
    "Momentum along the line of centres|{M}{U} cos {A} + {N}{W} cos {B} = {M}{P} + {N}{Q}",
    "Restitution|{Q} - {P} = {E}({U} cos {A} - {W} cos {B})",
    NULL,
    NULL,
    "Speed of A after|{V}\x04" "2\x03 = {P}\x04" "2\x03 + ({U} sin {A})\x04" "2\x03",
    "Speed of B after|{X}\x04" "2\x03 = {Q}\x04" "2\x03 + ({W} sin {B})\x04" "2\x03",
    "Along the line of centres|{V} cos {C} = {P}",
    "Along the line of centres|{X} cos {D} = {Q}",
    "Direction of A after|{P} sin {C} = {U} sin {A} cos {C}",
    "Direction of B after|{Q} sin {D} = {W} sin {B} cos {D}",
    "Impulse on B|{I} = {N}({Q} - {W} cos {B})",
    "Kinetic energy lost|{K} = \x01" "1\x02" "2\x03{M}{U}\x04" "2\x03 + \x01" "1\x02" "2\x03{N}{W}\x04" "2\x03 - \x01" "1\x02" "2\x03{M}{V}\x04" "2\x03 - \x01" "1\x02" "2\x03{N}{X}\x04" "2\x03",
    NULL,
    NULL,
    NULL,
    NULL,
};
static char const *const wall_t[] = {
    "Along the wall|{P} = {U} cos {A}",
    "Into the wall|{Q} = {U} sin {A}",
    "Speed before|{U}\x04" "2\x03 = {P}\x04" "2\x03 + {Q}\x04" "2\x03",
    "Speed after|{V}\x04" "2\x03 = {P}\x04" "2\x03 + ({E}{Q})\x04" "2\x03",
    "Along the wall after|{V} cos {B} = {P}",
    "Direction after|tan {B} = \x01{E}{Q}\x02{P}\x03",
    "Turn|{D} = {A} + {B}",
    "Impulse|{I} = {M}{Q} + {M}{E}{Q}",
    "Kinetic energy lost|{K} = \x01" "1\x02" "2\x03{M}{U}\x04" "2\x03 - \x01" "1\x02" "2\x03{M}{V}\x04" "2\x03",
    "Loss as a percentage|{L} = \x01" "100{K}\x02\x01" "1\x02" "2\x03{M}{U}\x04" "2\x03\x03",
    NULL,
    NULL,
};
static char const *const slope_up_t[] = {
    SLOPE_F_T,
    "Height gained|{H} = {S} sin {T}",
    "Work-energy|" PULL_T "\x0e" "\x05" "P\x05" "S \x0f- {F}{S}\x0e" " - {R}{S}\x0f = \x01" "1\x02" "2\x03{M}{V}\x04" "2\x03 - \x01" "1\x02" "2\x03{M}{U}\x04" "2\x03 + {M}{G}{H}",
    NULL,
    WEIGHT_T,
};
static char const *const slope_down_t[] = {
    SLOPE_F_T,
    "Height lost|{H} = {S} sin {T}",
    "Work-energy|" PULL_T "\x0e" "\x05" "P\x05" "S + \x0f{M}{G}{H} - {F}{S}\x0e" " - {R}{S}\x0f = \x01" "1\x02" "2\x03{M}{V}\x04" "2\x03 - \x01" "1\x02" "2\x03{M}{U}\x04" "2\x03",
    NULL,
    WEIGHT_T,
};
static char const *const vcirc_t[] = {
    "Height above the lowest point|{H} = {R} - {R} cos {T}",
    "Energy|{V}\x04" "2\x03 = {U}\x04" "2\x03 - 2{G}{H}",
    "Newton II towards the centre|{N} - {M}{G} cos {T} = \x01{M}{V}\x04" "2\x03\x02{R}\x03",
    "Least speed for complete circles|{S}\x04" "2\x03 = 5{G}{R}",
    NULL,
    NULL,
    WEIGHT_T,
};
static char const *const vout_t[] = {
    "Height below the top|{H} = {R} - {R} cos {T}",
    "Energy|{V}\x04" "2\x03 = {U}\x04" "2\x03 + 2{G}{H}",
    "Newton II towards the centre|{M}{G} cos {T} - {N} = \x01{M}{V}\x04" "2\x03\x02{R}\x03",
    NULL,
    NULL,
    WEIGHT_T,
};
static char const *const com_t[] = {
    "Moments about the y-axis|({M} + {N} + {O}){X} = {M}{A} + {N}{B} + {O}{C}",
    "Moments about the x-axis|({M} + {N} + {O}){Y} = {M}{D} + {N}{E} + {O}{F}",
};
static xf_taught_t const taught[XF_NFORMS] = {
    TAUGHT(suvat_t),
    TAUGHT(proj_t),
    TAUGHT(force_up_t),
    TAUGHT(force_down_t),
    TAUGHT(moment_t),
    TAUGHT(coll_t),
    TAUGHT(energy_t),
    TAUGHT(power_t),
    TAUGHT(circ_t),
    TAUGHT(elastic_t),
    TAUGHT(shm_t),
    { NULL, 0 },
    { NULL, 0 },
    TAUGHT(ap_t),
    TAUGHT(gp_t),
    TAUGHT(tri_t),
    TAUGHT(arc_t),
    TAUGHT(obl_t),
    TAUGHT(wall_t),
    TAUGHT(slope_up_t),
    TAUGHT(slope_down_t),
    TAUGHT(vcirc_t),
    TAUGHT(vout_t),
    TAUGHT(com_t),
};

static char const *const notes[XF_NFORMS] = {
    "Acceleration is constant.|Modelled as a particle: its size is ignored.|It moves in a straight line.|No air resistance (when falling freely).",
    "No air resistance.|Modelled as a particle (no spin).|g is constant: 9.8 m/s\xe5\xc2 near the Earth.|The ground is horizontal.|Air resistance would make the range and the greatest height smaller.",
    "Modelled as a particle.|Friction is limiting (F=\xe6\x4bR) while it slides or is about to.|If it does not slide, F\x10\xe6\x4bR.|\xe6\x4b is constant over the surface.|The force acts along the line of greatest slope.",
    "Modelled as a particle.|Friction is limiting (F=\xe6\x4bR) while it slides or is about to.|If it does not slide, F\x10\xe6\x4bR.|\xe6\x4b is constant over the surface.|The force acts along the line of greatest slope.",
    "The beam is uniform, so its weight acts at its midpoint.|The beam is rigid: it does not bend.|The loads are particles (point masses).|About to tip about a support: the reaction at the other support is 0.",
    "Momentum is conserved: no external impulse.|The spheres are smooth: the impulse acts along the line of centres.|Equal radii: a direct impact.|e<1: kinetic energy is lost (as heat and sound).|e=1: perfectly elastic, no kinetic energy lost.|e=0: they coalesce and move together.",
    "The resistance is constant.|Modelled as a particle.|Work done = force \xa9 distance moved in its direction.|No other forces do work.",
    "The resistance is constant (really it grows with speed).|Maximum speed when a=0: driving force = resistance.|P=Fv with F the driving force.",
    "The speed is constant.|The acceleration is towards the centre.|Modelled as a particle.|The string is light and inextensible.",
    "The string is light.|It obeys Hooke's law: not stretched past its elastic limit.|A string is slack when x<0: no tension.|A spring can also be compressed.",
    "Acceleration is proportional to the displacement and towards the centre.|Greatest speed at the centre, 0 at the ends.|No resistance (else the amplitude dies away).",
    "The data are continuous, symmetrical and bell-shaped.|About 68% lie within \xe6\x4b\xb1\xe6\x51, 95% within \xe6\x4b\xb1" "2\xe6\x51.|z=(x-\xe6\x4b)/\xe6\x51.",
    "The data are continuous, symmetrical and bell-shaped.|Two statements give two equations in \xe6\x4b and \xe6\x51.|z=(x-\xe6\x4b)/\xe6\x51.",
    "l=a+(n-1)d.|S=n(2a+(n-1)d)/2=n(a+l)/2.|n must be a whole number: round up for \"least n\".",
    "Term n=ar^(n-1).|Sum n=a(1-r^n)/(1-r).|S\x7f\x53=a/(1-r) only when |r|<1 (convergent).|n must be a whole number: round up for \"least n\".",
    "Sine rule: a/sin A=b/sin B=c/sin C.|Cosine rule: a\xe5\xc2=b\xe5\xc2+c\xe5\xc2-2bc cos A.|Area=(1/2)ab sin C.|Given two sides and a non-included angle there may be two triangles.",
    "\xe6\x47 is in radians.|Arc=r\xe6\x47, sector=(1/2)r\xe5\xc2\xe6\x47.|Segment=(1/2)r\xe5\xc2(\xe6\x47-sin \xe6\x47).",
    "The spheres are smooth: the impulse acts along the line of centres.|Angles are measured from the line of centres, in the direction from A to B (0 to 180).|w\xe5\xd1, w\xe5\xd2 are the velocities along the line of centres after.|Velocities perpendicular to the line of centres do not change.|Along it: momentum is conserved and Newton's law of restitution holds.|A sphere at rest after: w=0 (it has no direction then).",
    "The wall and the sphere are smooth: the impulse is perpendicular to the wall.|ux is the velocity along the wall: it does not change.|uy is the velocity into the wall: it comes back as e\xa9uy.|The angles are between the path and the wall.|Turn is the angle the direction of motion turns through.|Loss % is of the kinetic energy before.",
    "Work-energy: change in KE + change in PE = work done by P - work against friction and R.|d is measured along the slope: h=d sin \xe6\x47.|Friction is F=\xe6\x4bmg cos \xe6\x47 while it slides.|P acts along the slope in the direction of motion (P=0: no force pulls it).|R is a constant resistance.",
    "Work-energy: change in KE + change in PE = work done by P - work against friction and R.|d is measured along the slope: h=d sin \xe6\x47.|Friction is F=\xe6\x4bmg cos \xe6\x47 while it slides.|P acts along the slope in the direction of motion (P=0: no force pulls it).|R is a constant resistance.",
    "u is the speed at the lowest point; \xe6\x47 is measured from the downward vertical.|Energy is conserved: no air resistance.|T is the tension (or the reaction inside a smooth bowl).|A string goes slack when T=0.|Complete circles on a string: T\x12" "0 at the top, so u\xe5\xc2\x12" "5gr (u min).|On a rod: v\x12" "0 at the top, so u\xe5\xc2\x12" "4gr.",
    "u is the speed at the top; \xe6\x47 is measured from the upward vertical.|Energy is conserved: the surface is smooth.|R is the reaction of the surface.|It leaves the surface when R=0.",
    "Each part is a particle at its own centre of mass.|A uniform lamina: use areas for the masses.|A part cut out has a negative mass.|Moments about each axis: total mass \xa9 \xc2 = the sum of each mass \xa9 its x.",
};
static char const *const descs[XF_NFORMS] = {
    /* suvat */ "displacement from the start; take one direction as +|velocity at the start|velocity at the end|acceleration, constant; - if it slows down|time taken",
    /* proj */ "speed it is projected at|angle of projection above the horizontal|height it starts above the ground|" G98 "|time in the air, until it lands|range: horizontal distance to where it lands|greatest height above the ground|speed as it lands",
    /* forces up */ "angle of the slope; 0 on level ground|mass; or give Weight instead|" G98 "|coefficient of friction|pulling force, up the slope (forwards on level ground)|acceleration up the slope; - if down|normal reaction from the surface|friction, down the slope: it moves up the slope, or is about to|angle of P above the slope; 0: along the slope|" WT,
    /* forces down */ "angle of the slope; 0 on level ground|mass; or give Weight instead|" G98 "|coefficient of friction|pulling force, up the slope; - if it pulls down the slope|acceleration up the slope; - if down|normal reaction from the surface|friction, up the slope: it moves down the slope, or is about to|angle of P above the slope; 0: along the slope|" WT,
    /* moments */ "length of the beam PQ|weight of the beam, at its middle|distance of support X from end P|distance of support Y from end Q|a load on the beam; 0 if there is none|distance of W\xe5\xd1 from end P|a second load; 0 if there is none|distance of W\xe5\xd2 from end P|reaction at support X, upwards|reaction at support Y, upwards",
    /* collisions */ "mass of A|mass of B|velocity of A before; + is towards B|velocity of B before; + is the same way as for A|velocity of A after|velocity of B after|coefficient of restitution, 0 to 1|impulse on B, + in the + direction|kinetic energy lost|kinetic energy lost, as a % of the kinetic energy before|speed of separation after",
    /* energy */ "mass; or give Weight instead|" G98 "|speed at the start|speed at the end|height gained; - if it goes down|work done by a driving force, such as an engine|constant resistance or friction, against the motion|distance moved|pulling force|angle of P above the direction of motion; 0: along it|" WT,
    /* power */ "power of the engine|driving force of the engine|speed|resistance to the motion|mass; or give Weight instead|" G98 "|angle of the slope it goes up; 0 on a level road|acceleration; 0 at its greatest speed|" WT,
    /* circular */ "mass|radius of the circle|speed|angular speed|acceleration, towards the centre|resultant force, towards the centre|time for one revolution",
    /* elastic */ "modulus of elasticity|natural length|extension beyond the natural length|tension|elastic potential energy stored|stiffness \xe6\x4a/l",
    /* shm */ "acceleration = -\xe6\x58\xe5\xc2x|period: time for one oscillation|amplitude|displacement from the centre|speed at x|greatest speed, at the centre|greatest acceleration, at the ends",
    /* normal 1 */ "a value of X|probability that X is less than x ([OK]: greater than, exceeds)|standardised value of x, (x-\xe6\x4b)/\xe6\x51|mean|standard deviation",
    /* normal 2 */ "first value of X|probability that X is less than x\xe5\xd1 ([OK]: greater than, exceeds)|standardised value of x\xe5\xd1|second value of X|probability that X is less than x\xe5\xd2 ([OK]: greater than, exceeds)|standardised value of x\xe5\xd2|mean|standard deviation",
    /* ap */ "the term after the \xe5\x51, as printed (ALPHA 6 types r); its other letters are unknown constants|the number under the \xe5\x51 (empty: 1)|the number on top of the \xe5\x51|first term|common difference|the term's number (40 for the 40th term)|a number, or like 4u2 (4 \xa9 the 2nd term)|sum of the first n terms, or of the \xe5\x51|how many terms the sum has|first term of a second series (S\xe5\xde = T\xe5\xde)|common difference of the second series",
    /* gp */ "the sum's term in n, as printed after \xe5\x51 (ALPHA 8 types n); fills a and r|where n starts (empty: 1)|first term|common ratio|number of terms|the nth term|sum of the first n terms|sum to infinity; only when r is between -1 and 1",
    /* triangle */ "side opposite angle A|side opposite angle B|side opposite angle C|angle A, in degrees|angle B, in degrees|angle C, in degrees|area of the triangle",
    /* arc */ "radius|angle at the centre, in radians|arc length|area of the sector|area of the segment, between the chord and the arc|length of the chord|perimeter of the sector",
    /* oblique */ "mass of A|mass of B|coefficient of restitution, 0 to 1|speed of A before|angle of A's path to the line of centres (A to B)|speed of B before|angle of B's path to the line of centres|velocity of A along the line of centres after|velocity of B along the line of centres after|speed of A after|angle of A's path after, to the line of centres|speed of B after|angle of B's path after, to the line of centres|impulse on B, along the line of centres|kinetic energy lost",
    /* wall */ "mass|velocity along the wall: it does not change|velocity into the wall, before|speed before|angle between the path and the wall, before|coefficient of restitution, 0 to 1|speed after|angle between the path and the wall, after|angle the direction of motion turns through|impulse from the wall|kinetic energy lost|kinetic energy lost, as a % of the kinetic energy before",
    /* slope up */ "mass; or give Weight instead|" G98 "|speed at the start|speed after moving d up the slope|angle of the slope|distance moved up the slope|coefficient of friction; 0: smooth|any other constant resistance|pulling force; 0 if there is none|height gained|friction, down the slope|angle of P above the slope; 0: along the slope|" WT,
    /* slope down */ "mass; or give Weight instead|" G98 "|speed at the start|speed after moving d down the slope|angle of the slope|distance moved down the slope|coefficient of friction; 0: smooth|any other constant resistance|pulling force, down the slope; 0 if there is none|height lost|friction, up the slope|angle of P above the slope; 0: along the slope|" WT,
    /* vertical circle */ "mass|radius: the length of the string|" G98 "|speed at the lowest point|angle turned from the lowest point (from the downward vertical)|height above the lowest point|speed at that point|tension in the string (or the reaction inside a bowl)|least speed at the bottom for complete circles|" WT,
    /* outside */ "mass|radius of the sphere|" G98 "|speed at the top|angle from the upward vertical|height below the top|speed at that point|reaction of the surface; 0 as it leaves|" WT,
    /* centre of mass */ "mass (or area) of part 1|x of part 1's centre of mass|y of part 1's centre of mass|mass (or area) of part 2|x of part 2's centre of mass|y of part 2's centre of mass|mass of part 3; 0 if none, - if it is cut out|x of part 3's centre of mass|y of part 3's centre of mass|x of the whole shape's centre of mass|y of the whole shape's centre of mass",
};
#endif

#endif
