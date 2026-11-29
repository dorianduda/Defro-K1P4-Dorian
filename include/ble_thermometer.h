#ifndef BLE_THERMOMETER_H
#define BLE_THERMOMETER_H

#include <Arduino.h>

// ============================================================================
// STRUKTURA DANYCH CZUJNIKA XIAOMI (LYWSD03MMC / ATC_MiThermometer / PVVX)
// ============================================================================
struct BleSensorData {
    bool hasData = false;
    bool isConnected = false;    // Czy odebrano pakiet w ciągu ostatnich 30 minut
    float temperature = -99.9f;  // Temperatura w °C
    uint8_t humidity = 0;        // Wilgotność w %
    uint8_t battery = 0;         // Poziom baterii w % (0-100)
    uint16_t batteryMv = 0;      // Napięcie baterii w mV
    int8_t rssi = 0;             // Siła sygnału BLE w dBm (np. -65 dBm)
    uint8_t counter = 0;         // Licznik ramek
    uint32_t lastSeenMs = 0;     // Czas millis() ostatniego odebranego pakietu
    char macStr[18] = "";        // Wykryty adres MAC czujnika (np. "A4:C1:38:12:34:56")
    char targetMac[18] = "";     // Docelowy adres MAC (pusty = przyjmij pierwszy wykryty)
};

// ============================================================================
// DEKODER PAKIETÓW ROZGŁOSZENIOWYCH SERVICE DATA 0x181A (ATC / PVVX)
// ============================================================================
inline bool parseMiThermometerData(const uint8_t *p, size_t len, BleSensorData &out) {
    if (!p || len < 13) return false;

    if (len == 13) {
        // Format standardowy ATC1441 (Big-Endian)
        int16_t tempRaw = (int16_t)(((uint16_t)p[6] << 8) | p[7]);
        out.temperature = (float)tempRaw / 10.0f;
        out.humidity = p[8];
        out.battery = p[9];
        out.batteryMv = ((uint16_t)p[10] << 8) | p[11];
        out.counter = p[12];
        out.hasData = true;
        return true;
    } else if (len >= 15) {
        // Format PVVX (Little-Endian)
        int16_t tempRaw = (int16_t)((uint16_t)p[6] | ((uint16_t)p[7] << 8));
        out.temperature = (float)tempRaw / 100.0f;
        uint16_t humRaw = (uint16_t)p[8] | ((uint16_t)p[9] << 8);
        out.humidity = (uint8_t)(humRaw / 100);
        out.batteryMv = (uint16_t)p[10] | ((uint16_t)p[11] << 8);
        out.battery = p[12];
        out.counter = p[13];
        out.hasData = true;
        return true;
    }
    return false;
}

#if defined(ESP32)

#include <NimBLEDevice.h>

// Pojedynczy wpis w buforze historii odczytów BLE (8 bajtów)
// 1440 próbek * 8 B = 11.25 KB RAM (24h przy interwale 1 min / 10 dni przy 10 min)
struct BleHistoryPoint {
    uint32_t timestampSec;
    int16_t tempX100;
    uint8_t humidity;
    int8_t rssi;
};

class BleThermometer {
public:
    static const size_t HISTORY_CAPACITY = 1440;

private:
    BleSensorData data;
    BleHistoryPoint history[HISTORY_CAPACITY];
    size_t historyHead = 0;
    size_t historyCount = 0;
    mutable portMUX_TYPE dataMux = portMUX_INITIALIZER_UNLOCKED;
    bool enabled = true;
    volatile bool isScanning = false;
    volatile bool stopRequested = false;
    volatile bool scanNowRequested = false;
    volatile bool gotPacketThisScan = false;
    uint8_t retryCount = 0;
    bool retryScheduled = false;
    uint32_t retryAtMs = 0;
    uint32_t lastScanStartTime = 0;
    uint32_t lastScanTriggerTime = 0;
    uint32_t scanIntervalMs = 600000;   // Domyślnie co 10 minut (600 000 ms)
    uint32_t scanDurationSec = 15;      // Maks. czas okna nasłuchu (zatrzymuje się od razu po odbiorze)
    uint32_t activeScanDurationSec = 15;
    uint32_t activeScanDurationPendingSec = 15;
    bool scanPendingInitial = true;
    uint8_t consecutiveScanErrors = 0;  // Licznik zawieszeń/błędów startu stosu BLE
    uint32_t bleResetCount = 0;

    class AdvertisedDeviceCallbacks : public NimBLEScanCallbacks {
    private:
        BleThermometer* parent;
    public:
        AdvertisedDeviceCallbacks(BleThermometer* p) : parent(p) {}

        void onDiscovered(const NimBLEAdvertisedDevice* advertisedDevice) override {
            if (!advertisedDevice || !parent) return;

            // Sprawdzamy czy urządzenie rozgłasza usługę Environmental Sensing 0x181A
            if (!advertisedDevice->haveServiceData()) return;

            std::string serviceData = advertisedDevice->getServiceData(NimBLEUUID((uint16_t)0x181A));
            if (serviceData.empty()) {
                for (size_t i = 0; i < advertisedDevice->getServiceDataCount(); i++) {
                    if (advertisedDevice->getServiceDataUUID(i) == NimBLEUUID((uint16_t)0x181A)) {
                        serviceData = advertisedDevice->getServiceData(i);
                        break;
                    }
                }
            }

            if (serviceData.empty()) return;

            std::string devMac = advertisedDevice->getAddress().toString();

            // Odczyt filtra MAC pod sekcją krytyczną
            char targetCopy[18] = "";
            portENTER_CRITICAL(&parent->dataMux);
            strncpy(targetCopy, parent->data.targetMac, sizeof(targetCopy) - 1);
            targetCopy[sizeof(targetCopy) - 1] = '\0';
            portEXIT_CRITICAL(&parent->dataMux);

            if (strlen(targetCopy) > 0 && strcasecmp(targetCopy, devMac.c_str()) != 0) {
                return; // Inny czujnik - ignoruj
            }

            // Dekodowanie pakietu ATC / PVVX
            const uint8_t* payload = (const uint8_t*)serviceData.data();
            size_t payloadLen = serviceData.size();
            BleSensorData parsed;
            if (parseMiThermometerData(payload, payloadLen, parsed)) {
                int8_t rssiVal = (int8_t)advertisedDevice->getRSSI();
                uint32_t nowMs = millis();

                portENTER_CRITICAL(&parent->dataMux);
                parent->data.hasData = true;
                parent->data.isConnected = true;
                parent->data.temperature = parsed.temperature;
                parent->data.humidity = parsed.humidity;
                parent->data.battery = parsed.battery;
                parent->data.batteryMv = parsed.batteryMv;
                parent->data.counter = parsed.counter;
                parent->data.rssi = rssiVal;
                parent->data.lastSeenMs = nowMs;
                strncpy(parent->data.macStr, devMac.c_str(), sizeof(parent->data.macStr) - 1);
                parent->data.macStr[sizeof(parent->data.macStr) - 1] = '\0';

                // Zapisz dokładnie 1 punkt historii na okno skanowania (unikaj duplikatów w obrębie 1 skanu)
                if (!parent->gotPacketThisScan) {
                    int32_t tScaled = (int32_t)lroundf(parsed.temperature * 100.0f);
                    if (tScaled < -32000) tScaled = -32000;
                    if (tScaled > 32000) tScaled = 32000;
                    parent->history[parent->historyHead] = {
                        nowMs / 1000UL,
                        (int16_t)tScaled,
                        parsed.humidity,
                        rssiVal
                    };
                    parent->historyHead = (parent->historyHead + 1) % HISTORY_CAPACITY;
                    if (parent->historyCount < HISTORY_CAPACITY) {
                        parent->historyCount++;
                    }
                }
                portEXIT_CRITICAL(&parent->dataMux);

                Serial.printf("[BLE] Odebrano dane z czujnika Xiaomi (%s): Temp=%.1f°C Wilg=%u%% Bat=%u%% (%umV) RSSI=%ddBm\n",
                              devMac.c_str(), parsed.temperature,
                              parsed.humidity, parsed.battery, parsed.batteryMv, rssiVal);

                // Bezpieczne zatrzymanie skanowania w wątku głównym (unikanie deadlocka w callbacku FreeRTOS)
                parent->gotPacketThisScan = true;
                parent->retryCount = 0;
                parent->retryScheduled = false;
                parent->consecutiveScanErrors = 0;
                parent->stopRequested = true;
            }
        }

        void onScanEnd(const NimBLEScanResults& results, int reason) override {
            if (parent) {
                parent->isScanning = false;
                parent->consecutiveScanErrors = 0;
                if (!parent->gotPacketThisScan && parent->retryCount < 2) {
                    parent->retryCount++;
                    parent->retryScheduled = true;
                    parent->retryAtMs = millis() + 8000; // Szybka powtórka za 8s (do 2 prób)
                }
            }
        }
    };

    AdvertisedDeviceCallbacks* callbacks = nullptr;

    void configureScanner() {
        NimBLEDevice::init("");
        NimBLEScan* pBLEScan = NimBLEDevice::getScan();
        if (!callbacks) {
            callbacks = new AdvertisedDeviceCallbacks(this);
        }
        pBLEScan->setScanCallbacks(callbacks, true);
        pBLEScan->setActiveScan(false);     // Pasywny nasłuch - brak odpowiedzi scan response
        pBLEScan->setDuplicateFilter(false);// Nie odrzucaj identycznych ramek (np. przy stałej temperaturze)
        pBLEScan->setMaxResults(0);         // Nie buforuj zbędnych wyników w pamięci RAM

        // Parametry koegzystencji w milisekundach (NimBLE v2):
        // Interwał 100 ms (okres beaconów WiFi AP), okno nasłuchu BLE 55 ms (55% czasu) —
        // maksymalizuje niezawodność odbioru co 1 minutę, zostawiając 45 ms na cykl dla WiFi.
        pBLEScan->setInterval(100);
        pBLEScan->setWindow(55);
    }

public:
    BleThermometer() {
        data = BleSensorData();
    }

    void init(const char* targetMac = nullptr) {
        if (targetMac && strlen(targetMac) > 0) {
            portENTER_CRITICAL(&dataMux);
            strncpy(data.targetMac, targetMac, sizeof(data.targetMac) - 1);
            data.targetMac[sizeof(data.targetMac) - 1] = '\0';
            portEXIT_CRITICAL(&dataMux);
        }

        configureScanner();

        // Pierwszy skan zostanie wyzwolony 20 sekund po starcie
        scanPendingInitial = true;
        lastScanTriggerTime = millis();
    }

    // Watchdog BLE: miękki restart stosu NimBLE w razie zawieszenia skanera
    void resetBleStack() {
        Serial.println("[BLE WATCHDOG] Wykryto zawieszenie stosu BLE — restartuję kontroler NimBLE...");
        isScanning = false;
        stopRequested = false;
        retryScheduled = false;
        consecutiveScanErrors = 0;
        bleResetCount++;

        NimBLEDevice::deinit(false);
        delay(50);
        configureScanner();
        lastScanTriggerTime = millis();
        Serial.printf("[BLE WATCHDOG] Stos NimBLE zrestartowany pomyślnie (liczba resetów: %lu)\n", (unsigned long)bleResetCount);
    }

    uint32_t getResetCount() const {
        return bleResetCount;
    }

    void setEnabled(bool en) {
        enabled = en;
        if (!enabled && isScanning) {
            stopScan();
        }
    }

    bool isEnabled() const {
        return enabled;
    }

    void setTargetMac(const char* mac) {
        portENTER_CRITICAL(&dataMux);
        if (!mac) {
            data.targetMac[0] = '\0';
        } else {
            strncpy(data.targetMac, mac, sizeof(data.targetMac) - 1);
            data.targetMac[sizeof(data.targetMac) - 1] = '\0';
        }
        portEXIT_CRITICAL(&dataMux);
        Serial.printf("[BLE] Ustawiono filtr MAC czujnika: %s\n", (mac && mac[0]) ? mac : "(Auto-wykrywanie)");
    }

    void setIntervalMin(int minutes) {
        if (minutes < 1) minutes = 1;
        if (minutes > 60) minutes = 60;
        scanIntervalMs = (uint32_t)minutes * 60000;
    }

    void scheduleImmediateScan(uint32_t durationSec = 15) {
        activeScanDurationPendingSec = durationSec;
        scanNowRequested = true;
    }

    void startScan(uint32_t durationSec = 15, bool isRetry = false) {
        if (!enabled) return;
        if (!NimBLEDevice::isInitialized()) {
            configureScanner();
        }
        NimBLEScan* pBLEScan = NimBLEDevice::getScan();
        if (isScanning) return;

        // Jeśli kontroler NimBLE zgłasza aktywny skan mimo flagi isScanning == false, zatrzymaj go przed startem
        if (pBLEScan->isScanning()) {
            pBLEScan->stop();
        }

        stopRequested = false;
        gotPacketThisScan = false;
        retryScheduled = false;
        if (!isRetry) {
            retryCount = 0;
            lastScanTriggerTime = millis();
        }
        activeScanDurationSec = durationSec;
        pBLEScan->clearResults();
        lastScanStartTime = millis();

        // Start skanowania w tle (restart=true resetuje filtr kontrolera i gwarantuje świeży skan)
        if (pBLEScan->start(activeScanDurationSec * 1000, false, true)) {
            isScanning = true;
            Serial.printf("[BLE] Uruchomiono %s BLE na maks. %lu s...\n",
                          isRetry ? "ponowne skanowanie" : "skanowanie",
                          (unsigned long)activeScanDurationSec);
        } else {
            isScanning = false;
            consecutiveScanErrors++;
            Serial.printf("[BLE WARN] Nie udało się uruchomić skanowania BLE (próba %u/3)\n", consecutiveScanErrors);
            if (consecutiveScanErrors >= 3) {
                resetBleStack();
            }
        }
    }

    void stopScan() {
        stopRequested = false;
        scanNowRequested = false;
        retryScheduled = false;
        if (!isScanning) return;
        NimBLEDevice::getScan()->stop();
        isScanning = false;
        if (NimBLEDevice::isInitialized()) {
            NimBLEDevice::deinit(true);
            Serial.printf("[BLE] Zwolniono stos NimBLE po skanowaniu (wolny RAM: %lu B)\n", (unsigned long)ESP.getFreeHeap());
        }
    }

    bool getIsScanning() const {
        return isScanning;
    }

    const BleSensorData& getData() const {
        return data;
    }

    void getDataCopy(BleSensorData &out) const {
        portENTER_CRITICAL(&dataMux);
        out = data;
        portEXIT_CRITICAL(&dataMux);
    }

    size_t getHistoryCount() const {
        portENTER_CRITICAL(&dataMux);
        size_t c = historyCount;
        portEXIT_CRITICAL(&dataMux);
        return c;
    }

    size_t getHistoryCapacity() const {
        return HISTORY_CAPACITY;
    }

    String getHistoryJson(size_t limit = 120) const {
        if (limit < 1) limit = 1;
        if (limit > HISTORY_CAPACITY) limit = HISTORY_CAPACITY;

        size_t total = 0;
        size_t head = 0;
        portENTER_CRITICAL(&dataMux);
        total = historyCount;
        head = historyHead;
        portEXIT_CRITICAL(&dataMux);

        size_t count = (limit < total) ? limit : total;
        uint32_t nowSec = millis() / 1000UL;

        String tArr, vArr, hArr;
        tArr.reserve(count * 7 + 8);
        vArr.reserve(count * 6 + 8);
        hArr.reserve(count * 4 + 8);
        tArr = "[";
        vArr = "[";
        hArr = "[";

        if (count > 0) {
            size_t startIdx = (head + HISTORY_CAPACITY - count) % HISTORY_CAPACITY;
            BleHistoryPoint chunk[32];
            size_t processed = 0;
            while (processed < count) {
                size_t batch = count - processed;
                if (batch > 32) batch = 32;

                portENTER_CRITICAL(&dataMux);
                for (size_t i = 0; i < batch; i++) {
                    size_t idx = (startIdx + processed + i) % HISTORY_CAPACITY;
                    chunk[i] = history[idx];
                }
                portEXIT_CRITICAL(&dataMux);

                for (size_t i = 0; i < batch; i++) {
                    if (processed + i > 0) {
                        tArr += ',';
                        vArr += ',';
                        hArr += ',';
                    }
                    tArr += String(chunk[i].timestampSec);
                    vArr += String((float)chunk[i].tempX100 / 100.0f, 2);
                    hArr += String(chunk[i].humidity);
                }
                processed += batch;
            }
        }

        tArr += "]";
        vArr += "]";
        hArr += "]";

        String json;
        json.reserve(tArr.length() + vArr.length() + hArr.length() + 96);
        json = "{\"available\":true,\"now\":";
        json += String(nowSec);
        json += ",\"capacity\":";
        json += String((uint32_t)HISTORY_CAPACITY);
        json += ",\"total\":";
        json += String((uint32_t)total);
        json += ",\"t\":";
        json += tArr;
        json += ",\"v\":";
        json += vArr;
        json += ",\"h\":";
        json += hArr;
        json += "}";
        return json;
    }

    // Cykliczny nadzór wywoływany w loop()
    void poll(uint32_t now) {
        if (!enabled) return;

        // 1. Bezpieczne asynchroniczne zatrzymanie skanowania w wątku głównym
        if (stopRequested) {
            stopRequested = false;
            if (isScanning) {
                NimBLEDevice::getScan()->stop();
                isScanning = false;
                Serial.println("[BLE] Zatrzymano skanowanie BLE (odebrano ramkę z czujnika)");
            }
        }

        // 2. Sprawdzenie timeoutu ważności odczytu (30 minut bez odebranego pakietu = brak połączenia)
        portENTER_CRITICAL(&dataMux);
        bool stale = (data.hasData && data.isConnected && (now - data.lastSeenMs > 1800000));
        if (stale) {
            data.isConnected = false;
        }
        portEXIT_CRITICAL(&dataMux);
        if (stale) {
            Serial.println("[BLE WARN] Brak odczytu z czujnika Xiaomi przez ponad 30 minut!");
        }

        // 3. Żądanie natychmiastowego skanowania z wątku WWW (przycisk "Skanuj teraz" / zmiana konfiguracji)
        if (scanNowRequested && !isScanning) {
            scanNowRequested = false;
            scanPendingInitial = false;
            startScan(activeScanDurationPendingSec, false);
            return;
        }

        // 4. Wstępny start skanowania 20 sekund po uruchomieniu urządzenia
        if (scanPendingInitial && now >= 20000) {
            scanPendingInitial = false;
            startScan(scanDurationSec, false);
            return;
        }

        // 5. Watchdog skanera: jeśli zawiesił się bez wywołania onScanEnd
        if (isScanning) {
            if (now - lastScanStartTime >= (activeScanDurationSec + 4) * 1000) {
                isScanning = false;
                NimBLEDevice::getScan()->stop();
                consecutiveScanErrors++;
                Serial.printf("[BLE WARN] Timeout skanowania bez onScanEnd (próba %u/3)\n", consecutiveScanErrors);
                if (consecutiveScanErrors >= 3) {
                    resetBleStack();
                    return;
                }
                if (!gotPacketThisScan && retryCount < 2) {
                    retryCount++;
                    retryScheduled = true;
                    retryAtMs = now + 8000;
                }
            }
            return;
        }

        // 6. Szybka ponowna próba po 8s, jeśli poprzednie okno nie złapało pakietu (do 2 prób)
        if (retryScheduled && (int32_t)(now - retryAtMs) >= 0) {
            retryScheduled = false;
            startScan(scanDurationSec, true);
            return;
        }

        // 7. Cykliczne wyzwalanie skanowania co wyznaczony interwał (np. 1 lub 10 minut)
        if (!isScanning && (now - lastScanTriggerTime >= scanIntervalMs)) {
            startScan(scanDurationSec, false);
        }
    }
};

#else

// Pusta klasa zastępcza (stub) dla platform bez BLE (Wemos D1 Mini / ESP8266)
class BleThermometer {
private:
    BleSensorData data;
    bool enabled = false;
public:
    void init(const char* = nullptr) {}
    void setEnabled(bool en) { enabled = en; }
    bool isEnabled() const { return false; }
    void setTargetMac(const char*) {}
    void setIntervalMin(int) {}
    void scheduleImmediateScan(uint32_t = 15) {}
    void startScan(uint32_t = 15, bool = false) {}
    void stopScan() {}
    bool getIsScanning() const { return false; }
    const BleSensorData& getData() const { return data; }
    void getDataCopy(BleSensorData &out) const { out = data; }
    size_t getHistoryCount() const { return 0; }
    size_t getHistoryCapacity() const { return 0; }
    String getHistoryJson(size_t = 120) const {
        return "{\"available\":false,\"now\":0,\"capacity\":0,\"total\":0,\"t\":[],\"v\":[],\"h\":[]}";
    }
    uint32_t getResetCount() const { return 0; }
    void poll(uint32_t) {}
};

#endif // ESP32

#endif // BLE_THERMOMETER_H
