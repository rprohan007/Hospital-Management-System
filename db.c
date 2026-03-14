#include "db.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------- Initialize Database ---------------- */
sqlite3* db_init(const char *filename) {
    sqlite3 *db = NULL;
    if (sqlite3_open(filename, &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open DB: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return NULL;
    }

    const char *sql =
        "CREATE TABLE IF NOT EXISTS patients ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT, "
        "age INTEGER, "
        "gender TEXT, "
        "contact TEXT, "
        "ailment TEXT, "
        "doctor TEXT"
        ");";

    char *err = NULL;
    if (sqlite3_exec(db, sql, 0, 0, &err) != SQLITE_OK) {
        fprintf(stderr, "DB init error: %s\n", err);
        sqlite3_free(err);
        sqlite3_close(db);
        return NULL;
    }

    return db;
}

/* ---------------- Close Database ---------------- */
void db_close(sqlite3 *db) {
    if (db) sqlite3_close(db);
}

/* ---------------- Add Patient ---------------- */
int db_add_patient(sqlite3 *db, const Patient *p) {
    if (!db || !p || !p->name) return -1;

    const char *sql =
        "INSERT INTO patients(name, age, gender, contact, ailment, doctor) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
        return -1;

    sqlite3_bind_text(stmt, 1, p->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, p->age);
    sqlite3_bind_text(stmt, 3, p->gender ? p->gender : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, p->contact ? p->contact : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, p->ailment ? p->ailment : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, p->doctor ? p->doctor : "", -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return (rc == SQLITE_DONE) ? 0 : -1;
}

/* ---------------- Delete Patient ---------------- */
int db_delete_patient(sqlite3 *db, int id) {
    if (!db) return -1;

    const char *sql = "DELETE FROM patients WHERE id = ?;";
    sqlite3_stmt *stmt = NULL;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
        return -1;

    sqlite3_bind_int(stmt, 1, id);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 0 : -1;
}

/* ---------------- Update Patient ---------------- */
int db_update_patient(sqlite3 *db, const Patient *p) {
    if (!db || !p || p->id <= 0) return -1;

    const char *sql =
        "UPDATE patients "
        "SET name=?, age=?, gender=?, contact=?, ailment=?, doctor=? "
        "WHERE id=?;";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
        return -1;

    sqlite3_bind_text(stmt, 1, p->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, p->age);
    sqlite3_bind_text(stmt, 3, p->gender ? p->gender : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, p->contact ? p->contact : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, p->ailment ? p->ailment : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, p->doctor ? p->doctor : "", -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, p->id);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return (rc == SQLITE_DONE) ? 0 : -1;
}

/* ---------------- Fetch All Patients ---------------- */
GList* db_get_all_patients(sqlite3 *db) {
    if (!db) return NULL;

    const char *sql =
        "SELECT id, name, age, gender, contact, ailment, doctor "
        "FROM patients ORDER BY id;";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
        return NULL;

    GList *list = NULL;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Patient *p = malloc(sizeof(Patient));
        if (!p) continue;
        memset(p, 0, sizeof(*p));

        p->id = sqlite3_column_int(stmt, 0);

        const unsigned char *name = sqlite3_column_text(stmt, 1);
        p->name = name ? strdup((const char*)name) : strdup("");

        p->age = sqlite3_column_int(stmt, 2);

        const unsigned char *gender = sqlite3_column_text(stmt, 3);
        if (gender) strncpy(p->gender, (const char*)gender, sizeof(p->gender)-1);

        const unsigned char *contact = sqlite3_column_text(stmt, 4);
        p->contact = contact ? strdup((const char*)contact) : strdup("");

        const unsigned char *ailment = sqlite3_column_text(stmt, 5);
        p->ailment = ailment ? strdup((const char*)ailment) : strdup("");

        const unsigned char *doctor = sqlite3_column_text(stmt, 6);
        p->doctor = doctor ? strdup((const char*)doctor) : strdup("");

        list = g_list_append(list, p);
    }

    sqlite3_finalize(stmt);
    return list;
}
