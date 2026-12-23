/* The late packs: all the constants (tables and text) of the files that CMakeLists.txt lists as LATE are in the add-in
   deflated, and unpacked to where the code expects them when their app is first used, not at the start.
   LATE_READY(name): unpacks that pack once. false: no memory for the decoder (4 KB), so nothing of those files may run.
   Every function that other files call, or whoever reads their tables, asks it first (tests/latetest.py checks that:
   there the constants can't be read until then). In the simulator and the giac build the constants are as they are. */
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct { uint8_t *ram; int32_t *done; int32_t len, zlen; uint8_t z[]; } late_t;     /* (made by lib/coldlink.py) */
bool late_unpack(late_t const *p);
#if defined CG_COLD || defined CG_LATE_TEST
#define LATE_READY(name) ({ extern late_t const late_##name; late_unpack(&late_##name); })
#else
#define LATE_READY(name) true
#endif
