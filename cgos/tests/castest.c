/* Host harness for cas.c: one command per line on stdin.
     parse E | expand E | diff E   (d/dx)   | zero E (expand, then "ZERO" if it is exactly 0)
   Output: "OK <text>" (Python/SymPy syntax) or "ERR <code>". */
#include "cas.h"
#include <stdio.h>
#include <string.h>
int main(void)
{
    static char in[4096], out[16384];
    while(fgets(in, sizeof in, stdin)) {
        in[strcspn(in, "\r\n")] = 0;
        char *sp = strchr(in, ' ');
        if(!sp) { puts("ERR 9"); continue; }
        *sp++ = 0;
        cas_reset();
        cx a = cas_parse(sp);
        if(a && !strcmp(in, "expand")) a = cas_expand(a);
        if(a && !strcmp(in, "diff")) a = cas_diff(a, S_X);
        if(a && !strcmp(in, "zero")) a = cas_simplify(a);
        if(a && !strcmp(in, "simplify")) a = cas_simplify(a);
        if(a && !strcmp(in, "factor")) a = cas_factor(a);
        if(a && !strcmp(in, "integrate")) a = cas_integrate(a, S_X);
        if(a && !strcmp(in, "solve")) a = cas_solve(a, cas_main_symbol(a));
        if(!a || cas_error) { printf("ERR %d\n", cas_error); continue; }
        cas_text(a, out, sizeof out);
        printf("OK %s\n", out);
    }
    return 0;
}
