/**
 * @file soldered-relay.c
 * @brief Implementation for the soldered-relay component
 * @author Soldered Electronics
 */

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include <stdint.h>
#include "soldered_relay.h"

static const char *TAG = "Relay";

static bool relay_level_for(const relay_t *relay, bool want_on)
{
    return want_on == relay->active_high;
}

void relay_init(relay_t *relay, gpio_num_t gpio_pin, bool active_high)
{
    relay->gpio_pin = gpio_pin;
    relay->active_high = active_high;
    relay->state = false;
    relay->backend = RELAY_BACKEND_GPIO;

    gpio_set_direction(relay->gpio_pin, GPIO_MODE_OUTPUT);
    gpio_set_level(relay->gpio_pin, relay_level_for(relay, false));

    ESP_LOGI(TAG, "Relay successfully initialized!");
}

void relay_init_qwiic(relay_t *relay, bool active_high, i2c_master_bus_handle_t bus, uint8_t i2c_addr, uint8_t channel)
{
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = i2c_addr,
        .scl_speed_hz = 100000,
    };

    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev_cfg, &relay->dev));

    relay->channel = channel;
    relay->state = false;
    relay->backend = RELAY_BACKEND_QWIIC;
    relay->active_high = active_high;

    ESP_LOGI(TAG, "Relay successfully initialized!");
}

void relay_on(relay_t *relay)
{
    relay->state = true;

    if (relay->backend == RELAY_BACKEND_GPIO) {
        gpio_set_level(relay->gpio_pin, relay_level_for(relay, true));
    } else {
        uint8_t data[2] = {relay->channel, relay_level_for(relay, true)};
        i2c_master_transmit(relay->dev, data, 2, -1);
    }

    ESP_LOGI(TAG, "Relay turned on.");
}

void relay_off(relay_t *relay)
{
    relay->state = false;

    if (relay->backend == RELAY_BACKEND_GPIO) {
        gpio_set_level(relay->gpio_pin, relay_level_for(relay, false));
    } else {
        uint8_t data[2] = {relay->channel, relay_level_for(relay, false)};
        i2c_master_transmit(relay->dev, data, 2, -1);
    }

    ESP_LOGI(TAG, "Relay turned off.");
}

void relay_toggle(relay_t *relay)
{
    if (relay->state) {
        relay_off(relay);
    } else {
        relay_on(relay);
    }
}

bool relay_get_state(relay_t *relay)
{
    return relay->state;
}
