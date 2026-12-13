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

int write_sys_file(const char *path, int value)
{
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

int flow_manual_mode(int speed)
{
    if (speed < 0 || speed > 100) {
        fprintf(stderr,
                "Error: Speed must be between 0 and 100%%.\n");
        return -1;
    }

    // Switch to manual mode
    if (write_sys_file(PWM_ENABLE, 1) != 0) {
        perror("Unable to enable manual PWM");
        return -1;
    }

    // Convert percentage to PWM
    int pwm = (speed * 255 + 50) / 100;

    if (write_sys_file(PWM_VALUE, pwm) != 0) {
        perror("Unable to set fan speed");
        return -1;
    }

    printf("Manual mode enabled: %d%% (PWM %d)\n",
           speed, pwm);

    return 0;
}

int flow_auto_mode(void)
{
    if (write_sys_file(PWM_ENABLE, 2) != 0) {
        perror("Unable to enable automatic mode");
        return -1;
    }

    printf("Automatic fan mode enabled.\n");

    return 0;
}

int flow_set_fan_speed(int speed)
{
    return flow_manual_mode(speed);
}

int flow_get_fan_speed() {
    // Get the current fan speed
    int speed;
    get_fan_speed(&speed);
    return speed; // Return the fan speed
}


int flow_get_temperature() {
    // Get the current temperature
    double temperature;
    get_cpu_temperature(&temperature);
    return (int)temperature; // Return the temperature
}