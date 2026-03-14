#include "reports.h"
#include "queue.h"
#include <stdio.h>
#include <sqlite3.h>

void report_all_patients(sqlite3 *db) {
    sqlite3_stmt *st;
    const char *q = "SELECT id, name, doctor, age, ailment FROM patients;";
    if (sqlite3_prepare_v2(db, q, -1, &st, NULL) == SQLITE_OK) {
        printf("\n---All Patients---\n");
        while (sqlite3_step(st) == SQLITE_ROW) {
            printf("%d | %s | %s | %d | %s\n",
                sqlite3_column_int(st, 0),
                sqlite3_column_text(st, 1),
                sqlite3_column_text(st, 2),
                sqlite3_column_int(st, 3),
                sqlite3_column_text(st, 4));
        }
    }
    sqlite3_finalize(st);
}

void report_patients_per_doctor(sqlite3 *db) {
    sqlite3_stmt *st;
    const char *q = "SELECT doctor, COUNT(*) FROM patients GROUP BY doctor;";
    if (sqlite3_prepare_v2(db, q, -1, &st, NULL) == SQLITE_OK) {
        printf("\n---Patients per Doctor---\n");
        while (sqlite3_step(st) == SQLITE_ROW) {
            printf("%s : %d patients\n",
                sqlite3_column_text(st, 0),
                sqlite3_column_int(st, 1));
        }
    }
    sqlite3_finalize(st);
}

void report_pending_appointments(void) {
    extern Queue appointment_queue;  // declared in main.c
    queue_display(&appointment_queue);

}
