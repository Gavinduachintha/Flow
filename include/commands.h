#ifndef COMMANDS_H
#define COMMANDS_H

static void flow_help();
static int flow_init();
static int flow_check_status();
static int flow_manual_mode();
static int flow_auto_mode();
static int flow_get_fan_speed();
static int flow_set_fan_speed(int speed);
static int flow_get_temperature();

#endif // COMMANDS_H
