#ifndef LIGHTING_H
#define LIGHTING_H
 
#include <stdint.h>
#include <stdbool.h>
 
#ifdef __cplusplus
extern "C" {
#endif
 
/** Stanja automata automatske rasvjete. */
typedef enum {
    LIGHTING_DISABLED,   /* automatika iskljucena, LED ugasena */
    LIGHTING_IDLE,       /* ceka pokret u mraku, LED ugasena */
    LIGHTING_ON          /* LED svijetli, odbrojava od zadnjeg pokreta */
} lighting_state_t;
 
/**
 * Ucitava postavke iz EEPROM-a (ako su ispravne, inace ostaju zadane),
 * postavlja pocetno stanje (IDLE), gasi LED i ocitava svjetlinu.
 * Prije toga moraju biti pozvani timer_init, led_init, pir_init i adc_init.
 */
void lighting_init(void);
 
/**
 * Jedan korak automata. Pozivati u svakom prolazu glavne petlje.
 * Ne blokira.
 */
void lighting_update(void);
 
/**
 * Prebacuje izmedu automatike ukljucene (IDLE) i iskljucene (DISABLED).
 * Pri iskljucivanju gasi LED.
 */
void lighting_toggle_enabled(void);
 
/**
 * Ukljucuje (true) ili iskljucuje (false) automatiku.
 * Pri iskljucivanju gasi LED. Ako je vec u trazenom stanju, nista ne radi.
 */
void lighting_set_enabled(bool enabled);
 
/** Vraca trenutno stanje automata. */
lighting_state_t lighting_get_state(void);
 
/** Vraca tekstualni naziv stanja (za ispis). Za nepoznato stanje vraca "?". */
const char *lighting_state_name(lighting_state_t state);
 
/** Vraca zadnju izmjerenu svjetlinu u postotcima (0..100). */
uint8_t lighting_get_brightness(void);
 
/** Vraca prag mraka u postotcima: svjetlina ispod praga = mrak. */
uint8_t lighting_get_dark_threshold(void);
 
/** Vraca N: koliko sekundi LED svijetli nakon zadnjeg pokreta. */
uint16_t lighting_get_off_delay_s(void);
 
/**
 * Postavlja prag mraka i sprema ga u EEPROM.
 * Parametar: percent 0..100.
 * Povratna vrijednost: true ako je prihvaceno, false ako je izvan raspona.
 */
bool lighting_set_dark_threshold(uint8_t percent);
 
/**
 * Postavlja N (sekunde do gasenja) i sprema ga u EEPROM.
 * Parametar: seconds 1..3600.
 * Povratna vrijednost: true ako je prihvaceno, false ako je izvan raspona.
 */
bool lighting_set_off_delay_s(uint16_t seconds);
 
#ifdef __cplusplus
}
#endif
 
#endif /* LIGHTING_H */
