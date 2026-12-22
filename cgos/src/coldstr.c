/* CG100+ (V110FIN): the text of the files CMakeLists.txt lists as COLD (Formulas, Solve a Question, CATALOG...), 70 KB,
   is in the add-in deflated, for its 2 MiB, and inflated once to where the code expects it (lib/coldlink.py). Called
   with the apps' pictures (assets_unpack_rest): after HOME's first frame, or before an app or the tour that opens without
   HOME. Nothing in those files runs before that. (Not in the simulator, nor in the giac build: there the text is as is.) */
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
