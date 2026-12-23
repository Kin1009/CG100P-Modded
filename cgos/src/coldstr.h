/* imp2: the text of the files CMakeLists.txt lists as LATE (the forms, the search, the sciences: nothing the first screen or
   Calculate's typing needs) is in the add-in deflated, like all other text, but it is unpacked after the first screen, a piece at
   each quiet moment of the key wait (keywait.c), so the start does not wait for it. A function of these files that another file
   calls says late_text() before it uses any: what is left is unpacked then (tests/latetest.py checks every one). In memory it is on the heap
   (lib/codemap.c). In the simulator and the giac build the text is as is. */
#pragma once
#include <stdint.h>
extern uint8_t late_done;
void late_step(void);           /* one piece, a few ms */
void late_unpack(void);
/* The packed text itself is not read again after that, and it lies in the RAM the loader copied the add-in to: size bytes of it
   (190 KB in all) as uncached (P2) RAM for a DMA, from a multiple of 32; NULL: not yet, too much, or CG100+ runs from flash. One user:
   the first picture of the power-off (offfx.c). The loader copies the add-in again at every start */
void *packed_ram(uint32_t size);
static inline void late_text(void) { if(!late_done) late_unpack(); }
