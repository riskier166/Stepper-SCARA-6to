#ifndef __DEFINITIONS_H__
#define __DEFINITIONS_H__

#include <stdio.h>
#include <SimpleADC.h>
#include <SimpleTimer.h>
#include <SimpleUART.h>
#include <HBridge.h>
#include <QuadratureEncoder.h>
#include <esp_task_wdt.h> //Watch Dog 
#include <PID.h>
#include <SimpleGPIO.h>
#include <AS5600.h>
#include <SimpleI2C.h>

// PID Stepper help stuff 
float duty_stepper; int dir_stepper;
float measurement;float error; float u;

// // // Stepper Cadera Stuff
SimplePWM Step1;
SimpleGPIO Dir1;
const uint8_t step_pin1 = 18, dir_pin1 = 19,step1_channel = 0;
TimerConfig stepper1_config{
    .timer = LEDC_TIMER_1,
    .frequency = 400, // 400Hz
    .bit_resolution = LEDC_TIMER_10_BIT,
    .mode = LEDC_HIGH_SPEED_MODE};
/// Base Servo Stepper
SimpleGPIO StepperISR1;
uint8_t stepper_isr_pin1 = 35;
int step_count1=0,step1,angle_base;
// Servo-Stepper stuff
int direccion,step, angle, step_count = 0;

// UP-DOWN Stepper stuff
SimplePWM Step2;
SimpleGPIO Dir2;
const uint8_t step_pin2 = 33, dir_pin2 = 32,step2_channel = 1;
TimerConfig stepper2_config{
    .timer = LEDC_TIMER_0,
    .frequency = 1000, // 400Hz
    .bit_resolution = LEDC_TIMER_10_BIT,
    .mode = LEDC_HIGH_SPEED_MODE};
// Help vars
int frequency = 1000, direction2, on_off_2; 
// Limit switches stuff
SimpleGPIO down_LS, up_LS;
int8_t DOWN_PIN = 35, UP_PIN = 34;

// while Timer Stuff
SimpleTimer timer;
bool flag = false;
uint64_t dt_us = 10000; // 10 ms = 10000 us

//UART Stuff
SimpleUART uart(115200); //UART class
char buffer[30];int message_length;

#endif // __DEFINITIONS_H__