// storage_driver.c
// ECNG3006 Lab 3 — Non-Volatile Storage driver (NVS wrapper)
// Author: <YOUR NAME / ID>

#include "storage_driver.h"

#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"

static const char *TAG = "storage_drv";

static storage_cfg_t g_cfg;
static nvs_handle_t  g_handle     = 0;
static bool          g_inited     = false;
static bool          g_session_on = false;

bool storage_init(const storage_cfg_t *cfg) {
    if (!cfg || !cfg->ns) return false;

    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        // Reinitialize if partition was truncated or layout changed
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "nvs_flash_init failed: %d", err);
        return false;
    }

    g_cfg = *cfg;

    err = nvs_open(g_cfg.ns, NVS_READWRITE, &g_handle);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "nvs_open(%s) failed: %d", g_cfg.ns, err);
        return false;
    }

    g_inited = true;
    g_session_on = false;
    ESP_LOGI(TAG, "Init ok (ns='%s', auto_commit=%d)", g_cfg.ns, g_cfg.auto_commit);
    return true;
}

bool storage_start(void) {
    if (!g_inited) return false;
    g_session_on = true;
    return true;
}

bool storage_stop(void) {
    if (!g_inited) return false;
    if (g_session_on && !g_cfg.auto_commit) {
        (void)nvs_commit(g_handle);
    }
    g_session_on = false;
    return true;
}

bool storage_is_done(void) {
    return !g_session_on;
}

bool storage_singlewrite_u32(const char *key, uint32_t value) {
    if (!g_inited || !key) return false;
    esp_err_t err = nvs_set_u32(g_handle, key, value);
    if (err != ESP_OK) return false;
    if (g_cfg.auto_commit) err = nvs_commit(g_handle);
    return err == ESP_OK;
}

bool storage_singleread_u32(const char *key, uint32_t *out_value) {
    if (!g_inited || !key || !out_value) return false;
    esp_err_t err = nvs_get_u32(g_handle, key, out_value);
    return err == ESP_OK;
}

size_t storage_burstread(const char *key, void *dst, size_t max) {
    if (!g_inited || !key || !dst || max == 0) return 0;

    size_t required = 0;
    esp_err_t err = nvs_get_blob(g_handle, key, NULL, &required);
    if (err == ESP_ERR_NVS_NOT_FOUND) return 0;
    if (err != ESP_OK) return 0;

    if (required > max) required = max;
    err = nvs_get_blob(g_handle, key, dst, &required);
    if (err != ESP_OK) return 0;

    return required;
}

bool storage_burstwrite(const char *key, const void *src, size_t len) {
    if (!g_inited || !key || !src || len == 0) return false;
    esp_err_t err = nvs_set_blob(g_handle, key, src, len);
    if (err != ESP_OK) return false;
    if (g_cfg.auto_commit) err = nvs_commit(g_handle);
    return err == ESP_OK;
}

bool storage_erase_key(const char *key) {
    if (!g_inited || !key) return false;
    esp_err_t err = nvs_erase_key(g_handle, key);
    if (err != ESP_OK) return false;
    if (g_cfg.auto_commit) err = nvs_commit(g_handle);
    return err == ESP_OK;
}

bool storage_erase_all(void) {
    if (!g_inited) return false;
    esp_err_t err = nvs_erase_all(g_handle);
    if (err != ESP_OK) return false;
    if (g_cfg.auto_commit) err = nvs_commit(g_handle);
    return err == ESP_OK;
}
