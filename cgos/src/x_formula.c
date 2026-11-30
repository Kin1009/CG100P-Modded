/* CG100+: the Formula Solver (see x_formula.h). A CG100+ extra: the real OS
   has no such screen; it is drawn in the Solver's style (solver.c).

   Solving: while there is an equation with just one unknown, every real root
   of it in that field's range is found numerically (samples, then bisection;
   a root where the curve only touches 0 is found from its turning point) and
   each root is carried on as a solution set of its own. Every equation with
   nothing unknown left must then hold, which throws out the pairs that do not
   belong together. */
#include "x_formula.h"
#include "x_freebody.h"
#include "cas.h"
#include "distmath.h"

#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

//--- Forms ------------------------------------------------------------------------------

#define SQ "\xe5\xc2"                  /* superscript 2 */
#define DEG "\x9c"
#define SN "sin(T*pi/180)"
#define CS "sin((90-T)*pi/180)"         /* cos T, exactly 0 at 90 */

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
};
/* P and a are up the slope; moving up, friction acts down it */
static char const *const force_up_e[] = {
    "R-M*G*" CS, "F-Q*R", "P-M*G*" SN "-F-M*A",
    "P-M*G*" SN "-Q*M*G*" CS "-M*A",
};
static char const *const force_down_e[] = {
    "R-M*G*" CS, "F-Q*R", "P-M*G*" SN "+F-M*A",
    "P-M*G*" SN "+Q*M*G*" CS "-M*A",
};

/* beam L, W; supports at P, Q; loads M at D, N at E; reactions R, S */
static xf_field_t const moment_f[] = {
    { 'L', XF_GT0, XF_EMPTY, "L", "m" },
    { 'W', XF_GE0, XF_EMPTY, "W", "N" },
    { 'P', XF_GE0, XF_EMPTY, "p", "m" },
    { 'Q', XF_GE0, XF_EMPTY, "q", "m" },
    { 'M', XF_GE0, XF_EMPTY, "W\xe5\xd1", "N" },
    { 'D', XF_GE0, XF_EMPTY, "d\xe5\xd1", "m" },
    { 'N', XF_GE0, XF_ZERO, "W\xe5\xd2", "N" },
    { 'E', XF_GE0, XF_ZERO, "d\xe5\xd2", "m" },
    { 'R', XF_ANY, XF_EMPTY, "R\xe5\xd1", "N" },
    { 'S', XF_ANY, XF_EMPTY, "R\xe5\xd2", "N" },
};
static char const *const moment_e[] = {
    "R+S-W-M-N",
    "S*Q-S*P-W*L/2+W*P-M*D+M*P-N*E+N*P",               /* moments about p */
    "R*Q-R*P-W*Q+W*L/2-M*Q+M*D-N*Q+N*E",               /* about q: R1 alone */
    /* about a load, which drops out: for two unknown weights */
    "R*P-R*D+S*Q-S*D-W*L/2+W*D-N*E+N*D",
    "R*P-R*E+S*Q-S*E-W*L/2+W*E-M*D+M*E",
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
};
static char const *const energy_e[] = { "M*V^2-M*U^2+2*M*G*H-2*W+2*R*S" };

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
};
static char const *const power_e[] = {
    "P-F*V", "F-R-M*G*" SN "-M*A", "P-R*V-M*G*" SN "*V-M*A*V",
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
static xf_field_t const ap_f[] = {
    { 'A', XF_ANY, XF_EMPTY, "a", "" },
    { 'D', XF_ANY, XF_EMPTY, "d", "" },
    { 'N', XF_GT0, XF_EMPTY, "n", "" },
    { 'U', XF_ANY, XF_EMPTY, "Term n", "" },
    { 'S', XF_ANY, XF_EMPTY, "Sum n", "" },
};
static char const *const ap_e[] = { "U-A-N*D+D", "2*S-2*N*A-N^2*D+N*D", "2*S-N*A-N*U" };
/* Geometric: a, r, n, nth term, sum, sum to infinity (|r| < 1) */
static xf_field_t const gp_f[] = {
    { 'A', XF_ANY, XF_EMPTY, "a", "" },
    { 'R', XF_ANY, XF_EMPTY, "r", "" },
    { 'N', XF_GT0, XF_EMPTY, "n", "" },
    { 'U', XF_ANY, XF_EMPTY, "Term n", "" },
    { 'S', XF_ANY, XF_EMPTY, "Sum n", "" },
    { 'T', XF_ANY, XF_EMPTY, "S\x7f\x53", "" },
};
static char const *const gp_e[] = { "U-A*R^(N-1)", "S-S*R-A+A*R^N", "T-T*R-A" };
/* Triangle: sides a, b, c opposite angles A, B, C (degrees), area */
#define SIND(L) "sin(" L "*pi/180)"
#define COSD(L) "sin(pi/2-" L "*pi/180)"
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
#define SI(L) "sin(" L "*pi/180)"
#define CO(L) "sin((90-" L ")*pi/180)"
#define SUB1 "\xe5\xd1"
#define SUB2 "\xe5\xd2"
#define ALPHA_ "\xe6\x40"
#define BETA_ "\xe6\x41"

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
#define OA "U*" CO("A")
#define OB "W*" CO("B")
#define OP "((M-N*E)*" OA "+N*(1+E)*" OB ")"       /* (m1+m2) v1 along */
#define OQ "((N-M*E)*" OB "+M*(1+E)*" OA ")"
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
};
static char const *const slope_up_e[] = {
    "F-Q*M*G*" CS, "H-S*" SN, "M*V^2-M*U^2+2*M*G*H-2*P*S+2*F*S+2*R*S",
    "~M*V^2-M*U^2+2*M*G*S*" SN "-2*P*S+2*Q*M*G*" CS "*S+2*R*S",
};
static char const *const slope_down_e[] = {
    "F-Q*M*G*" CS, "H-S*" SN, "M*V^2-M*U^2-2*M*G*H-2*P*S+2*F*S+2*R*S",
    "~M*V^2-M*U^2-2*M*G*S*" SN "-2*P*S+2*Q*M*G*" CS "*S+2*R*S",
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
};
static char const *const vcirc_e[] = {
    "H-R+R*" CS, "V^2-U^2+2*G*H", "N*R-M*G*R*" CS "-M*V^2", "S^2-5*G*R",
    "~N*R-M*U^2+2*M*G*R-3*M*G*R*" CS, "~V^2-U^2+2*G*R-2*G*R*" CS,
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
};
static char const *const vout_e[] = {
    "H-R+R*" CS, "V^2-U^2-2*G*H", "N*R-M*G*R*" CS "+M*V^2",
    "~N*R-3*M*G*R*" CS "+2*M*G*R+M*U^2", "~V^2-U^2-2*G*R+2*G*R*" CS,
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

#define FORM(m, t, fs, es) { m, t, sizeof fs / sizeof *fs, sizeof es / sizeof *es, fs, es }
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

static double prob_to_z(double p)
{
    dist_t N = { D_NORMAL, 0, 1, 0 };
    double z;
    return dm_inverse(&N, TAIL_LE, p, &z) ? z : NAN;
}
static double z_to_prob(double z)
{
    double lo, hi;
    dm_norm_pq(z, &lo, &hi);
    return lo;
}

//--- Engine -----------------------------------------------------------------------------

#define MAXROOTS 4

static struct {
    xf_form_t const *form;
    cx eq[XF_MAXE];
    uint32_t uses[XF_MAXE];         /* bit i: field i is in the equation */
    double sv[26];                  /* by CAS symbol */
    double v[XF_MAXF];              /* NAN: unknown */
    double known[XF_MAXF];          /* as given */
    double (*sol)[XF_MAXF];
    int n;
    bool stalled;
} S;

/* The equation in hand: its one unknown */
static cx cur;
static int cur_sym;

/* The sum at x; *mag: the size of its terms, which says what counts as 0 */
static double value_at(double x, double *mag)
{
    S.sv[cur_sym] = x;
    int n = c_type(cur) == C_ADD ? c_n(cur) : 1;
    double f = 0, m = 0;
    for(int i = 0; i < n; i++) {
        double t = cas_eval(n > 1 ? c_arg(cur, i) : cur, S.sv);
        f += t;
        m += fabs(t);
    }
    *mag = m;
    return f;
}

typedef struct { double lo, hi; bool open; int n; double r[MAXROOTS]; } roots_t;

static void add_root(roots_t *rs, double x)
{
    if(x != 0 && fabs(x) < 1e-6) {      /* 0, but for rounding? */
        double mag, f = value_at(0, &mag);
        if(fabs(f) <= 1e-12 * mag) x = 0;
    }
    if(rs->open ? x <= rs->lo : x < rs->lo - 1e-7) return;
    if(x > rs->hi + 1e-7) return;
    if(x < rs->lo) x = rs->lo;
    if(x > rs->hi) x = rs->hi;
    int at = 0;
    for(int i = 0; i < rs->n; i++) {
        if(fabs(x - rs->r[i]) <= 1e-7 * (1 + fabs(x))) return;
        if(rs->r[i] < x) at = i + 1;
    }
    if(rs->n == MAXROOTS) return;
    for(int i = rs->n++; i > at; i--) rs->r[i] = rs->r[i - 1];
    rs->r[at] = x;
}

/* A change of sign between a and b: halve it down. A jump across a pole is
   not a root: the terms must really cancel there */
static void bisect(roots_t *rs, double a, double fa, double b)
{
    double m = a, fm = fa, mag;
    for(int i = 0; i < 90; i++) {
        m = (a + b) / 2;
        fm = value_at(m, &mag);
        if(fm == 0 || m == a || m == b) break;
        if((fm < 0) == (fa < 0)) { a = m; fa = fm; }
        else b = m;
        if(fabs(b - a) <= 4e-16 * fabs(m)) break;
    }
    fm = value_at(m, &mag);
    if(fabs(fm) <= 1e-7 * mag + 1e-10) add_root(rs, m);
}

/* No change of sign from a to b, but the curve comes towards 0 and goes away
   again (sign: its sign at the ends). Halve down on the turning point: past 0
   there are two roots, on 0 one that touches */
static void dip(roots_t *rs, double a, double b, double sign)
{
    double lo = a, hi = b, m = a, mag;
    for(int i = 0; i < 60; i++) {
        m = (lo + hi) / 2;
        double f = value_at(m, &mag);
        if(f * sign < -1e-12 * mag) {
            double fa = value_at(a, &mag);
            bisect(rs, a, fa, m);
            bisect(rs, m, f, b);
            return;
        }
        double h = 1e-4 * (fabs(m) > 1 ? fabs(m) : 1), m2;
        if((value_at(m + h, &m2) - value_at(m - h, &m2)) * sign > 0) hi = m;
        else lo = m;
    }
    double f = value_at(m, &mag);
    /* a touching root comes out to half the digits only: the round number beside it, if that is as good */
    if(m != 0) {
        double q = pow(10, 8 - floor(log10(fabs(m)))), r = floor(m * q + 0.5) / q, m2;
        double h = 1e-4 * (fabs(m) > 1 ? fabs(m) : 1);
        double gm = value_at(m + h, &m2) - value_at(m - h, &m2), gr = value_at(r + h, &m2) - value_at(r - h, &m2);
        if(fabs(gr) <= fabs(gm) + 1e-14 * mag) { m = r; f = value_at(m, &mag); }
    }
    if(fabs(f) <= 1e-9 * mag) add_root(rs, m);
}

/* The samples: an angle every degree; anything else 0 and, either side of
   it, 8 to a power of ten from 1e-6 to 1e10 */
#define DECADE8 1.333521432163324       /* 10^(1/8) */
#define HALF 129

/* Every root of cur in the range. False: it is 0 everywhere (it does not fix
   the unknown) */
static bool find_roots(int range, roots_t *rs)
{
    rs->n = 0;
    rs->lo = range == XF_ANY ? -1e12 : 0;
    rs->hi = range == XF_ANGLE ? 90 : range == XF_ANG180 || range == XF_DIR ? 180 : range == XF_RAD ? 2 * M_PI : range == XF_UNIT ? 1 : 1e12;
    bool lin = range == XF_ANGLE || range == XF_ANG180 || range == XF_RAD || range == XF_DIR;     /* even samples */
    rs->open = range == XF_GT0;
    int count = range == XF_ANGLE ? 91 : range == XF_ANG180 || range == XF_DIR ? 181 : range == XF_RAD ? 361 : 2 * HALF + 1;
    int first = range == XF_ANY || lin ? 0 : HALF;
    double x0 = 0, f0 = 0, x1 = 0, f1 = 0, scale = 1e-6;
    for(int i = 0; i < HALF - 1; i++) scale *= DECADE8;     /* 1e10 */
    int seen = 0, zeros = 0;
    for(int i = first; i < count; i++) {
        double x;
        if(lin) x = rs->hi * i / (count - 1);
        else if(i < HALF) {
            x = -scale;
            if(i < HALF - 1) scale /= DECADE8;
        }
        else if(i == HALF) { x = 0; scale = 1e-6; }
        else { x = scale; scale *= DECADE8; }
        double mag, f = value_at(x, &mag);
        if(!isfinite(f)) { seen = 0; continue; }
        if(fabs(f) <= 1e-13 * mag) {
            if(++zeros > 24) return false;
            add_root(rs, x);
            f = 0;
        }
        if(seen && f1 * f < 0) bisect(rs, x1, f1, x);
        if(f1 * f > 0 && seen) {
            /* the first or last pair may hide a turning point too */
            if(seen == 1 && fabs(f1) <= fabs(f)) dip(rs, x1, x, f1 < 0 ? -1 : 1);
            if(i == count - 1 && fabs(f) < fabs(f1)) dip(rs, x1, x, f < 0 ? -1 : 1);
        }
        if(seen >= 2 && f0 * f1 > 0 && f1 * f > 0 && fabs(f1) < fabs(f0) && fabs(f1) <= fabs(f))
            dip(rs, x0, x, f1 < 0 ? -1 : 1);
        x0 = x1; f0 = f1; x1 = x; f1 = f;
        seen++;
    }
    return true;
}

static void load_values(void)
{
    for(int i = 0; i < S.form->nf; i++) S.sv[S.form->f[i].sym - 'A'] = S.v[i];
}

/* The equations with nothing unknown left all hold */
static bool consistent(void)
{
    load_values();
    for(int e = 0; e < S.form->ne; e++) {
        bool all = true;
        for(int i = 0; i < S.form->nf; i++)
            if((S.uses[e] >> i & 1) && isnan(S.v[i])) all = false;
        if(!all) continue;
        cur = S.eq[e];
        cur_sym = 25;                       /* Z: in no form */
        double mag, f = value_at(0, &mag);
        if(!(fabs(f) <= 1e-7 * mag + 1e-9)) return false;
    }
    return true;
}

static void keep_set(void)
{
    for(int k = 0; k < S.n; k++) {
        bool same = true;
        for(int i = 0; i < S.form->nf; i++)
            if(fabs(S.sol[k][i] - S.v[i]) > 1e-6 * (1 + fabs(S.v[i]))) same = false;
        if(same) return;
    }
    if(S.n < XF_SOLS) memcpy(S.sol[S.n++], S.v, S.form->nf * sizeof(double));
}

static void search(void)
{
    if(S.n == XF_SOLS || !consistent()) return;
    bool any = false;
    for(int i = 0; i < S.form->nf; i++) if(isnan(S.v[i])) any = true;
    if(!any) { keep_set(); return; }
    for(int e = 0; e < S.form->ne; e++) {
        int unknown = -1, count = 0;
        for(int i = 0; i < S.form->nf; i++)
            if((S.uses[e] >> i & 1) && isnan(S.v[i])) { unknown = i; count++; }
        if(count != 1) continue;
        load_values();
        cur = S.eq[e];
        cur_sym = S.form->f[unknown].sym - 'A';
        roots_t rs;
        int rg = S.form->f[unknown].range;
        if(!find_roots(rg == XF_PROB ? XF_ANY : rg, &rs)) continue;
        for(int k = 0; k < rs.n; k++) {
            S.v[unknown] = rs.r[k];
            search();
        }
        S.v[unknown] = NAN;
        return;                             /* no root: this set has no solution */
    }
    S.stalled = true;
    /* the screens: what could be found, the rest left unknown */
    if(xf_partial) {
        bool more = false;
        for(int i = 0; i < S.form->nf; i++) if(!isnan(S.v[i]) && isnan(S.known[i])) more = true;
        if(more) keep_set();
    }
}

bool xf_partial;

int xf_solve(int form, double const *known, double sol[XF_SOLS][XF_MAXF], int *n)
{
    xf_form_t const *F = &xf_forms[form];
    *n = 0;
    bool any = false;
    for(int i = 0; i < F->nf; i++) {
        double v = known[i];
        if(isnan(v)) { any = true; continue; }
        int r = F->f[i].range;
        if((r != XF_ANY && v < 0) || (r == XF_ANGLE && v > 90) || (r == XF_GT0 && v == 0) || (r == XF_UNIT && v > 1)
           || (r == XF_ANG180 && (v == 0 || v >= 180)) || (r == XF_RAD && (v == 0 || v > 2 * M_PI))
           || (r == XF_PROB && !(v > 0 && v < 1)) || (r == XF_DIR && v > 180)) {
            *n = i;
            return XF_RANGE;
        }
    }
    if(!cas_init(0, 0, 0)) return XF_MEMORY;
    cas_reset();
    S.form = F;
    S.sol = sol;
    S.n = 0;
    S.stalled = false;
    for(int e = 0; e < F->ne; e++) {
        S.eq[e] = F->eq[e][0] == '~' ? cas_expand(cas_parse(F->eq[e] + 1)) : cas_parse(F->eq[e] + (F->eq[e][0] == '+'));    /* (expanded: a square alone has no size to compare with) */
        if(!S.eq[e]) return XF_MEMORY;
        S.uses[e] = 0;
        for(int i = 0; i < F->nf; i++)
            if(!c_free_of(S.eq[e], F->f[i].sym - 'A')) S.uses[e] |= 1u << i;
    }
    memset(S.sv, 0, sizeof S.sv);
    memcpy(S.v, known, F->nf * sizeof(double));
    memcpy(S.known, known, F->nf * sizeof(double));
    for(int i = 0; i < F->nf; i++)
        if(F->f[i].range == XF_PROB && !isnan(S.v[i])) S.v[i] = prob_to_z(S.v[i]);
    search();
    for(int k = 0; k < S.n; k++)
        for(int i = 0; i < F->nf; i++)
            if(F->f[i].range == XF_PROB) sol[k][i] = z_to_prob(sol[k][i]);
    if(!any) return S.n ? XF_NOTHING : XF_NO_SOLUTION;
    if(S.n) { *n = S.n; return XF_OK; }
    return S.stalled ? XF_NOT_ENOUGH : XF_NO_SOLUTION;
}

//--- Letters (PG01) ----------------------------------------------------------------------
/* The same search with CAS expressions: each field is a symbol S_F0 + i; an
   equation with one unknown field is solved exactly (cas_solve) and every
   root in range is carried on. Ranges and "holds" checks with letters are
   made at sample values of the letters (positive, as mechanics letters are). */

static struct {
    xf_form_t const *F;
    cx eq[XF_MAXE];
    uint32_t uses[XF_MAXE];
    cx v[XF_MAXF];                  /* 0: unknown */
    uint16_t (*out)[XF_MAXF];
    int n;
    bool stalled;
    double sample[S_COUNT];         /* the letters' sample values */
    uint32_t given;                 /* bit i: field i was given */
    int ne;                         /* equations used here (not the "~" ones) */
    uint32_t plus;                  /* bit e: equation e is the first two put together ("+...") */
    bool numbers;                   /* no field was typed in letters */
} Y;

/* Reverse solving (PG09): field rev_p is carried as a letter until an
   equation with nothing else unknown fixes it (-1: none) */
static int rev_p = -1;
static int sym_last = -1;           /* the field the search has just found (-1: check every equation) */
static void rev_solve(int e, int depth);
static void reject_label(int i, cx root, char *lab, int size);
static cx plain_num(int i, cx v);
static void xf_work(char const *label, cx a);
static void work_value(int i, cx v);

bool xf_has_letters(uint16_t e)
{
    for(int s = 0; s < 26; s++) if(!c_free_of(e, s)) return true;
    return !c_free_of(e, S_X) || !c_free_of(e, S_THETA) || !c_free_of(e, S_R);
}

/* a typed decimal as the fraction it is */
static cx exact_of(double v)
{
    double q = 1;
    /* (to 4 places: a longer decimal is carried as it is, not as a fraction of millions) */
    for(int k = 0; k <= 4; k++, q *= 10) {
        double p = v * q, r = floor(p + 0.5);
        if(fabs(r) < 9e15 && fabs(p - r) <= 1e-9 * fabs(p) + 1e-12) return c_rat((int64_t)r, (int64_t)q);
    }
    return c_flt(v);
}

static double at_sample(cx e, double *mag)
{
    double f = 0, m = 0;
    int n = c_type(e) == C_ADD ? c_n(e) : 1;
    for(int i = 0; i < n; i++) { double t = cas_eval(n > 1 ? c_arg(e, i) : e, Y.sample); f += t; m += fabs(t); }
    if(mag) *mag = m;
    return f;
}

static bool is_zero(cx e)
{
    /* (the numbers first: simplifying every equation at every step used the CAS's memory up) */
    double mag0, f0 = at_sample(e, &mag0);
    if(isfinite(f0) && isfinite(mag0)) return fabs(f0) <= 1e-9 * mag0 + 1e-12;
    e = cas_simplify(e);
    if(cas_error) return false;
    if(c_is(e, 0)) return true;
    double mag, f = at_sample(e, &mag);
    return isfinite(f) && fabs(f) <= 1e-9 * mag + 1e-12;
}

static bool in_range(int i, cx v)
{
    if(!c_free_of(v, S_I)) return false;
    double x = at_sample(v, NULL);
    if(!isfinite(x)) return false;
    switch(Y.F->f[i].range) {
    case XF_GE0: return x >= -1e-9;
    case XF_GT0: return x > 1e-12;
    case XF_ANGLE: return x >= -1e-9 && x <= M_PI / 2 + 1e-9;
    case XF_UNIT: return x >= -1e-9 && x <= 1 + 1e-9;
    case XF_ANG180: return x > 1e-12 && x < M_PI - 1e-12;
    case XF_RAD: return x > 1e-12 && x <= 2 * M_PI + 1e-9;
    case XF_DIR: return x >= -1e-9 && x <= M_PI + 1e-9;
    }
    return true;
}

/* Mechanics letters are positive: whole powers come out of roots,
   sqrt(U^2 sin(A)^2) = U sin(A) */
static cx pos_roots(cx a)
{
    int n = c_n(a);
    if(!n || n > 16) return a;
    cx v[16];
    for(int i = 0; i < n; i++) v[i] = pos_roots(c_arg(a, i));
    switch(c_type(a)) {
    case C_POW: {
        int64_t p, q;
        if(c_rational(v[1], &p, &q) && q > 1 && xf_has_letters(v[0])) {
            cx b = v[0], out = c_int(1), rest = c_int(1);
            int nb = c_type(b) == C_MUL ? c_n(b) : 1;
            for(int i = 0; i < nb; i++) {
                cx f = nb > 1 ? c_arg(b, i) : b, base = f;
                int64_t k = 1;
                if(c_type(f) == C_POW && c_integer(c_arg(f, 1), &k)) base = c_arg(f, 0);
                else k = 1;
                if((k * p) % q == 0 && xf_has_letters(base)) out = c_mul(out, c_powi(base, (int)(k * p / q)));
                else rest = c_mul(rest, f);
            }
            if(!c_is(out, 1)) return c_mul(out, c_pow(rest, v[1]));
        }
        return c_pow(v[0], v[1]); }
    case C_ADD: return c_sum(v, n);
    case C_MUL: return c_prod(v, n);
    case C_FN: return c_fn(c_kind(a), v[0]);
    case C_REL: return c_rel(c_kind(a), v[0], v[1]);
    case C_LIST: return c_list(v, n);
    }
    return a;
}

/* an "= 0" equation without number denominators (for the Working lines) */
static cx whole_eq(cx e)
{
    e = cas_expand(e);
    int n = c_type(e) == C_ADD ? c_n(e) : 1;
    int64_t L = 1;
    for(int i = 0; i < n; i++) {
        cx t = n > 1 ? c_arg(e, i) : e, k = t;
        if(c_type(t) == C_MUL && c_type(c_arg(t, 0)) == C_NUM) k = c_arg(t, 0);
        int64_t p, q;
        if(c_rational(k, &p, &q) && q > 1) {
            int64_t a = L, b = q;
            while(b) { int64_t r = a % b; a = b; b = r; }
            if(L / a > 1000000 / q) return e;
            L = L / a * q;
        }
    }
    return L > 1 ? cas_expand(c_mul(c_int(L), e)) : e;
}

/* a sum's common factor taken out: U/2 - EU/2 = U(1-E)/2 (also inside a product) */
static int64_t gcd64(int64_t a, int64_t b) { if(a < 0) a = -a; if(b < 0) b = -b; while(b) { int64_t r = a % b; a = b; b = r; } return a; }
static cx pull_common(cx s)
{
    if(c_type(s) == C_MUL) {
        int n = c_n(s);
        if(n > 16) return s;
        cx v[16];
        bool changed = false;
        for(int i = 0; i < n; i++) { v[i] = pull_common(c_arg(s, i)); if(v[i] != c_arg(s, i)) changed = true; }
        return changed ? c_raw(C_MUL, v, n) : s;
    }
    if(c_type(s) != C_ADD) return s;
    int n = c_n(s);
    int64_t P = 0, Q = 1;
    bool all_neg = true;
    cx common = c_int(1);
    for(int i = 0; i < n; i++) {
        cx t = c_arg(s, i), k = t;
        if(c_type(t) == C_MUL && c_type(c_arg(t, 0)) == C_NUM) k = c_arg(t, 0);
        int64_t p = 1, q = 1;
        if(c_type(k) == C_NUM && !c_rational(k, &p, &q)) return s;
        if(c_type(k) != C_NUM) { p = 1; q = 1; }
        if(p > 0) all_neg = false;
        P = gcd64(P, p);
        if(Q / gcd64(Q, q) > 1000000 / q) return s;
        Q = Q / gcd64(Q, q) * q;
    }
    /* symbolic factors of the first term found in every term, at the least power */
    cx t0 = c_arg(s, 0);
    int n0 = c_type(t0) == C_MUL ? c_n(t0) : 1;
    for(int j = 0; j < n0; j++) {
        cx g = n0 > 1 ? c_arg(t0, j) : t0, base = g;
        int64_t e = 1;
        if(c_type(g) == C_NUM) continue;
        if(c_type(g) == C_POW) { if(!c_integer(c_arg(g, 1), &e) || e < 1) continue; base = c_arg(g, 0); }
        int64_t least = e;
        for(int i = 1; i < n && least > 0; i++) {
            cx t = c_arg(s, i);
            int nt = c_type(t) == C_MUL ? c_n(t) : 1;
            int64_t here = 0;
            for(int m = 0; m < nt; m++) {
                cx h = nt > 1 ? c_arg(t, m) : t, hb = h;
                int64_t he = 1;
                if(c_type(h) == C_POW) { if(!c_integer(c_arg(h, 1), &he)) continue; hb = c_arg(h, 0); }
                if(!c_cmp(hb, base)) { here = he; break; }
            }
            if(here < least) least = here;
        }
        if(least > 0) common = c_mul(common, c_powi(base, (int)least));
    }
    cx num = c_rat(all_neg ? -P : P, Q);
    if(c_is(common, 1) && c_is(num, 1)) return s;
    cx rest = cas_expand(c_div(s, c_mul(num, common)));
    if(cas_error) return s;
    /* one flat product: number, the common letters, the bracket */
    cx v[18];
    int k = 0;
    if(!c_is(num, 1)) v[k++] = num;
    int nc = c_type(common) == C_MUL ? c_n(common) : !c_is(common, 1);
    if(nc > 16) return s;
    for(int i = 0; i < nc; i++) v[k++] = c_type(common) == C_MUL ? c_arg(common, i) : common;
    if(!c_is(rest, 1)) v[k++] = rest;
    return k == 1 ? v[0] : c_raw(C_MUL, v, k);
}

/* (M + LM)^-1 as M^-1 (1 + L)^-1, so that the M cancels with one on top */
static cx split_powers(cx a)
{
    int n = c_n(a);
    if(!n || n > 16) return a;
    cx v[16];
    for(int i = 0; i < n; i++) v[i] = split_powers(c_arg(a, i));
    switch(c_type(a)) {
    case C_POW: {
        int64_t k;
        if(c_type(v[0]) == C_ADD && c_integer(v[1], &k)) {
            cx f = pull_common(v[0]);
            if(f != v[0] && c_type(f) == C_MUL) {
                cx out = c_int(1);
                for(int j = 0; j < c_n(f); j++) out = c_mul(out, c_pow(c_arg(f, j), v[1]));
                return out;
            }
        }
        return c_pow(v[0], v[1]); }
    case C_ADD: return c_sum(v, n);
    case C_MUL: {
        /* one flat product, so that powers of the same letter meet */
        cx w[32];
        int m = 0;
        for(int i = 0; i < n; i++) {
            if(c_type(v[i]) == C_ADD) v[i] = pull_common(v[i]);     /* (and the letters every term of a bracket has) */
            int k = c_type(v[i]) == C_MUL ? c_n(v[i]) : 1;
            if(m + k > 32) return c_prod(v, n);
            for(int j = 0; j < k; j++) w[m++] = c_type(v[i]) == C_MUL ? c_arg(v[i], j) : v[i];
        }
        return c_prod(w, m); }
    case C_FN: return c_fn(c_kind(a), v[0]);
    }
    return a;
}

/* the shorter of two simplified forms ((V^2-U^2)/(2A), not (AV^2-AU^2)/(2A^2)) */
static cx tidy(cx v)
{
    v = pos_roots(v);
    cx a = cas_simplify(v), b = cas_simplify(cas_expand(v));
    if(cas_error) return v;
    char t[240];
    int la = cas_text(a, t, sizeof t), lb = cas_text(b, t, sizeof t);
    if(lb < la) { a = b; la = lb; }
    /* letters that cancel top and bottom (m and km: the m goes) */
    if(la > 24 && xf_has_letters(a)) {
        int e0 = cas_error;
        cx c = split_powers(a);
        if(!cas_error && c) { lb = cas_text(c, t, sizeof t); if(lb < la) { a = c; la = lb; } }
        cas_error = e0;
    }
    /* a common factor out when that is shorter: U(1-E)/2, not U/2-EU/2 */
    int err = cas_error;
    cx f = pull_common(a);
    if(cas_error || !f) { cas_error = err; return a; }
    return cas_text(f, t, sizeof t) < la ? f : a;
}

static cx subst_known(cx e)
{
    for(int i = 0; i < Y.F->nf; i++) if(Y.v[i]) e = cas_subst(e, S_F0 + i, Y.v[i]);
    return e;
}

static void sym_keep(void)
{
    for(int k = 0; k < Y.n; k++) {
        bool same = true;
        for(int i = 0; i < Y.F->nf && same; i++) {
            cx a = Y.out[k][i], b = Y.v[i];
            if(!a || !b ? a != b : c_cmp(a, b) != 0) same = false;
        }
        if(same) return;
    }
    if(Y.n == XF_SOLS) return;
    for(int i = 0; i < Y.F->nf; i++) Y.out[Y.n][i] = Y.v[i];
    Y.n++;
}

static void sym_search(int depth)
{
    if(Y.n == XF_SOLS || cas_error || depth > XF_MAXF) return;
    uint32_t unknown = 0;
    for(int i = 0; i < Y.F->nf; i++) if(!Y.v[i]) unknown |= 1u << i;
    int last = sym_last;
    for(int e = 0; e < Y.ne; e++)
        if(!(Y.uses[e] & unknown) && (last < 0 || (Y.uses[e] >> last & 1))) {     /* (those the last field found completes) */
            cx r = subst_known(Y.eq[e]);
            if(is_zero(r)) continue;
            /* it fixes the carried letter */
            if(rev_p >= 0 && !cas_error && !c_free_of(r, S_F0 + rev_p)) rev_solve(e, depth);
            return;
        }
    if(!unknown) { if(rev_p < 0) sym_keep(); return; }
    for(int e = 0; e < Y.ne; e++) {
        uint32_t u = Y.uses[e] & unknown;
        if(!u || (u & (u - 1))) continue;           /* not just one unknown */
        int i = 0;
        while(!(u >> i & 1)) i++;
        int err = cas_error;
        cx g = subst_known(Y.eq[e]);
        if(is_zero(g)) { cas_error = err; continue; }       /* 0 = 0: it does not fix the unknown */
        cx sol = cas_solve(g, S_F0 + i);
        if(cas_error || !sol || c_type(sol) != C_LIST) { cas_error = err; continue; }
        int nr = c_n(sol) < 8 ? c_n(sol) : 8;
        cx roots[8];
        for(int k = 0; k < nr; k++) roots[k] = plain_num(i, tidy(c_arg(sol, k)));
        /* Working: the equation in the fields' names, made the asked one's
           subject, then the values put in */
        char lab[64];
        /* "+": the first two equations solved together; each is shown as it is used */
        if(Y.plus >> e & 1)
            for(int j = 0; j < 2; j++) {
                xf_work("Use:", c_rel(R_EQ, whole_eq(Y.eq[j]), c_int(0)));
                if(j == 0) xf_work("Substitute:", c_rel(R_EQ, whole_eq(subst_known(Y.eq[j])), c_int(0)));
            }
        else xf_work("Use:", c_rel(R_EQ, whole_eq(Y.eq[e]), c_int(0)));
        cx gen = Y.numbers || (Y.plus >> e & 1) || rev_p >= 0 ? 0 : cas_solve(Y.eq[e], S_F0 + i);     /* (in numbers, or with a letter carried: the substituted line says it) */
        if(gen && !cas_error && c_type(gen) == C_LIST && c_n(gen) >= 1 && c_n(gen) <= 2) {
            snprintf(lab, sizeof lab, "Make %s the subject:", Y.F->f[i].name);
            cx gl[2];
            for(int k = 0; k < c_n(gen); k++) gl[k] = tidy(c_arg(gen, k));
            cas_work(lab, c_rel(R_EQ, c_sym(S_F0 + i), c_n(gen) == 1 ? gl[0] : c_list(gl, 2)));
        }
        cas_error = err;
        xf_work("Substitute:", c_rel(R_EQ, whole_eq(Y.plus >> e & 1 ? subst_known(Y.eq[1]) : g), c_int(0)));
        snprintf(lab, sizeof lab, "%s=", Y.F->f[i].name);
        for(int k = 0; k < nr; k++) {
            if(cas_error) continue;
            work_value(i, roots[k]);
            if(rev_p >= 0 && !c_free_of(roots[k], S_F0 + rev_p)) ;      /* in the carried letter: checked once that is found */
            else if(!in_range(i, roots[k])) {
                reject_label(i, roots[k], lab, sizeof lab);
                cas_work(lab, 0);
                continue;
            }
            int kept = Y.n, w = cas_work_n();
            Y.v[i] = roots[k];
            sym_last = i;
            sym_search(depth + 1);
            Y.v[i] = 0;
            /* a root in the carried letter that led nowhere (the other sign of a square root) */
            if(rev_p >= 0 && Y.n == kept && !c_free_of(roots[k], S_F0 + rev_p)) cas_work_trim(w - 1);
        }
        return;
    }
    Y.stalled = true;
    if(xf_partial && rev_p < 0) {
        bool more = false;
        for(int i = 0; i < Y.F->nf; i++) if(Y.v[i] && !(Y.given >> i & 1)) more = true;
        if(more) sym_keep();
    }
}

static bool has_flt(cx a)
{
    if(c_type(a) == C_FLT) return true;
    for(int i = 0; i < c_n(a); i++) if(has_flt(c_arg(a, i))) return true;
    return false;
}

static bool is_angle(int i)
{
    int r = Y.F->f[i].range;
    return r == XF_ANGLE || r == XF_ANG180 || r == XF_DIR;
}

/* A number found: kept exact while that is short (7/5, 2 sqrt(3), 30
   degrees), else carried on as a decimal */
static cx plain_num(int i, cx v)
{
    if(cas_error || xf_has_letters(v) || !c_free_of(v, S_I)) return v;
    for(int s = S_F0; s < S_COUNT; s++) if(!c_free_of(v, s)) return v;
    char t[40];
    if(!has_flt(v) && cas_text(v, t, sizeof t) < 30) {
        if(!is_angle(i)) return v;
        int64_t p, q;
        cx d = cas_simplify(c_mul(v, c_div(c_int(180), c_sym(S_PI))));
        if(!cas_error && c_rational(d, &p, &q)) return v;
        cas_error = 0;
    }
    double x = cas_eval(v, NULL);
    return isfinite(x) ? c_flt(x) : v;
}

static bool has_sym(cx a)
{
    if(c_type(a) == C_SYM) return c_kind(a) != S_PI && c_kind(a) != S_E;
    for(int i = 0; i < c_n(a); i++) if(has_sym(c_arg(a, i))) return true;
    return false;
}

/* decimals in a Working line: 5 figures; a part that is all numbers is
   worked out (3.4641 sqrt(3) is 6) */
static cx round_flt(cx a)
{
    if(!has_flt(a)) return a;
    if(!has_sym(a) && c_type(a) != C_REL && c_type(a) != C_LIST) {
        double x = cas_eval(a, NULL);
        if(!isfinite(x)) return a;
        if(x == 0) return c_int(0);
        double q = pow(10, 4 - floor(log10(fabs(x))));
        x = floor(x * q + 0.5) / q;
        return x == floor(x) && fabs(x) < 1e9 ? c_int((int64_t)x) : c_flt(x);
    }
    int n = c_n(a);
    if(!n || n > 16) return a;
    cx v[16];
    for(int i = 0; i < n; i++) v[i] = round_flt(c_arg(a, i));
    switch(c_type(a)) {
    case C_POW: return c_pow(v[0], v[1]);
    case C_ADD: {
        /* like terms put together: -2.4e-0.7e is -3.1e */
        cx rest[16];
        double co[16];
        int m = 0;
        for(int i = 0; i < n; i++) {
            cx t = v[i], f[16];
            int nt = c_type(t) == C_MUL ? c_n(t) : 1, k = 0;
            double c = 1;
            if(nt > 16) return c_sum(v, n);
            for(int j = 0; j < nt; j++) {
                cx g = nt > 1 || c_type(t) == C_MUL ? c_arg(t, j) : t;
                if(c_type(g) == C_FLT || c_type(g) == C_NUM) c *= cas_eval(g, NULL);
                else f[k++] = g;
            }
            cx r = k ? c_prod(f, k) : c_int(1);
            int at = 0;
            while(at < m && c_cmp(rest[at], r)) at++;
            if(at == m) { rest[m] = r; co[m++] = 0; }
            co[at] += c;
        }
        for(int i = 0; i < m; i++) {
            double x = co[i];
            if(x != 0) { double q = pow(10, 4 - floor(log10(fabs(x)))); x = floor(x * q + 0.5) / q; }
            cx num = x == floor(x) && fabs(x) < 1e9 ? c_int((int64_t)x) : c_flt(x);
            if(c_is(rest[i], 1) || x == 0 || x == 1) { v[i] = x == 1 ? rest[i] : x == 0 ? c_int(0) : num; continue; }
            cx w[17];
            int nr = c_type(rest[i]) == C_MUL ? c_n(rest[i]) : 1;
            if(nr > 16) { v[i] = c_mul(num, rest[i]); continue; }
            w[0] = num;
            for(int j = 0; j < nr; j++) w[j + 1] = nr > 1 ? c_arg(rest[i], j) : rest[i];
            v[i] = c_type(num) == C_FLT ? c_raw(C_MUL, w, nr + 1) : c_mul(num, rest[i]);
        }
        return c_sum(v, m); }
    case C_MUL: {
        /* the number first: 3.5d */
        cx p = c_prod(v, n);
        int m = c_type(p) == C_MUL ? c_n(p) : 0;
        if(m < 2 || m > 16) return p;
        cx w[16];
        int k = 0;
        for(int pass = 0; pass < 2; pass++)
            for(int i = 0; i < m; i++) if((c_type(c_arg(p, i)) == C_FLT) == (pass == 0)) w[k++] = c_arg(p, i);
        return c_raw(C_MUL, w, m); }
    case C_FN: return c_fn(c_kind(a), v[0]);
    case C_REL: return c_rel(c_kind(a), v[0], v[1]);
    case C_LIST: return c_list(v, n);
    }
    return a;
}

static void xf_work(char const *label, cx a)
{
    int err = cas_error;
    cx r = a ? round_flt(a) : 0;
    cas_work(label, cas_error ? a : r);
    cas_error = err;
}

/* "name=" and the value (an angle that is a number: in degrees) */
static void work_value(int i, cx v)
{
    char lab[72];
    snprintf(lab, sizeof lab, "%s=", Y.F->f[i].name);
    bool number = !xf_has_letters(v);
    for(int s = S_F0; s < S_COUNT; s++) if(!c_free_of(v, s)) number = false;
    if(number && is_angle(i)) {
        int err = cas_error;
        cx d = c_type(v) == C_FLT ? c_flt(c_float(v) * 180 / M_PI) : cas_simplify(c_mul(v, c_div(c_int(180), c_sym(S_PI))));
        if(!cas_error) v = d;
        cas_error = err;
    }
    xf_work(lab, v);
}

/* Why a root is thrown out, in the field's own name ("Rejected: e > 1") */
static void reject_label(int i, cx root, char *lab, int size)
{
    xf_field_t const *f = &Y.F->f[i];
    double x = c_free_of(root, S_I) ? at_sample(root, NULL) : NAN;
    char const *nm = !strcmp(f->unit, "m/s") && f->range != XF_ANY ? "speed" : f->name;
    if(!isfinite(x)) snprintf(lab, size, "Rejected: not real");
    else if(f->range == XF_ANGLE) snprintf(lab, size, "Rejected: not an acute angle");
    else if(f->range == XF_DIR || f->range == XF_ANG180 || f->range == XF_RAD) snprintf(lab, size, "Rejected: angle out of range");
    else if(f->range == XF_UNIT && x > 1) snprintf(lab, size, "Rejected: %s > 1", nm);
    else snprintf(lab, size, x == 0 ? "Rejected: %s = 0" : "Rejected: %s < 0", nm);
}

/* An "= 0" equation without the factors and denominators the unknown is not
   in (mechanics letters are positive: none of them is 0) */
static cx strip_free(cx g, int sym)
{
    int err = cas_error;
    cx t = cas_simplify(g);
    for(int pass = 0; pass < 2 && !cas_error && t; pass++) {
        if(c_type(t) == C_ADD) t = pull_common(t);
        if(c_type(t) != C_MUL) break;
        cx keep = c_int(1);
        for(int i = 0; i < c_n(t); i++) if(!c_free_of(c_arg(t, i), sym)) keep = c_mul(keep, c_arg(t, i));
        t = keep;
    }
    if(cas_error || !t || c_free_of(t, sym)) { cas_error = err; return g; }
    return t;
}

/* Equation e has only the carried letter left: every root of it, each put
   back into what was found in terms of it; a root that sends any field out
   of its range is rejected with the reason */
static void rev_solve(int e, int depth)
{
    int p = rev_p, err = cas_error;
    cx g = subst_known(Y.eq[e]);
    if(!Y.numbers) g = strip_free(g, S_F0 + p);
    cx sol = cas_solve(g, S_F0 + p);
    if(cas_error || !sol || c_type(sol) != C_LIST || !c_n(sol)) { cas_error = err; return; }
    /* ("+": the first two equations put together: those are what a student writes) */
    for(int j = Y.plus >> e & 1 ? 0 : e; j <= (Y.plus >> e & 1 ? 1 : e); j++)
        xf_work("Use:", c_rel(R_EQ, whole_eq(Y.eq[j]), c_int(0)));
    xf_work("Substitute:", c_rel(R_EQ, whole_eq(g), c_int(0)));
    char lab[72];
    cx keep[XF_MAXF];
    memcpy(keep, Y.v, sizeof keep);
    int nr = c_n(sol) < 8 ? c_n(sol) : 8;
    /* the rejected roots first, then each one that stands with what follows from it */
    for(int pass = 0; pass < 2; pass++)
    for(int k = 0; k < nr && !cas_error; k++) {
        cx root = plain_num(p, tidy(c_arg(sol, k)));
        int w = cas_work_n();
        work_value(p, root);
        int bad = in_range(p, root) ? -1 : p;
        Y.v[p] = root;
        for(int i = 0; i < Y.F->nf && bad < 0; i++) {
            if(!keep[i] || i == p || c_free_of(keep[i], S_F0 + p)) continue;
            Y.v[i] = plain_num(i, tidy(cas_subst(keep[i], S_F0 + p, root)));
            if(cas_error) break;
            work_value(i, Y.v[i]);
            if(!in_range(i, Y.v[i])) bad = i;
        }
        if((bad >= 0) != (pass == 0)) cas_work_trim(w);
        else if(bad >= 0) {
            reject_label(bad, Y.v[bad], lab, sizeof lab);
            cas_work(lab, 0);
        }
        else if(!cas_error) {
            rev_p = -1;
            sym_last = -1;
            sym_search(depth + 1);
            rev_p = p;
        }
        memcpy(Y.v, keep, sizeof keep);
    }
}

/* the equation's text with the angle in radians: sin(T), cos(T) */
static void sym_text_of(char const *s, char *t, int size)
{
    static char const *const from[2] = { SN, CS }, *const to[2] = { "sin(T)", "cos(T)" };
    int n = 0;
    while(*s && n < size - 8) {
        int k;
        if(!strncmp(s, "sin((90-", 8) && s[8] && !strncmp(s + 9, ")*pi/180)", 9)) {     /* CO(): any letter's cosine */
            n += snprintf(t + n, size - n, "cos(%c)", s[8]);
            s += 18;
            continue;
        }
        for(k = 0; k < 2; k++) if(!strncmp(s, from[k], strlen(from[k]))) break;
        if(k < 2) { strcpy(t + n, to[k]); n += 6; s += strlen(from[k]); }
        else if(!strncmp(s, "*pi/180", 7)) s += 7;             /* degrees: the angle is in radians here */
        else if(!strncmp(s, "-180", 4) && s[4] == 0) { memcpy(t + n, "-pi", 3); n += 3; s += 4; }
        else t[n++] = *s++;
    }
    t[n] = 0;
}

/* one search from scratch; p >= 0: with unknown field p carried as a letter */
static int sym_run(int form, double const *known, char const *const *text, uint16_t out[XF_SOLS][XF_MAXF], int *n, int p)
{
    xf_form_t const *F = &xf_forms[form];
    *n = 0;
    if(!cas_init(0, 0, 0)) return XF_MEMORY;
    cas_reset();
    Y.F = F; Y.out = out; Y.n = 0; Y.stalled = false;
    for(int i = 0; i < S_COUNT; i++) Y.sample[i] = 1.3 + 0.37 * i;
    Y.given = 0;
    Y.plus = 0;
    Y.numbers = true;
    bool any = false;
    for(int i = 0; i < F->nf; i++) {
        cas_slot_name[i] = F->f[i].name;
        cx v = 0;
        int r = F->f[i].range;
        if(text && text[i]) {
            v = cas_parse(text[i]);
            if(!v || cas_error) { *n = i; return XF_RANGE; }
            if(xf_has_letters(v)) Y.numbers = false;
            if((r == XF_ANGLE || r == XF_ANG180 || r == XF_DIR) && !xf_has_letters(v)) v = c_mul(v, c_div(c_sym(S_PI), c_int(180)));
            /* a field given as one letter: its sample value inside the field's range */
            if(c_type(v) == C_SYM && (r == XF_UNIT || r == XF_ANGLE || r == XF_PROB))
                Y.sample[c_kind(v)] = r == XF_ANGLE ? 0.7 + 0.05 * i : 0.35 + 0.03 * i;
        }
        else if(!isnan(known[i])) {
            double d = known[i];
            if((r != XF_ANY && d < 0) || (r == XF_ANGLE && d > 90) || (r == XF_GT0 && d == 0) || (r == XF_UNIT && d > 1)
               || (r == XF_ANG180 && (d == 0 || d >= 180)) || (r == XF_RAD && (d == 0 || d > 2 * M_PI))
               || (r == XF_PROB && !(d > 0 && d < 1)) || (r == XF_DIR && d > 180)) { *n = i; return XF_RANGE; }
            v = r == XF_PROB ? c_flt(prob_to_z(d)) : exact_of(d);
            if(r == XF_ANGLE || r == XF_ANG180 || r == XF_DIR) v = c_mul(v, c_div(c_sym(S_PI), c_int(180)));
        }
        else any = true;
        Y.v[i] = v;
        if(v) Y.given |= 1u << i;
    }
    Y.ne = 0;
    for(int k = 0; k < F->ne; k++) {
        char t[240];
        if(F->eq[k][0] == '~') continue;        /* Working uses the equations a student writes */
        int e = Y.ne++;
        if(F->eq[k][0] == '+') Y.plus |= 1u << e;
        sym_text_of(F->eq[k] + (F->eq[k][0] == '+'), t, sizeof t);
        cx q = cas_parse(t);
        if(!q) return XF_MEMORY;
        for(int i = 0; i < F->nf; i++) q = cas_subst(q, F->f[i].sym - 'A', c_sym(S_F0 + i));
        Y.eq[e] = q;
        Y.uses[e] = 0;
        for(int i = 0; i < F->nf; i++) if(!c_free_of(q, S_F0 + i)) Y.uses[e] |= 1u << i;
    }
    if(cas_error) return XF_MEMORY;
    if(p >= 0) {
        int r = F->f[p].range;
        if(Y.v[p] || r == XF_PROB) return XF_NOT_ENOUGH;
        rev_p = p;
        Y.v[p] = c_sym(S_F0 + p);
        /* (no value a question would have as its answer) */
        Y.sample[S_F0 + p] = r == XF_UNIT ? 0.41371 : r == XF_ANY || r == XF_GE0 || r == XF_GT0 ? 1.73193 : 0.61737;
    }
    sym_last = -1;
    sym_search(0);
    rev_p = -1;
    for(int k = 0; k < Y.n; k++)
        for(int i = 0; i < F->nf; i++) {
            cx v = out[k][i];
            if(!v) continue;                /* left unknown (partial) */
            int r = F->f[i].range;
            if(is_angle(i) && c_type(v) == C_FLT) v = c_flt(c_float(v) * 180 / M_PI);
            else if((r == XF_ANGLE || r == XF_ANG180 || r == XF_DIR) && !xf_has_letters(v)) v = cas_simplify(c_mul(v, c_div(c_int(180), c_sym(S_PI))));
            if(r == XF_PROB && !xf_has_letters(v)) v = c_flt(z_to_prob(cas_eval(v, NULL)));
            out[k][i] = xf_has_letters(v) ? tidy(v) : v;
        }
    if(cas_error == CAS_MEMORY) return XF_MEMORY;
    if(!any) return Y.n ? XF_NOTHING : XF_NO_SOLUTION;
    if(Y.n) { *n = Y.n; return XF_OK; }
    return Y.stalled ? XF_NOT_ENOUGH : XF_NO_SOLUTION;
}

/* PG09: any field can be the unknown. The number search; where it stalls,
   the exact search (which can carry an unknown as a letter), its results as
   numbers; then, with xf_partial, whatever could be found */
int xf_solve_any(int form, double const *known, double sol[XF_SOLS][XF_MAXF], int *n)
{
    xf_form_t const *F = &xf_forms[form];
    bool part = xf_partial;
    xf_partial = false;
    int rc = xf_solve(form, known, sol, n);
    if(rc == XF_NOT_ENOUGH && form != XF_NORMAL1 && form != XF_NORMAL2) {
        uint16_t (*out)[XF_MAXF] = malloc(XF_SOLS * sizeof *out);
        int m = 0, w = cas_work_n();
        if(out && xf_solve_sym(form, known, NULL, out, &m) == XF_OK) {
            for(int k = 0; k < m; k++)
                for(int i = 0; i < F->nf; i++) {
                    sol[k][i] = out[k][i] ? cas_eval(out[k][i], NULL) : NAN;
                    if(!isfinite(sol[k][i])) m = 0;
                }
            if(m) { *n = m; rc = XF_OK; }
        }
        cas_work_trim(w);
        free(out);
    }
    xf_partial = part;
    if(rc == XF_NOT_ENOUGH && part) rc = xf_solve(form, known, sol, n);
    return rc;
}

/* The search; when it stalls, again with each unknown in turn carried as a
   letter (e first): v1 and v2 in terms of e, then the energy equation in e */
int xf_solve_sym(int form, double const *known, char const *const *text, uint16_t out[XF_SOLS][XF_MAXF], int *n)
{
    bool part = xf_partial;
    int w0 = cas_work_n();
    xf_partial = false;
    int rc = sym_run(form, known, text, out, n, -1);
    for(int pass = 0; pass < 2; pass++)
        for(int p = 0; p < xf_forms[form].nf && rc == XF_NOT_ENOUGH; p++) {
            if((xf_forms[form].f[p].range == XF_UNIT) != (pass == 0)) continue;
            cas_work_trim(w0);
            if(sym_run(form, known, text, out, n, p) == XF_OK) rc = XF_OK;
        }
    xf_partial = part;
    /* with xf_partial: what could be found, the carried letter fixed if it can be */
    for(int p = 0; p < xf_forms[form].nf && rc == XF_NOT_ENOUGH && part; p++) {
        cas_work_trim(w0);
        if(sym_run(form, known, text, out, n, p) == XF_OK) rc = XF_OK;
    }
    if(rc == XF_NOT_ENOUGH) {
        cas_work_trim(w0);
        rc = sym_run(form, known, text, out, n, -1);
    }
    return rc;
}

//--- Screens ----------------------------------------------------------------------------
#ifndef XF_HOST

#include "equation.h"
#include "eqapp.h"
#include <stdio.h>

extern bopti_image_t img_eq_execute;
bool keypad_type(cursor_t *c, int k);

#define VALUE_Y 48
#define WINDOW 144                      /* six 24-row lines */

static double val[XF_NFORMS][XF_MAXF];  /* kept while CG100+ runs */
static expr_t *sym_e[XF_NFORMS][XF_MAXF];  /* a field typed with letters (its value is then NAN) */
static expr_t **cs;                     /* the form's */
static expr_t *res_e[XF_SOLS][XF_MAXF];   /* a result in letters, drawn */
static bool sym_result;
/* TOOLS > Assumptions: the model's standard assumptions and comments (PG04),
   one string per form, sentences split by '|' */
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
    "Term n=a+(n-1)d.|Sum n=n(2a+(n-1)d)/2=n(a+l)/2.|n must be a whole number: round up for \"least n\".",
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

static expr_t **work_rows;              /* Working of the last letters solve (FORMAT) */
static int work_n;
static expr_t *work_q;
void working_view(expr_t const *q, expr_t *const *work, int nwork);     /* calc.c */
static int res_first;                   /* the result tab scrolled: first shown */
static bool res_more;                   /* a result is below the window */
static uint32_t filled;                  /* bit k: val[k] has its defaults */

static xf_form_t const *form;
static double *cv;                      /* its values */
static int line, off;                   /* the form: line lit, scroll */

static double sols[XF_SOLS][XF_MAXF];
static double asked[XF_MAXF];           /* the values it was solved from */
static int nsols, sol_at;

/* "s=" at x; returns where the value goes */
static int put_name(int x, int y, uint16_t fg, int i)
{
    /* a narrow subscript (wherever it is in the name) takes 6 px less */
    char const *name = form->f[i].name;
    char part[24];
    while(*name) {
        char const *s1 = strstr(name, "\xe5\xd1"), *s2 = strstr(name, "\xe5\xd2"), *s3 = strstr(name, "\xe5\xd3");
        char const *s = s1 && (!s2 || s1 < s2) ? s1 : s2;
        if(s3 && (!s || s3 < s)) s = s3;
        size_t n = s ? (size_t)(s - name) + 2 : strlen(name);
        if(n >= sizeof part) n = sizeof part - 1;
        memcpy(part, name, n);
        part[n] = 0;
        x = eq_put(x, y, OSF_MATH, fg, part);
        if(s) x -= 6;
        name += n;
    }
    return eq_put(x, y, OSF_MATH, fg, "=");
}

/* Field i's value v at x, in Norm1 with the OS's exponent (as the Solver
   writes its numbers), then its unit, unless the number reaches that far */
static void put_number(int x, int y, uint16_t fg, int i, double v)
{
    char t[64];
    expr_t *e = m2_new(NULL, 0, false);
    ev_show(eq_number(v), 2, e);
    m2_to_linear(e, t, sizeof t);
    m2_free(e);
    int end = eq_put(x, y, OSF_MATH, fg, t);
    char const *u = form->f[i].unit;
    int at = at_right(358) - os_text_width(OSF_MENU, u);
    if(end + 3 <= at) eq_put(at, y + 3, OSF_MENU, fg, u);
}

static void put_unit(int y, uint16_t fg, int i)
{
    char const *u = form->f[i].unit;
    eq_put(at_right(358) - os_text_width(OSF_MENU, u), y + 3, OSF_MENU, fg, u);
}

/* The line being typed, on a white patch over its neighbours: a fraction is
   taller than the row, and is moved to stay between the title and the tabs */
static void draw_typed(expr_t const *e, cursor_t const *c, int x, int y)
{
    int w, up, down;
    m2_measure(e, &w, &up, &down);
    if(down < 24) down = 24;
    int ly = y;
    if(ly + down > at_bottom(192)) ly = at_bottom(192) - down;
    /* (a root sign's few rows above may reach into the title's gap) */
    if(ly - up < VALUE_Y - 6) ly = VALUE_Y - 6 + up;
    if(up > 0 || down > 24 || ly != y) {
        int x1 = x + w + 4 < at_right(377) ? x + w + 4 : at_right(377);
        eq_bar(x, ly - up, x1, ly + down - 1, OS_WHITE);
    }
    m2_clip_x(x, at_right(377));
    m2_draw(e, x, ly, c);
    m2_clip_x(-1000, 1000);             /* off again */
}

static void pencil_at(int y)
{
    static uint16_t const rows[15] = { 0x0018, 0x003c, 0x001e, 0x00ce, 0x01e4, 0x03f0, 0x07f0,
        0x0fe0, 0x1fc0, 0x3f80, 0x7f00, 0xfe00, 0xfc00, 0xf800, 0xf000 };
    for(int j = 0; j < 15; j++)
        for(int i = 0; i < 15; i++)
            if((rows[j] >> (15 - i)) & 1) eq_bar(at_right(362 + i), y + 4 + j, at_right(362 + i), y + 4 + j, OS_WHITE);
}

/* edit != NULL: the lit line is being typed */
static void draw_form_with(expr_t const *edit, cursor_t const *cur_)
{
    eq_blank();
    eq_put(0, 24, OSF_MATH, EQ_BLUE, form->title);
    int total = (form->nf + 1) * 24;
    int edit_x = 0, edit_y = 0;
    /* the lit line and the one below it stay in view, as in the Solver */
    if(line * 24 < off) off = line * 24;
    int next = (line < form->nf ? line + 2 : line + 1) * 24;
    if(next - off > WINDOW) off = next - WINDOW;
    for(int i = 0; i <= form->nf; i++) {
        int y = VALUE_Y + 24 * i - off;
        if(y < VALUE_Y || y + 24 > VALUE_Y + WINDOW) continue;
        bool lit = i == line && !edit;
        if(i == form->nf) {
            dsubimage(FR_X + at_right(289), FR_Y + y, &img_eq_execute, 0, lit ? 24 : 0, 90, 24, DIMAGE_NONE);
            continue;
        }
        uint16_t fg = lit ? OS_WHITE : OS_BLACK;
        if(lit) eq_bar(0, y, at_right(378), y + 23, OS_BLACK);
        int x = put_name(18, y, fg, i);
        if(edit && i == line) { edit_x = x; edit_y = y; continue; }   /* last */
        if(cs[i]) {
            int w, up, down;
            m2_measure(cs[i], &w, &up, &down);
            m2_clip_x(x, at_right(358));
            m2_draw_color(cs[i], x, y, fg);
            m2_clip_x(-1000, 1000);
        }
        else if(isnan(cv[i])) { eq_put(x, y, OSF_MATH, fg, "?"); put_unit(y, fg, i); }
        else put_number(x, y, fg, i, cv[i]);
        if(lit) pencil_at(y);
    }
    if(edit && edit_y) draw_typed(edit, cur_, edit_x, edit_y);
    if(total > WINDOW) {                /* the Solver's scroll bar */
        int track = at_bottom(192) - VALUE_Y;
        int y0 = VALUE_Y + track * off / total, y1 = y0 + track * WINDOW / total - 1;
        eq_bar(at_right(381), y0, at_right(381), y1, OS_BLACK);
        eq_bar(at_right(380), y0 + 1, at_right(382), y1 - 1, OS_BLACK);
    }
    eq_tab_bar(TB_SETUP);
}

static void draw_form(void) { draw_form_with(NULL, NULL); }

/* The unknowns that were asked for: four at most (a form has no more
   equations of its own), so they always fit */
static void draw_result(void)
{
    eq_blank();
    eq_put(0, 24, OSF_MATH, EQ_BLUE, form->title);
    int top = VALUE_Y;
    if(nsols > 1) {
        char s[24];
        snprintf(s, sizeof s, "Solution %d / %d", sol_at + 1, nsols);
        eq_put(0, top, OSF_MATH, EQ_BLUE, s);
        eq_put(at_right(340), top + 3, OSF_MENU, EQ_BLUE, "\xe6\x90");
        eq_put(at_right(362), top + 3, OSF_MENU, EQ_BLUE, "\xe6\x91");
        top += 24;
    }
    int shown = 0, count = 0;
    res_more = false;
    for(int i = 0; i < form->nf; i++) {
        if(!isnan(asked[i])) continue;
        if(count++ < res_first) continue;
        if(top >= VALUE_Y + WINDOW) { res_more = true; continue; }
        if(sym_result && res_e[sol_at][i]) {
            /* in letters: the name on the expression's main line */
            int w, up, down;
            m2_measure(res_e[sol_at][i], &w, &up, &down);
            if(shown && top + up + (down > 24 ? down : 24) > VALUE_Y + WINDOW) { res_more = true; top = VALUE_Y + WINDOW; continue; }
            shown++;
            int x = put_name(36, top + up, OS_BLACK, i);
            m2_clip_x(x, at_right(377));
            m2_draw(res_e[sol_at][i], x, top + up, NULL);
            m2_clip_x(-1000, 1000);
            top += up + (down > 24 ? down : 24);
            continue;
        }
        if(isnan(sols[sol_at][i])) eq_put(put_name(36, top, OS_BLACK, i), top, OSF_MATH, OS_BLACK, "?");
        else put_number(put_name(36, top, OS_BLACK, i), top, OS_BLACK, i, sols[sol_at][i]);
        top += 24;
        shown++;
    }
    if(res_first || res_more) {             /* the Solver's scroll bar, by results */
        int track = at_bottom(192) - VALUE_Y;
        int y0 = VALUE_Y + track * res_first / count, y1 = VALUE_Y + track * (res_first + shown) / count - 1;
        eq_bar(at_right(381), y0, at_right(381), y1, OS_BLACK);
        eq_bar(at_right(380), y0 + 1, at_right(382), y1 - 1, OS_BLACK);
    }
    eq_tab_bar(TB_SOLVED);
}

/* True: solved, the result is to be shown */
static void free_results(void)
{
    for(int k = 0; k < XF_SOLS; k++)
        for(int i = 0; i < XF_MAXF; i++) { if(res_e[k][i]) m2_free(res_e[k][i]); res_e[k][i] = NULL; }
}

/* the sentences word-wrapped to the screen, shown in the Working viewer */
static void show_notes(void)
{
    char const *s = notes[form - xf_forms];
    expr_t *rows[40], *q = m2_new(NULL, 0, false);
    cursor_t qc = { q, 0 };
    m2_insert_string(&qc, form->title);
    int n = 0, num = 1;
    bool first = true;
    while(*s && n < 40) {
        char line[64];
        int len = 0, w, up, down;
        /* "1. " on a sentence's first row, the same indent after */
        len = snprintf(line, sizeof line, first ? "%d. " : "   ", num);
        expr_t *row = m2_new(NULL, 0, false);
        while(*s && *s != '|') {
            /* the next word, if it fits */
            char const *e = s;
            while(*e && *e != ' ' && *e != '|') e++;
            int wl = e - s + (*e == ' ');
            if(len + wl >= (int)sizeof line) break;
            memcpy(line + len, s, wl);
            line[len + wl] = 0;
            m2_clear(row);
            cursor_t c = { row, 0 };
            m2_insert_string(&c, line);
            m2_measure(row, &w, &up, &down);
            if(w > 360 && len > 3) break;
            len += wl;
            s += wl;
        }
        line[len] = 0;
        m2_clear(row);
        cursor_t c = { row, 0 };
        m2_insert_string(&c, line);
        rows[n++] = row;
        first = false;
        if(*s == '|') { s++; num++; first = true; }
        else if(len <= 3 && *s) s++;        /* a word wider than the screen */
    }
    working_view(q, rows, n);
    for(int i = 0; i < n; i++) m2_free(rows[i]);
    m2_free(q);
}

static bool can_work(void);
static void show_work(void);

static bool tools_menu(bool result)
{
    static popitem_t const it[2] = { { "Assumptions", NULL, 0 }, { "Show Working", NULL, 0 } };
    int n = result && can_work() ? 2 : 1;
    int r = popup_list("Tools", it, n, 0, result ? draw_result : draw_form);
    if(r == 0) show_notes();
    if(r == 1) show_work();
    return r >= 0;
}

/* the CAS's logged lines become the Working rows */
static void take_work(void)
{
    cas_render_work();
    work_rows = cas_work_rows;
    work_n = cas_work_nrows;
    cas_work_rows = NULL;
    cas_work_nrows = 0;
    if(!work_q) {
        work_q = m2_new(NULL, 0, false);
        cursor_t qc = { work_q, 0 };
        m2_insert_string(&qc, "Formula Solver");
    }
}

/* Working for a result in numbers (PG09): made when it is asked for, by the
   exact search from the same values */
static bool can_work(void)
{
    int f = form - xf_forms;
    return sym_result ? work_n > 0 : f != XF_NORMAL1 && f != XF_NORMAL2;
}

static void show_work(void)
{
    if(!sym_result && !work_n) {
        uint16_t (*out)[XF_MAXF] = malloc(XF_SOLS * sizeof *out);
        int n;
        cas_work_reset();
        if(out && xf_solve_sym(form - xf_forms, asked, NULL, out, &n) == XF_OK) take_work();
        free(out);
    }
    if(work_n) working_view(work_q, work_rows, work_n);
    else eq_error("No Working", NULL, draw_result);
}

static bool execute(void)
{
    int n, rc;
    xf_partial = true;
    bool letters = false;
    for(int i = 0; i < form->nf; i++) if(cs[i]) letters = true;
    free_results();
    sym_result = letters;
    for(int i = 0; i < work_n; i++) m2_free(work_rows[i]);
    free(work_rows);
    work_rows = NULL;
    work_n = 0;
    if(letters) {
        /* PG01: letters in a field: solved exactly, results drawn now
           (the CAS's trees live until its next reset) */
        static char buf[XF_MAXF][160];
        char const *txt[XF_MAXF] = { 0 };
        for(int i = 0; i < form->nf; i++) if(cs[i]) { m2_to_ascii(cs[i], buf[i], sizeof buf[i]); txt[i] = buf[i]; }
        uint16_t out[XF_SOLS][XF_MAXF];
        cas_work_reset();
        rc = xf_solve_sym(form - xf_forms, cv, txt, out, &n);
        if(rc == XF_OK) take_work();
        if(rc == XF_OK)
            for(int k = 0; k < n; k++)
                for(int i = 0; i < form->nf; i++) {
                    if(cs[i] || !isnan(cv[i])) continue;
                    if(!out[k][i]) { sols[k][i] = NAN; continue; }
                    res_e[k][i] = m2_new(NULL, 0, false);
                    cas_show(out[k][i], res_e[k][i]);
                    sols[k][i] = cas_eval(out[k][i], NULL);
                }
    }
    else rc = xf_solve_any(form - xf_forms, cv, sols, &n);
    if(rc == XF_OK) {
        memcpy(asked, cv, sizeof asked[0] * form->nf);
        for(int i = 0; i < form->nf; i++) if(cs[i]) asked[i] = 0;     /* given, in letters */
        res_first = 0;
        nsols = n;
        sol_at = 0;
        return true;
    }
    static char const *const msg[] = { "", "Not enough values", "No Solution", "Range ERROR",
        "Nothing to solve", "Memory ERROR" };
    eq_error(msg[rc], rc == XF_RANGE ? form->f[n].name : NULL, draw_form);
    return false;
}

/* Type on the lit line; first: the key pressed, or -1 to edit what is there.
   An empty line makes the field unknown. True: HOME */
static bool enter(int first)
{
    expr_t *e = m2_new(NULL, 0, false);
    cursor_t c = { e, 0 };
    char before[96] = "";
    if(first >= 0) keypad_type(&c, first);
    else if(cs[line]) {
        m2_free(e);
        e = m2_copy(cs[line], NULL, 0);
        c.e = e;
        c.pos = e->n;
    }
    else if(!isnan(cv[line])) {
        char t[32];
        ev_num_text(cv[line], 10, '\x87', t, sizeof t);
        if(!strchr(t, 'E')) {
            m2_insert_string(&c, t);
            m2_to_ascii(e, before, sizeof before);
        }
    }
    bool home = false;
    while(1) {
        draw_form_with(e, &c);
        dupdate();
        int k = key_wait();
        if(k == K_EXE || k == K_OK) {
            if(m2_empty(e)) { cv[line] = NAN; if(cs[line]) m2_free(cs[line]); cs[line] = NULL; }
            else {
                char ascii[160];
                m2_to_ascii(e, ascii, sizeof ascii);
                /* letters (A-Z, x, theta, r) are symbols here, not variables */
                bool letters = false;
                if(cas_init(0, 0, 0)) {
                    cas_reset();
                    cx p = cas_parse(ascii);
                    letters = p && !cas_error && xf_has_letters(p);
                }
                if(letters) {
                    if(cs[line]) m2_free(cs[line]);
                    cs[line] = m2_copy(e, NULL, 0);
                    cv[line] = NAN;
                    line++;
                    break;
                }
                if(cs[line]) { m2_free(cs[line]); cs[line] = NULL; before[0] = 0; }
                if(!before[0] || strcmp(ascii, before)) {   /* unchanged: kept exactly */
                    value_t keep = ev_ans;
                    double v;
                    expr_t *res = m2_new(NULL, 0, false);
                    int rc = ev_line(ascii, res);
                    m2_free(res);
                    if(rc == EV_OK && (ev_ans.im || ev_ans.kind)) rc = ev_ans.im ? EV_NONREAL : EV_SYNTAX;
                    v = ev_ans.d;
                    ev_ans = keep;
                    if(rc == EV_OK && !isfinite(v)) rc = EV_MATH;
                    if(rc != EV_OK) { eq_error(ev_message(rc), NULL, draw_form); continue; }
                    cv[line] = v;
                }
            }
            line++;
            break;
        }
        if(k == K_HOME) home = true;
        if(k == K_BACK || k == K_HOME) break;
        if(k == K_AC) { m2_clear(e); c.e = e; c.pos = 0; continue; }
        keypad_type(&c, k);
    }
    m2_free(e);
    return home;
}

/* One form until it is left. True: HOME */
static bool run_form(int which)
{
    form = &xf_forms[which];
    cv = val[which];
    cs = sym_e[which];
    if(!(filled >> which & 1)) {
        filled |= 1 << which;
        for(int i = 0; i < form->nf; i++) {
            int d = form->f[i].def;
            cv[i] = d == XF_ZERO ? 0 : d == XF_NINE8 ? 9.8 : NAN;
        }
    }
    line = off = 0;
    bool result = false;
    key_wait_release();
    while(1) {
        if(result) draw_result();
        else draw_form();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_SHIFT || k == K_ALPHA) { keypad_type(&(cursor_t){ NULL, 0 }, k); continue; }
        if(result) {
            if(k == K_BACK || k == K_PREVTAB) result = false;
            if(k == K_FORMAT && can_work()) { show_work(); continue; }
            if(k == K_TOOLS) { tools_menu(true); continue; }
            if(k == K_UP && res_first) res_first--;
            if(k == K_DOWN && res_more) res_first++;
            if(k == K_LEFT) sol_at = (sol_at + nsols - 1) % nsols;
            if(k == K_RIGHT) sol_at = (sol_at + 1) % nsols;
            continue;
        }
        if(k == K_BACK || k == K_PREVTAB) return false;
        if(k == K_TOOLS) { tools_menu(false); continue; }
        int lines = form->nf + 1;
        if(k == K_UP) line = (line + lines - 1) % lines;
        else if(k == K_DOWN) line = (line + 1) % lines;
        else if(k == K_NEXTTAB) result = execute();
        else if(line == form->nf) {
            if(k == K_EXE || k == K_OK) result = execute();
        }
        else if(k == K_DEL || k == K_AC) { cv[line] = NAN; if(cs[line]) m2_free(cs[line]); cs[line] = NULL; }
        else if(k == K_EXE || k == K_OK || k == K_RIGHT) { if(enter(-1)) return true; }
        else if(eq_types_something(k)) { if(enter(k)) return true; }
    }
}

bool x_formula_form(int which)
{
    return run_form(which);
}

bool x_formula_menu(void (*behind)(void))
{
    /* two lists: Mechanics, Normal Distribution; BACK in one returns to them */
    /* (PG09's forms are a list of their own: the earlier lists and their keys stay as they were) */
    static popitem_t const cats[4] = { { "Mechanics", NULL, POP_CHEVRON },
        { "Normal Distribution", NULL, POP_CHEVRON }, { "Pure", NULL, POP_CHEVRON }, { "Further Mechanics", NULL, POP_CHEVRON } };
    static int const first_of[4] = { 0, XF_NMECH, XF_PURE, XF_MORE }, count_of[4] = { XF_NMECH, XF_PURE - XF_NMECH, XF_MORE - XF_PURE, XF_NFORMS - XF_MORE };
    static char const *const title_of[4] = { "Formula Solver > Mechanics", "Formula Solver > Normal", "Formula Solver > Pure", "Formula Solver > Further" };
    static int last_cat, last[4];
    bool home = false;
    popup_whole_frame = true;
    while(1) {
        int c = popup_list("Formula Solver", cats, 4, last_cat, behind);
        if(c < 0) break;
        last_cat = c;
        int first = first_of[c], n = count_of[c];
        popitem_t it[XF_NFORMS + 1];
        for(int i = 0; i < n; i++) it[i] = (popitem_t){ xf_forms[first + i].menu, NULL, 0 };
        if(c == 0) it[n] = (popitem_t){ "Free Body", NULL, 0 };       /* PG03: x_freebody.c */
        int r = popup_list(title_of[c], it, n + (c == 0), last[c], behind);
        if(r < 0) continue;
        last[c] = r;
        popup_whole_frame = false;
        if(c == 0 && r == n) return x_freebody();
        home = run_form(first + r);
        return home;
    }
    popup_whole_frame = false;
    return home;
}

#endif
