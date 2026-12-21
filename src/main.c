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
    if(argc > 1){
        if(strcmp(argv[1],"--about")==0){
            flow_about();
            return 0;
        }else if(strcmp(argv[1],"--help")==0){
            flow_help();
            return 0;
        }else if(strcmp(argv[1],"status")==0){
            flow_check_status();
            return 0;
        
        }else if(strcmp(argv[1],"auto")==0){
            flow_auto_mode();
            return 0;
        }else if(strcmp(argv[1],"turbo")==0){
            flow_turbo_mode();
            return 0;
        }else {
            printf("Unknown command: %s\n", argv[1]);
            printf("Use 'flow --help' for available commands.\n");
            return 1;
        }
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
