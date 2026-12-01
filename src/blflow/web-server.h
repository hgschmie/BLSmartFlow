#ifndef _BLLEDWEB_SERVER
#define _BLLEDWEB_SERVER

#include <Arduino.h>
#include <ArduinoJson.h> 
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Update.h>
#include "filesystem.h"
#include "fans.h"
#include "mqttmanager.h"
#include "wifi-manager.h"
#include "diagnostics.h"


WebServer webServer(80);

void handleDiagnostics() {
    JsonDocument doc;
    writeDiagnostics(doc, millis());
    String body;
    serializeJson(doc, body);
    webServer.sendHeader("Cache-Control", "no-store");
    webServer.send(200, "application/json", body);
}

#include "../www/www.h"
#include "history.h"

bool readUnsignedReportCursor(const String &text, uint32_t &value) {
    if (!text.length() || text.length() > 10) return false;
    uint64_t number = 0;
    for (size_t i = 0; i < text.length(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
        number = number * 10 + (text[i] - '0');
    }
    if (number > UINT32_MAX) return false;
    value = number;
    return true;
}

void handleHistory() {
    constexpr size_t rangeCount = sizeof(historyRanges) / sizeof(historyRanges[0]);
    const String selected = webServer.arg("range");
    size_t index = 0;
    while (index < rangeCount && selected != historyRanges[index].name) ++index;
    if (index == rangeCount) {
        webServer.send(400, "text/plain", "Unknown history range");
        return;
    }
    const auto &range = historyRanges[index];
    const uint32_t current = telemetryHistory.latest / range.seconds;
    const uint32_t first = current >= range.capacity ? current - range.capacity + 1 : 0;
    uint32_t start = first;
    bool full = true;
    uint32_t cursor;
    if (webServer.arg("boot") == diagnosticBootId &&
        readUnsignedReportCursor(webServer.arg("since"), cursor) && cursor >= first && cursor <= current) {
        start = cursor; // Include the bucket that was incomplete on the previous poll.
        full = false;
    }
    char row[160];
    snprintf(row, sizeof(row), "{\"boot\":\"%s\",\"now\":%lu,\"cursor\":%lu,\"full\":%s,\"points\":[",
        diagnosticBootId, (unsigned long)telemetryHistory.latest, (unsigned long)current, full ? "true" : "false");
    webServer.sendHeader("Cache-Control", "no-store");
    webServer.setContentLength(CONTENT_LENGTH_UNKNOWN);
    webServer.send(200, "application/json", "");
    String chunk(row);
    chunk.reserve(768);
    for (uint32_t n = start; telemetryHistory.started && n <= current; ++n) {
        const auto &b = telemetryHistory.slots[range.offset + n % range.capacity];
        const char *comma = n == start ? "" : ",";
        const unsigned long time = (unsigned long)n * range.seconds;
        if (!b.count || b.number != n) {
            snprintf(row, sizeof(row), "%s[%lu,null,null,null]", comma, time);
        } else {
            char temp[32] = "null";
            if (!b.temperatureMissing) snprintf(temp, sizeof(temp), "%.2f", b.temperatureSum / b.count);
            snprintf(row, sizeof(row), "%s[%lu,%s,%.2f,%.2f]", comma, time, temp,
                double(b.fan1Sum) / b.count, double(b.fan2Sum) / b.count);
        }
        chunk += row;
        if (chunk.length() > 600) { webServer.sendContent(chunk); chunk = ""; }
    }
    chunk += "]}";
    webServer.sendContent(chunk);
    webServer.sendContent("");
}

void handleWifiPage() {
    webServer.sendHeader("Cache-Control", "no-store");
    webServer.sendHeader("Content-Encoding", "gzip");
    webServer.send_P(200, "text/html", (const char*)wifiPortal_html_gz, (int)wifiPortal_html_gz_len);
}

void handleWifiStatus() {
    JsonDocument doc;
    const bool connected = WiFi.status() == WL_CONNECTED && !wifiRuntime.reconnectPending;
    doc["ssid"] = globalVariables.SSID;
    doc["hasPassword"] = globalVariables.APPW[0] != '\0';
    doc["connected"] = connected;
    doc["ip"] = connected ? WiFi.localIP().toString() : String("");
    doc["apActive"] = wifiRuntime.apActive;
    doc["firmwareversion"] = globalVariables.FWVersion;
    String body;
    serializeJson(doc, body);
    webServer.sendHeader("Cache-Control", "no-store");
    webServer.send(200, "application/json", body);
}

void handleSaveWifi() {
    const String ssid = webServer.arg("ssid");
    String password = webServer.arg("password");
    const String open = webServer.arg("open");
    if (!webServer.hasArg("ssid") || !webServer.hasArg("password") ||
        (open != "true" && open != "false")) {
        webServer.send(400, "text/plain", "Supply a network name, password and open-network choice");
        return;
    }
    if (open == "true") password = "";
    else if (password.length() == 0 && ssid == globalVariables.SSID) password = globalVariables.APPW;
    if ((open != "true" && password.length() == 0) || !validWifiCredentials(ssid, password)) {
        webServer.send(400, "text/plain", "Use a network name of 1–32 bytes and a password of 8–63 bytes (or 64 hexadecimal digits). Select Open network only for a network without a password.");
        return;
    }
    PrinterConfig candidate = printerConfig;
    candidate.BSSID[0] = '\0';
    if (!saveFileSystem(candidate, ssid.c_str(), password.c_str())) {
        webServer.send(500, "text/plain", "Could not save Wi-Fi settings; previous configuration retained");
        return;
    }
    strcpy(globalVariables.SSID, ssid.c_str());
    strcpy(globalVariables.APPW, password.c_str());
    printerConfig = std::move(candidate);
    requestWifiReconnect();
    webServer.sendHeader("Cache-Control", "no-store");
    webServer.send(200, "text/plain", "Wi-Fi settings saved. Connecting…");
}

bool isAuthorized() {
  return true; //webServer.authenticate("BLLC", printerConfig.webpagePassword);
}

void handleSetup(){
    if (!isAuthorized()){
        webServer.requestAuthentication();
        return;
    }
    webServer.sendHeader(F("Content-Encoding"), F("gzip"));
    webServer.send_P(200, "text/html", (const char*)fanpage_html_gz, (int)fanpage_html_gz_len);
}

template <typename T>
String toJson(T val) {
    return String(val);
}

template <>
String toJson<bool>(bool val) {
    return val ? "true" : "false";
}

String obfuscate(const char* value) {
    String result(value);
    for (size_t i = 0; i + 3 < result.length(); ++i) result[i] = '*';
    return result;
}

void handleGetOptions(){
    if (!isAuthorized()){
        webServer.requestAuthentication();
        return;
    }

    JsonDocument doc;
    const char* firmwareVersionChar = globalVariables.FWVersion.c_str();
    doc["firmwareversion"] = firmwareVersionChar;

    doc["ip"] = printerConfig.printerIP;
    doc["code"] = obfuscate(printerConfig.accessCode);
    doc["id"] = obfuscate(printerConfig.serialNumber);

    doc["staticfans"] = printerConfig.staticFan;
    doc["staticfanspeed"] = printerConfig.staticFanSpeed;
    doc["followPrinterFan"] = printerConfig.followPrinterFan;
    doc["printerFanSource"] = printerFanSourceName(printerConfig.printerFanSource);
    doc["postPrint"] = printerConfig.postPrint.enabled;
    doc["postPrintSeconds"] = printerConfig.postPrint.seconds;
    doc["postPrintSpeed"] = printerConfig.postPrint.speed;
    doc["fansSynchronized"] = printerConfig.fansSynchronized;
    const bool fan2Configured = !printerConfig.fanGraph2.empty();
    doc["fan2Configured"] = fan2Configured;
    doc["staticfans2"] = fan2Configured ? printerConfig.staticFan2 : printerConfig.staticFan;
    doc["staticfanspeed2"] = fan2Configured ? printerConfig.staticFanSpeed2 : printerConfig.staticFanSpeed;
    doc["followPrinterFan2"] = fan2Configured ? printerConfig.followPrinterFan2 : printerConfig.followPrinterFan;
    doc["printerFanSource2"] = printerFanSourceName(fan2Configured ? printerConfig.printerFanSource2 : printerConfig.printerFanSource);
    const auto &postPrint2 = fan2Configured ? printerConfig.postPrint2 : printerConfig.postPrint;
    doc["postPrint2"] = postPrint2.enabled;
    doc["postPrintSeconds2"] = postPrint2.seconds;
    doc["postPrintSpeed2"] = postPrint2.speed;

    // Debugging
    doc["debuging"] = printerConfig.debuging;
    doc["debugingchange"] = printerConfig.debugingchange;
    doc["mqttdebug"] = printerConfig.mqttdebug;


    String jsonString;
    serializeJson(doc, jsonString);
    webServer.send(200, "application/json", jsonString);

    if (debugLoggingEnabled()) Serial.println(F("Packet sent to setuppage"));
}

// All web updates are staged, persisted, then applied to the running controller.
bool readIntegerArgument(const char *name, int &value, int minimum, int maximum) {
    if (!webServer.hasArg(name)) return true;
    const String arg = webServer.arg(name);
    if (arg.length() == 0 || arg.length() > 10) return false;
    int parsed = 0;
    for (size_t i = 0; i < arg.length(); ++i) {
        if (arg[i] < '0' || arg[i] > '9') return false;
        const int digit = arg[i] - '0';
        if (parsed > (maximum - digit) / 10) return false;
        parsed = parsed * 10 + digit;
    }
    if (parsed < minimum || parsed > maximum) return false;
    value = parsed;
    return true;
}

bool readSpeedArgument(const char *name, int &speed) {
    return readIntegerArgument(name, speed, 0, 100);
}

bool readBoolArgument(const char *name, bool &value) {
    if (!webServer.hasArg(name)) return true;
    const String arg = webServer.arg(name);
    if (arg == "on" || arg == "true") value = true;
    else if (arg == "off" || arg == "false") value = false;
    else return false;
    return true;
}

bool readPostPrintArguments(const char *enabledName, const char *secondsName, const char *speedName,
                            PostPrintSettings &settings) {
    return readBoolArgument(enabledName, settings.enabled) &&
        readIntegerArgument(secondsName, settings.seconds, 1, postPrintMaxSeconds) &&
        readSpeedArgument(speedName, settings.speed);
}

bool readFanModeArguments(const char *staticName, const char *followName, const char *sourceName,
                          bool &staticEnabled, bool &followEnabled, PrinterFanSource &source) {
    if (!readBoolArgument(staticName, staticEnabled) || !readBoolArgument(followName, followEnabled)) return false;
    if (webServer.hasArg(sourceName) && !readPrinterFanSource(webServer.arg(sourceName).c_str(), source)) return false;
    const bool enableStatic = webServer.hasArg(staticName) && staticEnabled;
    const bool enableFollow = webServer.hasArg(followName) && followEnabled;
    if (enableStatic && enableFollow) return false;
    if (enableStatic) followEnabled = false;
    if (enableFollow) staticEnabled = false;
    return true;
}

template <size_t N>
bool readStringArgument(const char *name, char (&value)[N]) {
    if (!webServer.hasArg(name)) return true;
    const String arg = webServer.arg(name);
    if (arg.indexOf('*') != -1) return true;
    if (arg.length() >= N) return false;
    strcpy(value, arg.c_str());
    return true;
}

void submitOptions() {
    if (webServer.args() == 0) {
        webServer.send(204);
        return;
    }
    PrinterConfig candidate = printerConfig;
    const String section = webServer.arg("section");
    if (section.length() && section != "settings" && section != "fans") {
        webServer.send(400, "text/plain", "Unknown settings section");
        return;
    }
    if (section != "fans") {
        if (!readStringArgument("ip", candidate.printerIP) ||
            !readStringArgument("code", candidate.accessCode) ||
            !readStringArgument("serial", candidate.serialNumber)) {
            webServer.send(400, "text/plain", "Printer field is too long");
            return;
        }
        for (size_t i = 0; i < strlen(candidate.serialNumber); ++i) {
            candidate.serialNumber[i] = toupper(static_cast<unsigned char>(candidate.serialNumber[i]));
        }
        candidate.debuging = (webServer.arg("debuging") == "on");
        candidate.debugingchange = (webServer.arg("debugingchange") == "on");
        candidate.mqttdebug = (webServer.arg("mqttdebug") == "on");
    }
    if (section != "settings") {
        // Legacy forms omit unchecked Fan 1 checkboxes.
        candidate.staticFan = false;
        if (!readBoolArgument("fansSynchronized", candidate.fansSynchronized) ||
            !readFanModeArguments("staticfan", "followPrinterFan", "printerFanSource",
                candidate.staticFan, candidate.followPrinterFan, candidate.printerFanSource) ||
            !readSpeedArgument("staticfanspeed", candidate.staticFanSpeed)) {
            webServer.send(400, "text/plain", "Invalid Fan 1 settings; choose one override, a valid printer fan, and an integer speed from 0 to 100");
            return;
        }
        if (!readPostPrintArguments("postPrint", "postPrintSeconds", "postPrintSpeed", candidate.postPrint)) {
            webServer.send(400, "text/plain", "Invalid Fan 1 Post Print settings; use 1 to 86400 whole seconds and a speed from 0 to 100");
            return;
        }
        if (!candidate.fansSynchronized) {
            initializeSecondFan(candidate);
            if (!readFanModeArguments("staticfan2", "followPrinterFan2", "printerFanSource2",
                    candidate.staticFan2, candidate.followPrinterFan2, candidate.printerFanSource2) ||
                !readSpeedArgument("staticfanspeed2", candidate.staticFanSpeed2)) {
                webServer.send(400, "text/plain", "Invalid Fan 2 settings; choose one override, a valid printer fan, and an integer speed from 0 to 100");
                return;
            }
            if (!readPostPrintArguments("postPrint2", "postPrintSeconds2", "postPrintSpeed2", candidate.postPrint2)) {
                webServer.send(400, "text/plain", "Invalid Fan 2 Post Print settings; use 1 to 86400 whole seconds and a speed from 0 to 100");
                return;
            }
        }
    }
    if (!saveFileSystem(candidate)) {
        webServer.send(500, "text/plain", "Failed to save settings to flash");
        return;
    }
    cancelChangedPostPrint(printerConfig, candidate);
    printerConfig = std::move(candidate);
    applyDebugLogging();
    fanloop();
    webServer.send(200, "text/plain", "Settings saved");
}

void handleGetFanConfig() {
    JsonDocument doc;
    doc["fansSynchronized"] = printerConfig.fansSynchronized;
    writeFanCurve(doc["points"].to<JsonArray>(), printerConfig.fanGraph);
    writeFanCurve(doc["points2"].to<JsonArray>(), printerConfig.fanGraph2.empty()
                 ? printerConfig.fanGraph : printerConfig.fanGraph2);
    writeFanCurve(doc["followPoints"].to<JsonArray>(), printerConfig.followGraph, "input");
    writeFanCurve(doc["followPoints2"].to<JsonArray>(), printerConfig.fanGraph2.empty()
                 ? printerConfig.followGraph : printerConfig.followGraph2, "input");
    String response;
    serializeJson(doc, response);
    webServer.send(200, "application/json", response);
}

void handleUpdateFanConfig() {
    const String fan = webServer.hasArg("fan") ? webServer.arg("fan") : String("1");
    const String mode = webServer.hasArg("mode") ? webServer.arg("mode") : String("temperature");
    if (mode != "temperature" && mode != "follow") {
        webServer.send(400, "text/plain", "Choose a temperature or follow curve");
        return;
    }
    const bool following = mode == "follow";
    if ((fan != "1" && fan != "2") || !webServer.hasArg("points")) {
        webServer.send(400, "text/plain", "Supply points and a fan number of 1 or 2");
        return;
    }
    JsonDocument doc;
    FanCurve curve;
    if (deserializeJson(doc, webServer.arg("points")) || !readFanCurve(doc["points"], curve, following)) {
        webServer.send(400, "text/plain", following
            ? "Use unique whole-number inputs and speeds from 0 to 100, with points at 0, 1 and 100; 0 must map to 0"
            : "Use unique temperatures from 0 to 400 and integer speeds from 0 to 100; at least one point is required");
        return;
    }
    PrinterConfig candidate = printerConfig;
    if (fan == "2") {
        initializeSecondFan(candidate);
        (following ? candidate.followGraph2 : candidate.fanGraph2) = std::move(curve);
    } else {
        (following ? candidate.followGraph : candidate.fanGraph) = std::move(curve);
    }
    if (!saveFileSystem(candidate)) {
        webServer.send(500, "text/plain", "Failed to save fan curve to flash");
        return;
    }
    printerConfig = std::move(candidate);
    fanloop();
    webServer.send(200, "text/plain", "Fan curve saved");
}

void handleSensorData() {
    const uint32_t now = millis();
    fanloop(now);
    JsonDocument doc;
    doc["temp"] = printerVariables.nozzletemp;
    doc["speed"] = globalVariables.fanSpeed;
    doc["speed2"] = globalVariables.fanSpeed2;
    JsonArray counters = doc["filters"].to<JsonArray>();
    for (const auto &filter : filters) {
        if (!filter.loaded) {
            counters.add(nullptr);
            continue;
        }
        JsonObject entry = counters.add<JsonObject>();
        entry["hours"] = filter.hours;
        entry["remainingMinutes"] = FilterLifetime::minutes(filter.remainingMs());
        entry["storageError"] = filter.storageError;
    }
    doc["postPrintRemaining"] = postPrintSecondsRemaining(0, now);
    doc["postPrintRemaining2"] = postPrintSecondsRemaining(1, now);
    const auto connection = mqttConnectionStatus(now);
    doc["printerConnection"]["state"] = connection.state;
    doc["printerConnection"]["retryInSeconds"] = connection.retryInSeconds;
    for (int fan = 0; fan < printerFanCount; ++fan) {
        const char *name = printerFanSourceName(static_cast<PrinterFanSource>(fan));
        if (printerVariables.fans[fan].known) doc["printerFans"][name] = printerVariables.fans[fan].percent;
        else doc["printerFans"][name] = nullptr;
    }
    String response;
    serializeJson(doc, response);
    webServer.send(200, "application/json", response);
}

void handleFilterLifetime() {
    if (!isAuthorized()) {
        webServer.requestAuthentication();
        return;
    }
    int fan = 0;
    if (!readIntegerArgument("fan", fan, 1, 2) || !fan) {
        webServer.send(400, "text/plain", "Choose Fan 1 or Fan 2.");
        return;
    }
    const bool reset = webServer.hasArg("reset");
    int hours = 0;
    if (reset == webServer.hasArg("hours") || (reset && webServer.arg("reset") != "1") ||
        !readIntegerArgument("hours", hours, 0, maxFilterHours)) {
        webServer.send(400, "text/plain", "Supply whole lifetime hours (0–65535) or reset=1.");
        return;
    }
    const uint32_t now = millis();
    fanloop(now); // Charge both outputs up to this instant before replacing one filter.
    auto &filter = filters[fan - 1];
    if (!filter.loaded) {
        webServer.send(503, "text/plain", "Filter lifetime storage unavailable.");
        return;
    }
    if (reset) hours = filter.hours;
    if ((hours != filter.hours || (reset && hours)) &&
        filter.store(filterKeys[fan - 1], hours, hours * msPerFilterHour, now) != ESP_OK) {
        webServer.send(500, "text/plain", "Could not save filter lifetime.");
        return;
    }
    handleSensorData();
}

void handleCancelPostPrint() {
    if (!isAuthorized()) {
        webServer.requestAuthentication();
        return;
    }
    const String fan = webServer.arg("fan");
    if (fan != "1" && fan != "2") {
        webServer.send(400, "text/plain", "Supply a fan number of 1 or 2");
        return;
    }
    // Cancel only the current run; retain the settings for the next print.
    cancelPostPrint(fan == "1" ? 0 : 1);
    handleSensorData(); // Applies normal control immediately and returns fresh speeds.
}

void serveCompressedAsset(const char *path, const char *mime, const uint8_t *data, size_t length) {
    webServer.on(path, HTTP_GET, [mime, data, length]() {
        webServer.sendHeader(F("Content-Encoding"), F("gzip"));
        webServer.send_P(200, mime, reinterpret_cast<const char *>(data), length);
    });
}

void setupWebserver(){
    Serial.println(F("Setting up webserver"));
    
    webServer.on("/", HTTP_GET, []() {
        if (wifiRuntime.apActive) handleWifiPage();
        else handleSetup();
    });
    webServer.on("/fans", HTTP_GET, handleSetup);
    webServer.on("/wifi", HTTP_GET, handleWifiPage);
    webServer.on("/wifi/status", HTTP_GET, handleWifiStatus);
    webServer.on("/wifi/save", HTTP_POST, handleSaveWifi);
    serveCompressedAsset("/chart.js", "application/javascript", chart_js_gz, chart_js_gz_len);
    serveCompressedAsset("/dashboard.js", "application/javascript", dashboard_js_gz, dashboard_js_gz_len);
    serveCompressedAsset("/fan_shell.png", "image/png", fan_shell_png_gz, fan_shell_png_gz_len);
    serveCompressedAsset("/fan_blades.png", "image/png", fan_blades_png_gz, fan_blades_png_gz_len);
    serveCompressedAsset("/theme.css", "text/css", theme_css_gz, theme_css_gz_len);
    webServer.on("/dashboard", HTTP_GET, handleSetup);
    webServer.on("/settings", HTTP_GET, handleSetup);
    webServer.on("/history", HTTP_GET, handleHistory);
    webServer.on("/diagnostics", HTTP_GET, handleDiagnostics);
    webServer.onNotFound([]() {
        // URI excludes query parameters; do not log submitted settings/secrets.
        if (debugLoggingEnabled())
            Serial.printf("[http uptime=%lus] Unhandled method=%d path=%.160s\n",
                static_cast<unsigned long>(millis() / 1000), webServer.method(), webServer.uri().c_str());
        if (wifiRuntime.apActive) {
            webServer.sendHeader("Location", "http://192.168.4.1/");
            webServer.send(302, "text/plain", "Open Wi-Fi setup");
        } else webServer.send(404, "text/plain", "Not found");
    });
    webServer.on("/favicon.ico", HTTP_GET, []() {
        webServer.sendHeader(F("Content-Encoding"), F("gzip"));
        webServer.send_P(200, "image/x-icon", (const char*)favicon_ico_gz, (int)favicon_ico_gz_len);
    });
    webServer.on("/submitOptions",HTTP_POST,submitOptions);
    webServer.on("/getOptions", handleGetOptions);

    webServer.on("/update", HTTP_POST, []() { //OTA
        webServer.sendHeader("Connection", "close");
        webServer.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
        Serial.println(F("Restarting Device"));
        delay(1000);
        ESP.restart();
    }, []() {
        HTTPUpload& upload = webServer.upload();
        if (upload.status == UPLOAD_FILE_START) {
            Serial.printf("Update: %s\n", upload.filename.c_str());
            if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
                Update.printError(Serial);
            }
        } else if (upload.status == UPLOAD_FILE_WRITE) {
        
            if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
                Update.printError(Serial);
            }
        } else if (upload.status == UPLOAD_FILE_END) {
            if (Update.end(true)) {
                Serial.printf("Update Success: %u\nRebooting...\n", upload.totalSize);
            } else {
                Update.printError(Serial);
            }
        }
    });

    webServer.on("/getFanConfig", HTTP_GET, handleGetFanConfig);
    webServer.on("/updateFanConfig", HTTP_POST, handleUpdateFanConfig);
    webServer.on("/sensorData", HTTP_GET, handleSensorData);
    webServer.on("/filterLifetime", HTTP_POST, handleFilterLifetime);
    webServer.on("/cancelPostPrint", HTTP_POST, handleCancelPostPrint);

    webServer.begin();

    Serial.println(F("Webserver started"));
    Serial.println();
}

void webserverloop(){
    webServer.handleClient();
    delay(10);
}

#endif
