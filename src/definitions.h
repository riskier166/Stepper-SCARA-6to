#include <stdio.h>
#include <SimpleADC.h>
#include <SimpleTimer.h>
#include <SimpleUART.h>
#include <HBridge.h>
#include <QuadratureEncoder.h>
#include <esp_task_wdt.h> //Watch Dog 
#include <PID.h>
#include <SimpleGPIO.h>
#include <string.h>


#define RX 17
#define TX 16

uint64_t current = 0, prev = 0, dt_us = 1000;
SimpleUART uart(115200);
SimpleUART uart2(9600, UART_NUM_2, TX, RX);
float velocity = 0;
int dir_stepper = 0;

uint8_t message_length, message_length2;

char message[128];
char response[128];

// // // Stepper Base Stuff
SimplePWM Step1;
SimpleGPIO Dir;
const uint8_t step_pin1 = 18, dir_pin = 19,step1_channel = 0;
TimerConfig stepper1_config{
    .timer = LEDC_TIMER_0,
    .frequency = 400, // 400Hz
    .bit_resolution = LEDC_TIMER_10_BIT,
    .mode = LEDC_HIGH_SPEED_MODE};
/// Base Servo Stepper
SimpleGPIO StepperISR1;
uint8_t stepper_isr_pin1 = 36;
int step_count1=0,step1,angle_base;


TimerConfig motorTimer{
    .timer = LEDC_TIMER_1,
    .frequency = 20000,
    .bit_resolution = LEDC_TIMER_10_BIT,
    .mode = LEDC_LOW_SPEED_MODE};