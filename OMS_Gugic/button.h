#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Postavlja PD3 kao ulaz s internim pull-upom.
 * Tipkalo se spaja izmedu PD3 i mase (pritisnuto = logicka 0 na pinu).
 * Zahtijeva da je prije toga pozvan timer_init().
 */
void button_init(void);

/**
 * Obraduje stanje tipkala (debouncing). Pozivati u svakom prolazu
 * glavne petlje.
 */
void button_update(void);

/**
 * Vraca true tocno jednom po pritisku tipkala (događaj se nakon citanja brise).
 */
bool button_was_pressed(void);

/**
 * Vraca true dok je tipkalo (stabilno) pritisnuto.
 */
bool button_is_down(void);

#ifdef __cplusplus
}
#endif

#endif /* BUTTON_H */
