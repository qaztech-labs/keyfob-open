/*
 * Passive BLE listener for ESP32-S3 (ESP-IDF, NimBLE).
 * Prints each advertiser heard with its address type, RSSI and payload length.
 * Passive scan: the radio only listens, no scan requests are sent.
 * SPDX-License-Identifier: Apache-2.0
 */
#include <stdio.h>
#include "esp_log.h"
#include "nvs_flash.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"

static const char *TAG = "ble_listen";

static int on_gap_event(struct ble_gap_event *event, void *arg)
{
    if (event->type == BLE_GAP_EVENT_DISC) {
        const struct ble_gap_disc_desc *d = &event->disc;
        const uint8_t *a = d->addr.val;
        ESP_LOGI(TAG, "%02x:%02x:%02x:%02x:%02x:%02x type=%d rssi=%d len=%d",
                 a[5], a[4], a[3], a[2], a[1], a[0],
                 d->addr.type, d->rssi, d->length_data);
    } else if (event->type == BLE_GAP_EVENT_DISC_COMPLETE) {
        ESP_LOGI(TAG, "scan window ended");
    }
    return 0;
}

static void start_passive_scan(void)
{
    struct ble_gap_disc_params p = {0};
    p.passive = 1;            /* listen only: no scan requests on air */
    p.filter_duplicates = 0;  /* show every advertisement */
    p.itvl = 0x0060;          /* 60 ms */
    p.window = 0x0030;        /* 30 ms */
    uint8_t own_addr_type;
    int rc = ble_hs_id_infer_auto(0, &own_addr_type);
    if (rc != 0) {
        ESP_LOGE(TAG, "no usable address: %d", rc);
        return;
    }
    rc = ble_gap_disc(own_addr_type, BLE_HS_FOREVER, &p, on_gap_event, NULL);
    if (rc != 0) {
        ESP_LOGE(TAG, "ble_gap_disc failed: %d", rc);
    }
}

static void on_sync(void)
{
    start_passive_scan();
}

static void host_task(void *param)
{
    nimble_port_run();
    nimble_port_freertos_deinit();
}

void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);
    ESP_ERROR_CHECK(nimble_port_init());
    ble_hs_cfg.sync_cb = on_sync;
    nimble_port_freertos_init(host_task);
}
