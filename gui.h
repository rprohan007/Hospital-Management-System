#ifndef GUI_H
#define GUI_H

#include <gtk/gtk.h>
#include <sqlite3.h>
#include "queue.h"
#include "hash.h"
#include "reports.h"

typedef struct {
    sqlite3 *db;
    GtkWidget *entry_name;
    GtkWidget *entry_age;
    GtkWidget *entry_gender;
    GtkWidget *entry_contact;
    GtkWidget *entry_ailment;
    GtkWidget *combo_doctor;
    GtkWidget *treeview;
    GtkListStore *store;
    int selected_id;

    GtkWidget *btn_book;
    GtkWidget *btn_cancel;
    GtkWidget *btn_search;
    GtkWidget *btn_reports;
} AppWidgets;

GtkWidget* create_main_window(AppWidgets *app);

#endif // GUI_H