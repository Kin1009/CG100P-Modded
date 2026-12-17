/* CG100+ (V1APPS2): the Memory app (memory.c). The apps' own groups of Main
   Memory show once the app has been used, as OS 02.20's do: main.c marks an app
   opened, Num Ineq a degree chosen (RAM only; memory.c also reads the apps' saved state). */
#pragma once

enum { MEM_SYSTEM = 1, MEM_DIST = 2, MEM_RECUR = 4, MEM_TABLE = 8, MEM_YDATA = 16,
       MEM_NUMINEQ = 32, MEM_STAT = 64, MEM_YSTAT = 128 };
void memory_mark(unsigned bits);
void memory_app_opened(int app);    /* main.c: the app's index (apps.h) */
