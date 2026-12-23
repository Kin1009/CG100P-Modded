/* CG100+: true when the student is a GCSE one (Exam Board GCSE): a word or a row that only GCSE wants in a tool that
   A-level uses too asks here. False until the board choice is connected: every A-level screen stays as it is. */
#ifndef GCSE_ON_H
#define GCSE_ON_H
#include <stdbool.h>
static inline bool gcse_on(void) { return false; }
#endif
