/**
 * @file main.c
 * @brief 4-channel GPIO usage example for the soldered-relay component
 *
 * Drives four relays wired directly to GPIO pins, toggling each on
 * and off in turn, one second apart.
 *
 * @author Soldered Electronics
 */

#include "freertos/idf_additions.h"
#include "soldered_relay.h"

void app_main(void)
{
    // One relay_t per relay channel - each wired to its own GPIO
    // control pin. Pin numbers below are just examples; wire to
    // whichever GPIOs you've connected each relay's control input to.
    relay_t relay1, relay2, relay3, relay4;
    relay_init(&relay1, GPIO_NUM_10, true);
    relay_init(&relay2, GPIO_NUM_12, true);
    relay_init(&relay3, GPIO_NUM_11, true);
    relay_init(&relay4, GPIO_NUM_13, true);

    // Toggles each relay in turn, one second apart, so you can see
    // each channel switch independently rather than all at once.
    while (1) {
        relay_toggle(&relay1);
        vTaskDelay(pdMS_TO_TICKS(1000));

        relay_toggle(&relay2);
        vTaskDelay(pdMS_TO_TICKS(1000));

        relay_toggle(&relay3);
        vTaskDelay(pdMS_TO_TICKS(1000));

        relay_toggle(&relay4);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
