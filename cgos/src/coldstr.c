/* CG100+ (V110FIN, V110G3D): the text of nearly every file (those CMakeLists.txt lists as COLD and all that are link-time
   optimised), 170 KB, is in the add-in deflated, for its 2 MiB, and inflated once to where the code expects it
   (lib/coldlink.py): before main(), as a constructor, for main() starts with gint's and lib/'s own files and those are
   optimised so too. Nothing before that reads a literal of theirs; this file and inflate.c are not among them. (In the simulator and the giac build the text is as is.) */
#include "inflate.h"
#include "coldstr.h"
#include <string.h>

#ifdef CG_COLD
__attribute__((constructor))
#endif
int cold_unpack(void)
{
#ifdef CG_COLD
    extern uint8_t cold_ram[];
    extern uint8_t const cold_z[];
    extern uint32_t const cold_len, cold_zlen;
    static uint8_t done;     /* (no Adler-32 pass: coldlink.py checked it) */
    if(!done) done = zinflate_packed(cold_ram, (int)cold_len, cold_z, (int)cold_zlen) == (int)cold_len;
    return done;
#else
    return 1;
#endif
}

uint8_t late_done;
void late_unpack(void)
{
#ifdef CG_COLD
    extern uint8_t late_ram[];
    extern uint8_t const late_z[];
    extern uint32_t const late_len, late_zlen;
    late_done = zinflate_packed(late_ram, (int)late_len, late_z, (int)late_zlen) == (int)late_len;
    if(!late_done) memset(late_ram, 0, late_len);       /* (no memory for the decoder: empty names, and again at the next use) */
#else
    late_done = 1;
#endif
}
