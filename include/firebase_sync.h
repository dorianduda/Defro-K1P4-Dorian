#ifndef FIREBASE_SYNC_H
#define FIREBASE_SYNC_H

#include <Arduino.h>

#if defined(ESP32)

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <esp_task_wdt.h>

class FirebaseSync {
private:
    bool enabled = false;
    String dbUrl = "";
    String authSecret = "";

    uint32_t lastPushMs = 0;
    uint32_t lastCmdPollMs = 0;
    uint32_t lastProcessedSeq = 0;

    bool lastPushOk = false;
    bool lastPollOk = false;
    int lastHttpCode = 0;
    uint32_t lastSuccessMs = 0;
    String lastError = "";

    String buildEndpoint(const char* path) const {
        String url = dbUrl;
        while (url.endsWith("/")) url.remove(url.length() - 1);
        url += path;
        if (authSecret.length() > 0) {
            url += "?auth=" + authSecret;
        }
        return url;
    }

public:
    void configure(bool en, const char* url, const char* secret) {
        enabled = en;
        dbUrl = url ? String(url) : "";
        dbUrl.trim();
        authSecret = secret ? String(secret) : "";
        authSecret.trim();
        if (!enabled) {
            lastPushOk = false;
            lastPollOk = false;
        }
    }

    bool isEnabled() const { return enabled && dbUrl.length() > 10; }
    bool isConnected() const { return isEnabled() && (lastPushOk || lastPollOk) && (millis() - lastSuccessMs < 60000); }
    int getLastHttpCode() const { return lastHttpCode; }
    const String& getLastError() const { return lastError; }
    uint32_t getLastSuccessAgoSec() const {
        return (lastSuccessMs > 0 && millis() >= lastSuccessMs) ? (millis() - lastSuccessMs) / 1000 : 0;
    }

    // Wysyła aktualny status kotła i czujnika BLE do /status.json w Firebase RTDB
    bool pushStatus(const String& statusJson) {
        if (!isEnabled() || WiFi.status() != WL_CONNECTED) return false;

        esp_task_wdt_reset();
        WiFiClientSecure client;
        client.setInsecure();
        client.setTimeout(8);

        HTTPClient http;
        http.setTimeout(8000);
        String url = buildEndpoint("/status.json");
        if (!http.begin(client, url)) {
            lastPushOk = false;
            lastError = "HTTP begin failed";
            return false;
        }
        http.addHeader("Content-Type", "application/json");
        int code = http.PUT(statusJson);
        lastHttpCode = code;
        http.end();
        esp_task_wdt_reset();

        if (code >= 200 && code < 300) {
            lastPushOk = true;
            lastSuccessMs = millis();
            lastError = "";
            return true;
        } else {
            lastPushOk = false;
            lastError = "PUT /status.json HTTP " + String(code);
            return false;
        }
    }

    // Pobiera oczekujący rozkaz z /cmd.json w Firebase RTDB
    // Zwraca true jeśli pobrano nowy, nieprzetworzony rozkaz (seq != lastProcessedSeq)
    bool pollCommand(String& outCmdJson, uint32_t& outSeq) {
        if (!isEnabled() || WiFi.status() != WL_CONNECTED) return false;

        esp_task_wdt_reset();
        WiFiClientSecure client;
        client.setInsecure();
        client.setTimeout(8);

        HTTPClient http;
        http.setTimeout(8000);
        String url = buildEndpoint("/cmd.json");
        if (!http.begin(client, url)) {
            lastPollOk = false;
            lastError = "HTTP begin failed";
            return false;
        }
        int code = http.GET();
        lastHttpCode = code;
        if (code <= 0) {
            Serial.printf("[FIREBASE DBG] GET /cmd.json -> %d (%s) | free=%lu B maxAlloc=%lu B\n",
                          code, http.errorToString(code).c_str(),
                          (unsigned long)ESP.getFreeHeap(), (unsigned long)ESP.getMaxAllocHeap());
        }
        String payload = "";
        if (code >= 200 && code < 300) {
            payload = http.getString();
        }
        http.end();
        esp_task_wdt_reset();

        if (code < 200 || code >= 300) {
            lastPollOk = false;
            lastError = "GET /cmd.json HTTP " + String(code);
            return false;
        }

        lastPollOk = true;
        lastSuccessMs = millis();
        lastError = "";
        payload.trim();
        if (payload.length() < 2 || payload == "null") return false;

        // Szukamy pola "seq"
        int seqIdx = payload.indexOf("\"seq\"");
        if (seqIdx < 0) return false;
        int colon = payload.indexOf(':', seqIdx);
        if (colon < 0) return false;
        uint32_t seq = (uint32_t)strtoul(payload.substring(colon + 1).c_str(), nullptr, 10);
        if (seq == 0 || seq == lastProcessedSeq) return false;

        outCmdJson = payload;
        outSeq = seq;
        return true;
    }

    void markCommandAcked(uint32_t seq) {
        lastProcessedSeq = seq;
        if (!isEnabled() || WiFi.status() != WL_CONNECTED) return;

        esp_task_wdt_reset();
        WiFiClientSecure client;
        client.setInsecure();
        client.setTimeout(8);

        HTTPClient http;
        http.setTimeout(8000);
        String url = buildEndpoint("/cmd_ack.json");
        if (http.begin(client, url)) {
            http.addHeader("Content-Type", "application/json");
            http.PUT("{\"seq\":" + String(seq) + ",\"ack\":true}");
            http.end();
        }
        esp_task_wdt_reset();
    }

    bool pushHistoryPoint(float bleTemp, int bleHum, float boilerTemp) {
        if (!isEnabled() || WiFi.status() != WL_CONNECTED) return false;
        esp_task_wdt_reset();
        WiFiClientSecure client;
        client.setInsecure();
        client.setTimeout(8);

        HTTPClient http;
        http.setTimeout(8000);
        String url = buildEndpoint("/history.json");
        if (!http.begin(client, url)) return false;

        http.addHeader("Content-Type", "application/json");
        String body = "{\"t\":{\".sv\":\"timestamp\"},\"v\":" + String(bleTemp, 1) +
                      ",\"h\":" + String(bleHum) +
                      ",\"bt\":" + String(boilerTemp, 1) + "}";
        int code = http.POST(body);
        http.end();
        esp_task_wdt_reset();
        return (code >= 200 && code < 300);
    }

    bool shouldPush(uint32_t now) {
        if (!isEnabled() || WiFi.status() != WL_CONNECTED) return false;
        if (now - lastPushMs >= 15000) {
            lastPushMs = now;
            return true;
        }
        return false;
    }

    bool shouldPollCmd(uint32_t now) {
        if (!isEnabled() || WiFi.status() != WL_CONNECTED) return false;
        if (now - lastCmdPollMs >= 5000) {
            lastCmdPollMs = now;
            return true;
        }
        return false;
    }

    void forceImmediatePush() {
        lastPushMs = 0;
    }
};

#else

class FirebaseSync {
public:
    void configure(bool, const char*, const char*) {}
    bool isEnabled() const { return false; }
    bool isConnected() const { return false; }
    int getLastHttpCode() const { return 0; }
    String getLastError() const { return ""; }
    uint32_t getLastSuccessAgoSec() const { return 0; }
    bool pushStatus(const String&) { return false; }
    bool pushHistoryPoint(float, int, float) { return false; }
    bool pollCommand(String&, uint32_t&) { return false; }
    void markCommandAcked(uint32_t) {}
    bool shouldPush(uint32_t) { return false; }
    bool shouldPollCmd(uint32_t) { return false; }
    void forceImmediatePush() {}
};

#endif // ESP32

#endif // FIREBASE_SYNC_H
