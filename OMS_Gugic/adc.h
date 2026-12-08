#ifndef ADC_H
#define ADC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Najveca vrijednost 10-bitnog ADC-a. */
#define ADC_MAX_VALUE 1023U

/** Povratna vrijednost adc_read() za nedozvoljen kanal. */
#define ADC_INVALID   0xFFFFU

/**
 * Ukljucuje ADC: referenca AVcc (5 V), prescaler 128 (125 kHz takt ADC-a).
 * Pozvati jednom na pocetku programa.
 */
void adc_init(void);

/**
 * Obavlja jednu pretvorbu na zadanom kanalu i ceka rezultat (oko 104 us).
 * Parametar: channel - 0..7 (0 = ADC0 = PC0 = Arduino A0).
 * Povratna vrijednost: sirova vrijednost 0..1023,
 * ili ADC_INVALID ako je kanal izvan dozvoljenog raspona.
 */
uint16_t adc_read(uint8_t channel);

/**
 * Pretvara sirovu ADC vrijednost u postotak 0..100.
 * Vrijednosti vece od ADC_MAX_VALUE tretiraju se kao ADC_MAX_VALUE.
 */
uint8_t adc_to_percent(uint16_t raw);

#ifdef __cplusplus
}
#endif

#endif /* ADC_H */
