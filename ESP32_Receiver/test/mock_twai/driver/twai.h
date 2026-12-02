/*
 * Mock driver/twai.h for host-side gcc unit testing of ESP32 TWAI AUTOSAR Driver.
 * Note: On real ESP32 ESP-IDF builds, ESP-IDF's native <driver/twai.h> is used.
 */
#ifndef MOCK_DRIVER_TWAI_H
#define MOCK_DRIVER_TWAI_H

#include <stdint.h>
#include <stdbool.h>

typedef int esp_err_t;
#define ESP_OK              (0)
#define ESP_FAIL            (-1)
#define ESP_ERR_INVALID_ARG (0x102)
#define ESP_ERR_INVALID_STATE (0x103)

typedef int gpio_num_t;
#define GPIO_NUM_21 ((gpio_num_t)21)
#define GPIO_NUM_22 ((gpio_num_t)22)

typedef enum {
    TWAI_MODE_NORMAL = 0,
    TWAI_MODE_NO_ACK,
    TWAI_MODE_LISTEN_ONLY
} twai_mode_t;

typedef enum {
    TWAI_STATE_STOPPED = 0,
    TWAI_STATE_RUNNING,
    TWAI_STATE_BUS_OFF,
    TWAI_STATE_RECOVERING
} twai_state_t;

#define TWAI_ALERT_NONE (0U)

typedef struct {
    twai_mode_t mode;
    gpio_num_t  tx_io;
    gpio_num_t  rx_io;
    int         clkout_io;
    int         bus_off_io;
    uint32_t    tx_queue_len;
    uint32_t    rx_queue_len;
    uint32_t    alerts_enabled;
    uint32_t    clkout_divider;
    int         intr_flags;
} twai_general_config_t;

typedef struct {
    uint32_t brp;
    uint8_t  tseg_1;
    uint8_t  tseg_2;
    uint8_t  sjw;
    bool     triple_sampling;
} twai_timing_config_t;

typedef struct {
    uint32_t acceptance_code;
    uint32_t acceptance_mask;
    bool     single_filter;
} twai_filter_config_t;

typedef struct {
    twai_state_t state;
    uint32_t     msgs_to_tx;
    uint32_t     msgs_to_rx;
    uint32_t     tx_error_counter;
    uint32_t     rx_error_counter;
    uint32_t     tx_failed_count;
    uint32_t     rx_missed_count;
    uint32_t     rx_overrun_count;
    uint32_t     arb_lost_count;
    uint32_t     bus_error_count;
} twai_status_info_t;

typedef struct {
    uint32_t extd : 1;
    uint32_t rtr  : 1;
    uint32_t ss   : 1;
    uint32_t self : 1;
    uint32_t dlc_non_comp : 1;
    uint32_t reserved : 27;
    uint32_t identifier;
    uint8_t  data_length_code;
    uint8_t  data[8];
} twai_message_t;

#define TWAI_GENERAL_CONFIG_DEFAULT(tx, rx, op_mode) \
    { .mode = (op_mode), .tx_io = (tx), .rx_io = (rx), .clkout_io = -1, \
      .bus_off_io = -1, .tx_queue_len = 5, .rx_queue_len = 5, \
      .alerts_enabled = TWAI_ALERT_NONE, .clkout_divider = 0, .intr_flags = 0 }

#define TWAI_TIMING_CONFIG_500KBITS() \
    { .brp = 8, .tseg_1 = 15, .tseg_2 = 4, .sjw = 3, .triple_sampling = false }

#define TWAI_FILTER_CONFIG_ACCEPT_ALL() \
    { .acceptance_code = 0, .acceptance_mask = 0xFFFFFFFFU, .single_filter = true }

esp_err_t twai_driver_install(const twai_general_config_t *g_config,
                              const twai_timing_config_t *t_config,
                              const twai_filter_config_t *f_config);
esp_err_t twai_driver_uninstall(void);
esp_err_t twai_start(void);
esp_err_t twai_stop(void);
esp_err_t twai_get_status_info(twai_status_info_t *status_info);
esp_err_t twai_receive(twai_message_t *message, uint32_t ticks_to_wait);
esp_err_t twai_clear_transmit_queue(void);
esp_err_t twai_clear_receive_queue(void);

/* --- Mock Controls for Testing ------------------------------------------ */
void mock_twai_reset(void);
void mock_twai_set_install_fail(bool fail);
void mock_twai_set_delay_polls(uint32_t delay_polls);
void mock_twai_force_bus_off(void);
void mock_twai_push_rx(uint32_t id, bool extd, bool rtr, uint8_t dlc, const uint8_t* data);
void mock_twai_set_rx_missed(uint32_t missed);
void mock_twai_set_error_counters(uint32_t tx_err, uint32_t rx_err);
bool mock_twai_is_installed(void);
twai_state_t mock_twai_get_hw_state(void);

#endif /* MOCK_DRIVER_TWAI_H */
