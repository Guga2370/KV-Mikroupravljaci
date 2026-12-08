#ifndef SERIAL_CMD_H
#define SERIAL_CMD_H

/*
 * Serijska komunikacija: upravljanje naredbama i debug ispis.
 * Brzina 9600 baud, naredba zavrsava novim redom (Enter).
 * Naredbe: STATUS?, AUTO ON, AUTO OFF, SET N <sekunde>, SET THR <postotak>
 * Velika/mala slova nisu bitna.
 */

/** Pokrece Serial na 9600 baud. Pozvati jednom na pocetku. */
void serial_cmd_init(void);

/**
 * Cita primljene znakove i izvrsava potpune naredbe.
 * Ne blokira. Pozivati u svakom prolazu glavne petlje.
 */
void serial_cmd_update(void);

/**
 * Debug: ispisuje svaku promjenu stanja i povremeno izmjerene vrijednosti.
 * Pozivati u svakom prolazu glavne petlje.
 */
void serial_cmd_debug_update(void);

#endif /* SERIAL_CMD_H */
