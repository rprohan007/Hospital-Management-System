#include <gtk/gtk.h>
#include <stdlib.h>
#include <stdio.h>
#include "gui.h"
#include "db.h"
#include "queue.h"
#include "hash.h"
#include "reports.h"

/* Global appointment queue (used in GUI and reports) */
Queue appointment_queue;

int main(int argc, char *argv[]) {
    /* Initialize GTK */
    gtk_init(&argc, &argv);

    /* Initialize database */
    const char *dbfile = "hospital.db";
    sqlite3 *db = db_init(dbfile);
    if (!db) {
        fprintf(stderr, "Failed to open DB file '%s'\n", dbfile);
        return EXIT_FAILURE;
    }

    /* Initialize queue (for appointments) */
    init_queue(&appointment_queue);


    /* Allocate AppWidgets structure for GUI components */
    AppWidgets *app = g_malloc0(sizeof(AppWidgets));
    app->db = db;

    /* Create and display main window */
    GtkWidget *main_win = create_main_window(app);
    gtk_widget_show_all(main_win);

    /* Start the GTK main loop */
    gtk_main();

    /* Cleanup before exit */
    db_close(db);
    g_free(app);
    return 0;
}
