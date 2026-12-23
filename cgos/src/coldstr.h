/* imp2: the text of the science subjects (sci_chem.c, sci_bio.c, sci_phys.c: LATE in CMakeLists.txt) is in the add-in deflated
   and inflated at its first use, not at the start. late_text() comes before anything of theirs is read: sci.c calls it wherever a
   subject or a form is given out or opened. (In the simulator and the giac build the text is as is.) */
#pragma once
#include <stdint.h>
extern uint8_t late_done;
void late_unpack(void);
static inline void late_text(void) { if(!late_done) late_unpack(); }
