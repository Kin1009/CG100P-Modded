/* v200real: as much of gint's interrupt levels as lib/remote.c uses */
#pragma once
enum { INTC_USB };
static inline int intc_priority(int intname, int level) { (void)intname; (void)level; return 0; }
