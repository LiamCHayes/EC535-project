#include "motor_driver.h"
#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <termios.h>

#define UART_PORT "dev/tty04"

int open_serial_port(const char *port_name) {
    int fd = open(port_name, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening UART port for ESP32");
        exit(1);
    } else {
        fcntl(fd, F_SETFL, 0);
    }
    return fd;
}

int configure_serial_port(int fd) {
    // Get the current settings of the serial port
    struct termios options;
    tcgetattr(fd, &options);

    // Set baud rate
    cfsetispeed(&options, B115200);
    cfsetospeed(&options, B115200);

    options.c_cflag |= (CLOCAL | CREAD); // Enable receiver and set local mode
    options.c_cflag |= CS8; // Set the size to 8 bits
    options.c_cflag &= ~PARENB; // Disable parity for use with uart
    options.c_cflag &= ~CSTOPB; // Use one stop bit
    options.c_cflag &= ~CSIZE; // Clear the current size bits
    options.c_cflag &= ~CRTSCTS; // Disable hardware control flow
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Disable canonical mode
    options.c_iflag &= ~(IXON | IXOFF | IXANY | IGNPAR | ICRNL); // Disable software flow control and ignore parity errors
    options.c_cflag &= ~OPOST; // Disable output post-processing
    options.c_cc[VMIN] = 0;   // Minimum number of characters to read
    options.c_cc[VTIME] = 5;  // Time to wait for data (0.5 seconds)

    // Apply settings
    tcsetattr(fd, TCSANOW, &options);

}

int send_velocity(int fd, int velocity) {
    char buffer[32];
    int len = snprintf(buffer, sizeof(buffer), "V%d\n", velocity);

    if (len > 0) {
        int bytes_written = write(fd, buffer, len);
        if (bytes_written < 0) {
            perror("Error writing to serial port");
        }
    }
}

