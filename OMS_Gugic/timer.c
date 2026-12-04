#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#define TIMER_PRESCALER   64UL
#define TIMER_TICK_HZ     1000UL
/* OCR1A = F_CPU / (prescaler * f_tick) - 1 = 16e6 / (64 * 1000) - 1 = 249 */
#define TIMER_OCR_VALUE   ((F_CPU / (TIMER_PRESCALER * TIMER_TICK_HZ)) - 1UL)

/* Dijele ga ISR i glavni program -> volatile */
static volatile uint32_t tick_ms = 0;

void timer_init(void)
{
    /* Normalni rad pinova (COM1A/COM1B = 0), WGM11:10 = 0 */
    TCCR1A = 0;

    /* WGM12 = 1 -> CTC mod (brojac se resetira kad dosegne OCR1A)
       CS11 | CS10 -> prescaler 64 */
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);

    /* Brojac na nulu, pa gornja granica */
    TCNT1  = 0;
    OCR1A  = (uint16_t)TIMER_OCR_VALUE;

    /* Dozvoli prekid na Compare Match A */
    TIMSK1 = (1 << OCIE1A);

    /* Globalno dozvoli prekide */
    sei();
}

uint32_t timer_millis(void)
{
    uint8_t sreg = SREG;   /* spremi stanje (i I-bit) */
    cli();                 /* 32-bitno citanje na 8-bitnom AVR-u nije atomarno */
    uint32_t value = tick_ms;
    SREG = sreg;           /* vrati prijasnje stanje prekida */
    return value;
}

bool timer_elapsed(uint32_t start, uint32_t interval)
{
    return (uint32_t)(timer_millis() - start) >= interval;
}

/* ISR je kratka: samo povecava brojac */
ISR(TIMER1_COMPA_vect)
{
    tick_ms++;
}
