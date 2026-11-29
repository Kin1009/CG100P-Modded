/* CG100+: the OS's Catalog (the CATALOG key), the same for every app. */
#pragma once
#include "math2d.h"
#include <stdbool.h>

/* The screen behind the Catalog's popups (drawn without dupdate): set it
   before every catalog_run, which clears it. */
extern void (*catalog_behind)(void);

/* The CATALOG key of the app (its index in app_names): shows the OS's Catalog
   and inserts the item picked at the cursor. False if nothing was inserted,
   which includes the apps whose CATALOG key does nothing. */
bool catalog_run(cursor_t *c, int app);

/* For math2d: a catalog item typed as one token (code >= CAT_TOK_FN, or in
   the CAT_TOK_VALUE block): its Casio text and its ASCII form */
void cat_token_text(uint16_t code, char *out, int size);
void cat_token_ascii(uint16_t code, char *out, int size);
