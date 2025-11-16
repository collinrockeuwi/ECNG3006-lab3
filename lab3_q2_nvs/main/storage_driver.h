// storage_driver.h
// ECNG3006 Lab 3 — Non-Volatile Storage driver (NVS wrapper)
// Author: <YOUR NAME / ID>

#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Configuration for the storage driver
typedef struct {
    const char *ns;        // NVS namespace, e.g. "lab"
    bool auto_commit;      // commit after each write if true
} storage_cfg_t;

// ---- Required lab-style routines ----
bool   storage_init(const storage_cfg_t *cfg);  // init NVS and open namespace
bool   storage_start(void);                     // begin a logical session/transaction
bool   storage_stop(void);                      // end session; commits if needed
bool   storage_is_done(void);                   // true when no session active

// Single word R/W (keyed)
bool   storage_singlewrite_u32(const char *key, uint32_t value);
bool   storage_singleread_u32 (const char *key, uint32_t *out_value);

// Burst/blob R/W (keyed)
// Returns number of bytes read, or 0 if key missing/error.
size_t storage_burstread (const char *key, void *dst, size_t max);
// Returns true on success; writes 'len' bytes from src to key.
bool   storage_burstwrite(const char *key, const void *src, size_t len);

// Optional helper: erase a single key or entire namespace.
bool   storage_erase_key(const char *key);
bool   storage_erase_all(void);

#ifdef __cplusplus
}
#endif
