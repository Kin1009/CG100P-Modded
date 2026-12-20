/* CG100+ (V1DB): the Database app's parts (database.c) */
#ifndef DATABASE_H
#define DATABASE_H
#include <stdbool.h>
#include "vars.h"

void db_blit(int id, int x, int y, int sy, int h);
void db_panel(int id, int x, int y);    /* V103THEME: a dialog's picture, a popup's panel in a theme */
void db_blit_rect(int id, int x, int y, int sx, int sy, int w, int h);
void db_status(char const *text);
/* the Periodic Table and Physical Constants: true if HOME was pressed */
bool db_table_run(void);
bool db_const_run(void);

/* dbconst.c, shared with dbtable.c: the saved data (one record for both), the
   "..." badge of a lit row (17 x 17 at frame (x, y)), the letter keys and the
   "Store Alpha Mem." dialog over behind (the letter, or 0) */
void db_load(void);
void db_changed(void);
void db_badge_at(int x, int y);
char db_letter_of(int k);
char db_ask_letter(void (*behind)(void));
/* dbtable.c's part of the record */
void db_table_pack(vpack_t *w);
void db_table_read(vread_t *r);
void db_table_commit(bool ok);

#endif
