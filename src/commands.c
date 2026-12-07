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

void flow_about(void)
{
    printf("\n");
    printf("  Flow - Raspberry Pi Fan Controller\n");
    printf("  ----------------------------------\n");
    printf("  Version    : %s\n", FLOW_VERSION);
    printf("  Author     : Gavindu Achintha\n");
    printf("  GitHub     : https://github.com/Gavinduachintha/Flow\n");
    printf("  License    : MIT License\n");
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