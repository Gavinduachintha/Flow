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

    printf("FLOW - Raspberry Pi Fan Controller\n\n");

    printf("Usage:\n");
    printf("  flow [OPTION]\n");
    printf("  flow [COMMAND]\n\n");

    printf("Options:\n");
    printf("  " ORANGE "--version" RESET "     Show version\n");
    printf("  " ORANGE "--help" RESET "        Show help information\n\n");

    printf("Commands:\n");
    printf("  " WHITE "status" RESET "         Show system status\n");
    printf("  " WHITE "fan speed" RESET "      Show fan speed\n");
    printf("  " WHITE "temperature" RESET "    Show CPU temperature\n");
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


void flow_check_status(void) {

    double frequency = 0.0;
    double temperature = 0.0;

    temperature = get_cpu_temperature(&temperature);
    frequency = get_cpu_frequency(&frequency);

    if (frequency < 0 || temperature < 0) {
        printf(ORANGE "  Error: " RESET
               "Unable to read CPU metrics\n");
        return;
    }

    printf("\n");

    printf(ORANGE BOLD "  SYSTEM STATUS" RESET "\n");
    printf(GRAY "  ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n\n");

    printf("  " GRAY "CPU FREQUENCY" RESET "\n");
    printf("  " WHITE BOLD "%.2f GHz" RESET "\n\n", frequency);

    printf("  " GRAY "CPU TEMPERATURE" RESET "\n");
    printf("  " WHITE BOLD "%.2f °C" RESET "\n\n", temperature);

    printf(GRAY "  ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n");
    
}




