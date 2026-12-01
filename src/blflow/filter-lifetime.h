#pragma once

#include <Arduino.h>
#include <nvs.h>

// One NVS integer per physical output keeps its rating and remaining runtime
// atomic across power loss, independently of ordinary printer configuration saves.
constexpr int maxFilterHours = UINT16_MAX;
constexpr uint64_t msPerFilterHour = 3600000;
constexpr uint32_t msPerFilterMinute = 60000;
const char *const filterKeys[] = {"fan1", "fan2"};

struct FilterLifetime {
    int hours = 0;
    uint64_t savedMs = 0;
    uint64_t runSinceSaveMs = 0;
    bool loaded = false;
    bool storageError = false;
    uint32_t lastFailure = 0;
    uint32_t lastWrite = 0;

    uint64_t remainingMs() const {
        return savedMs > runSinceSaveMs ? savedMs - runSinceSaveMs : 0;
    }
    static uint32_t minutes(uint64_t ms) {
        return (ms + msPerFilterMinute - 1) / msPerFilterMinute;
    }

    bool checkStorage(esp_err_t result, uint32_t now) {
        if (result != ESP_OK) {
            if (!storageError) Serial.printf("Filter lifetime storage error: %d\n", int(result));
            lastFailure = now;
        }
        storageError = result != ESP_OK;
        return !storageError;
    }

    void load(const char *key, uint32_t now) {
        uint64_t record = 0;
        nvs_handle_t handle;
        esp_err_t result = nvs_open("filters", NVS_READONLY, &handle);
        if (result == ESP_OK) {
            result = nvs_get_u64(handle, key, &record);
            nvs_close(handle);
        }
        // An absent namespace/key is a new or upgraded controller.
        if (result == ESP_ERR_NVS_NOT_FOUND) result = ESP_OK;
        const int rating = record >> 48;
        const uint64_t left = record & ((uint64_t(1) << 48) - 1);
        if (left > rating * msPerFilterHour) result = ESP_ERR_INVALID_STATE;
        if (!checkStorage(result, now)) return;
        hours = rating;
        savedMs = left;
        loaded = true;
    }

    esp_err_t store(const char *key, int rating, uint64_t left, uint32_t now) {
        nvs_handle_t handle;
        esp_err_t result = nvs_open("filters", NVS_READWRITE, &handle);
        if (result == ESP_OK) {
            result = nvs_set_u64(handle, key, (uint64_t(rating) << 48) | left);
            if (result == ESP_OK) result = nvs_commit(handle);
            nvs_close(handle);
        }
        if (result != ESP_OK) return result;
        hours = rating;
        savedMs = left;
        runSinceSaveMs = 0;
        lastWrite = now;
        storageError = false;
        return ESP_OK;
    }

    void update(const char *key, uint32_t elapsed, bool wasRunning, bool willRun, uint32_t now) {
        if (wasRunning && (!loaded || savedMs)) runSinceSaveMs += elapsed;
        if (storageError && now - lastFailure < 10000) return;
        if (!loaded) load(key, now);
        if (!loaded || !runSinceSaveMs) return;
        if (!savedMs) {
            runSinceSaveMs = 0;
            return;
        }

        const uint64_t left = remainingMs();
        // Commit each displayed minute. Also keep partial runs when idle,
        // rate-limited so rapid PWM on/off transitions cannot wear out flash.
        if (minutes(left) != minutes(savedMs) || (!willRun && now - lastWrite >= msPerFilterMinute))
            checkStorage(store(key, hours, left, now), now);
    }
};

FilterLifetime filters[2];
uint32_t filterLastTick = 0;
