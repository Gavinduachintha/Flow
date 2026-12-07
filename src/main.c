
#include <gtk/gtk.h>

#include "ui/window.h"
#include "commands.h"

static void
activate (GtkApplication *app,
          gpointer         user_data)
{
    GtkWidget *window;

    (void) user_data;

    window = flow_window_new (app);
    gtk_window_present (GTK_WINDOW (window));
}

int
main (int argc, char *argv[])
{
    if(argc > 1) {
        if(strcmp(argv[1], "--help") == 0) {
            flow_help();
            // return 0;
        } else if(strcmp(argv[1], "--version") == 0) {
            // return flow_get_version();
            printf("Flow - Raspberry Pi Fan Controller\n");
            printf("Version: 1.0.0\n");
            return 0;
        }else if(strcmp(argv[1], "status") == 0) {
            // return flow_check_status();
            return 0;
        } else if(strcmp(argv[1], "manual") == 0) {
            // return flow_manual_mode();
            return 0;
        } else if(strcmp(argv[1], "auto") == 0) {
            // return flow_auto_mode();
            return 0;
        } else if(strcmp(argv[1], "fan") == 0 && argc > 2 && strcmp(argv[2], "speed") == 0) {
            // return flow_get_fan_speed();
            return 0;
        } else if(strcmp(argv[1], "fan") == 0 && argc > 3 && strcmp(argv[2], "set") == 0) {
            // int speed = atoi(argv[3]);
            // return flow_set_fan_speed(speed);
            return 0;
        } else if(strcmp(argv[1], "temperature") == 0) {
            // return flow_get_temperature();
            return 0;
        } else {
            printf("Unknown command: %s\n", argv[1]);
            // flow_help();
            return 1;
        }
    }
    GtkApplication *app;
    int status;

    app = gtk_application_new ("com.zenlab64.flow", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);

    status = g_application_run (G_APPLICATION (app), argc, argv);
    g_object_unref (app);

    return status;
}