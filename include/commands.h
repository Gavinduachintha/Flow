#ifndef COMMANDS_H
#define COMMANDS_H

void flow_help();
void flow_check_status();
int flow_manual_mode(int speed);
int flow_auto_mode();
int flow_get_fan_speed();
int flow_set_fan_speed(int speed);
int flow_get_temperature();
void flow_turbo_mode();
void flow_about(void);

#endif // COMMANDS_H
