/* The late packs: all the constants (tables and text) of the files that CMakeLists.txt lists as LATE are in the add-in
   deflated, and unpacked to where the code expects them when their app is first used, not at the start.
   LATE(name); unpacks that pack, once. It can't fail: the room is static, and so is the decoder's (zinflate_late).
   Every function that other files call, or whoever reads their tables, says it first (tests/latetest.py checks that:
   there the constants can't be read until then). In the simulator and the giac build the constants are as they are. */
#pragma once
#include <stdint.h>

typedef struct { uint8_t *ram; int32_t *done; int32_t len, zlen; uint8_t z[]; } late_t;     /* (made by lib/coldlink.py) */
void late_unpack(late_t const *p);
#if defined CG_COLD || defined CG_LATE_TEST
#define LATE(name) do { extern late_t const late_##name; late_unpack(&late_##name); } while(0)
#else
#define LATE(name) do { } while(0)
#endif
