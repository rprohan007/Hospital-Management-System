#ifndef REPORTS_H
#define REPORTS_H
#include <sqlite3.h>

void report_all_patients(sqlite3 *db);
void report_patients_per_doctor(sqlite3 *db);
void report_pending_appointments(void); // uses Queue

#endif
