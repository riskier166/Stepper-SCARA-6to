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

//PID DC1 help stuff
PID control;
float gains[3];
float reference=0;
int mode;

// PID Stepper help stuff 
float duty_stepper; int dir_stepper;

float measurement;float error; float u;

enum MODE{
    NOTHING = 0,
    SPEED_CONTROL,
    ANGULAR_CONTROL,
    PWM_CONTROL,
};
MODE current_mode;

// // // Motor DC1 Stuff
//HBridge Stuff
uint8_t PWM_PIN[2] = {32, 33};uint8_t PWMCH[2] = {0, 1}; //PWM Channels
HBridge MOTOR_PWM; //HBridge class instance
//Quadrature Encoder Stuff
QuadratureEncoder encoder;
uint8_t EncIN[] = {18, 19}; const float degrees_per_edge = 0.36437;


// // // Stepper Base Stuff
SimplePWM Step1;
SimpleGPIO Dir;
const uint8_t step_pin1 = 21, dir_pin = 19,step1_channel = 2;
TimerConfig stepper1_config{
    .timer = LEDC_TIMER_0,
    .frequency = 400, // 400Hz
    .bit_resolution = LEDC_TIMER_10_BIT,
    .mode = LEDC_HIGH_SPEED_MODE};
/// Base Servo Stepper
SimpleGPIO StepperISR1;
uint8_t stepper_isr_pin1 = 36;
int step_count1=0,step1,angle_base;


// while Timer Stuff
SimpleTimer timer;
bool flag = false;
uint64_t dt_us = 10000; // 10 ms = 10000 us

//UART Stuff
SimpleUART uart(115200); //UART class
char buffer[30];int message_length;

#endif // __DEFINITIONS_H__