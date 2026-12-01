#pragma once

#include <cstdint>
#include <map>
#include <string>

using esp_err_t = int;
using nvs_handle_t = unsigned;
constexpr int ESP_OK = 0, ESP_ERR_NVS_NOT_FOUND = 1, ESP_ERR_INVALID_STATE = 2;
constexpr int NVS_READONLY = 0, NVS_READWRITE = 1;
struct {
    std::map<std::string, uint64_t> records, pending;
    bool readFails = false, commitFails = false;
    unsigned commits = 0;
} mockFilterNvs;

inline esp_err_t nvs_open(const char *, int mode, nvs_handle_t *handle) {
    *handle = 1;
    if (mode == NVS_READONLY && mockFilterNvs.readFails) return ESP_ERR_INVALID_STATE;
    return mode == NVS_READONLY && mockFilterNvs.records.empty() ? ESP_ERR_NVS_NOT_FOUND : ESP_OK;
}
inline esp_err_t nvs_get_u64(nvs_handle_t, const char *key, uint64_t *record) {
    auto found = mockFilterNvs.records.find(key);
    if (found == mockFilterNvs.records.end()) return ESP_ERR_NVS_NOT_FOUND;
    *record = found->second;
    return ESP_OK;
}
inline esp_err_t nvs_set_u64(nvs_handle_t, const char *key, uint64_t record) {
    mockFilterNvs.pending[key] = record;
    return ESP_OK;
}
inline esp_err_t nvs_commit(nvs_handle_t) {
    ++mockFilterNvs.commits;
    if (mockFilterNvs.commitFails) return ESP_ERR_INVALID_STATE;
    for (const auto &item : mockFilterNvs.pending) mockFilterNvs.records[item.first] = item.second;
    return ESP_OK;
}
inline void nvs_close(nvs_handle_t) { mockFilterNvs.pending.clear(); }
