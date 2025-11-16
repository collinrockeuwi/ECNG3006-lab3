// app_main.c
// ECNG3006 Lab 3 — Unit test for Non-Volatile Storage driver (ESP8266)
// Author: <YOUR NAME / ID>

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "storage_driver.h"

static const char *TAG = "app";

static void print_hex(const uint8_t *p, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        printf("%02X ", p[i]);
        if ((i & 0x0F) == 0x0F) printf("\n");
    }
    if ((n & 0x0F) != 0) printf("\n");
}

void app_main(void) {
    ESP_LOGI(TAG, "Storage test starting");

    storage_cfg_t cfg = {
        .ns = "lab",
        .auto_commit = true
    };

    if (!storage_init(&cfg)) {
        ESP_LOGE(TAG, "storage_init failed");
        return;
    }

    // Start a logical session
    storage_start();

    // --- Single write/read (u32) ---
    uint32_t counter = 0;
    (void)storage_singleread_u32("counter", &counter);
    ESP_LOGI(TAG, "Counter (before) = %u", (unsigned)counter);

    counter += 1;
    if (!storage_singlewrite_u32("counter", counter)) {
        ESP_LOGE(TAG, "counter write failed");
    }
    uint32_t chk = 0;
    (void)storage_singleread_u32("counter", &chk);
    ESP_LOGI(TAG, "Counter (after)  = %u", (unsigned)chk);

    // --- Burst write/read (blob) ---
    uint8_t out_blob[32];
    for (uint8_t i = 0; i < sizeof(out_blob); ++i) out_blob[i] = (uint8_t)(i + counter);

    if (!storage_burstwrite("blob", out_blob, sizeof(out_blob))) {
        ESP_LOGE(TAG, "blob write failed");
    } else {
        uint8_t in_blob[32] = {0};
        size_t got = storage_burstread("blob", in_blob, sizeof(in_blob));
        ESP_LOGI(TAG, "Read blob %u bytes:", (unsigned)got);
        print_hex(in_blob, got);
    }

    // End session
    storage_stop();

    ESP_LOGI(TAG, "Storage test complete");
}
