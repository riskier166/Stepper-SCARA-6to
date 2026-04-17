#include "definitions.h"

extern "C" void app_main()
{
    esp_task_wdt_deinit();
    prev = esp_timer_get_time();

    // Setup Up stepper
    Step1.setup(step_pin1, step1_channel, &stepper1_config);
    Dir.setup(dir_pin, GPO);


    static int index = 0; // posición actual en el buffer

    while (1)
    {
        current = esp_timer_get_time();

        if (current - prev >= dt_us)
        {
            prev = current;

            // Leer datos disponibles del UART2
            while (uart2.available())
            {
                char c;
                uart2.read(&c, 1);

                if (c == '\n')  // fin del mensaje completo
                {
                    message[index] = '\0';
                    sscanf(message, "%f,%d\n", &velocity, &dir_stepper);

                    Step1.setDuty(velocity);
                    Dir.set(dir_stepper);

                    index = 0; // reinicia buffer
                }
                else if (index < sizeof(message) - 1)
                {
                    message[index++] = c;
                }
                else
                {
                    // overflow del buffer, reiniciar por seguridad
                    index = 0;
                }
            }
        }
    }
}