#ifndef FLOW_VERSION
#define FLOW_VERSION "dev"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

#define PWM_MODE_MANUAL 1
#define PWM_MODE_AUTO   2
#define PWM_TURBO 255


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
    printf("  " ORANGE "--about" RESET "       Show about\n");
    printf("  " ORANGE "--help" RESET "        Show help information\n\n");

    printf("Commands:\n");
    printf("  " WHITE "status" RESET "               Show system status\n");
    printf("  " WHITE "auto" RESET "                 Enable auto mode\n");
    printf("  " WHITE "turbo" RESET "                Enable turbo mode\n");
    printf("  " WHITE "manual [<speed>]" RESET "     Set manual fan speed (0-100)\n");

}


void flow_about(void) {

    printf("\n");
    printf(ORANGE BOLD
        "  ╭─────────────────────────────────────────────╮\n"
        "  │                                             │\n"
        "  │     ███████╗██╗      ██████╗ ██╗    ██╗     │\n"
        "  │     ██╔════╝██║     ██╔═══██╗██║    ██║     │\n"
        "  │     █████╗  ██║     ██║   ██║██║ █╗ ██║     │\n"
        "  │     ██╔══╝  ██║     ██║   ██║██║███╗██║     │\n"
        "  │     ██║     ███████╗╚██████╔╝╚███╔███╔╝     │\n"
        "  │     ╚═╝     ╚══════╝ ╚═════╝  ╚══╝╚══╝      │\n"
        "  │                                             │\n"
        "  ╰─────────────────────────────────────────────╯\n"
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

void flow_turbo_mode(void){
    int fan_speed = PWM_TURBO;

    if (set_pwm_enable(PWM_MODE_MANUAL) == -1) {
        printf("Error enabling manual control for turbo mode\n");
        return;
    }

    if (set_fan_speed(fan_speed) == -1) {
        printf("Error activating the turbo mode\n");
        return;
    }
    printf("Turbo mode activated: Fan speed set to maximum (%d)\n", fan_speed);
}


void flow_check_status(void) {

    double frequency = 0.0;
    double temperature = 0.0;
    int fan_speed = 0;
    char fan_status[4] = "OFF";

    if (get_cpu_temperature(&temperature) != 0) {
        temperature = -1.0;
    }
    if (get_cpu_frequency(&frequency) != 0) {
        frequency = -1.0;
    }
    fan_speed = get_fan_speed(&fan_speed);
    

    if (frequency < 0 || temperature < 0) {
        printf(ORANGE "  Error: " RESET
               "Unable to read CPU metrics\n");
        return;
    }
    //Use strcpy to copy the fan status into the fan_status variable.
    if(fan_speed>0){
        strcpy(fan_status, "ON");
    }else{
        strcpy(fan_status, "OFF");
    }
    printf("\n");

    printf(ORANGE BOLD "  SYSTEM STATUS" RESET "\n");
    printf(GRAY "  ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n\n");

    printf("  " GRAY "CPU FREQUENCY" RESET "\n");
    printf("  " WHITE BOLD "%.2f GHz" RESET "\n\n", frequency);

    printf("  " GRAY "CPU TEMPERATURE" RESET "\n");
    printf("  " WHITE BOLD "%.2f °C" RESET "\n\n", temperature);


    printf("  " GRAY "FAN STATUS" RESET "\n");
    printf("  " WHITE BOLD "%s" RESET "\n\n", fan_status);

    printf(GRAY "  ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RESET "\n");
    
}



int flow_auto_mode(void)
{
    int result = set_pwm_enable(PWM_MODE_AUTO);

    if (result == 0) {
        printf("Auto mode enabled successfully.\n");
    } else {
        fprintf(stderr, "Error enabling auto mode.\n");
    }
    return 0;
}


int flow_manual_mode(int speed){
    if (speed < 0 || speed > 100) {
        fprintf(stderr, "Error: fan speed must be between 0 and 100.\n");
        return -1;
    }

    if (set_pwm_enable(PWM_MODE_MANUAL) == -1) {
        printf("Error enabling the manual control\n");
        return -1;
    }

    int pwm = (speed * 255 + 50) / 100;
    if (set_fan_speed(pwm) == -1) {
        printf("Error enabling the speed: %d%%\n", speed);
        return -1;
    }

    printf("Manual speed enabled: %d%% (PWM %d)\n", speed, pwm);
    return 0;
}



