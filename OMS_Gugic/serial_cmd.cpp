#include "serial_cmd.h"
#include <Arduino.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "lighting.h"
#include "pir.h"
#include "timer.h"

#define SERIAL_BAUD_RATE   9600UL
#define LINE_BUFFER_SIZE   24
#define DEBUG_INTERVAL_MS  5000UL
#define NUMBER_BASE        10

/* Sve naredbe koje sustav zna (i dvije greske pri citanju) */
typedef enum {
    CMD_STATUS,
    CMD_AUTO_ON,
    CMD_AUTO_OFF,
    CMD_SET_N,
    CMD_SET_THR,
    CMD_BAD_NUMBER,
    CMD_UNKNOWN
} command_t;

static const char TEXT_STATUS[]    = "STATUS?";
static const char TEXT_AUTO_ON[]   = "AUTO ON";
static const char TEXT_AUTO_OFF[]  = "AUTO OFF";
static const char PREFIX_SET_N[]   = "SET N ";
static const char PREFIX_SET_THR[] = "SET THR ";

/* Spremnik za jednu naredbu: fiksna velicina, bez dinamicke memorije */
static char    line[LINE_BUFFER_SIZE];
static uint8_t length   = 0;
static bool    overflow = false;

/* Stanje debug ispisa */
static uint32_t         last_debug_ms = 0;
static lighting_state_t last_state    = LIGHTING_IDLE;

static void print_status(void)
{
    Serial.print(F("svjetlina="));
    Serial.print(lighting_get_brightness());
    Serial.print(F("%  prag="));
    Serial.print(lighting_get_dark_threshold());
    Serial.print(F("%  N="));
    Serial.print(lighting_get_off_delay_s());
    Serial.print(F("s  pokret="));
    Serial.print(pir_motion_detected() ? 1 : 0);
    Serial.print(F("  stanje="));
    Serial.println(lighting_state_name(lighting_get_state()));
}

/* Pretvara tekst u broj; true samo ako je cijeli tekst broj */
static bool parse_number(const char *text, long *value)
{
    char *end;

    if (*text == '\0') {
        return false;
    }
    *value = strtol(text, &end, NUMBER_BASE);
    return *end == '\0';
}

static command_t parse_command(const char *text, long *value)
{
    if (strcmp(text, TEXT_STATUS) == 0) {
        return CMD_STATUS;
    }
    if (strcmp(text, TEXT_AUTO_ON) == 0) {
        return CMD_AUTO_ON;
    }
    if (strcmp(text, TEXT_AUTO_OFF) == 0) {
        return CMD_AUTO_OFF;
    }
    if (strncmp(text, PREFIX_SET_N, sizeof(PREFIX_SET_N) - 1) == 0) {
        return parse_number(text + sizeof(PREFIX_SET_N) - 1, value)
                   ? CMD_SET_N : CMD_BAD_NUMBER;
    }
    if (strncmp(text, PREFIX_SET_THR, sizeof(PREFIX_SET_THR) - 1) == 0) {
        return parse_number(text + sizeof(PREFIX_SET_THR) - 1, value)
                   ? CMD_SET_THR : CMD_BAD_NUMBER;
    }
    return CMD_UNKNOWN;
}

static void process_line(const char *text)
{
    long value = 0;

    switch (parse_command(text, &value)) {
    case CMD_STATUS:
        print_status();
        break;

    case CMD_AUTO_ON:
        lighting_set_enabled(true);
        Serial.println(F("OK"));
        break;

    case CMD_AUTO_OFF:
        lighting_set_enabled(false);
        Serial.println(F("OK"));
        break;

    case CMD_SET_N:
        if (value >= 0 && value <= UINT16_MAX &&
            lighting_set_off_delay_s((uint16_t)value)) {
            Serial.println(F("OK"));
        } else {
            Serial.println(F("ERR: N must be 1-3600"));
        }
        break;

    case CMD_SET_THR:
        if (value >= 0 && value <= UINT8_MAX &&
            lighting_set_dark_threshold((uint8_t)value)) {
            Serial.println(F("OK"));
        } else {
            Serial.println(F("ERR: THR must be 0-100"));
        }
        break;

    case CMD_BAD_NUMBER:
        Serial.println(F("ERR: invalid number"));
        break;

    case CMD_UNKNOWN:
    default:
        Serial.println(F("ERR: unknown command"));
        break;
    }
}

void serial_cmd_init(void)
{
    Serial.begin(SERIAL_BAUD_RATE);
}

void serial_cmd_update(void)
{
    while (Serial.available() > 0) {
        char c = (char)Serial.read();

        if (c == '\r' || c == '\n') {
            if (overflow) {
                Serial.println(F("ERR: line too long"));
            } else if (length > 0) {
                line[length] = '\0';
                process_line(line);
            }
            length   = 0;
            overflow = false;
        } else if (length < LINE_BUFFER_SIZE - 1) {
            line[length++] = (char)toupper((unsigned char)c);
        } else {
            overflow = true;   /* preduga naredba: odbaci do kraja retka */
        }
    }
}

void serial_cmd_debug_update(void)
{
    lighting_state_t current = lighting_get_state();

    if (current != last_state) {
        last_state = current;
        Serial.print(F("STANJE -> "));
        Serial.println(lighting_state_name(current));
    }

    if (timer_elapsed(last_debug_ms, DEBUG_INTERVAL_MS)) {
        last_debug_ms = timer_millis();
        print_status();
    }
}
