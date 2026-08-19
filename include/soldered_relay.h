/**
 * @file soldered-relay.h
 * @brief Public API for the soldered-relay component
 * @author Soldered Electronics
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "stdbool.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"

/**
 * @brief Which physical interface a relay_t is driven through
 */
typedef enum {
    RELAY_BACKEND_GPIO,   /**< Relay wired directly to a GPIO pin */
    RELAY_BACKEND_QWIIC   /**< Relay on a Soldered Qwiic relay board, driven over I2C */
} backend_t;

/**
 * @brief Handle for a single relay
 *
 * One instance controls one relay channel, either on one GPIO pin or
 * one channel of a Qwiic relay board. For boards with more than one
 * relay, create one relay_t per channel.
 */
typedef struct {
    gpio_num_t gpio_pin;  /**< GPIO pin driving the relay's control input. Only used when backend == RELAY_BACKEND_GPIO */
    bool active_high;     /**< true if energizing the relay means HIGH (GPIO) or byte value 1 (Qwiic), false if LOW/0 does */
    bool state;           /**< Last commanded logical state: true = on, false = off */
    i2c_master_dev_handle_t dev;  /**< I2C device handle. Only used when backend == RELAY_BACKEND_QWIIC */
    backend_t backend;             /**< Which interface this relay is driven through */
    uint8_t channel;               /**< Channel byte sent to the Qwiic relay board. Only used when backend == RELAY_BACKEND_QWIIC */
} relay_t;

/**
 * @brief Initialize a relay handle and its GPIO pin
 *
 * Configures gpio_pin as an output and immediately drives it to the
 * "off" level so the relay does not glitch on before the first
 * relay_on()/relay_off() call. Must be called once per relay_t before
 * any other relay_* function is used on it.
 *
 * @param[out] relay Relay handle to initialize
 * @param[in] gpio_pin GPIO pin connected to the relay's control input
 * @param[in] active_high true if the relay energizes when the pin is
 *                         driven HIGH, false if it energizes on LOW
 */
void relay_init(relay_t *relay, gpio_num_t gpio_pin, bool active_high);

/**
 * @brief Initialize a relay handle backed by a Soldered Qwiic relay board
 *
 * Registers the relay as a device on an already-initialized I2C master
 * bus. Does not drive the relay off on init; the board's own power-on
 * state applies until the first relay_on()/relay_off() call. Must be
 * called once per relay_t before any other relay_* function is used
 * on it.
 *
 * @param[out] relay Relay handle to initialize
 * @param[in] active_high true if energizing the relay corresponds to
 *                         sending byte value 1, false if 0
 * @param[in] bus I2C master bus handle the relay board is connected to,
 *                previously created with i2c_new_master_bus()
 * @param[in] i2c_addr 7-bit I2C address of the relay board (default 0x30,
 *                      switch-selectable on the board)
 * @param[in] channel Channel byte for the relay board's onboard MCU
 *                     (e.g. 0 for channel 1, 1 for channel 2, ...)
 */
void relay_init_qwiic(relay_t *relay, bool active_high, i2c_master_bus_handle_t bus, uint8_t i2c_addr, uint8_t channel);

/**
 * @brief Energize the relay
 *
 * @param[in,out] relay Relay handle, previously initialized with relay_init() or relay_init_qwiic()
 */
void relay_on(relay_t *relay);

/**
 * @brief De-energize the relay
 *
 * @param[in,out] relay Relay handle, previously initialized with relay_init() or relay_init_qwiic()
 */
void relay_off(relay_t *relay);

/**
 * @brief Flip the relay to the opposite of its current commanded state
 *
 * @param[in,out] relay Relay handle, previously initialized with relay_init() or relay_init_qwiic()
 */
void relay_toggle(relay_t *relay);

/**
 * @brief Get the relay's last commanded logical state
 *
 * @param[in] relay Relay handle, previously initialized with relay_init() or relay_init_qwiic()
 *
 * @return true if the relay was last commanded on, false if off
 */
bool relay_get_state(relay_t *relay);

#ifdef __cplusplus
}
#endif
