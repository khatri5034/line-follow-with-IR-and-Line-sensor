/**************************************************************
* Class:: CSC-615-01 Spring 2026
* Name:: Kiran Khatri
* Student ID:: 923750019
* Github-Name:: khatri5034
* Project:: CSC 615 - Follow the Line but Stop
*
* File:: Thread_Logic.h
*
* Description:: This header file defines the GPIO pins used for 
* the line sensor and IR obstacle sensor. It also includes the 
* shared variables that store sensor readings and the thread 
* functions that will continuously read values from the sensors.
*
**************************************************************/

#ifndef THREAD_LOGIC_H
#define THREAD_LOGIC_H

#include <pigpio.h>

// GPIO pin for line sensor (detects black or white surface)
#define LINE_PIN 17

// GPIO pin for IR obstacle sensor (detects object in front)
#define OBSTACLE_PIN 23

// Control flag to stop program safely
extern int running;

// Stores latest sensor readings
extern volatile int line_state;
extern volatile int obstacle_state;

// Thread functions to read sensors
void* line_thread(void* arg);
void* infrared_thread(void* arg);

#endif