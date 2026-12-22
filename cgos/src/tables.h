/* CG100+: big tables of texts that the calculator's build keeps deflated (V110G3D). CGOS.g3a must stay
   under 2 MiB, and a form's words are read only while it is open: tools/mktables.py compiles
   x_eqx_tab.h, x_formula_tab.h, catalog_tab.h and x_statnotes_tab.h as they are written, takes the bytes and the places of the
   pointers, and deflates them into the build folder (tables_packed.h). tables_get() inflates a table
   the first time it is asked for (some 30 KB of heap each, about 10 ms) and keeps it. The simulator
   and the host tests have the tables as plain C. */
#ifndef TABLES_H
#define TABLES_H
#if defined(__sh__) && !defined(MKTABLES)
#define TABLES_PACKED 1
enum { TAB_EQX, TAB_FORMULA, TAB_CATALOG, TAB_NOTES, TAB_N };
void const *tables_get(int t);
#endif
#endif
