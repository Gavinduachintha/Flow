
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

int main(int argc, char *argv[]){
    if(strcmp(argv[1],"--about")==0){
        flow_about();
        return 0;
    }else if(strcmp(argv[1],"--help")==0){
        flow_help();
        return 0;
    }else if(strcmp(argv[1],"status")==0){
        flow_check_status();
        return 0;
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
