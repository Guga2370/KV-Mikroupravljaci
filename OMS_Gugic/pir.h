#ifndef PIR_H
#define PIR_H

#include <avr/io.h>
#include <stdbool.h>

/* PIR senzor na PD2 (Arduino D2). Modul sam daje 1 kad vidi pokret. */
#define PIR_DDR      DDRD
#define PIR_PORT     PORTD
#define PIR_PIN_REG  PIND
#define PIR_BIT      PD2

/** Postavlja PD2 kao ulaz bez pull-upa (modul sam vodi liniju). */
static inline void pir_init(void)
{
    PIR_DDR  &= ~(1 << PIR_BIT);   /* 0 u DDRD = ulaz */
    PIR_PORT &= ~(1 << PIR_BIT);   /* 0 u PORTD na ulazu = pull-up iskljucen */
}

/** Vraca true dok PIR javlja pokret. */
static inline bool pir_motion_detected(void)
{
    return (PIR_PIN_REG & (1 << PIR_BIT)) != 0;
}

#endif /* PIR_H */
