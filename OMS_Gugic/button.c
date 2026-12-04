#include "button.h"
#include "timer.h"
#include <avr/io.h>

/* Tipkalo na PD3 (Arduino D3) */
#define BUTTON_DDR         DDRD
#define BUTTON_PORT        PORTD
#define BUTTON_PIN_REG     PIND
#define BUTTON_BIT         PD3
#define BUTTON_DEBOUNCE_MS 30UL

/* Interno stanje modula, vanjski kod do njega ne smije */
static bool     stable_pressed = false;  /* debouncano stanje */
static bool     last_raw       = false;  /* zadnje sirovo ocitanje */
static uint32_t last_change_ms = 0;      /* kad se sirovo ocitanje zadnji put promijenilo */
static bool     pressed_event  = false;  /* javlja novi pritisak */

/* Sirovo ocitanje: pull-up znaci da je pritisnuto = 0 na pinu */
static bool read_raw(void)
{
    return (BUTTON_PIN_REG & (1 << BUTTON_BIT)) == 0;
}

void button_init(void)
{
    BUTTON_DDR  &= ~(1 << BUTTON_BIT);  /* 0 u DDRD = ulaz */
    BUTTON_PORT |=  (1 << BUTTON_BIT);  /* 1 u PORTD na ulazu = ukljuci pull-up */

    last_raw       = read_raw();
    stable_pressed = last_raw;
    last_change_ms = timer_millis();
    pressed_event  = false;
}

void button_update(void)
{
    bool raw = read_raw();

    if (raw != last_raw) {
        /* Nesto se mijenja: zapamti i mjeri vrijeme ispocetka */
        last_raw       = raw;
        last_change_ms = timer_millis();
    } else if (raw != stable_pressed &&
               timer_elapsed(last_change_ms, BUTTON_DEBOUNCE_MS)) {
        /* Isto stanje stabilno 30 ms -> prihvati ga */
        stable_pressed = raw;
        if (stable_pressed) {
            pressed_event = true;
        }
    }
}

bool button_was_pressed(void)
{
    bool event = pressed_event;
    pressed_event = false;
    return event;
}

bool button_is_down(void)
{
    return stable_pressed;
}
