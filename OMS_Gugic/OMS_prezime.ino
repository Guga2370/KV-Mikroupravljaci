#include "timer.h"
#include "led.h"
#include "pir.h"
#include "button.h"
#include "adc.h"
#include "lighting.h"
#include "serial_cmd.h"
 
void setup()
{
    serial_cmd_init();
    timer_init();
    led_init();
    pir_init();
    button_init();
    adc_init();
    lighting_init();
}
 
void loop()
{
    button_update();
 
    if (button_was_pressed()) {
        lighting_toggle_enabled();
    }
 
    lighting_update();
    serial_cmd_update();
    serial_cmd_debug_update();
}
