#ifndef DB_H
#define DB_H

#include <sqlite3.h>
#include <glib.h>
#include "patient.h"

sqlite3* db_init(const char *filename);
void db_close(sqlite3 *db);

int db_add_patient(sqlite3 *db, const Patient *p);
int db_delete_patient(sqlite3 *db, int id);
int db_update_patient(sqlite3 *db, const Patient *p);
GList* db_get_all_patients(sqlite3 *db);

#endif // DB_H
