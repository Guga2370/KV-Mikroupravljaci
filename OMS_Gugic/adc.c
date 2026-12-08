#include "adc.h"
#include <avr/io.h>

#define ADC_CHANNEL_COUNT 8U
#define ADC_PERCENT_MAX   100UL

/* Cetiri bita MUX3:0 u ADMUX biraju kanal */
#define ADC_MUX_MASK ((1 << MUX3) | (1 << MUX2) | (1 << MUX1) | (1 << MUX0))

void adc_init(void)
{
    /* REFS1:0 = 01 -> referenca AVcc (5 V)
       ADLAR = 0   -> rezultat zdesna poravnat (10 bita u ADCH:ADCL)
       MUX3:0 = 0  -> pocetni kanal ADC0 */
    ADMUX = (1 << REFS0);

    /* ADEN = 1 -> ukljuci ADC
       ADPS2:0 = 111 -> prescaler 128: 16 MHz / 128 = 125 kHz */
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    /* Iskljuci digitalni ulazni bufer na PC0 (ADC0): manje suma,
       manja potrosnja. Pin se koristi samo kao analogni. */
    DIDR0 |= (1 << ADC0D);
}

uint16_t adc_read(uint8_t channel)
{
    if (channel >= ADC_CHANNEL_COUNT) {
        return ADC_INVALID;
    }

    /* Obrisi stari kanal, upisi novi (REFS i ADLAR ostaju netaknuti) */
    ADMUX = (uint8_t)((ADMUX & ~ADC_MUX_MASK) | channel);

    /* ADSC = 1 -> pokreni pretvorbu; hardver ga sam vrati na 0 kad zavrsi */
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC)) {
        /* pretvorba traje 13 ADC taktova = 104 us */
    }

    return ADC;   /* avr-libc cita ADCL pa ADCH */
}

uint8_t adc_to_percent(uint16_t raw)
{
    if (raw > ADC_MAX_VALUE) {
        raw = ADC_MAX_VALUE;
    }
    /* 32-bitno mnozenje: 1023 * 100 = 102300 ne stane u 16 bita */
    return (uint8_t)(((uint32_t)raw * ADC_PERCENT_MAX) / ADC_MAX_VALUE);
}
