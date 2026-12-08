#include "timer.h"
#include "led.h"
#include "pir.h"
#include "button.h"
#include "adc.h"
#include "lighting.h"
 
#define PRINT_INTERVAL_MS  1000UL
 
void setup()
{
    Serial.begin(9600);
    timer_init();
    led_init();
    pir_init();
    button_init();
    adc_init();
    lighting_init();
}
 
void loop()
{
    static uint32_t last_print = 0;
    static lighting_state_t last_state = LIGHTING_IDLE;
 
    button_update();
 
    if (button_was_pressed()) {
        lighting_toggle_enabled();
    }
 
    lighting_update();
 
    /* Debug: ispis svake promjene stanja */
    lighting_state_t current_state = lighting_get_state();
    if (current_state != last_state) {
        last_state = current_state;
        Serial.print("STANJE -> ");
        Serial.println(lighting_state_name(current_state));
    }
 
    /* Debug: periodicni ispis izmjerenih vrijednosti */
    if (timer_elapsed(last_print, PRINT_INTERVAL_MS)) {
        last_print = timer_millis();
        Serial.print("svjetlina=");
        Serial.print(lighting_get_brightness());
        Serial.print("%  prag=");
        Serial.print(lighting_get_dark_threshold());
        Serial.print("%  pokret=");
        Serial.print(pir_motion_detected() ? 1 : 0);
        Serial.print("  stanje=");
        Serial.println(lighting_state_name(lighting_get_state()));
    }
}
