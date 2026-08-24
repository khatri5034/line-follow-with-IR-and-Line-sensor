/**************************************************************
* Class:: CSC-615-01 Spring 2026
* Name:: Kiran Khatri
* Student ID:: 923750019
* Github-Name:: khatri5034
* Project:: CSC 615 - Follow the Line but Stop
*
* File:: Thread_Logic.c
*
* Description:: This file implements the threaded logic for 
* continuously reading the line sensor and IR obstacle sensor 
* using GPIO on the Raspberry Pi.Two separate thread functions 
* are defined, each for reading the sensor and storing the state 
* in a shared global variable. The threads run in parallel and
* repeatedly read digital input values using gpioRead(), storing the
* latest sensor states in shared global variables. 
**************************************************************/

#include "Thread_Logic.h"
#include <unistd.h>
#include <pigpio.h>

// Shared sensor states used by main() to print the latest readings.
volatile int line_state = 0;
volatile int obstacle_state = 0;

// Controls thread execution (stopped via SIGINT in main.c)
int running = 1;

// Thread for line sensor
void* line_thread(void* arg)
{
    // Continuously read the line sensor and store the state in the shared global variable
    while (running)
    {
        line_state = gpioRead(LINE_PIN);
        usleep(10000); // 10ms delay to keep smooth reading
    }

    return NULL;
}

// Thread for IR obstacle sensor
void* infrared_thread(void* arg)
{
    // Continuously read the obstacle sensor and store the state in the shared global variable
    while (running)
    {
        obstacle_state = gpioRead(OBSTACLE_PIN);
        usleep(10000); // 10ms delay to keep smooth reading
    }

    return NULL;
}