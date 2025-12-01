#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <unistd.h>
#include <stdint.h>

// Functions
int open_serial_port(const char* port_name);
int configure_serial_port(int fd);
int send_velocity(int fd, int velocity);

#endif
