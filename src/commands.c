#ifndef FLOW_VERSION
#define FLOW_VERSION "dev"
#endif

#include <stdio.h>
#include "commands.h"
#include "fan.h"
#include "system_info.h"
#include "thermal.h"
#include "controller.h"
#include "config.h"


void flow_help(void) {
    // Display help information for flow control commands
    printf("Flow - Raspberry Pi Fan Controller\n\n");

    printf("Usage:\n");
    printf("  flow [OPTION]\n");
    printf("  flow [COMMAND]\n\n");

    printf("Options:\n");
    printf("  --version     Show version\n");
    printf("  --help        Show help\n\n");

    printf("Commands:\n");
    printf("  status        Show system status\n");
    printf("  fan speed     Show fan speed\n");
    printf("  temperature   Show temperature\n");
}


#include <stdio.h>

#define RESET   "\033[0m"
#define ORANGE  "\033[38;5;214m"
#define WHITE   "\033[97m"
#define GRAY    "\033[90m"
#define BOLD    "\033[1m"

void flow_about(void)
{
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
    printf("  " GRAY "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n");

    printf("  " ORANGE "VERSION  " RESET "%s\n", FLOW_VERSION);
    printf("  " ORANGE "AUTHOR   " RESET "Gavindu Achintha\n");
    printf("  " ORANGE "GITHUB   " RESET "github.com/Gavinduachintha/Flow\n");
    printf("  " ORANGE "LICENSE  " RESET "MIT License\n");

    printf("  " GRAY "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n");
    printf("  " GRAY "Linux utility | Raspberry Pi | Built with C" RESET "\n");

    printf("\n");
}


int flow_init() {
    // Initialize flow control system
    return 0; // Return 0 on success
}

int flow_check_status() {
    // Check the status of the flow control system
    return 0; // Return 0 on success
}

int flow_manual_mode() {
    // Set the flow control system to manual mode
    return 0; // Return 0 on success
}

int flow_auto_mode() {
    // Set the flow control system to automatic mode
    return 0; // Return 0 on success
}

int flow_get_fan_speed() {
    // Get the current fan speed
    int speed;
    get_fan_speed(&speed);
    return speed; // Return the fan speed
}

int flow_set_fan_speed(int speed) {
    // Set the fan speed
    if (speed < 0 || speed > 100) {
        return -1;
    }
    return 0; // Return 0 on success
}

int flow_get_temperature() {
    // Get the current temperature
    double temperature;
    get_cpu_temperature(&temperature);
    return (int)temperature; // Return the temperature
}