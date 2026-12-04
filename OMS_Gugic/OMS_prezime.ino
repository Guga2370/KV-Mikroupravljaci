#include "timer.h"
#include "led.h"
#include "button.h"

void setup()
{
    Serial.begin(9600);
    timer_init();
    led_init();
    button_init();
}

void loop()
{
    button_update();

    if (button_was_pressed()) {
        led_toggle();
        Serial.println(led_is_on() ? "LED ON" : "LED OFF");
    }
}
