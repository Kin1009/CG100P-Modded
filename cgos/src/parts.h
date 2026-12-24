/* V200CORE: the parts of CG100+ that are files of their own beside CGOS.g3a (docs/ARCHITECTURE.md; which files: PARTS in
   CMakeLists.txt). Code outside a part calls its functions by their names, as always: lib/coldlink.py put a small stub there that
   opens the part first. Where a part may be missing, ask before: part_open() says whether it is there and why not, and
   the stub of one that can't be opened answers 0.
   Opening one reads storage, so the OS has the screen meanwhile: only at the start of something, and draw it all after.
   In the simulator and the giac build the parts are in the program; SIM_NOPART=python,pyplus (names) hides them. */
#pragma once
#include <stdbool.h>
#include "coldstr.h"

enum { PART_OK, PART_MISSING, PART_OTHER, PART_DAMAGED, PART_MEMORY };

typedef struct { late_t const *pack; char const *file; int32_t at, len, zlen; uint32_t sum; } part_t;     /* (made by lib/coldlink.py) */

int part_open_(late_t const *p, char const *name);      /* PART_OK, or why not */
bool part_is_open_(late_t const *p);                    /* now, without a look at storage */
bool part_need(late_t const *p);                        /* what a stub calls */
/* What a message says of a PART_* that is not OK, under a title with the part's name ("Python can't be opened") */
char const *part_why(int why);
/* Memory wanted for something else: parts that nothing is running in are closed until size bytes are free (or none is left) */
void parts_make_room(uint32_t size);

#if defined CG_COLD || defined CG_PARTS || defined CG_LATE_TEST
#define PART_OPEN(name) ({ extern late_t const late_##name; part_open_(&late_##name, #name); })
#define PART_IS_OPEN(name) ({ extern late_t const late_##name; part_is_open_(&late_##name); })
#else
#define PART_OPEN(name) part_open_(NULL, #name)
#define PART_IS_OPEN(name) (part_open_(NULL, #name) == PART_OK)
#endif
