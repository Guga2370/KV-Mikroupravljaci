#include "lighting.h"
#include "adc.h"
#include "led.h"
#include "pir.h"
#include "timer.h"

#define LIGHT_ADC_CHANNEL               0
#define SAMPLE_INTERVAL_MS              100UL
#define MS_PER_SECOND                   1000UL
#define PERCENT_MAX                     100U
#define DEFAULT_DARK_THRESHOLD_PERCENT  40U
#define DEFAULT_OFF_DELAY_S             10U
#define MIN_OFF_DELAY_S                 1U
#define MAX_OFF_DELAY_S                 3600U

/* Interno stanje modula */
static lighting_state_t state                 = LIGHTING_IDLE;
static uint8_t          brightness_percent    = 0;
static uint8_t          dark_threshold_percent = DEFAULT_DARK_THRESHOLD_PERCENT;
static uint16_t         off_delay_s           = DEFAULT_OFF_DELAY_S;
static uint32_t         last_sample_ms        = 0;
static uint32_t         last_motion_ms        = 0;

static void read_brightness(void)
{
    brightness_percent = adc_to_percent(adc_read(LIGHT_ADC_CHANNEL));
    last_sample_ms = timer_millis();
}

static bool is_dark(void)
{
    return brightness_percent < dark_threshold_percent;
}

void lighting_init(void)
{
    led_off();
    state = LIGHTING_IDLE;
    read_brightness();
}

void lighting_update(void)
{
    bool motion;

    if (timer_elapsed(last_sample_ms, SAMPLE_INTERVAL_MS)) {
        read_brightness();
    }

    motion = pir_motion_detected();

    switch (state) {
    case LIGHTING_IDLE:
        /* Mrak se provjerava samo ovdje, pri paljenju. Dok LED svijetli,
           senzor ne smije utjecati na gasenje. */
        if (motion && is_dark()) {
            led_on();
            last_motion_ms = timer_millis();
            state = LIGHTING_ON;
        }
        break;

    case LIGHTING_ON:
        if (motion) {
            last_motion_ms = timer_millis();
        } else if (timer_elapsed(last_motion_ms,
                                 (uint32_t)off_delay_s * MS_PER_SECOND)) {
            led_off();
            state = LIGHTING_IDLE;
        }
        break;

    case LIGHTING_DISABLED:
    default:
        break;
    }
}

void lighting_toggle_enabled(void)
{
    if (state == LIGHTING_DISABLED) {
        state = LIGHTING_IDLE;
    } else {
        led_off();
        state = LIGHTING_DISABLED;
    }
}

lighting_state_t lighting_get_state(void)
{
    return state;
}

const char *lighting_state_name(lighting_state_t s)
{
    switch (s) {
    case LIGHTING_DISABLED: return "DISABLED";
    case LIGHTING_IDLE:     return "IDLE";
    case LIGHTING_ON:       return "ON";
    default:                return "?";
    }
}

uint8_t lighting_get_brightness(void)
{
    return brightness_percent;
}

uint8_t lighting_get_dark_threshold(void)
{
    return dark_threshold_percent;
}

uint16_t lighting_get_off_delay_s(void)
{
    return off_delay_s;
}

bool lighting_set_dark_threshold(uint8_t percent)
{
    if (percent > PERCENT_MAX) {
        return false;
    }
    dark_threshold_percent = percent;
    return true;
}

bool lighting_set_off_delay_s(uint16_t seconds)
{
    if (seconds < MIN_OFF_DELAY_S || seconds > MAX_OFF_DELAY_S) {
        return false;
    }
    off_delay_s = seconds;
    return true;
}
