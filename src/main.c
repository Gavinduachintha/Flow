
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ui/window.h"
#include "commands.h"

static void
activate(GtkApplication *app, gpointer user_data)
{
    (void) user_data;

    GtkWidget *window = flow_window_new(app);
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[])
{
    if (argc > 1) {

        if (strcmp(argv[1], "--help") == 0) {
            flow_help();
            return 0;
        }

        else if (strcmp(argv[1], "--about") == 0) {
            flow_about();
            return 0;
        }

        else if (strcmp(argv[1], "status") == 0) {
            return flow_check_status();
        }

        else if (strcmp(argv[1], "manual") == 0) {
            if (argc != 3) {
                fprintf(stderr, "Usage: flow manual <0-100>\n");
                return 1;
            }

            int speed = atoi(argv[2]);
            return flow_manual_mode(speed);
        }

        else if (strcmp(argv[1], "auto") == 0) {
            return flow_auto_mode();
        }

        else if (strcmp(argv[1], "fan") == 0) {

            if (argc == 3 && strcmp(argv[2], "speed") == 0) {
                printf("Fan speed: %d RPM\n",
                       flow_get_fan_speed());
                return 0;
            }

            else if (argc == 4 && strcmp(argv[2], "set") == 0) {
                int speed = atoi(argv[3]);
                return flow_set_fan_speed(speed);
            }
        }

        else if (strcmp(argv[1], "temperature") == 0) {
            printf("Temperature: %d°C\n",
                   flow_get_temperature());
            return 0;
        }

        fprintf(stderr, "Unknown command: %s\n", argv[1]);
        flow_help();
        return 1;
    }

    GtkApplication *app;
    int status;

    app = gtk_application_new(
        "com.zenlab64.flow",
        G_APPLICATION_DEFAULT_FLAGS
    );

    g_signal_connect(app, "activate",
                     G_CALLBACK(activate), NULL);

    status = g_application_run(
        G_APPLICATION(app), argc, argv
    );

    g_object_unref(app);

    return status;
}
