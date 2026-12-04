#include "timer.h"

void setup()
{
    Serial.begin(9600);
    timer_init();
}

void loop()
{
    static uint32_t lastPrint = 0;

    if (timer_elapsed(lastPrint, 1000)) {
        lastPrint = timer_millis();
        Serial.println(lastPrint);   /* treba ispisivati ~1000, 2000, 3000... */
    }
}
