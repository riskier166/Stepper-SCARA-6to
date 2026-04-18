#include <definitions.h>

static void IRAM_ATTR timerISR(void *arg);
void setup();

// Servo Stepper Functions
void IRAM_ATTR handler(void *arg);
int setangle(int desired_angle);

extern "C" void app_main()
{
    setup();
    while (1)
    {
        if (timer.interruptAvailable())
        {
            //setangle(angle);
            Step1.setDuty(angle);

            Step2.setDuty(on_off_2);
            Dir2.set(direction2);

            if (down_LS.get() != 1 && direction2 == 0) Step2.setDuty(0);
            else if (up_LS.get() != 1 && direction2 == 1) Step2.setDuty(0);
            else Step2.setDuty(on_off_2);

            message_length = uart.available();
            if (message_length)
            {
                uart.read(buffer, message_length); // Echo back
                sscanf(buffer, "%d,%d,%d\n",&direction2,&on_off_2,&angle); // Angulo referencia stepper
            }
            // printf("Angle: %f, Speed: %f\n",angle, speed);
        }
    }
}

static void IRAM_ATTR timerISR(void *arg)
{
    timer.setInterrupt();
}

void IRAM_ATTR handler(void *arg)
{
    step_count++;
}

void setup()
{
    esp_task_wdt_deinit();

    // Timer init
    timer.setup(timerISR, "MainTimer");
    timer.startPeriodic(dt_us);

    // Cadera stepper
    Step1.setup(step_pin1, step1_channel, &stepper1_config);
    Dir1.setup(dir_pin1, GPO);
    // ServoStepper
    StepperISR1.setup(stepper_isr_pin1, GPI);
    StepperISR1.addInterrupt(GPIO_INTR_POSEDGE, handler);

    // UP-DOWN stepper
    Step2.setup(step_pin2, step2_channel, &stepper2_config);
    Dir2.setup(dir_pin2, GPO);
    // Limit switches init 
    down_LS.setup(DOWN_PIN,GPI); up_LS.setup(UP_PIN,GPI);
}

int setangle(int desired_angle)
{
    int direction = 0;
    if (desired_angle > 0)
        direction = 1;
    else if (desired_angle < 0)
        direction = 0, desired_angle = -desired_angle;
    Dir1.set(direction);
    step = (desired_angle / 360.0) * 200; // 1.8 degrees per step
    Step1.setDuty(90);
    if (step_count >= step)
    {
        Step1.setDuty(0);
        step_count = 0;
        step = 0;
        angle = 0;
    }
    return 0;
}