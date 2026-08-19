/**
 * @file main.c
 * @brief Basic GPIO usage example for the soldered-relay component
 *
 * Drives a single relay wired directly to a GPIO pin, toggling it
 * on and off once a second.
 *
 * @author Soldered Electronics
 */

#include "freertos/idf_additions.h"
#include "soldered_relay.h"

void app_main(void)
{
    relay_t relay;
    // GPIO_NUM_12: wire to the relay module's control input pin.
    // active_high = true: pin driven HIGH energizes the relay. Most
    // relay modules energize on HIGH, but some (active-low modules)
    // energize on LOW instead - set false if the relay behaves
    // inverted from what you expect.
    relay_init(&relay, GPIO_NUM_12, true);

    while (1) {
        relay_toggle(&relay);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
