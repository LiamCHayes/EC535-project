#include <imu_driver.h>
#include <encoder_driver.h>

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

#define I2C_BUS_FILE "/dev/i2c-2"
#define ENCODER_ANALOG_PIN 0

// System control global variables
// TODO IMU constants?
// TODO PID constants
// TODO Motor control parameters?
// TODO Time step variables

// Sensors and motor global variables
// TODO GPIO pin numbers
int imu_file_handle;
FILE *encoder_file_handle;

// Robot state global variables
int initialized = 0;
enum RobotState {
    VERTICAL,
    RECOVERABLE,
    UNRECOVERABLE
};

// Setup
int system_init() {
    // IMU
    if ((imu_file_handle = open(I2C_BUS_FILE, O_RDWR)) < 0) {
        perror("Failed to open the i2c bus");
        return 1;
    }

    int success = imu_init(imu_file_handle);
    if (success != 0) {
        perror("Could not initialize IMU device");
        return 1;
    }

    // Set up encoder
    const char *adc_path = "/sys/bus/iio/devices/iio:device0/in_voltage";
    FILE *fp;
    char file_path[100];
    sprintf(file_path, "%s%d_raw", adc_path, ENCODER_ANALOG_PIN);

    encoder_file_handle = fopen(file_path, "r");
    if (fp == NULL) {
        perror("Error opening file\n");
        return 1;
    }

    // TODO Set up GPIO pins
    // TODO Set up motor
    // TODO check the state of the pendulum and initialize the RobotState enum

    initialized = 1;
    return 0;
}

int main() {
    int success = system_init();
    if (success != 0) {
        perror("Failed to initialize the system");
        exit(1);
    }

    // Main control loop
    // TODO Change to while and execute every [timestep] ms
    for (int i=0; i<10000; i++) {
        // TODO set current time

        // Read from sensors
        imu_data_t imu_data = imu_read(imu_file_handle);
        double encoder_postion = get_encoder_rot(encoder_file_handle);

        // TODO Calculate robot angle
        // TODO Check if the robot is veritcal, recoverable, or unrecoverable
        // TODO low pass filter the gyroscope reading to avoid large outliers
        // TODO if vertical/recoverable and initialized, calculate target velocity and apply
        // TODO else turn off and reset
        // TODO set previous time as current time

        // printf("Gyroscope X: %.03f, Y: %.03f, Z: %.03f\n", imu_data.gyro_x, imu_data.gyro_y, imu_data.gyro_z);
        printf("Encoder: %.03f\n", encoder_postion);
    }

    return 0;
}
