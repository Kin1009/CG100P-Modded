/* CG100+ (V110FIN, V110G3D): the text of nearly every file (those CMakeLists.txt lists as COLD and all that are link-time
   optimised), 170 KB, is in the add-in deflated, for its 2 MiB, and inflated once to where the code expects it
   (lib/coldlink.py): the first thing main() does. Nothing before that may use a literal of theirs, so this file, main.c
   and inflate.c are not among them. (In the simulator and the giac build the text is as is.) */
#include "inflate.h"

int cold_unpack(void)
{
#ifdef CG_COLD
    extern uint8_t cold_ram[];
    extern uint8_t const cold_z[];
    extern uint32_t const cold_len, cold_zlen;
    static uint8_t done;
    if(!done) done = zinflate(cold_ram, (int)cold_len, cold_z, (int)cold_zlen) == (int)cold_len;
    return done;
#else
    return 1;
#endif
}
