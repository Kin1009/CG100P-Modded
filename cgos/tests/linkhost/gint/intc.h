/* linkhost: nothing to interrupt here */
#pragma once
enum { INTC_USB };
static inline int intc_priority(int which, int level) { (void)which; return level; }
