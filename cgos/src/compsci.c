/* CG100+: what the core knows of Computer Science (cs.h), whose screens and tools are a part of their own, CGCS.CGP: the tools'
   names and key words, for HOME's search and Database. Nothing of it shows while the part isn't installed. */
#include "cs.h"
#include "parts.h"
#include <string.h>

#define NTOPICS 8
static part_kept_t const *topic(int i)       /* in the order of cs.c's list */
{
    switch(i) {
        case 0: return PART_KEPT(cs_basen);
        case 1: return PART_KEPT(cs_boolean);
        case 2: return PART_KEPT(cs_trace);
        case 3: return PART_KEPT(cs_algo);
        case 4: return PART_KEPT(cs_data);
        case 5: return PART_KEPT(cs_theory);
        case 6: return PART_KEPT(cs_net);
    }
    return PART_KEPT(cs_facts);
}
int cs_count(void)
{
    if(!PART_THERE(cs)) return 0;
    int n = 0;
    for(int i = 0; i < NTOPICS; i++) n += topic(i)->n;
    return n;
}
char const *cs_name(int i, char const **keys)
{
    int t = 0;
    while(t < NTOPICS - 1 && i >= topic(t)->n) i -= topic(t++)->n;
    char const *const *s = topic(t)->text;
    if(keys) *keys = s[2 * i + 1];
    return s[2 * i];
}
bool cs_term(char const *q)
{
    static char const *const terms[] = {
        "floating point", "relative error", "absolute error", "computer science", "bit depth", "colour depth", "sample rate",
        "truth table", "hash table", "trace table", "baud rate", "bit rate", "state machine", "finite state", "state transition",
        "shortest path", "binary search", "linear search", "merge sort", "bubble sort", "run length", "turing", "interrupt", "fetch execute", "de morgan", "half adder", "full adder", "flip flop", "big o", "big data", "time complexity",
        "adjacency", "logic gate", "logic circuit", "regular expression", "regular language", "reverse polish", "subnet", "public key", "private key", "context free", "halting", "boolean",
    };
    if(!PART_THERE(cs)) return false;
    int n = (int)strlen(q);
    while(n && q[n - 1] == ' ') n--;
    for(int i = 0; i < (int)(sizeof terms / sizeof *terms); i++) {
        int w = (int)strcspn(terms[i], " "), l = (int)strlen(terms[i]);
        if(l == w ? n >= 5 && n <= l && !strncmp(q, terms[i], n) : n >= w + 2 && !strncmp(q, terms[i], n < l ? n : l)) return true;   /* (one more letter may follow: gates, circuits) */
    }
    return false;
}
