/**
 * @file main.c
 * @brief Qwiic (I2C) usage example for the soldered-relay component
 *
 * Drives channel 1 of a Soldered Qwiic relay board (default address
 * 0x30) over I2C, toggling it on and off once a second.
 *
 * @author Soldered Electronics
 */

#include "esp_err.h"
#include "freertos/idf_additions.h"
#include "driver/i2c_master.h"
#include "soldered_relay.h"

void app_main(void)
{
    int i2c_addr = 0x30; // Default address; change to match the board's onboard address-select DIP switches if not left at default
    int channel = 0;     // Which relay channel to drive: 0 = CH1, 1 = CH2, 2 = CH3, 8 = CH4 (board numbering, not sequential)

    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = GPIO_NUM_8, // SDA pin wired to the board's Qwiic connector
        .scl_io_num = GPIO_NUM_9, // SCL pin wired to the board's Qwiic connector
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7
    };

    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    relay_t relay;
    relay_init_qwiic(&relay, true, bus, i2c_addr, channel);

    while (1) {
        relay_toggle(&relay);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
