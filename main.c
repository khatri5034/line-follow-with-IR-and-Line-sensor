/**************************************************************
* Class:: CSC-615-01 Spring 2026
* Name:: Kiran Khatri
* Student ID:: 923750019
* Github-Name:: khatri5034
* Project:: CSC 615 - Follow the Line but Stop
*
* File:: main.c
*
* Description:: This file implements the main control logic for 
* the line-following and obstacle detection system using a Raspberry
* Pi. The program initializes the pigpio library to enable GPIO
* communication and configures the pins connected to the line 
* sensor and IR obstacle sensor as inputs. It then creates two 
* separate threads, one for continuously reading the line sensor
* and the other for the obstacle sensor, allowing both sensors 
* to be monitored in parallel without blocking the main 
* execution. The main loop repeatedly checks the shared sensor 
* states updated by the threads and prints the current status 
* to the console, indicating whether the system is on the line 
* or off the line, and whether an obstacle is detected or not.
* A signal handler is also implemented to catch a SIGINT 
* (Ctrl+C) event, allowing the program to stop gracefully by 
* exiting the loop and cleaning up resources using gpioTerminate().
*
**************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <pigpio.h>
#include <signal.h>
#include "Thread_Logic.h"

// Triggered when user presses Ctrl+C (SIGINT signal).
void handle_sigint(int sig) {
    (void)sig;
    printf("\nCleaning up and exiting.\n");
    running = 0;
}

int main(void)
{
    // Initialize pigpio library (required for GPIO access).
    if (gpioInitialise() < 0) {
        printf("pigpio initialization failed\n");
        exit(1); // Exit if initialization fails
    }

    // Register signal handler for Ctrl+C (SIGINT).
    signal(SIGINT, handle_sigint);

    // Configure GPIO pins as inputs for sensors.
    gpioSetMode(LINE_PIN, PI_INPUT);
    gpioSetMode(OBSTACLE_PIN, PI_INPUT);

    pthread_t t1;
    pthread_t t2;

    // Create threads for independent sensor reading.
    // This allows continuous sensor monitoring without blocking the main loop.
    pthread_create(&t1, NULL, line_thread, NULL);
    pthread_create(&t2, NULL, infrared_thread, NULL);

    // Main loop runs until interrupted (Ctrl+C).
    while (running) {
        // Most sensors are active-low:
        // 0 = black line detected
        // 1 = white surface.
        if (line_state == 0) {
            printf("On Line | ");
        } else {
            printf("Off Line | ");
        }

        // 0 = obstacle detected
        // 1 = no obstacle.
        if (obstacle_state == 0) {
            printf("Obstacle Detected\n");
        } else {
            printf("No Obstacle\n");
        }

        // Delay to keep console output readable.
        usleep(500000); // 200ms
    }

    // Cleanup GPIO resources before exiting.
    gpioTerminate();

    return 0;
}