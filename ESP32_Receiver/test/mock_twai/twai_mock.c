/*
 * twai_mock.c
 * Host-side mock of ESP-IDF TWAI driver for testing AUTOSAR Can & CanIf drivers
 */
#include "driver/twai.h"
#include <string.h>

static bool               s_installed      = false;
static twai_state_t       s_state          = TWAI_STATE_STOPPED;
static twai_state_t       s_pending_state  = TWAI_STATE_STOPPED;
static uint32_t           s_delay_polls    = 0U;
static uint32_t           s_poll_counter   = 0U;
static bool               s_install_fail   = false;
static uint32_t           s_tx_err         = 0U;
static uint32_t           s_rx_err         = 0U;
static uint32_t           s_rx_missed      = 0U;
static uint32_t           s_msgs_to_tx     = 0U;

static twai_message_t     s_rx_queue[8];
static uint32_t           s_rx_head        = 0U;
static uint32_t           s_rx_tail        = 0U;
static uint32_t           s_rx_count       = 0U;

void mock_twai_reset(void)
{
    s_installed     = false;
    s_state         = TWAI_STATE_STOPPED;
    s_pending_state = TWAI_STATE_STOPPED;
    s_delay_polls   = 0U;
    s_poll_counter  = 0U;
    s_install_fail  = false;
    s_tx_err        = 0U;
    s_rx_err        = 0U;
    s_rx_missed     = 0U;
    s_msgs_to_tx    = 0U;
    s_rx_head       = 0U;
    s_rx_tail       = 0U;
    s_rx_count      = 0U;
}

void mock_twai_set_install_fail(bool fail) { s_install_fail = fail; }
void mock_twai_set_delay_polls(uint32_t delay_polls) { s_delay_polls = delay_polls; }
void mock_twai_force_bus_off(void) { s_state = TWAI_STATE_BUS_OFF; s_pending_state = TWAI_STATE_BUS_OFF; }
void mock_twai_set_rx_missed(uint32_t missed) { s_rx_missed = missed; }
void mock_twai_set_error_counters(uint32_t tx_err, uint32_t rx_err) { s_tx_err = tx_err; s_rx_err = rx_err; }
bool mock_twai_is_installed(void) { return s_installed; }
twai_state_t mock_twai_get_hw_state(void) { return s_state; }

void mock_twai_push_rx(uint32_t id, bool extd, bool rtr, uint8_t dlc, const uint8_t* data)
{
    if (s_rx_count >= 8U) {
        s_rx_missed++;
        return;
    }
    twai_message_t* m = &s_rx_queue[s_rx_tail];
    memset(m, 0, sizeof(*m));
    m->identifier       = id;
    m->extd             = extd ? 1U : 0U;
    m->rtr              = rtr  ? 1U : 0U;
    m->data_length_code = dlc;
    if (data != NULL && dlc > 0U) {
        uint8_t n = (dlc > 8U) ? 8U : dlc;
        memcpy(m->data, data, n);
    }
    s_rx_tail = (s_rx_tail + 1U) % 8U;
    s_rx_count++;
}

esp_err_t twai_driver_install(const twai_general_config_t *g_config,
                              const twai_timing_config_t *t_config,
                              const twai_filter_config_t *f_config)
{
    if (s_install_fail || g_config == NULL || t_config == NULL || f_config == NULL || s_installed) {
        return ESP_ERR_INVALID_STATE;
    }
    s_installed     = true;
    s_state         = TWAI_STATE_STOPPED;
    s_pending_state = TWAI_STATE_STOPPED;
    s_poll_counter  = 0U;
    s_tx_err        = 0U;
    s_rx_err        = 0U;
    return ESP_OK;
}

esp_err_t twai_driver_uninstall(void)
{
    if (!s_installed || (s_state != TWAI_STATE_STOPPED && s_state != TWAI_STATE_BUS_OFF)) {
        return ESP_ERR_INVALID_STATE;
    }
    s_installed = false;
    return ESP_OK;
}

esp_err_t twai_start(void)
{
    if (!s_installed || s_state != TWAI_STATE_STOPPED) {
        return ESP_ERR_INVALID_STATE;
    }
    if (s_delay_polls == 0U) {
        s_state         = TWAI_STATE_RUNNING;
        s_pending_state = TWAI_STATE_RUNNING;
    } else {
        s_pending_state = TWAI_STATE_RUNNING;
        s_poll_counter  = 0U;
    }
    return ESP_OK;
}

esp_err_t twai_stop(void)
{
    if (!s_installed || s_state != TWAI_STATE_RUNNING) {
        return ESP_ERR_INVALID_STATE;
    }
    if (s_delay_polls == 0U) {
        s_state         = TWAI_STATE_STOPPED;
        s_pending_state = TWAI_STATE_STOPPED;
    } else {
        s_pending_state = TWAI_STATE_STOPPED;
        s_poll_counter  = 0U;
    }
    return ESP_OK;
}

esp_err_t twai_get_status_info(twai_status_info_t *status_info)
{
    if (!s_installed || status_info == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    if (s_state != s_pending_state) {
        s_poll_counter++;
        if (s_poll_counter >= s_delay_polls) {
            s_state = s_pending_state;
        }
    }
    memset(status_info, 0, sizeof(*status_info));
    status_info->state            = s_state;
    status_info->msgs_to_tx       = s_msgs_to_tx;
    status_info->msgs_to_rx       = s_rx_count;
    status_info->tx_error_counter = s_tx_err;
    status_info->rx_error_counter = s_rx_err;
    status_info->rx_missed_count  = s_rx_missed;
    return ESP_OK;
}

esp_err_t twai_receive(twai_message_t *message, uint32_t ticks_to_wait)
{
    (void)ticks_to_wait;
    if (!s_installed || message == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    if (s_rx_count == 0U) {
        return ESP_FAIL;
    }
    *message = s_rx_queue[s_rx_head];
    s_rx_head = (s_rx_head + 1U) % 8U;
    s_rx_count--;
    return ESP_OK;
}

esp_err_t twai_clear_transmit_queue(void)
{
    if (!s_installed) return ESP_ERR_INVALID_STATE;
    s_msgs_to_tx = 0U;
    return ESP_OK;
}

esp_err_t twai_clear_receive_queue(void)
{
    if (!s_installed) return ESP_ERR_INVALID_STATE;
    s_rx_head  = 0U;
    s_rx_tail  = 0U;
    s_rx_count = 0U;
    return ESP_OK;
}
