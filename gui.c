#include "gui.h"
#include "db.h"
#include "queue.h"
#include "hash.h"
#include "reports.h"
#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

/* Tree columns */
enum {
    COL_ID,
    COL_NAME,
    COL_AGE,
    COL_GENDER,
    COL_CONTACT,
    COL_AILMENT,
    N_COLS
};

/* Free a Patient* from GList */
static void free_patient_ptr(gpointer data) {
    Patient *p = (Patient*)data;
    if (!p) return;
    if (p->name) free(p->name);
    if (p->contact) free(p->contact);
    if (p->ailment) free(p->ailment);
    if (p->doctor) free(p->doctor);
    free(p);
}

/* Forward declarations */
static void populate_treeview(AppWidgets *app);
static void setup_treeview_columns(GtkTreeView *view);

/* Populate treeview from DB */
static void populate_treeview(AppWidgets *app) {
    if (!app || !app->store) return;
    gtk_list_store_clear(app->store);
    GList *rows = db_get_all_patients(app->db);
    for (GList *iter = rows; iter; iter = iter->next) {
        Patient *p = (Patient*)iter->data;
        GtkTreeIter tree_iter;
        gtk_list_store_append(app->store, &tree_iter);
        gtk_list_store_set(app->store, &tree_iter,
                           COL_ID, p->id,
                           COL_NAME, p->name ? p->name : "",
                           COL_AGE, p->age,
                           COL_GENDER, p->gender,
                           COL_CONTACT, p->contact ? p->contact : "",
                           COL_AILMENT, p->ailment ? p->ailment : "",
                           -1);
    }
    g_list_free_full(rows, free_patient_ptr);
}

/* Create columns for treeview */
static void setup_treeview_columns(GtkTreeView *view) {
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *col;

    /* ID */
    renderer = gtk_cell_renderer_text_new();
    col = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", COL_ID, NULL);
    gtk_tree_view_append_column(view, col);

    /* Name */
    renderer = gtk_cell_renderer_text_new();
    col = gtk_tree_view_column_new_with_attributes("Name", renderer, "text", COL_NAME, NULL);
    gtk_tree_view_append_column(view, col);

    /* Age */
    renderer = gtk_cell_renderer_text_new();
    col = gtk_tree_view_column_new_with_attributes("Age", renderer, "text", COL_AGE, NULL);
    gtk_tree_view_append_column(view, col);

    /* Gender */
    renderer = gtk_cell_renderer_text_new();
    col = gtk_tree_view_column_new_with_attributes("Gender", renderer, "text", COL_GENDER, NULL);
    gtk_tree_view_append_column(view, col);

    /* Contact */
    renderer = gtk_cell_renderer_text_new();
    col = gtk_tree_view_column_new_with_attributes("Contact", renderer, "text", COL_CONTACT, NULL);
    gtk_tree_view_append_column(view, col);

    /* Ailment */
    renderer = gtk_cell_renderer_text_new();
    col = gtk_tree_view_column_new_with_attributes("Ailment", renderer, "text", COL_AILMENT, NULL);
    gtk_tree_view_append_column(view, col);
}

/* ---------------- Add Patient ---------------- */
static void on_add_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;
    const char *name = gtk_entry_get_text(GTK_ENTRY(app->entry_name));
    const char *age_text = gtk_entry_get_text(GTK_ENTRY(app->entry_age));
    const char *gender = gtk_entry_get_text(GTK_ENTRY(app->entry_gender));
    const char *contact = gtk_entry_get_text(GTK_ENTRY(app->entry_contact));
    const char *ailment = gtk_entry_get_text(GTK_ENTRY(app->entry_ailment));
    const char *doctor_text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(app->combo_doctor));

    if (!name || strlen(name) == 0) {
        GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                              GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                                              "Name is required.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    int age = (age_text && strlen(age_text) > 0) ? atoi(age_text) : 0;
    if (age < 0 || age > 150) age = 0;

    Patient p = {0};
    p.name = (char*)name;
    p.age = age;
    strncpy(p.gender, gender ? gender : "", sizeof(p.gender)-1);
    p.contact = (char*)contact;
    p.ailment = (char*)ailment;
    p.doctor = (char*)doctor_text;

    if (db_add_patient(app->db, &p) != 0) {
        GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                              GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                                              "Could not add patient. Check logs.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    gtk_entry_set_text(GTK_ENTRY(app->entry_name), "");
    gtk_entry_set_text(GTK_ENTRY(app->entry_age), "");
    gtk_entry_set_text(GTK_ENTRY(app->entry_gender), "");
    gtk_entry_set_text(GTK_ENTRY(app->entry_contact), "");
    gtk_entry_set_text(GTK_ENTRY(app->entry_ailment), "");
    populate_treeview(app);
}

/* ---------------- Delete Patient ---------------- */
static void on_delete_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;
    GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(app->treeview));
    GtkTreeIter iter;
    GtkTreeModel *model;
    if (gtk_tree_selection_get_selected(sel, &model, &iter)) {
        int id;
        gtk_tree_model_get(model, &iter, COL_ID, &id, -1);
        if (db_delete_patient(app->db, id) == 0) {
            populate_treeview(app);
        } else {
            GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                                  GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                                                  "Could not delete patient.");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
        }
    } else {
        GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                              GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                              "Select a patient to delete.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    }
}

/* ---------------- Row selection -> populate fields ---------------- */
static void on_row_selected(GtkTreeSelection *selection, gpointer user_data) {
    AppWidgets *app = (AppWidgets*)user_data;
    GtkTreeModel *model;
    GtkTreeIter iter;

    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id, age;
        char *name = NULL;
        char *gender = NULL;
        char *contact = NULL;
        char *ailment = NULL;

        gtk_tree_model_get(model, &iter,
                           COL_ID, &id,
                           COL_NAME, &name,
                           COL_AGE, &age,
                           COL_GENDER, &gender,
                           COL_CONTACT, &contact,
                           COL_AILMENT, &ailment,
                           -1);

        app->selected_id = id;
        if (name) gtk_entry_set_text(GTK_ENTRY(app->entry_name), name);
        else gtk_entry_set_text(GTK_ENTRY(app->entry_name), "");
        char age_buf[16];
        snprintf(age_buf, sizeof(age_buf), "%d", age);
        gtk_entry_set_text(GTK_ENTRY(app->entry_age), age_buf);
        if (gender) gtk_entry_set_text(GTK_ENTRY(app->entry_gender), gender);
        else gtk_entry_set_text(GTK_ENTRY(app->entry_gender), "");
        if (contact) gtk_entry_set_text(GTK_ENTRY(app->entry_contact), contact);
        else gtk_entry_set_text(GTK_ENTRY(app->entry_contact), "");
        if (ailment) gtk_entry_set_text(GTK_ENTRY(app->entry_ailment), ailment);
        else gtk_entry_set_text(GTK_ENTRY(app->entry_ailment), "");

        /* free strings returned by gtk if necessary */
        g_free(name);
        g_free(gender);
        g_free(contact);
        g_free(ailment);
    }
}

/* ---------------- Update Patient ---------------- */
static void on_update_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;

    if (app->selected_id <= 0) {
        GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                              GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                              "Select a patient to update.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    const char *name = gtk_entry_get_text(GTK_ENTRY(app->entry_name));
    const char *age_text = gtk_entry_get_text(GTK_ENTRY(app->entry_age));
    const char *gender = gtk_entry_get_text(GTK_ENTRY(app->entry_gender));
    const char *contact = gtk_entry_get_text(GTK_ENTRY(app->entry_contact));
    const char *ailment = gtk_entry_get_text(GTK_ENTRY(app->entry_ailment));
    const char *doctor_text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(app->combo_doctor));

    if (!name || strlen(name) == 0) {
        GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                              GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                                              "Name cannot be empty.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    int age = (age_text && strlen(age_text) > 0) ? atoi(age_text) : 0;
    if (age < 0 || age > 150) age = 0;

    Patient p = {0};
    p.id = app->selected_id;
    p.name = (char*)name;
    p.age = age;
    strncpy(p.gender, gender ? gender : "", sizeof(p.gender)-1);
    p.contact = (char*)contact;
    p.ailment = (char*)ailment;
    p.doctor = (char*)doctor_text;

    if (db_update_patient(app->db, &p) != 0) {
        GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                              GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                                              "Update failed. Please check logs.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    } else {
        GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                              GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                              "Patient details updated successfully.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        populate_treeview(app);
    }
}

/* ---------------- Refresh ---------------- */
static void on_refresh_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;
    populate_treeview(app);
}

/* ---------------- Appointments ---------------- */
extern Queue appointment_queue;

static void on_book_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;
    const char *patient = gtk_entry_get_text(GTK_ENTRY(app->entry_name));
    const char *doctor_selected = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(app->combo_doctor));

    if (!patient || strlen(patient) == 0) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                                   GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                                                   "Please enter a patient name before booking.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    Appointment a;
    a.id = rand() % 100000;
    strncpy(a.patient_name, patient, sizeof(a.patient_name)-1);
    strncpy(a.doctor_name, doctor_selected ? doctor_selected : "Unassigned", sizeof(a.doctor_name)-1);
    strncpy(a.date, "Tomorrow 10AM", sizeof(a.date)-1);

    queue_enqueue(&appointment_queue, &a);

    printf("[LOG] Appointment booked: Patient=%s, Doctor=%s\n", a.patient_name, a.doctor_name);

    GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                               "Appointment booked for %s with %s",
                                               a.patient_name, a.doctor_name);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

static void on_cancel_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;
    const char *patient_name = gtk_entry_get_text(GTK_ENTRY(app->entry_name));

    if (!patient_name || strlen(patient_name) == 0) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                                   GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                                                   "Please enter a patient name to cancel.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    int removed = dequeue_by_name(&appointment_queue, patient_name);

    if (removed) {
        printf("[LOG] Appointment canceled for patient: %s\n", patient_name);
        GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                                   GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                                   "Appointment canceled for %s", patient_name);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    } else {
        printf("[LOG] No appointment found for patient: %s (cancel request ignored)\n", patient_name);
        GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                                   GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                                                   "No appointment found for %s", patient_name);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

/* ---------------- Search ---------------- */
static void on_search_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;
    const char *name = gtk_entry_get_text(GTK_ENTRY(app->entry_name));

    if (!name || strlen(name) == 0) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Please enter a patient name to search.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    HashTable h;
    hash_init(&h);
    GList *rows = db_get_all_patients(app->db);
    for (GList *iter = rows; iter; iter = iter->next)
        hash_insert(&h, (Patient*)iter->data);

    Patient *found = hash_search(&h, name);
    GtkWidget *dialog;

    if (found) {
        dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
            "Found: %s\nDoctor: %s\nAilment: %s",
            found->name,
            (found->doctor && strlen(found->doctor) > 0) ? found->doctor : "Not assigned",
            (found->ailment && strlen(found->ailment) > 0) ? found->ailment : "N/A");
    } else {
        dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
            "No patient found with name: %s", name);
    }

    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);

    g_list_free_full(rows, free_patient_ptr);
    hash_free(&h);
}

/* ---------------- Reports ---------------- */
static void on_reports_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    AppWidgets *app = (AppWidgets*)user_data;
    report_patients_per_doctor(app->db);
    report_all_patients(app->db);
    report_pending_appointments();
}

/* ---------------- Build UI and return main window ---------------- */
GtkWidget* create_main_window(AppWidgets *app) {
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Hospital Management System");
    gtk_window_set_default_size(GTK_WINDOW(window), 900, 560);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 8);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    /* Entry grid */
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 6);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 6);
    gtk_box_pack_start(GTK_BOX(vbox), grid, FALSE, FALSE, 0);

    GtkWidget *lbl;
    lbl = gtk_label_new("Name:");
    gtk_grid_attach(GTK_GRID(grid), lbl, 0, 0, 1, 1);
    app->entry_name = gtk_entry_new();
    gtk_grid_attach(GTK_GRID(grid), app->entry_name, 1, 0, 1, 1);

    lbl = gtk_label_new("Age:");
    gtk_grid_attach(GTK_GRID(grid), lbl, 2, 0, 1, 1);
    app->entry_age = gtk_entry_new();
    gtk_grid_attach(GTK_GRID(grid), app->entry_age, 3, 0, 1, 1);

    lbl = gtk_label_new("Gender:");
    gtk_grid_attach(GTK_GRID(grid), lbl, 0, 1, 1, 1);
    app->entry_gender = gtk_entry_new();
    gtk_grid_attach(GTK_GRID(grid), app->entry_gender, 1, 1, 1, 1);

    lbl = gtk_label_new("Contact:");
    gtk_grid_attach(GTK_GRID(grid), lbl, 2, 1, 1, 1);
    app->entry_contact = gtk_entry_new();
    gtk_grid_attach(GTK_GRID(grid), app->entry_contact, 3, 1, 1, 1);

    lbl = gtk_label_new("Ailment:");
    gtk_grid_attach(GTK_GRID(grid), lbl, 0, 2, 1, 1);
    app->entry_ailment = gtk_entry_new();
    gtk_grid_attach(GTK_GRID(grid), app->entry_ailment, 1, 2, 3, 1);

    /* Doctor dropdown */
    GtkWidget *label_doctor = gtk_label_new("Doctor:");
    app->combo_doctor = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->combo_doctor), "Dr. Mehta");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->combo_doctor), "Dr. Singh");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->combo_doctor), "Dr. Radhika");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->combo_doctor), "Dr. Naidu");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(app->combo_doctor), "Dr. Dinesh");
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->combo_doctor), 0);
    gtk_grid_attach(GTK_GRID(grid), label_doctor, 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), app->combo_doctor, 1, 3, 2, 1);

    /* Buttons row */

    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 0);

    GtkWidget *btn_add = gtk_button_new_with_label("Add Patient");
    GtkWidget *btn_delete = gtk_button_new_with_label("Delete Selected");
    GtkWidget *btn_update = gtk_button_new_with_label("Update Patient");
    GtkWidget *btn_refresh = gtk_button_new_with_label("Refresh");
    GtkWidget *btn_search = gtk_button_new_with_label("Search");
    GtkWidget *btn_book = gtk_button_new_with_label("Book Appointment");
    GtkWidget *btn_cancel = gtk_button_new_with_label("Cancel Appointment");
    GtkWidget *btn_reports = gtk_button_new_with_label("Reports");

    gtk_box_pack_start(GTK_BOX(hbox), btn_add, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), btn_delete, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), btn_update, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), btn_refresh, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), btn_search, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), btn_book, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), btn_cancel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), btn_reports, FALSE, FALSE, 0);

    /* TreeView */
    app->store = gtk_list_store_new(N_COLS, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT,
                                   G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    app->treeview = gtk_tree_view_new_with_model(GTK_TREE_MODEL(app->store));
    setup_treeview_columns(GTK_TREE_VIEW(app->treeview));
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(app->treeview), TRUE);

    GtkWidget *sw = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_vexpand(sw, TRUE);
    gtk_container_add(GTK_CONTAINER(sw), app->treeview);
    gtk_box_pack_start(GTK_BOX(vbox), sw, TRUE, TRUE, 0);

    /* Connect callbacks */
    g_signal_connect(btn_add, "clicked", G_CALLBACK(on_add_clicked), app);
    g_signal_connect(btn_delete, "clicked", G_CALLBACK(on_delete_clicked), app);
    g_signal_connect(btn_update, "clicked", G_CALLBACK(on_update_clicked), app);
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(on_refresh_clicked), app);
    g_signal_connect(btn_search, "clicked", G_CALLBACK(on_search_clicked), app);
    g_signal_connect(btn_book, "clicked", G_CALLBACK(on_book_clicked), app);
    g_signal_connect(btn_cancel, "clicked", G_CALLBACK(on_cancel_clicked), app);
    g_signal_connect(btn_reports, "clicked", G_CALLBACK(on_reports_clicked), app);

    /* Row selection signal */
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(app->treeview));
    g_signal_connect(selection, "changed", G_CALLBACK(on_row_selected), app);

    /* initial population */
    app->selected_id = 0;
    populate_treeview(app);

    return window;
}