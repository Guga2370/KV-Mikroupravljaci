#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Konfigurira Timer1 u CTC modu na prekid svake 1 ms
 * i globalno ukljucuje prekide (sei).
 * Pozvati jednom, na pocetku programa.
 */
void timer_init(void);

/**
 * Vraca broj milisekundi od poziva timer_init().
 * Citanje je zasticeno od prekida (atomarno).
 * Povratna vrijednost: ms u uint32_t (overflow nakon ~49 dana).
 */
uint32_t timer_millis(void);

/**
 * Provjerava je li od trenutka 'start' proslo barem 'interval' ms.
 * Radi ispravno i kod overflowa brojaca.
 * Parametri: start - vrijeme iz timer_millis(), interval - ms.
 * Povratna vrijednost: true ako je interval istekao.
 */
bool timer_elapsed(uint32_t start, uint32_t interval);

#ifdef __cplusplus
}
#endif

#endif /* TIMER_H */
