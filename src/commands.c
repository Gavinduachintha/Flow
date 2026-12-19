#ifndef FLOW_VERSION
#define FLOW_VERSION "dev"
#endif

#include <stdio.h>
#include <stdlib.h>
#include "commands.h"
#include "fan.h"
#include "system_info.h"
#include "thermal.h"
#include "controller.h"
#include "config.h"

#define RESET   "\033[0m"
#define ORANGE  "\033[38;5;214m"
#define WHITE   "\033[97m"
#define GRAY    "\033[90m"
#define BOLD    "\033[1m"

#define PWM_ENABLE "/sys/class/hwmon/hwmon2/pwm1_enable"
#define PWM_VALUE  "/sys/class/hwmon/hwmon2/pwm1"

int write_sys_file(const char *path, int value){
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        perror(path);
        return -1;
    }

    if (fprintf(file, "%d", value) < 0) {
        perror("Sysfs write failed");
        fclose(file);
        return -1;
    }

    if (fclose(file) != 0) {
        perror("Sysfs close failed");
        return -1;
    }

    return 0;
}



void flow_help(void) {

    printf("\033[2J\033[H");

    printf(ORANGE BOLD "  FLOW" RESET
           WHITE " - Raspberry Pi Fan Controller" RESET "\n\n");

    printf("  " GRAY "Usage" RESET "\n");
    printf("    " WHITE "flow [OPTION]" RESET "\n");
    printf("    " WHITE "flow [COMMAND]" RESET "\n\n");
    printf("  " GRAY "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n");
    printf("  " ORANGE BOLD "OPTIONS" RESET "\n\n");
    printf("    " WHITE "--version" RESET
           "       " GRAY "Show version" RESET "\n");
    printf("    " WHITE "--help" RESET
           "          " GRAY "Show help information" RESET "\n\n");
    printf("  " GRAY "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n");
    printf("  " ORANGE BOLD "COMMANDS" RESET "\n\n");
    printf("    " WHITE "status" RESET
           "           " GRAY "Show system status" RESET "\n");
    printf("    " WHITE "fan speed" RESET
           "        " GRAY "Show fan speed" RESET "\n");
    printf("    " WHITE "temperature" RESET
           "      " GRAY "Show CPU temperature" RESET "\n\n");
    printf("  " GRAY "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n");
    printf("  " ORANGE "Linux utility" RESET
           " | " WHITE "Raspberry Pi" RESET
           " | " GRAY "Built with C" RESET "\n\n");
}


void flow_about(void) {

    printf("\n");

    printf(ORANGE BOLD
        "  ╭──────────────────────────────────────────────╮\n"
        "  │                                              │\n"
        "  │      ███████╗██╗      ██████╗ ██╗    ██╗     │\n"
        "  │      ██╔════╝██║     ██╔═══██╗██║    ██║     │\n"
        "  │      █████╗  ██║     ██║   ██║██║ █╗ ██║     │\n"
        "  │      ██╔══╝  ██║     ██║   ██║██║███╗██║     │\n"
        "  │      ██║     ███████╗╚██████╔╝╚███╔███╔╝     │\n"
        "  │      ╚═╝     ╚══════╝ ╚═════╝  ╚══╝╚══╝      │\n"
        "  │                                              │\n"
        "  ╰──────────────────────────────────────────────╯\n"
        RESET);

    printf("  " WHITE BOLD "Raspberry Pi Fan Controller" RESET "\n");

    printf("  " GRAY
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
        RESET "\n");

    printf("  " ORANGE BOLD "VERSION  " RESET "%s\n", FLOW_VERSION);
    printf("  " ORANGE BOLD "AUTHOR   " RESET "Gavindu Achintha\n");
    printf("  " ORANGE BOLD "GITHUB   " RESET "github.com/Gavinduachintha/Flow\n");
    printf("  " ORANGE BOLD "LICENSE  " RESET "MIT License\n");

    printf("  " GRAY
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
        RESET "\n");

    // Three-color footer
    printf("  " ORANGE "Linux utility" RESET
           " | " WHITE "Raspberry Pi" RESET
           " | " GRAY "Built with C" RESET "\n");

    printf("\n");
}



