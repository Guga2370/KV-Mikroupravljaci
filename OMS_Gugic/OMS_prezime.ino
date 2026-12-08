#include "timer.h"
#include "led.h"
#include "button.h"
#include "adc.h"

#define LIGHT_ADC_CHANNEL  0
#define PRINT_INTERVAL_MS  500UL

void setup()
{
    Serial.begin(9600);
    timer_init();
    led_init();
    button_init();
    adc_init();
}

void loop()
{
    static uint32_t last_print = 0;

    button_update();

    if (button_was_pressed()) {
        led_toggle();
        Serial.println(led_is_on() ? "LED ON" : "LED OFF");
    }

    if (timer_elapsed(last_print, PRINT_INTERVAL_MS)) {
        last_print = timer_millis();
        uint16_t raw = adc_read(LIGHT_ADC_CHANNEL);
        Serial.print("ADC=");
        Serial.print(raw);
        Serial.print("  svjetlina=");
        Serial.print(adc_to_percent(raw));
        Serial.println("%");
    }
}
