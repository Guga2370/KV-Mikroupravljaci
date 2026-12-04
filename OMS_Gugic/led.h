#ifndef LED_H
#define LED_H

#include <avr/io.h>
#include <stdbool.h>

/* Bijela LED na PB1 (Arduino D9) */
#define LED_DDR      DDRB
#define LED_PORT     PORTB
#define LED_PIN_REG  PINB
#define LED_BIT      PB1

/** Postavlja PB1 kao izlaz i gasi LED. */
static inline void led_init(void)
{
    LED_DDR  |=  (1 << LED_BIT);   /* 1 u DDRB = izlaz */
    LED_PORT &= ~(1 << LED_BIT);   /* pocetno stanje: ugasena */
}

/** Pali LED. */
static inline void led_on(void)  { LED_PORT |=  (1 << LED_BIT); }

/** Gasi LED. */
static inline void led_off(void) { LED_PORT &= ~(1 << LED_BIT); }

/** Mijenja stanje LED-a. */
static inline void led_toggle(void) { LED_PORT ^= (1 << LED_BIT); }

/** Vraca true ako LED svijetli (cita se PORTB, tj. ono sto smo zadali). */
static inline bool led_is_on(void) { return (LED_PORT & (1 << LED_BIT)) != 0; }

#endif /* LED_H */
