#include <Arduino.h>

#if defined(ESP32)
  #include <WiFi.h>
  #include <AsyncTCP.h>
  #include <ESPAsyncWebServer.h>
  #include <DNSServer.h>
  #include <LittleFS.h>
  #include <Update.h>
  #include <ArduinoOTA.h>
  #include <esp_task_wdt.h>
  #include <esp_system.h>
  #include <esp_wifi.h>
  using WebServerClass = AsyncWebServer;
#elif defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <ESP8266WebServer.h>
  #include <DNSServer.h>
  #include <LittleFS.h>
  #include <SoftwareSerial.h>
  using WebServerClass = ESP8266WebServer;
#else
  #error "Nieobsługiwana platforma! Wymagane ESP8266 lub ESP32."
#endif

#include "tech_protocol.h"
#include "web_page_gz.h"
#include "ble_thermometer.h"
#include "schedule_manager.h"
#include <time.h>

#if defined(ESP32)
// Rekurencyjny muteks FreeRTOS chroniący współdzielony stan (parser, kolejka, LittleFS)
// między główną pętlą loop() a asynchronicznym serwerem WWW (zadanie async_tcp).
SemaphoreHandle_t appMutex = nullptr;

struct StateLock {
    bool locked = false;
    explicit StateLock(uint32_t waitMs = 400) {
        if (appMutex) {
            locked = (xSemaphoreTakeRecursive(appMutex, pdMS_TO_TICKS(waitMs)) == pdTRUE);
        } else {
            locked = true;
        }
    }
    ~StateLock() {
        if (locked && appMutex) {
            xSemaphoreGiveRecursive(appMutex);
        }
    }
};
#else
struct StateLock {
    bool locked = true;
    explicit StateLock(uint32_t = 0) {}
};
#endif

// Trwałe archiwum błędów CRC w pamięci Flash (LittleFS: 2 x 128 KB = 256 KB max)
static const char* CRC_LOG_FILE = "/crc_errors.txt";
static const char* CRC_LOG_PREV = "/crc_errors.prev.txt";
static const size_t CRC_LOG_MAX_BYTES = 131072;
bool fsReady = false;
bool wroteBootBanner = false;
uint32_t lastFlushedErrorId = 0;
uint32_t lastFlashFlushMs = 0;
uint32_t flashErrorsBytes = 0;

// Trwała konfiguracja nastaw palnika i kotła (LittleFS)
static const char* BOILER_SETTINGS_FILE = "/boiler_settings.json";
static const char* SCHEDULE_FILE = "/schedule.json";

ScheduleManager scheduleMgr;
int lastActiveScheduleIdx = -1;
bool manualClockSet = false;
uint32_t manualBaseUnixLocal = 0;
uint32_t manualSetMs = 0;

void loadSchedule() {
    if (!fsReady || !LittleFS.exists(SCHEDULE_FILE)) return;
    File f = LittleFS.open(SCHEDULE_FILE, "r");
    if (!f) return;
    String content = f.readString();
    f.close();
    if (scheduleMgr.parseJsonPayload(content)) {
        Serial.printf("[SCHED] Załadowano harmonogram: %s, reguł: %u\n",
                      scheduleMgr.scheduleEnabled ? "WŁĄCZONY" : "WYŁĄCZONY",
                      (unsigned int)scheduleMgr.ruleCount);
    }
}

void saveSchedule() {
    if (!fsReady) return;
    File f = LittleFS.open(SCHEDULE_FILE, "w");
    if (!f) return;
    f.print(scheduleMgr.serializeJson());
    f.close();
}

struct BoilerSettings {
    int czasPodawania = 12;         // [s] domyślnie 12
    int przerwaPodawania = 70;      // [s] domyślnie 70
    int silaNadmuchu = 29;          // [%] domyślnie 29
    int pracaPodtrzymania = 7;      // [s] domyślnie 7 (i z 0x15A7)
    int przerwaPodtrzymania = 80;   // [min] domyślnie 80
    int wentylatorPraca = 10;       // [s] domyślnie 10
    int wentylatorPrzerwa = 20;     // [min] domyślnie 20
    int histerezaCO = 2;            // [°C] domyślnie 2
    int histerezaCWU = 5;           // [°C] domyślnie 5
    int tempZalaczeniaPomp = 45;    // [°C] domyślnie 45
    char bleMac[18] = "";           // Adres MAC czujnika Xiaomi BLE (pusty = dowolny pierwszy wykryty)
    int bleIntervalMin = 10;        // Interwał odpytywania BLE (w minutach, domyślnie 10)
    bool bleEnabled = true;         // Włączenie obsługi czujnika BLE
    bool emulateReg = true;         // Emulacja regulatora pokojowego TECH ST-280
    bool wifiStaEnabled = true;     // Włączenie połączenia z domowym routerem WiFi
    char wifiSsid[33] = "";         // SSID domowego routera WiFi (pusty = tylko AP)
    char wifiPass[65] = "";         // Hasło domowego routera WiFi
};
BoilerSettings boilerSettings;

bool needReboot = false;
uint32_t rebootTime = 0;
uint32_t pendingWifiApplyMs = 0;

void loadBoilerSettings() {
    if (!fsReady || !LittleFS.exists(BOILER_SETTINGS_FILE)) return;
    File f = LittleFS.open(BOILER_SETTINGS_FILE, "r");
    if (!f) return;
    String content = f.readString();
    f.close();

    auto parseVal = [&](const char *key, int &target) {
        int idx = content.indexOf(key);
        if (idx >= 0) {
            int colon = content.indexOf(':', idx);
            if (colon >= 0) {
                target = content.substring(colon + 1).toInt();
            }
        }
    };

    auto parseStr = [&](const char *key, char *target, size_t maxLen) {
        int idx = content.indexOf(key);
        if (idx >= 0) {
            int colon = content.indexOf(':', idx);
            if (colon >= 0) {
                int quote1 = content.indexOf('"', colon);
                if (quote1 >= 0) {
                    int quote2 = content.indexOf('"', quote1 + 1);
                    if (quote2 >= 0) {
                        String s = content.substring(quote1 + 1, quote2);
                        strncpy(target, s.c_str(), maxLen - 1);
                        target[maxLen - 1] = '\0';
                    }
                }
            }
        }
    };

    auto parseBool = [&](const char *key, bool &target) {
        int idx = content.indexOf(key);
        if (idx >= 0) {
            int colon = content.indexOf(':', idx);
            if (colon >= 0) {
                String sub = content.substring(colon + 1, colon + 8);
                if (sub.indexOf("true") >= 0 || sub.indexOf("1") >= 0) target = true;
                else if (sub.indexOf("false") >= 0 || sub.indexOf("0") >= 0) target = false;
            }
        }
    };

    parseVal("\"czasPodawania\"", boilerSettings.czasPodawania);
    parseVal("\"przerwaPodawania\"", boilerSettings.przerwaPodawania);
    parseVal("\"silaNadmuchu\"", boilerSettings.silaNadmuchu);
    parseVal("\"pracaPodtrzymania\"", boilerSettings.pracaPodtrzymania);
    parseVal("\"przerwaPodtrzymania\"", boilerSettings.przerwaPodtrzymania);
    parseVal("\"wentylatorPraca\"", boilerSettings.wentylatorPraca);
    parseVal("\"wentylatorPrzerwa\"", boilerSettings.wentylatorPrzerwa);
    parseVal("\"histerezaCO\"", boilerSettings.histerezaCO);
    parseVal("\"histerezaCWU\"", boilerSettings.histerezaCWU);
    parseVal("\"tempZalaczeniaPomp\"", boilerSettings.tempZalaczeniaPomp);
    parseStr("\"bleMac\"", boilerSettings.bleMac, sizeof(boilerSettings.bleMac));
    parseVal("\"bleIntervalMin\"", boilerSettings.bleIntervalMin);
    parseBool("\"bleEnabled\"", boilerSettings.bleEnabled);
    parseBool("\"emulateReg\"", boilerSettings.emulateReg);
    parseBool("\"wifiStaEnabled\"", boilerSettings.wifiStaEnabled);
    parseStr("\"wifiSsid\"", boilerSettings.wifiSsid, sizeof(boilerSettings.wifiSsid));
    parseStr("\"wifiPass\"", boilerSettings.wifiPass, sizeof(boilerSettings.wifiPass));
}

void saveBoilerSettings() {
    if (!fsReady) return;
    File f = LittleFS.open(BOILER_SETTINGS_FILE, "w");
    if (!f) return;
    f.printf("{\"czasPodawania\":%d,\"przerwaPodawania\":%d,\"silaNadmuchu\":%d,\"pracaPodtrzymania\":%d,\"przerwaPodtrzymania\":%d,\"wentylatorPraca\":%d,\"wentylatorPrzerwa\":%d,\"histerezaCO\":%d,\"histerezaCWU\":%d,\"tempZalaczeniaPomp\":%d,\"bleMac\":\"%s\",\"bleIntervalMin\":%d,\"bleEnabled\":%s,\"emulateReg\":%s,\"wifiStaEnabled\":%s,\"wifiSsid\":\"%s\",\"wifiPass\":\"%s\"}\n",
             boilerSettings.czasPodawania,
             boilerSettings.przerwaPodawania,
             boilerSettings.silaNadmuchu,
             boilerSettings.pracaPodtrzymania,
             boilerSettings.przerwaPodtrzymania,
             boilerSettings.wentylatorPraca,
             boilerSettings.wentylatorPrzerwa,
             boilerSettings.histerezaCO,
             boilerSettings.histerezaCWU,
             boilerSettings.tempZalaczeniaPomp,
             boilerSettings.bleMac,
             boilerSettings.bleIntervalMin,
             boilerSettings.bleEnabled ? "true" : "false",
             boilerSettings.emulateReg ? "true" : "false",
             boilerSettings.wifiStaEnabled ? "true" : "false",
             boilerSettings.wifiSsid,
             boilerSettings.wifiPass);
    f.close();
}

// ============================================================================
// KONFIGURACJA SPRZĘTOWA I PINY (WEMOS D1 MINI & ESP32-C3 SUPERMINI)
// ============================================================================

#if defined(ESP32)
  // ESP32-C3 SuperMini: dedykowany sprzętowy port UART0 (U0RXD / U0TXD)
  // GPIO20 = RX (Pin 7 lewego rzędu, odbiór z transoptora U3 Pin 4)
  // GPIO21 = TX (Pin 8 lewego rzędu, nadawanie do transoptora U4 Pin 1)
  #define TECH_RX_PIN             20
  #define TECH_TX_PIN             21
  #define DEVICE_CHIP_NAME        "ESP32-C3 SuperMini"
  #define AP_DEFAULT_SSID         "DEFRO-K1P4-ESP32"
#else
  // Wemos D1 Mini (ESP8266): programowy SoftwareSerial na pinach D5 i D6
  // D5 = GPIO14 (Odbiór RX z konwertera poziomów LV1 / transoptora U3 Pin 4)
  // D6 = GPIO12 (Nadawanie TX do konwertera poziomów LV2 / transoptora U4 Pin 1)
  #define TECH_RX_PIN             D5
  #define TECH_TX_PIN             D6
  #define DEVICE_CHIP_NAME        "Wemos D1 Mini (ESP8266)"
  #define AP_DEFAULT_SSID         "DEFRO-K1P4-WEMOS"
#endif

// Wybór typu interfejsu sprzętowego:
// - false: 4-kanałowy konwerter poziomów logicznych 3.3V/5V (nieodwracający) -> programowa inwersja włączona (DOMYŚLNE)
// - true:  układ na transoptorach H11L1M lub tranzystorach BC547 (sprzętowo odwracający) -> programowa inwersja wyłączona
#if defined(ESP32)
  // Płytka PCB z transoptorami H11L1M (sprzętowo odwracającymi) -> programowa inwersja wyłączona
  #define USE_TRANSISTOR_INVERTER   true
#else
  // Wemos D1 Mini z nieodwracającym konwerterem poziomów logicznych 3.3V/5V -> programowa inwersja włączona
  #define USE_TRANSISTOR_INVERTER   false
#endif

#if USE_TRANSISTOR_INVERTER
  #define TECH_SERIAL_INVERT      false
#else
  #define TECH_SERIAL_INVERT      true
#endif

// Konfiguracja punktu dostępowego WiFi (Access Point)
const char* AP_SSID = AP_DEFAULT_SSID;
const char* AP_PASS = "defro1234"; // Min. 8 znaków lub pusty "" dla sieci otwartej
const IPAddress AP_IP(192, 168, 4, 1);
const IPAddress AP_NETMASK(255, 255, 255, 0);

// ============================================================================
// OBIEKTY GLOBALNE
// ============================================================================
#if defined(ESP32)
  HardwareSerial techSerial(1); // Sprzętowy UART1 (wolny od logów systemowych ESP-IDF z UART0!)
#else
  SoftwareSerial techSerial(TECH_RX_PIN, TECH_TX_PIN, TECH_SERIAL_INVERT);
#endif

TechProtocolParser parser;
WebServerClass server(80);
DNSServer dnsServer;
BleThermometer bleSensor;

// ============================================================================
// WATCHDOG I AUTO-NAPRAWA SYSTEMU (ESP32-C3 / ESP8266)
// ============================================================================
#if defined(ESP32)
  volatile bool apRunning = false;
  volatile uint32_t apLastEventMs = 0;
  volatile uint32_t lastHttpActivityMs = 0;
  volatile bool otaInProgress = false;
  bool otaUploadOk = false;
  String otaErrorMsg = "";
  uint32_t wifiRecoveryCount = 0;
  uint8_t consecutiveApFailures = 0;
  uint8_t consecutiveLowHeapCount = 0;
  char resetReasonStr[24] = "Normal";

  void initResetReasonStr() {
      switch (esp_reset_reason()) {
          case ESP_RST_POWERON:   strncpy(resetReasonStr, "PowerOn", sizeof(resetReasonStr)); break;
          case ESP_RST_EXT:       strncpy(resetReasonStr, "External", sizeof(resetReasonStr)); break;
          case ESP_RST_SW:        strncpy(resetReasonStr, "Software", sizeof(resetReasonStr)); break;
          case ESP_RST_PANIC:     strncpy(resetReasonStr, "Panic", sizeof(resetReasonStr)); break;
          case ESP_RST_INT_WDT:   strncpy(resetReasonStr, "IntWDT", sizeof(resetReasonStr)); break;
          case ESP_RST_TASK_WDT:  strncpy(resetReasonStr, "TaskWDT", sizeof(resetReasonStr)); break;
          case ESP_RST_WDT:       strncpy(resetReasonStr, "OtherWDT", sizeof(resetReasonStr)); break;
          case ESP_RST_BROWNOUT:  strncpy(resetReasonStr, "Brownout", sizeof(resetReasonStr)); break;
          case ESP_RST_DEEPSLEEP: strncpy(resetReasonStr, "DeepSleep", sizeof(resetReasonStr)); break;
          default:                strncpy(resetReasonStr, "Unknown", sizeof(resetReasonStr)); break;
      }
      resetReasonStr[sizeof(resetReasonStr) - 1] = '\0';
  }

  void onWiFiEvent(WiFiEvent_t event) {
      apLastEventMs = millis();
      switch (event) {
          case ARDUINO_EVENT_WIFI_AP_START:
              apRunning = true;
              Serial.println("[WIFI EVT] Access Point uruchomiony");
              break;
          case ARDUINO_EVENT_WIFI_AP_STOP:
              apRunning = false;
              Serial.println("[WIFI EVT] UWAGA: Access Point zatrzymany!");
              break;
          case ARDUINO_EVENT_WIFI_AP_STACONNECTED:
              Serial.printf("[WIFI EVT] Klient połączony (stacje: %u)\n", WiFi.softAPgetStationNum());
              break;
          case ARDUINO_EVENT_WIFI_AP_STADISCONNECTED:
              Serial.printf("[WIFI EVT] Klient rozłączony (stacje: %u)\n", WiFi.softAPgetStationNum());
              break;
          case ARDUINO_EVENT_WIFI_STA_GOT_IP:
              Serial.printf("[WIFI STA] Połączono z routerem! IP: http://%s\n", WiFi.localIP().toString().c_str());
              break;
          case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
              Serial.println("[WIFI STA] Rozłączono z routerem");
              break;
          default:
              break;
      }
  }
#endif

bool startSoftAPAndDNS();

void connectHomeWiFi() {
#if defined(ESP32)
    if (boilerSettings.wifiStaEnabled && strlen(boilerSettings.wifiSsid) > 0) {
        WiFi.mode(WIFI_AP_STA);
        WiFi.setAutoReconnect(false);
        WiFi.begin(boilerSettings.wifiSsid, boilerSettings.wifiPass);
        Serial.printf("[WIFI STA] Łączenie z domową siecią '%s'...\n", boilerSettings.wifiSsid);
    } else {
        WiFi.setAutoReconnect(false);
        WiFi.disconnect(true);
        WiFi.mode(WIFI_AP);
        if (!apRunning) {
            startSoftAPAndDNS();
        }
        Serial.println("[WIFI STA] Połączenie z domowym WiFi wyłączone — aktywny tylko lokalny Access Point.");
    }
#endif
}

bool startSoftAPAndDNS() {
    WiFi.persistent(false);
#if defined(ESP32)
    bool wantSta = boilerSettings.wifiStaEnabled && strlen(boilerSettings.wifiSsid) > 0;
    WiFi.mode(wantSta ? WIFI_AP_STA : WIFI_AP);
#else
    WiFi.mode(WIFI_AP);
#endif
    WiFi.softAPConfig(AP_IP, AP_IP, AP_NETMASK);
#if defined(ESP32)
    esp_wifi_set_ps(WIFI_PS_NONE);
    bool apOk = (strlen(AP_PASS) >= 8) ? WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 4) : WiFi.softAP(AP_SSID, nullptr, 1, 0, 4);
    WiFi.setSleep(false);
    // ESP32-C3 SuperMini: 13 dBm zapobiega przesterowaniu anteny ceramicznej i spadkom LDO (wyższe dBm ukrywa AP i blokuje STA)
    WiFi.setTxPower(WIFI_POWER_13dBm);
    if (apOk) {
        apRunning = true;
    }
    if (wantSta) {
        WiFi.setAutoReconnect(false);
        WiFi.begin(boilerSettings.wifiSsid, boilerSettings.wifiPass);
    }
#else
    WiFi.setSleepMode(WIFI_NONE_SLEEP);
    bool apOk = (strlen(AP_PASS) >= 8) ? WiFi.softAP(AP_SSID, AP_PASS) : WiFi.softAP(AP_SSID);
#endif
    dnsServer.stop();
    dnsServer.start(53, "*", AP_IP);
    return apOk;
}

// ============================================================================
// TIMING I ZARZĄDZANIE MAGISTRALĄ RS (INTER-FRAME DELAY & BUS TIMING)
// Źródło: badania CTechManager (Elektroda topic2689981 / agirilovich)
// ============================================================================
// Czas oczekiwania (ciszy na linii) od momentu odebrania pełnej ramki z kotła
// do wysłania odpowiedzi regulatora lub bezpośredniej komendy.
// Kocioł po nadaniu ramki potrzebuje ~15-25 ms na przetworzenie danych i przełączenie w tryb nasłuchu RX.
// Wartość 20 ms jest optymalnym "złotym środkiem" (przed timeoutem kotła ~45-50 ms).
static const uint32_t TECH_INTERFRAME_DELAY_MS = 20;

// Minimalny odstęp między własnymi próbami nadawania (gdy kocioł jest offline na biurku)
static const uint32_t TECH_OFFLINE_TX_INTERVAL_MS = 500;

// Deklaracje wyprzedzające (forward declarations)
void pollTechSerial();
void flushErrorsToFlash(bool force = false);

// ============================================================================
// EMULACJA MODUŁÓW (REGULATOR POKOJOWY TECH & MODUŁ ETHERNET) & KOLEJKA ROZKAZÓW
// ============================================================================
bool emulateRoomReg = true;         // Automatyczna emulacja regulatora pokojowego
float virtualRoomTemp = 21.5f;      // Wirtualna temperatura pokojowa przekazywana do kotła
float virtualRoomTempSet = 22.0f;   // Zadana temperatura pokojowa

// Trwałe wartości zadane synchronizowane z regulatorem pokojowym aż do potwierdzenia przez kocioł
int16_t targetCOSet = -1;
uint32_t targetCOExpiry = 0;

int16_t targetCWUSet = -1;
uint32_t targetCWUExpiry = 0;

int16_t targetValve1Set = -1;
uint32_t targetValve1Expiry = 0;

int16_t targetPumpMode = -1;
uint32_t targetPumpModeExpiry = 0;
uint32_t targetPumpModeRetry = 0;

bool needRoomRegReply = false;
uint32_t nextRoomRegReplyTime = 0;
uint16_t activeMasterAddr = TECH_ADDR_ROOM_REG; // Domyślnie 0xFFFA (Regulator) lub 0xFFF8 (GSM)

bool needEthernetReply = false;
uint32_t nextEthernetReplyTime = 0;

bool needCmdSend = false;
uint32_t nextCmdSendTime = 0;

uint32_t lastTxEndTime = 0;

// Pomocnicza funkcja bezpiecznego nadawania z precyzyjnym czasem zajętości magistrali
inline void sendTechRaw(const uint8_t *buf, size_t len) {
    techSerial.write(buf, len);
#if defined(ESP32)
    techSerial.flush(); // Sprzętowo czeka, aż wszystkie bajty opuszczą rejestr nadajnika FIFO
    lastTxEndTime = millis();
#else
    // SoftwareSerial (ESP8266): 9600 Bd (10 bitów/bajt) = ~1.042 ms/bajt
    uint32_t txDurationMs = (len * 105) / 100 + 2;
    lastTxEndTime = millis() + txDurationMs;
#endif
}

// Kolejka bezpośrednich rozkazów zapisu pojedynczych lub podwójnych rejestrów
struct WriteCmd {
    uint16_t reg;
    uint16_t val;
    uint16_t reg2;
    uint16_t val2;
};
const size_t CMD_QUEUE_SIZE = 12;
WriteCmd cmdQueue[CMD_QUEUE_SIZE];
size_t cmdQueueCount = 0;

void queueWriteCommand(uint16_t reg, uint16_t val, uint16_t reg2 = 0, uint16_t val2 = 0) {
    if (cmdQueueCount < CMD_QUEUE_SIZE) {
        cmdQueue[cmdQueueCount++] = {reg, val, reg2, val2};
        Serial.printf("[TECH QUEUE] Reg=0x%04X Val=%u (w kolejce: %u)\n", reg, val, cmdQueueCount);
    } else {
        Serial.printf("[TECH QUEUE FULL] Odrzucono Reg=0x%04X Val=%u\n", reg, val);
    }
}

void logTxFrame(uint16_t addr, const char *prefix, const uint8_t *buf, size_t len) {
    String msg = prefix;
    TechProtocolParser::appendHex(msg, buf, len);
    parser.logger.addFrame(addr, len, msg);
}

void executePendingCommands() {
    if (cmdQueueCount == 0) return;

    uint32_t now = millis();

    // Gdy kocioł jest online, nadajemy TYLKO w wyznaczonym oknie (inter-frame delay po zakończeniu ramki kotła)
    if (parser.data.isConnected) {
        if (!needCmdSend || now < nextCmdSendTime) return;
    } else {
        // Gdy kocioł jest offline (np. testy na biurku), zezwalamy na wysyłkę co 500 ms
        if (now - lastTxEndTime < TECH_OFFLINE_TX_INTERVAL_MS) return;
    }

    // Ochrona magistrali (Carrier Sense / CSMA): jeśli na magistrali pojawiły się nowe bajty,
    // kocioł już zaczął nadawać, lub poprzednia transmisja jeszcze trwa, rezygnujemy z wysyłki!
    if (parser.inFrame || parser.bufIndex > 0 || techSerial.available() > 0 || now < lastTxEndTime) {
        needCmdSend = false;
        nextCmdSendTime = 0;
        return;
    }

    needCmdSend = false;
    nextCmdSendTime = 0;

    WriteCmd cmd = cmdQueue[0];
    for (size_t i = 0; i < cmdQueueCount - 1; i++) {
        cmdQueue[i] = cmdQueue[i + 1];
    }
    cmdQueueCount--;

    uint8_t txBuf[32];
    size_t txLen = (cmd.reg2 != 0)
        ? TechProtocolParser::buildWriteComboFrame(txBuf, cmd.reg, cmd.val, cmd.reg2, cmd.val2, TECH_ADDR_BROADCAST)
        : TechProtocolParser::buildWriteFrame(txBuf, cmd.reg, cmd.val, TECH_ADDR_BROADCAST);

    sendTechRaw(txBuf, txLen);

    logTxFrame(0x0000, "[TX CMD] ", txBuf, txLen);
    Serial.printf("[TECH TX CMD] Reg=0x%04X Val=%u Reg2=0x%04X Val2=%u (%uB, pozostało w kolejce: %u)\n",
                  cmd.reg, cmd.val, cmd.reg2, cmd.val2, txLen, cmdQueueCount);
}

// ============================================================================
// AUTOMATYCZNE WYKONYWANIE HARMONOGRAMU (CO ORAZ ZAWÓR 3-/4-DROŻNY)
// ============================================================================

bool getCurrentClock(int &wday, int &hour, int &minute, const char* &source) {
    time_t nowSec = time(nullptr);
    if (nowSec > 1700000000L) {
        struct tm tmNow;
        localtime_r(&nowSec, &tmNow);
        wday = tmNow.tm_wday;
        hour = tmNow.tm_hour;
        minute = tmNow.tm_min;
        source = "NTP";
        return true;
    }
    if (parser.data.isConnected && parser.data.boilerHour >= 0 && parser.data.boilerMinute >= 0 &&
        (millis() - parser.data.lastBoilerTimeMs) < 120000UL) {
        wday = (parser.data.boilerWday >= 0 && parser.data.boilerWday <= 6) ? parser.data.boilerWday : 1;
        hour = parser.data.boilerHour;
        minute = parser.data.boilerMinute;
        source = "Kocioł";
        return true;
    }
    if (manualClockSet) {
        uint32_t elapsedSec = (millis() - manualSetMs) / 1000UL;
        uint32_t localSec = manualBaseUnixLocal + elapsedSec;
        uint32_t secOfDay = localSec % 86400UL;
        hour = (int)(secOfDay / 3600UL);
        minute = (int)((secOfDay % 3600UL) / 60UL);
        wday = (int)(((localSec / 86400UL) + 4UL) % 7UL);
        source = "Przeglądarka";
        return true;
    }
    wday = 0;
    hour = 0;
    minute = 0;
    source = "Brak czasu";
    return false;
}

void applyScheduleNow(bool forceApply = false) {
    if (!scheduleMgr.scheduleEnabled) {
        lastActiveScheduleIdx = -1;
        return;
    }
    int wday = 0, hour = 0, minute = 0;
    const char *src = nullptr;
    if (!getCurrentClock(wday, hour, minute, src)) {
        return;
    }

    uint16_t minOfDay = (uint16_t)(hour * 60 + minute);
    int activeIdx = scheduleMgr.findActiveRuleIndex(wday, minOfDay);
    if (activeIdx < 0) {
        lastActiveScheduleIdx = -1;
        return;
    }

    if (activeIdx == lastActiveScheduleIdx && !forceApply) {
        return;
    }

    if (!parser.data.isConnected) {
        return;
    }

    const ScheduleRule &r = scheduleMgr.rules[activeIdx];
    if (r.tempCO >= 40 && r.tempCO <= 85 && (int)parser.data.tempCOSet != r.tempCO) {
        queueWriteCommand(REG_WRITE_TEMP_CO_REG, (uint16_t)r.tempCO);
        if (emulateRoomReg) {
            targetCOSet = r.tempCO;
            targetCOExpiry = millis() + 15000;
        }
        Serial.printf("[SCHED] Reguła #%d (%02d:%02d %s) -> Zadana CO=%d°C\n",
                      activeIdx + 1, hour, minute, src, (int)r.tempCO);
    }

    if (r.tempValve1 >= 15 && r.tempValve1 <= 85 && (int)parser.data.tempZawor1Set != r.tempValve1) {
        queueWriteCommand(REG_WRITE_VALVE_INDEX, 0x0001, REG_WRITE_TEMP_VALVE1_REG, (uint16_t)r.tempValve1);
        if (emulateRoomReg) {
            targetValve1Set = r.tempValve1;
            targetValve1Expiry = millis() + 15000;
        }
        Serial.printf("[SCHED] Reguła #%d (%02d:%02d %s) -> Zadana Zaworu 1=%d°C\n",
                      activeIdx + 1, hour, minute, src, (int)r.tempValve1);
    }

    lastActiveScheduleIdx = activeIdx;
}

String buildScheduleStatusJson() {
    int wday = 0, hour = 0, minute = 0;
    const char *src = nullptr;
    bool timeOk = getCurrentClock(wday, hour, minute, src);
    int activeIdx = timeOk ? scheduleMgr.findActiveRuleIndex(wday, (uint16_t)(hour * 60 + minute)) : -1;

    char timeBuf[8];
    if (timeOk) snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", hour, minute);
    else snprintf(timeBuf, sizeof(timeBuf), "--:--");

    String sched = scheduleMgr.serializeJson();
    // Doklejamy metadane czasu i aktywnej reguły przed końcowym '}'
    String prefix = "{\"time_ok\":";
    prefix += timeOk ? "true" : "false";
    prefix += ",\"time_str\":\"";
    prefix += timeBuf;
    prefix += "\",\"time_src\":\"";
    prefix += src;
    prefix += "\",\"wday\":";
    prefix += String(wday);
    prefix += ",\"active_idx\":";
    prefix += String(activeIdx);
    prefix += ",";
    return prefix + sched.substring(1);
}

// ============================================================================
// OBSŁUGA STRONY WWW I API (WSPÓLNA LOGIKA + ASYNC ESP32 / SYNC ESP8266)
// ============================================================================

String buildStatusJson() {
    TechBoilerData &d = parser.data;

    // Sprawdzenie czy połączenie nie wygasło (brak ramek przez 8 sekund)
    bool isAlive = d.isConnected && ((millis() - d.lastFrameTime) < 8000);
    BleSensorData bData;
    bleSensor.getDataCopy(bData);

    String json;
    json.reserve(2200);
    json = "{";
    json += "\"connected\":" + String(isAlive ? "true" : "false") + ",";
    json += "\"device\":\"" DEVICE_CHIP_NAME "\",";
    json += "\"temp_co\":" + String(d.tempCO, 1) + ",";
    json += "\"temp_co_set\":" + String(d.tempCOSet, 1) + ",";
    json += "\"temp_cwu\":" + String(d.tempCWU, 1) + ",";
    json += "\"temp_cwu_set\":" + String(d.tempCWUSet, 1) + ",";
    json += "\"last_addr\":" + String(d.lastAddr) + ",";
    json += "\"temp_spalin\":" + String(d.tempSpalin, 1) + ",";
    json += "\"temp_podajnik\":" + String(d.tempPodajnik, 1) + ",";
    json += "\"temp_powrot\":" + String(d.tempPowrot, 1) + ",";
    json += "\"temp_zewn\":" + String(d.tempZewnetrzna, 1) + ",";
    json += "\"temp_zawor1\":" + String(d.tempZawor1, 1) + ",";
    json += "\"temp_zawor1_set\":" + String(d.tempZawor1Set, 1) + ",";
    json += "\"zawor_otwarcie\":" + String(d.zaworOtwarcie) + ",";
    json += "\"zawor_praca\":" + String(d.zaworPraca ? "true" : "false") + ",";
    json += "\"zawor_typ\":" + String(d.zaworTyp) + ",";
    json += "\"has_valve\":" + String(d.hasValveData ? "true" : "false") + ",";
    json += "\"nadmuch\":" + String(boilerSettings.silaNadmuchu) + ",";
    json += "\"nadmuch_praca\":" + String(d.nadmuchPraca ? "true" : "false") + ",";
    json += "\"has_fan\":" + String(d.hasFanData ? "true" : "false") + ",";
    json += "\"czas_podawania\":" + String(boilerSettings.czasPodawania) + ",";
    json += "\"przerwa_podawania\":" + String(boilerSettings.przerwaPodawania) + ",";
    json += "\"sila_nadmuchu\":" + String(boilerSettings.silaNadmuchu) + ",";
    json += "\"praca_podtrzymania\":" + String((d.pracaPodtrzymania > 0) ? d.pracaPodtrzymania : boilerSettings.pracaPodtrzymania) + ",";
    json += "\"przerwa_podtrzymania\":" + String(boilerSettings.przerwaPodtrzymania) + ",";
    json += "\"wentylator_praca\":" + String(boilerSettings.wentylatorPraca) + ",";
    json += "\"wentylator_przerwa\":" + String(boilerSettings.wentylatorPrzerwa) + ",";
    json += "\"histereza_co\":" + String(boilerSettings.histerezaCO) + ",";
    json += "\"histereza_cwu\":" + String(boilerSettings.histerezaCWU) + ",";
    json += "\"temp_zalaczenia_pomp\":" + String(boilerSettings.tempZalaczeniaPomp) + ",";
    json += "\"soft_version\":\"DEFRO K1P4 3.6.5G/1.6.1\",";
    json += "\"pompa_co\":" + String(d.pompaCO ? "true" : "false") + ",";
    json += "\"pompa_cwu\":" + String(d.pompaCWU ? "true" : "false") + ",";
    json += "\"pompa_podlogowa\":" + String(d.pompaPodlogowa ? "true" : "false") + ",";
    json += "\"pompa_cyrkulacja\":" + String(d.pompaCyrkulacja ? "true" : "false") + ",";
    json += "\"has_floor_pump\":" + String(d.hasFloorPump ? "true" : "false") + ",";
    json += "\"has_circ_pump\":" + String(d.hasCircPump ? "true" : "false") + ",";
    json += "\"podajnik\":" + String(d.podajnikPraca ? "true" : "false") + ",";
    json += "\"tryb_pomp\":" + String(d.trybPomp) + ",";
    json += "\"tryb_pomp_nazwa\":\"" + String(tech_pump_mode_str(d.trybPomp)) + "\",";
    json += "\"stan_sterownika\":" + String(d.stanSterownika) + ",";
    json += "\"stan_sterownika_nazwa\":\"" + String(tech_boiler_state_str(d.stanSterownika)) + "\",";
    json += "\"regulator_wlaczony\":" + String(d.regulatorTechWlaczony ? "true" : "false") + ",";
    json += "\"emulacja_regulatora\":" + String(emulateRoomReg ? "true" : "false") + ",";
    json += "\"temp_pokojowa\":" + String(virtualRoomTemp, 1) + ",";
    json += "\"temp_pokojowa_set\":" + String(virtualRoomTempSet, 1) + ",";
#if defined(ESP32)
    json += "\"ble_available\":true,";
    json += "\"ota_available\":true,";
    json += "\"free_sketch_space\":" + String(ESP.getFreeSketchSpace()) + ",";
    json += "\"free_heap\":" + String(ESP.getFreeHeap()) + ",";
    json += "\"wifi_stations\":" + String(WiFi.softAPgetStationNum()) + ",";
    json += "\"reset_reason\":\"" + String(resetReasonStr) + "\",";
    json += "\"wifi_recoveries\":" + String(wifiRecoveryCount) + ",";
    json += "\"ble_resets\":" + String(bleSensor.getResetCount()) + ",";
    json += "\"sta_connected\":" + String(WiFi.status() == WL_CONNECTED ? "true" : "false") + ",";
    json += "\"sta_ip\":\"" + (WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("")) + "\",";
    json += "\"wifi_enabled\":" + String(boilerSettings.wifiStaEnabled ? "true" : "false") + ",";
    json += "\"wifi_ssid\":\"" + String(boilerSettings.wifiSsid) + "\",";
#else
    json += "\"ble_available\":false,";
    json += "\"ota_available\":false,";
    json += "\"free_heap\":" + String(ESP.getFreeHeap()) + ",";
    json += "\"wifi_stations\":" + String(WiFi.softAPgetStationNum()) + ",";
#endif
    json += "\"ble_enabled\":" + String(boilerSettings.bleEnabled ? "true" : "false") + ",";
    json += "\"ble_connected\":" + String(bData.isConnected ? "true" : "false") + ",";
    json += "\"ble_temp\":" + String(bData.temperature, 1) + ",";
    json += "\"ble_hum\":" + String(bData.humidity) + ",";
    json += "\"ble_bat\":" + String(bData.battery) + ",";
    json += "\"ble_bat_mv\":" + String(bData.batteryMv) + ",";
    json += "\"ble_rssi\":" + String(bData.rssi) + ",";
    json += "\"ble_mac\":\"" + String(bData.macStr) + "\",";
    json += "\"ble_target_mac\":\"" + String(boilerSettings.bleMac) + "\",";
    json += "\"ble_interval\":" + String(boilerSettings.bleIntervalMin) + ",";
    json += "\"ble_scanning\":" + String(bleSensor.getIsScanning() ? "true" : "false") + ",";
    json += "\"ble_last_sec\":" + String((bData.lastSeenMs > 0 && millis() >= bData.lastSeenMs) ? (millis() - bData.lastSeenMs) / 1000 : 0) + ",";
    json += "\"ble_history_count\":" + String((uint32_t)bleSensor.getHistoryCount()) + ",";
    json += "\"ble_history_cap\":" + String((uint32_t)bleSensor.getHistoryCapacity()) + ",";
    char alarmLabel[16];
    tech_alarm_code_str(d.activeAlarmCode, alarmLabel, sizeof(alarmLabel));
    json += "\"alarm_active\":" + String((isAlive && d.alarmActive) ? "true" : "false") + ",";
    json += "\"alarm_code\":" + String(d.activeAlarmCode) + ",";
    json += "\"alarm_label\":\"" + String(alarmLabel) + "\",";
    json += "\"alarm_title\":\"" + String(tech_alarm_title_str(d.activeAlarmCode)) + "\",";
    json += "\"alarm_count\":" + String(parser.alarmLogger.getTotalCount()) + ",";
    json += "\"reg_16b4\":" + String(d.rawReg16B4) + ",";
    json += "\"reg_183c\":" + String(d.rawReg183C) + ",";
    {
        int wday = 0, hour = 0, minute = 0;
        const char *src = nullptr;
        bool timeOk = getCurrentClock(wday, hour, minute, src);
        int activeIdx = timeOk ? scheduleMgr.findActiveRuleIndex(wday, (uint16_t)(hour * 60 + minute)) : -1;
        char tBuf[8];
        if (timeOk) snprintf(tBuf, sizeof(tBuf), "%02d:%02d", hour, minute);
        else snprintf(tBuf, sizeof(tBuf), "--:--");
        json += "\"sched_enabled\":" + String(scheduleMgr.scheduleEnabled ? "true" : "false") + ",";
        json += "\"sched_active_idx\":" + String(activeIdx) + ",";
        json += "\"sched_time\":\"" + String(tBuf) + "\",";
        json += "\"sched_time_src\":\"" + String(src) + "\",";
        json += "\"sched_wday\":" + String(wday) + ",";
    }
    json += "\"frame_count\":" + String(d.frameCount) + ",";
    json += "\"error_count\":" + String(d.errorCount) + ",";
    json += "\"overflow_count\":" + String(d.overflowCount) + ",";
    json += "\"flash_bytes\":" + String(flashErrorsBytes) + ",";
    json += "\"uptime_sec\":" + String((uint32_t)(millis() / 1000)) + ",";
    json += "\"raw_hex\":\"";
    json += d.lastRawHex;
    json += "\"";
    json += "}";
    return json;
}

template <typename THasArg, typename TGetArg>
String applySetParams(THasArg hasArg, TGetArg getArg) {
    bool hasChange = false;
    bool force = hasArg("force") && (getArg("force") == "1" || getArg("force") == "true");

    // 0. Zdalny restart (np. z GitHub Pages / MQTT)
    if (hasArg("reboot") && getArg("reboot") == "1") {
        needReboot = true;
        rebootTime = millis() + 500;
        return "{\"success\":true,\"message\":\"Restartowanie modułu...\"}";
    }

    // 0b. Włączenie/wyłączenie emulacji regulatora pokojowego PRZED innymi parametrami
    if (hasArg("emulate_reg")) {
        bool newEmu = (getArg("emulate_reg") == "1" || getArg("emulate_reg") == "true");
        if (emulateRoomReg != newEmu || boilerSettings.emulateReg != newEmu) {
            emulateRoomReg = newEmu;
            boilerSettings.emulateReg = newEmu;
            hasChange = true;
            Serial.printf("[TECH] Emulacja regulatora pokojowego: %s\n", emulateRoomReg ? "ON" : "OFF");
        }
    }

    // 1. Zmiana zadanej temperatury CO (zawsze kolejkowana bezpośrednio + opcjonalnie w ramce regulatora)
    if (hasArg("temp_co")) {
        int co = getArg("temp_co").toInt();
        if (co >= 40 && co <= 85) {
            if (force || abs((int)parser.data.tempCOSet - co) > 0 || !parser.data.isConnected) {
                queueWriteCommand(REG_WRITE_TEMP_CO_REG, (uint16_t)co);
                if (emulateRoomReg) {
                    targetCOSet = co;
                    targetCOExpiry = millis() + 15000;
                }
                hasChange = true;
            }
        }
    }

    // 2. Zmiana zadanej temperatury CWU
    if (hasArg("temp_cwu")) {
        int cwu = getArg("temp_cwu").toInt();
        if (cwu >= 30 && cwu <= 70) {
            if (force || abs((int)parser.data.tempCWUSet - cwu) > 0 || !parser.data.isConnected) {
                queueWriteCommand(REG_WRITE_TEMP_CWU_REG, (uint16_t)cwu);
                if (emulateRoomReg) {
                    targetCWUSet = cwu;
                    targetCWUExpiry = millis() + 15000;
                }
                hasChange = true;
            }
        }
    }

    // 3. Zmiana zadanej temperatury zaworu 1 (trójdrożny / czterodrożny)
    if (hasArg("temp_zawor1")) {
        int v1 = getArg("temp_zawor1").toInt();
        if (v1 >= 15 && v1 <= 85) {
            if (force || abs((int)parser.data.tempZawor1Set - v1) > 0 || !parser.data.isConnected) {
                queueWriteCommand(REG_WRITE_VALVE_INDEX, 0x0001, REG_WRITE_TEMP_VALVE1_REG, (uint16_t)v1);
                if (emulateRoomReg) {
                    targetValve1Set = v1;
                    targetValve1Expiry = millis() + 15000;
                }
                hasChange = true;
            }
        }
    }

    // 4. Zmiana trybu pomp (0=ogrzewanie domu, 1=priorytet CWU, 2=pompy równoległe, 3=tryb letni)
    if (hasArg("mode")) {
        int mode = getArg("mode").toInt();
        if (mode >= 0 && mode <= 3) {
            if (force || parser.data.trybPomp != (uint8_t)mode || !parser.data.isConnected) {
                targetPumpMode = mode;
                targetPumpModeExpiry = millis() + 15000;
                targetPumpModeRetry = millis() + 2500;
                queueWriteCommand(REG_WRITE_PUMP_MODE_DIRECT, (uint16_t)mode, REG_WRITE_PUMP_MODE_REG, (uint16_t)mode);
                hasChange = true;
            }
        }
    }

    // 6. Zmiana wirtualnej temperatury pokojowej
    if (hasArg("temp_room")) {
        float rTemp = getArg("temp_room").toFloat();
        if (fabs(virtualRoomTemp - rTemp) > 0.05f) {
            virtualRoomTemp = rTemp;
            hasChange = true;
        }
    }
    if (hasArg("temp_room_set")) {
        float rSet = getArg("temp_room_set").toFloat();
        if (fabs(virtualRoomTempSet - rSet) > 0.05f) {
            virtualRoomTempSet = rSet;
            hasChange = true;
        }
    }

    // 7. Parametry palnika, podtrzymania i kotła DEFRO K1P4 (zawsze kolejkowane bezpośrednio)
    if (hasArg("feeder_work") || hasArg("czas_podawania")) {
        int v = hasArg("feeder_work") ? getArg("feeder_work").toInt() : getArg("czas_podawania").toInt();
        if (v >= 1 && v <= 120) {
            boilerSettings.czasPodawania = v;
            queueWriteCommand(REG_WRITE_FEEDER_WORK, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę czasu podawania: %d s\n", v);
        }
    }
    if (hasArg("feeder_pause") || hasArg("przerwa_podawania")) {
        int v = hasArg("feeder_pause") ? getArg("feeder_pause").toInt() : getArg("przerwa_podawania").toInt();
        if (v >= 5 && v <= 300) {
            boilerSettings.przerwaPodawania = v;
            queueWriteCommand(REG_WRITE_FEEDER_PAUSE, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę przerwy podawania: %d s\n", v);
        }
    }
    if (hasArg("fan_power") || hasArg("sila_nadmuchu")) {
        int v = hasArg("fan_power") ? getArg("fan_power").toInt() : getArg("sila_nadmuchu").toInt();
        if (v >= 1 && v <= 100) {
            boilerSettings.silaNadmuchu = v;
            queueWriteCommand(REG_WRITE_FAN_POWER, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę siły nadmuchu: %d %%\n", v);
        }
    }
    if (hasArg("praca_podtrzymania") || hasArg("hold_work")) {
        int v = hasArg("praca_podtrzymania") ? getArg("praca_podtrzymania").toInt() : getArg("hold_work").toInt();
        if (v >= 1 && v <= 60) {
            boilerSettings.pracaPodtrzymania = v;
            queueWriteCommand(0x15A7, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę pracy podtrzymania: %d s\n", v);
        }
    }
    if (hasArg("przerwa_podtrzymania") || hasArg("hold_pause")) {
        int v = hasArg("przerwa_podtrzymania") ? getArg("przerwa_podtrzymania").toInt() : getArg("hold_pause").toInt();
        if (v >= 1 && v <= 180) {
            boilerSettings.przerwaPodtrzymania = v;
            queueWriteCommand(0x16F2, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę przerwy podtrzymania: %d min\n", v);
        }
    }
    if (hasArg("blow_work") || hasArg("wentylator_praca") || hasArg("hold_fan_work")) {
        int v = hasArg("blow_work") ? getArg("blow_work").toInt() : (hasArg("wentylator_praca") ? getArg("wentylator_praca").toInt() : getArg("hold_fan_work").toInt());
        if (v >= 1 && v <= 120) {
            boilerSettings.wentylatorPraca = v;
            queueWriteCommand(REG_WRITE_BLOW_WORK, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę pracy wentylatora w podtrzymaniu: %d s\n", v);
        }
    }
    if (hasArg("blow_pause") || hasArg("wentylator_przerwa") || hasArg("hold_fan_pause")) {
        int v = hasArg("blow_pause") ? getArg("blow_pause").toInt() : (hasArg("wentylator_przerwa") ? getArg("wentylator_przerwa").toInt() : getArg("hold_fan_pause").toInt());
        if (v >= 1 && v <= 120) {
            boilerSettings.wentylatorPrzerwa = v;
            queueWriteCommand(REG_WRITE_BLOW_PAUSE, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę przerwy wentylatora w podtrzymaniu: %d min\n", v);
        }
    }
    if (hasArg("histereza_co")) {
        int v = getArg("histereza_co").toInt();
        if (v >= 1 && v <= 10) {
            boilerSettings.histerezaCO = v;
            queueWriteCommand(0x01F9, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę histerezy CO: %d °C\n", v);
        }
    }
    if (hasArg("histereza_cwu")) {
        int v = getArg("histereza_cwu").toInt();
        if (v >= 1 && v <= 15) {
            boilerSettings.histerezaCWU = v;
            queueWriteCommand(0x0299, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę histerezy CWU: %d °C\n", v);
        }
    }
    if (hasArg("temp_zalaczenia_pomp") || hasArg("pump_start_temp")) {
        int v = hasArg("temp_zalaczenia_pomp") ? getArg("temp_zalaczenia_pomp").toInt() : getArg("pump_start_temp").toInt();
        if (v >= 30 && v <= 65) {
            boilerSettings.tempZalaczeniaPomp = v;
            queueWriteCommand(0x0311, (uint16_t)v);
            hasChange = true;
            Serial.printf("[TECH] Zlecono zmianę temp. załączenia pomp: %d °C\n", v);
        }
    }

    // 8. Konfiguracja bezprzewodowego czujnika Xiaomi BLE (ESP32-C3)
    bool bleRescanNeeded = false;
    if (hasArg("ble_mac")) {
        String newMac = getArg("ble_mac");
        newMac.trim();
        if (newMac != boilerSettings.bleMac) {
            strncpy(boilerSettings.bleMac, newMac.c_str(), sizeof(boilerSettings.bleMac) - 1);
            boilerSettings.bleMac[sizeof(boilerSettings.bleMac) - 1] = '\0';
            bleSensor.setTargetMac(boilerSettings.bleMac);
            hasChange = true;
            bleRescanNeeded = true;
            Serial.printf("[BLE] Zmieniono docelowy MAC czujnika: %s\n", boilerSettings.bleMac[0] ? boilerSettings.bleMac : "(Auto-wykrywanie)");
        }
    }
    if (hasArg("ble_interval")) {
        int interval = getArg("ble_interval").toInt();
        if (interval >= 1 && interval <= 60) {
            if (boilerSettings.bleIntervalMin != interval) {
                boilerSettings.bleIntervalMin = interval;
                bleSensor.setIntervalMin(interval);
                hasChange = true;
                bleRescanNeeded = true;
                Serial.printf("[BLE] Zmieniono interwał skanowania: %d min\n", interval);
            }
        }
    }
    if (hasArg("ble_enabled")) {
        bool en = (getArg("ble_enabled") == "1" || getArg("ble_enabled") == "true");
        if (boilerSettings.bleEnabled != en) {
            boilerSettings.bleEnabled = en;
            bleSensor.setEnabled(en);
            hasChange = true;
            if (en) bleRescanNeeded = true;
            Serial.printf("[BLE] Stan modułu BLE: %s\n", en ? "WŁĄCZONY" : "WYŁĄCZONY");
        }
    }
    if (bleRescanNeeded && boilerSettings.bleEnabled) {
        bleSensor.scheduleImmediateScan(15);
    }
    if (hasArg("ble_scan") && getArg("ble_scan") == "1") {
        if (!boilerSettings.bleEnabled) {
            boilerSettings.bleEnabled = true;
            bleSensor.setEnabled(true);
            hasChange = true;
        }
        bleSensor.scheduleImmediateScan(15);
        Serial.println("[BLE] Zdalne wymuszenie skanowania BLE (ble_scan=1)");
    }

    // 9. Konfiguracja połączenia z domowym WiFi STA (ESP32-C3)
    bool wifiStaChanged = false;
    if (hasArg("wifi_enabled")) {
        bool en = (getArg("wifi_enabled") == "1" || getArg("wifi_enabled") == "true");
        if (en != boilerSettings.wifiStaEnabled) {
            boilerSettings.wifiStaEnabled = en;
            hasChange = true;
            wifiStaChanged = true;
        }
    }
    if (hasArg("wifi_ssid")) {
        String s = getArg("wifi_ssid");
        s.trim();
        if (s != boilerSettings.wifiSsid) {
            strncpy(boilerSettings.wifiSsid, s.c_str(), sizeof(boilerSettings.wifiSsid) - 1);
            boilerSettings.wifiSsid[sizeof(boilerSettings.wifiSsid) - 1] = '\0';
            hasChange = true;
            wifiStaChanged = true;
        }
    }
    if (hasArg("wifi_pass")) {
        String p = getArg("wifi_pass");
        if (p.length() > 0 && p != boilerSettings.wifiPass) {
            strncpy(boilerSettings.wifiPass, p.c_str(), sizeof(boilerSettings.wifiPass) - 1);
            boilerSettings.wifiPass[sizeof(boilerSettings.wifiPass) - 1] = '\0';
            hasChange = true;
            wifiStaChanged = true;
        }
    }
    if (wifiStaChanged) {
        pendingWifiApplyMs = millis() + 400; // Odroczone o 400ms, aby HTTP 200 zdążył dotrzeć do przeglądarki
    }

    if (hasChange) {
        saveBoilerSettings();
        return "{\"success\":true,\"message\":\"Rozkazy zaplanowane i zapisane w pamięci modułu\"}";
    }
    return "{\"success\":true,\"message\":\"Nastawy są już aktualne (brak zmian do wysłania)\"}";
}

String triggerBleScanAction() {
#if defined(ESP32)
    if (!boilerSettings.bleEnabled) {
        boilerSettings.bleEnabled = true;
        bleSensor.setEnabled(true);
    }
    bleSensor.scheduleImmediateScan(15);
    return "{\"success\":true,\"message\":\"Uruchomiono natychmiastowe skanowanie BLE (maks. 15s)...\"}";
#else
    return "{\"success\":false,\"message\":\"BLE niedostępne na platformie ESP8266 (wymagany układ ESP32-C3)\"}";
#endif
}

uint32_t getFsFileSize(const char *path) {
    if (!fsReady || !LittleFS.exists(path)) return 0;
    File f = LittleFS.open(path, "r");
    if (!f) return 0;
    uint32_t sz = (uint32_t)f.size();
    f.close();
    return sz;
}

uint32_t calcFlashErrorBytes() {
    return getFsFileSize(CRC_LOG_PREV) + getFsFileSize(CRC_LOG_FILE);
}

// Bezpieczny zapis zaległych błędów CRC do Flash (LittleFS) w cichym oknie magistrali
void flushErrorsToFlash(bool force) {
    if (!fsReady) return;
    size_t pending = parser.errorLogger.pendingCount(lastFlushedErrorId);
    if (pending == 0) return;

    if (!force) {
        if (parser.inFrame || parser.bufIndex > 0) return;
        if (needRoomRegReply || needEthernetReply) return;
        if (techSerial.available() > 0) return;

        uint32_t now = millis();
        bool nearFull = (pending >= ErrorLogger::CAPACITY - 4);
        bool busIdle = (now - parser.data.lastFrameTime >= 2000) && (now - lastTxEndTime >= 2000) && ((now - lastFlashFlushMs) >= 30000);
        if (!nearFull && !busIdle) return;
    }

    do {
#if defined(ESP32)
        // Ochrona pamięci Flash: zostaw min. 40 KB wolnego miejsca na ustawienia i harmonogram
        size_t totalB = LittleFS.totalBytes();
        size_t usedB = LittleFS.usedBytes();
        if (totalB > usedB && (totalB - usedB) < 40960) {
            if (LittleFS.exists(CRC_LOG_PREV)) {
                LittleFS.remove(CRC_LOG_PREV);
            } else if (LittleFS.exists(CRC_LOG_FILE)) {
                LittleFS.remove(CRC_LOG_FILE);
            }
        }
#endif
        if (getFsFileSize(CRC_LOG_FILE) >= CRC_LOG_MAX_BYTES) {
            LittleFS.remove(CRC_LOG_PREV);
            LittleFS.rename(CRC_LOG_FILE, CRC_LOG_PREV);
        }

        String batch;
        uint32_t newLastId = lastFlushedErrorId;
        size_t cnt = parser.errorLogger.formatPendingLines(lastFlushedErrorId, batch, newLastId, 4);
        if (cnt == 0) break;

        File f = LittleFS.open(CRC_LOG_FILE, "a");
        if (!f) break;
        if (!wroteBootBanner) {
            f.printf("# --- Sesja %s (t=+%lus, F_CPU=%uMHz) ---\n",
                     DEVICE_CHIP_NAME,
                     (unsigned long)(millis() / 1000), (unsigned)(F_CPU / 1000000UL));
            wroteBootBanner = true;
        }
        f.print(batch);
        f.close();

        lastFlushedErrorId = newLastId;
        lastFlashFlushMs = millis();
        pending = parser.errorLogger.pendingCount(lastFlushedErrorId);
    } while (force && pending > 0);

    flashErrorsBytes = calcFlashErrorBytes();
}

String readRecentErrorsTail(size_t maxBytes = 8192) {
    if (!fsReady) return "";
    String out;
    out.reserve(maxBytes + 64);

    auto appendTailFrom = [&](const char *path, size_t budget) {
        if (budget == 0 || !LittleFS.exists(path)) return;
        File f = LittleFS.open(path, "r");
        if (!f) return;
        size_t sz = (size_t)f.size();
        if (sz > budget) {
            f.seek(sz - budget);
            // Pomiń uciętą pierwszą linię
            while (f.available() > 0 && f.read() != '\n') {}
        }
        char buf[256];
        while (f.available() > 0 && out.length() < maxBytes) {
            size_t toRead = sizeof(buf) - 1;
            if (out.length() + toRead > maxBytes) toRead = maxBytes - out.length();
            size_t n = f.read((uint8_t*)buf, toRead);
            if (n == 0) break;
            buf[n] = '\0';
            out += buf;
        }
        f.close();
    };

    size_t currSz = getFsFileSize(CRC_LOG_FILE);
    if (currSz < maxBytes) {
        appendTailFrom(CRC_LOG_PREV, maxBytes - currSz);
    }
    appendTailFrom(CRC_LOG_FILE, maxBytes);
    return out;
}

void performClearErrors() {
    parser.clearErrors();
    parser.data.errorCount = 0;
    lastFlushedErrorId = 0;
    wroteBootBanner = false;
    flashErrorsBytes = 0;
    if (fsReady) {
        LittleFS.remove(CRC_LOG_FILE);
        LittleFS.remove(CRC_LOG_PREV);
    }
}

#if defined(ESP32)
// ============================================================================
// ASYNCHRONICZNY SERWER WWW (ESP32-C3) + WATCHDOG WiFi/HEAP
// ============================================================================

void sendGzipWebPage(AsyncWebServerRequest *request) {
    lastHttpActivityMs = millis();
    AsyncWebServerResponse *res = request->beginResponse(200, "text/html; charset=utf-8", INDEX_HTML_GZ, INDEX_HTML_GZ_LEN);
    res->addHeader("Content-Encoding", "gzip");
    res->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    request->send(res);
}

void sendCaptiveRedirect(AsyncWebServerRequest *request) {
    lastHttpActivityMs = millis();
    AsyncWebServerResponse *res = request->beginResponse(302, "text/plain", "");
    res->addHeader("Location", "http://192.168.4.1/");
    request->send(res);
}

void setupWebRoutes() {
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        sendGzipWebPage(request);
    });

    // Natychmiastowe 204 dla ikon przeglądarki zapobiega podwójnemu ładowaniu strony
    auto noContent = [](AsyncWebServerRequest *request) {
        request->send(204);
    };
    server.on("/favicon.ico", HTTP_GET, noContent);
    server.on("/apple-touch-icon.png", HTTP_GET, noContent);
    server.on("/apple-touch-icon-precomposed.png", HTTP_GET, noContent);

    // Captive Portal - lekkie przekierowania zamiast wysyłania pełnego HTML w tle
    server.on("/generate_204", HTTP_ANY, sendCaptiveRedirect);
    server.on("/gen_204", HTTP_ANY, sendCaptiveRedirect);
    server.on("/fwlink", HTTP_ANY, sendCaptiveRedirect);
    server.on("/hotspot-detect.html", HTTP_ANY, sendCaptiveRedirect);
    server.on("/ncsi.txt", HTTP_ANY, sendCaptiveRedirect);
    server.on("/connecttest.txt", HTTP_ANY, sendCaptiveRedirect);
    server.on("/redirect", HTTP_ANY, sendCaptiveRedirect);

    server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"error\":\"busy\"}");
            return;
        }
        request->send(200, "application/json", buildStatusJson());
    });

    server.on("/api/frames", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        uint32_t since = 0;
        if (request->hasParam("since")) {
            since = (uint32_t)strtoul(request->getParam("since")->value().c_str(), nullptr, 10);
        }
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"error\":\"busy\"}");
            return;
        }
        request->send(200, "application/json", parser.getFramesJson(since, 8));
    });

    server.on("/api/errors", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        uint32_t since = 0;
        if (request->hasParam("since")) {
            since = (uint32_t)strtoul(request->getParam("since")->value().c_str(), nullptr, 10);
        }
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"error\":\"busy\"}");
            return;
        }
        request->send(200, "application/json", parser.getErrorsJson(since));
    });

    server.on("/api/errors/recent", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "text/plain; charset=utf-8", "");
            return;
        }
        request->send(200, "text/plain; charset=utf-8", readRecentErrorsTail(3072));
    });

    server.on("/api/alarms", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"error\":\"busy\"}");
            return;
        }
        request->send(200, "application/json", parser.getAlarmsJson());
    });

    server.on("/api/alarms/clear", HTTP_POST, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"success\":false}");
            return;
        }
        parser.clearAlarms();
        request->send(200, "application/json", "{\"success\":true}");
    });

    server.on("/api/schedule", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"error\":\"busy\"}");
            return;
        }
        request->send(200, "application/json", buildScheduleStatusJson());
    });

    server.on("/api/schedule", HTTP_POST, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        String dataStr;
        if (request->hasParam("data", true)) dataStr = request->getParam("data", true)->value();
        else if (request->hasParam("data")) dataStr = request->getParam("data")->value();

        StateLock lock(500);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"success\":false,\"message\":\"Zajety\"}");
            return;
        }
        if (dataStr.length() == 0 || !scheduleMgr.parseJsonPayload(dataStr)) {
            request->send(400, "application/json", "{\"success\":false,\"message\":\"Nieprawidłowy format harmonogramu\"}");
            return;
        }
        saveSchedule();
        lastActiveScheduleIdx = -1;
        applyScheduleNow(true);
        request->send(200, "application/json", "{\"success\":true}");
    });

    server.on("/api/time", HTTP_POST, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        String epStr;
        if (request->hasParam("local_epoch", true)) epStr = request->getParam("local_epoch", true)->value();
        else if (request->hasParam("local_epoch")) epStr = request->getParam("local_epoch")->value();
        uint32_t ep = (uint32_t)strtoul(epStr.c_str(), nullptr, 10);
        if (ep < 1700000000UL) {
            request->send(400, "application/json", "{\"success\":false}");
            return;
        }
        StateLock lock(200);
        manualBaseUnixLocal = ep;
        manualSetMs = millis();
        manualClockSet = true;
        applyScheduleNow(false);
        request->send(200, "application/json", "{\"success\":true}");
    });

    server.on("/api/errors/archive.txt", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(500);
        if (!lock.locked) {
            request->send(503, "text/plain; charset=utf-8", "Zajety");
            return;
        }
        flushErrorsToFlash(true);

        if (!fsReady) {
            String fallback = "# LittleFS niedostępny — zrzut bieżącego bufora RAM:\n";
            parser.errorLogger.dumpAllLines(fallback);
            AsyncWebServerResponse *res = request->beginResponse(200, "text/plain; charset=utf-8", fallback);
            res->addHeader("Content-Disposition", "attachment; filename=\"defro_k1p4_crc_archive.txt\"");
            request->send(res);
            return;
        }

        uint32_t prevSize = getFsFileSize(CRC_LOG_PREV);
        uint32_t currSize = getFsFileSize(CRC_LOG_FILE);
        uint32_t totalLen = prevSize + currSize;
        if (totalLen == 0) {
            AsyncWebServerResponse *res = request->beginResponse(200, "text/plain; charset=utf-8", "# Brak zapisanych błędów CRC w archiwum Flash.\n");
            res->addHeader("Content-Disposition", "attachment; filename=\"defro_k1p4_crc_archive.txt\"");
            request->send(res);
            return;
        }

        AsyncWebServerResponse *res = request->beginResponse("text/plain; charset=utf-8", totalLen,
            [prevSize, currSize](uint8_t *buffer, size_t maxLen, size_t index) -> size_t {
                StateLock chunkLock(200);
                if (!chunkLock.locked) return 0;

                if (index < prevSize) {
                    File f = LittleFS.open(CRC_LOG_PREV, "r");
                    if (!f) return 0;
                    f.seek(index);
                    size_t toRead = min(maxLen, (size_t)(prevSize - index));
                    size_t n = f.read(buffer, toRead);
                    f.close();
                    return n;
                }
                size_t currOffset = index - prevSize;
                if (currOffset < currSize) {
                    File f = LittleFS.open(CRC_LOG_FILE, "r");
                    if (!f) return 0;
                    f.seek(currOffset);
                    size_t toRead = min(maxLen, (size_t)(currSize - currOffset));
                    size_t n = f.read(buffer, toRead);
                    f.close();
                    return n;
                }
                return 0;
            });
        res->addHeader("Content-Disposition", "attachment; filename=\"defro_k1p4_crc_archive.txt\"");
        request->send(res);
    });

    server.on("/api/errors/clear", HTTP_POST, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"success\":false}");
            return;
        }
        performClearErrors();
        request->send(200, "application/json", "{\"success\":true}");
    });

    server.on("/api/set", HTTP_ANY, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        auto hasArgFn = [request](const char *name) -> bool {
            return request->hasParam(name) || request->hasParam(name, true);
        };
        auto getArgFn = [request](const char *name) -> String {
            if (request->hasParam(name)) return request->getParam(name)->value();
            if (request->hasParam(name, true)) return request->getParam(name, true)->value();
            return String();
        };
        StateLock lock(500);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"success\":false,\"message\":\"Magistrala zajeta\"}");
            return;
        }
        String resp = applySetParams(hasArgFn, getArgFn);
        request->send(200, "application/json", resp);
    });

    server.on("/api/ble/scan", HTTP_ANY, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        StateLock lock(400);
        if (!lock.locked) {
            request->send(503, "application/json", "{\"success\":false,\"message\":\"Zajety\"}");
            return;
        }
        request->send(200, "application/json", triggerBleScanAction());
    });

    server.on("/api/ble/history", HTTP_GET, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        size_t limit = 120;
        if (request->hasParam("limit")) {
            long reqLim = request->getParam("limit")->value().toInt();
            if (reqLim > 0) limit = (size_t)reqLim;
        }
        request->send(200, "application/json", bleSensor.getHistoryJson(limit));
    });

    server.on("/api/ota", HTTP_POST,
        [](AsyncWebServerRequest *request) {
            lastHttpActivityMs = millis();
            bool ok = otaUploadOk && !Update.hasError();
            if (ok) {
                AsyncWebServerResponse *res = request->beginResponse(200, "application/json",
                    "{\"success\":true,\"message\":\"Aktualizacja OTA wgrana pomyślnie! Moduł uruchamia się ponownie...\"}");
                res->addHeader("Connection", "close");
                request->send(res);
                needReboot = true;
                rebootTime = millis() + 800;
            } else {
                otaInProgress = false;
                String msg = otaErrorMsg.length() ? otaErrorMsg : String(Update.errorString());
                msg.replace("\"", "'");
                String resp = "{\"success\":false,\"message\":\"Błąd OTA: " + msg + "\"}";
                AsyncWebServerResponse *res = request->beginResponse(400, "application/json", resp);
                res->addHeader("Connection", "close");
                request->send(res);
            }
        },
        [](AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final) {
            lastHttpActivityMs = millis();
            if (index == 0) {
                otaUploadOk = false;
                otaErrorMsg = "";
                if (len == 0 || data[0] != 0xE9) {
                    otaErrorMsg = "Nieprawidłowy plik firmware ESP32 (.bin powinien zaczynać się od bajtu 0xE9)";
                    Serial.printf("[OTA ERR] Odrzucono plik %s (zły nagłówek)\n", filename.c_str());
                    return;
                }
                otaInProgress = true;
                bleSensor.stopScan();
                Serial.printf("[OTA WEB] Rozpoczynam aktualizację z pliku: %s\n", filename.c_str());
                if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) {
                    otaErrorMsg = Update.errorString();
                    Serial.printf("[OTA ERR] Update.begin nieudane: %s\n", otaErrorMsg.c_str());
                }
            }
            if (otaErrorMsg.length() == 0 && len > 0) {
                if (Update.write(data, len) != len) {
                    otaErrorMsg = Update.errorString();
                    Serial.printf("[OTA ERR] Update.write błąd: %s\n", otaErrorMsg.c_str());
                }
            }
            if (final && otaErrorMsg.length() == 0) {
                if (Update.end(true)) {
                    otaUploadOk = true;
                    Serial.printf("[OTA WEB] Zakończono zapis (%u B). Gotowy do restartu!\n", (unsigned)(index + len));
                } else {
                    otaErrorMsg = Update.errorString();
                    Serial.printf("[OTA ERR] Update.end błąd: %s\n", otaErrorMsg.c_str());
                }
            }
        }
    );

    server.on("/api/reboot", HTTP_ANY, [](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        request->send(200, "application/json", "{\"success\":true,\"message\":\"Restartowanie modułu " DEVICE_CHIP_NAME "...\"}");
        needReboot = true;
        rebootTime = millis() + 600;
    });

    server.onNotFound([](AsyncWebServerRequest *request) {
        lastHttpActivityMs = millis();
        String host = request->host();
        bool isLocalAp = (host == "192.168.4.1");
        bool isLocalSta = (WiFi.status() == WL_CONNECTED && host == WiFi.localIP().toString());
        if (!isLocalAp && !isLocalSta) {
            sendCaptiveRedirect(request);
        } else {
            request->send(404, "text/plain", "Not found");
        }
    });
}

void setupArduinoOTA() {
    ArduinoOTA.setHostname("defro-k1p4-esp32");
    ArduinoOTA.setPassword("defro1234");
    ArduinoOTA.onStart([]() {
        otaInProgress = true;
        bleSensor.stopScan();
        Serial.println("[OTA] Rozpoczynam aktualizację ArduinoOTA...");
    });
    ArduinoOTA.onEnd([]() {
        Serial.println("\n[OTA] Zakończono pomyślnie! Restart...");
    });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        esp_task_wdt_reset();
        static uint32_t lastPrintPct = 999;
        uint32_t pct = total ? (progress * 100U) / total : 0;
        if (pct != lastPrintPct && (pct % 20 == 0 || pct == 100)) {
            lastPrintPct = pct;
            Serial.printf("[OTA] Postęp: %lu%%\n", (unsigned long)pct);
        }
    });
    ArduinoOTA.onError([](ota_error_t error) {
        otaInProgress = false;
        Serial.printf("[OTA ERR] Kod błędu: %u\n", (unsigned)error);
    });
    ArduinoOTA.begin();
    Serial.println("[OTA] ArduinoOTA aktywne (port 3232, host: defro-k1p4-esp32.local, Web OTA: /api/ota)");
}

void recoverWiFiAP() {
    wifiRecoveryCount++;
    consecutiveApFailures++;
    Serial.printf("[WIFI WATCHDOG] Próba automatycznej naprawy Access Point (#%lu, awaria %u/2)...\n",
                  (unsigned long)wifiRecoveryCount, consecutiveApFailures);

    if (consecutiveApFailures >= 2) {
        Serial.println("[WIFI WATCHDOG] Kolejna awaria AP — wykonuję pełny restart modułu!");
        StateLock lock(300);
        flushErrorsToFlash(true);
        delay(100);
        ESP.restart();
    }

    WiFi.softAPdisconnect(true);
    delay(100);
    WiFi.mode(WIFI_OFF);
    delay(100);
    esp_task_wdt_reset();

    if (startSoftAPAndDNS()) {
        Serial.println("[WIFI WATCHDOG] Access Point został pomyślnie przywrócony.");
    } else {
        Serial.println("[WIFI WATCHDOG] Błąd przywracania AP — wymuszam restart!");
        delay(100);
        ESP.restart();
    }
}

void runSystemWatchdogs(uint32_t now) {
    static uint32_t lastWdtCheck = 0;
    if (now - lastWdtCheck < 5000) return;
    lastWdtCheck = now;

    // 1. Kontrola kondycji punktu dostępowego WiFi SoftAP (działa równolegle w WIFI_AP lub WIFI_AP_STA)
    wifi_mode_t curMode = WiFi.getMode();
    bool apHealthy = apRunning && (curMode == WIFI_AP || curMode == WIFI_AP_STA) && (WiFi.softAPIP() == AP_IP);
    if (!apHealthy) {
        recoverWiFiAP();
    } else {
        consecutiveApFailures = 0;
    }

    // 2. Kontrola wolnej pamięci RAM / fragmentacji sterty
    uint32_t freeHeap = ESP.getFreeHeap();
    uint32_t maxAlloc = ESP.getMaxAllocHeap();
    if (freeHeap < 14000 || maxAlloc < 4096) {
        consecutiveLowHeapCount++;
        Serial.printf("[HEAP WATCHDOG] Krytycznie niski poziom RAM: free=%lu B, maxAlloc=%lu B (%u/3)\n",
                      (unsigned long)freeHeap, (unsigned long)maxAlloc, consecutiveLowHeapCount);
        if (consecutiveLowHeapCount >= 3) {
            Serial.println("[HEAP WATCHDOG] Zapobiegawczy restart urządzenia z powodu wyczerpania RAM!");
            StateLock lock(300);
            flushErrorsToFlash(true);
            delay(100);
            ESP.restart();
        }
    } else {
        consecutiveLowHeapCount = 0;
    }
}

#else
// ============================================================================
// SYNCHRONICZNY SERWER WWW (ESP8266 WEMOS D1 MINI)
// ============================================================================

void streamFsFile(const char *path, WiFiClient &client) {
    File f = LittleFS.open(path, "r");
    if (!f) return;
    uint8_t buf[512];
    while (f.available() > 0) {
        size_t n = f.read(buf, sizeof(buf));
        if (n == 0) break;
        client.write(buf, n);
        yield();
    }
    f.close();
}

void handleRoot() {
    server.sendHeader("Content-Encoding", "gzip");
    server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server.send_P(200, "text/html; charset=utf-8", (PGM_P)INDEX_HTML_GZ, INDEX_HTML_GZ_LEN);
}

void handleCaptiveRedirect() {
    server.sendHeader("Location", "http://192.168.4.1/", true);
    server.send(302, "text/plain", "");
}

void handleRebootApi() {
    server.send(200, "application/json", "{\"success\":true,\"message\":\"Restartowanie modułu " DEVICE_CHIP_NAME "...\"}");
    needReboot = true;
    rebootTime = millis() + 600;
}

void handleStatusApi() {
    server.send(200, "application/json", buildStatusJson());
}

void handleSetApi() {
    auto hasArgFn = [](const char *name) -> bool { return server.hasArg(name); };
    auto getArgFn = [](const char *name) -> String { return server.arg(name); };
    server.send(200, "application/json", applySetParams(hasArgFn, getArgFn));
}

void handleBleScanApi() {
    server.send(200, "application/json", triggerBleScanAction());
}

void handleBleHistoryApi() {
    size_t limit = 120;
    if (server.hasArg("limit")) {
        long reqLim = server.arg("limit").toInt();
        if (reqLim > 0) limit = (size_t)reqLim;
    }
    server.send(200, "application/json", bleSensor.getHistoryJson(limit));
}

void handleFramesApi() {
    uint32_t since = 0;
    if (server.hasArg("since")) {
        since = (uint32_t)strtoul(server.arg("since").c_str(), nullptr, 10);
    }
    server.send(200, "application/json", parser.getFramesJson(since, 8));
}

void handleErrorsApi() {
    uint32_t since = 0;
    if (server.hasArg("since")) {
        since = (uint32_t)strtoul(server.arg("since").c_str(), nullptr, 10);
    }
    server.send(200, "application/json", parser.getErrorsJson(since));
}

void handleErrorsRecentApi() {
    server.send(200, "text/plain; charset=utf-8", readRecentErrorsTail(6144));
}

void handleAlarmsApi() {
    server.send(200, "application/json", parser.getAlarmsJson());
}

void handleClearAlarmsApi() {
    parser.clearAlarms();
    server.send(200, "application/json", "{\"success\":true}");
}

void handleScheduleGetApi() {
    server.send(200, "application/json", buildScheduleStatusJson());
}

void handleSchedulePostApi() {
    String dataStr = server.hasArg("data") ? server.arg("data") : "";
    if (dataStr.length() == 0 || !scheduleMgr.parseJsonPayload(dataStr)) {
        server.send(400, "application/json", "{\"success\":false,\"message\":\"Nieprawidłowy format harmonogramu\"}");
        return;
    }
    saveSchedule();
    lastActiveScheduleIdx = -1;
    applyScheduleNow(true);
    server.send(200, "application/json", "{\"success\":true}");
}

void handleTimePostApi() {
    uint32_t ep = server.hasArg("local_epoch") ? (uint32_t)strtoul(server.arg("local_epoch").c_str(), nullptr, 10) : 0;
    if (ep < 1700000000UL) {
        server.send(400, "application/json", "{\"success\":false}");
        return;
    }
    manualBaseUnixLocal = ep;
    manualSetMs = millis();
    manualClockSet = true;
    applyScheduleNow(false);
    server.send(200, "application/json", "{\"success\":true}");
}

void handleErrorsArchiveTxt() {
    flushErrorsToFlash(true);

    if (!fsReady) {
        String fallback = "# LittleFS niedostępny — zrzut bieżącego bufora RAM:\n";
        parser.errorLogger.dumpAllLines(fallback);
        server.sendHeader("Content-Disposition", "attachment; filename=\"defro_k1p4_crc_archive.txt\"");
        server.send(200, "text/plain; charset=utf-8", fallback);
        return;
    }

    uint32_t totalLen = calcFlashErrorBytes();
    if (totalLen == 0) {
        server.sendHeader("Content-Disposition", "attachment; filename=\"defro_k1p4_crc_archive.txt\"");
        server.send(200, "text/plain; charset=utf-8", "# Brak zapisanych błędów CRC w archiwum Flash.\n");
        return;
    }

    server.sendHeader("Content-Disposition", "attachment; filename=\"defro_k1p4_crc_archive.txt\"");
    server.setContentLength(totalLen);
    server.send(200, "text/plain; charset=utf-8", "");
    WiFiClient client = server.client();
    streamFsFile(CRC_LOG_PREV, client);
    streamFsFile(CRC_LOG_FILE, client);
    pollTechSerial();
}

void handleClearErrorsApi() {
    performClearErrors();
    server.send(200, "application/json", "{\"success\":true}");
}

void handleNotFound() {
    if (server.hostHeader() != "192.168.4.1") {
        handleCaptiveRedirect();
    } else {
        server.send(404, "text/plain", "Not found");
    }
}

void setupWebRoutes() {
    server.on("/", HTTP_GET, handleRoot);
    auto noContent = []() { server.send(204); };
    server.on("/favicon.ico", HTTP_GET, noContent);
    server.on("/apple-touch-icon.png", HTTP_GET, noContent);
    server.on("/apple-touch-icon-precomposed.png", HTTP_GET, noContent);

    server.on("/api/status", HTTP_GET, handleStatusApi);
    server.on("/api/frames", HTTP_GET, handleFramesApi);
    server.on("/api/errors", HTTP_GET, handleErrorsApi);
    server.on("/api/errors/recent", HTTP_GET, handleErrorsRecentApi);
    server.on("/api/alarms", HTTP_GET, handleAlarmsApi);
    server.on("/api/alarms/clear", HTTP_POST, handleClearAlarmsApi);
    server.on("/api/schedule", HTTP_GET, handleScheduleGetApi);
    server.on("/api/schedule", HTTP_POST, handleSchedulePostApi);
    server.on("/api/time", HTTP_POST, handleTimePostApi);
    server.on("/api/errors/archive.txt", HTTP_GET, handleErrorsArchiveTxt);
    server.on("/api/errors/clear", HTTP_POST, handleClearErrorsApi);
    server.on("/api/set", HTTP_POST, handleSetApi);
    server.on("/api/set", HTTP_GET, handleSetApi);
    server.on("/api/reboot", HTTP_POST, handleRebootApi);
    server.on("/api/reboot", HTTP_GET, handleRebootApi);
    server.on("/api/ble/scan", HTTP_POST, handleBleScanApi);
    server.on("/api/ble/scan", HTTP_GET, handleBleScanApi);
    server.on("/api/ble/history", HTTP_GET, handleBleHistoryApi);

    server.on("/generate_204", handleCaptiveRedirect);
    server.on("/gen_204", handleCaptiveRedirect);
    server.on("/fwlink", handleCaptiveRedirect);
    server.on("/hotspot-detect.html", handleCaptiveRedirect);
    server.on("/ncsi.txt", handleCaptiveRedirect);
    server.on("/connecttest.txt", handleCaptiveRedirect);
    server.on("/redirect", handleCaptiveRedirect);
    server.onNotFound(handleNotFound);
}
#endif

// ============================================================================
// SETUP I LOOP
// ============================================================================

void setup() {
    // Port szeregowy USB do debugowania i podglądu w PlatformIO
    Serial.begin(115200);
    delay(500);
    Serial.println("\n\n==========================================");
    Serial.printf("DEFRO K1P4 (TechSterowniki) - %s\n", DEVICE_CHIP_NAME);
    Serial.println("==========================================");

#if defined(ESP32)
    initResetReasonStr();
    Serial.printf("[SYSTEM] Powód ostatniego startu: %s | Wolny RAM: %lu B\n",
                  resetReasonStr, (unsigned long)ESP.getFreeHeap());

    appMutex = xSemaphoreCreateRecursiveMutex();

    // Konfiguracja sprzętowego Task Watchdog Timer (15 sekund)
    esp_task_wdt_config_t twdtConfig = {
        .timeout_ms = 15000,
        .idle_core_mask = (1 << 0),
        .trigger_panic = true
    };
    if (esp_task_wdt_reconfigure(&twdtConfig) != ESP_OK) {
        esp_task_wdt_init(&twdtConfig);
    }
    esp_task_wdt_add(NULL);

    // Wyłączamy UART0, aby logi systemowe ESP-IDF (wifi/ble) nie zaśmiecały pinu GPIO21
    Serial0.end();
    // ESP32 HardwareSerial1 z dedykowanym sprzętowym buforem FIFO 1024B
    techSerial.setRxBufferSize(1024);
    techSerial.begin(9600, SERIAL_8N1, TECH_RX_PIN, TECH_TX_PIN, TECH_SERIAL_INVERT);
    Serial.printf("[TECH] Sprzętowy UART1 na pinach RX: %d (GPIO20), TX: %d (GPIO21), bufor FIFO 1024B, invert: %s\n",
                  TECH_RX_PIN, TECH_TX_PIN, TECH_SERIAL_INVERT ? "true" : "false");

    WiFi.onEvent(onWiFiEvent);
#else
    // Inicjalizacja SoftwareSerial dla magistrali kotła (9600 Bd, 8N1, bufor RX 384B, ISR 1536 zboczy)
    // Jawne powiększenie obu buforów zapobiega gubieniu zboczy/bajtów podczas obsługi HTTP/SoftAP
    techSerial.begin(9600, SWSERIAL_8N1, TECH_RX_PIN, TECH_TX_PIN, TECH_SERIAL_INVERT, 384, 1536);
    Serial.printf("[TECH] Nasłuch portu RS na pinach RX: %d (D5), TX: %d (D6), bufor RX 384B / ISR 1536, invert: %s\n",
                  TECH_RX_PIN, TECH_TX_PIN, TECH_SERIAL_INVERT ? "true" : "false");
#endif

    // Montowanie trwałego systemu plików LittleFS (archiwum błędów CRC + ustawienia przed startem WiFi!)
#if defined(ESP32)
    fsReady = LittleFS.begin(true);
#else
    fsReady = LittleFS.begin();
#endif
    if (fsReady) {
        loadBoilerSettings();
        loadSchedule();
        emulateRoomReg = boilerSettings.emulateReg;
        flashErrorsBytes = calcFlashErrorBytes();
        Serial.printf("[FS] LittleFS gotowy, zapisane archiwum CRC: %lu B\n", (unsigned long)flashErrorsBytes);
    } else {
        Serial.println("[FS] Ostrzeżenie: nie udało się zamontować LittleFS");
    }

    // Konfiguracja Access Point i Captive Portal DNS
    bool apOk = startSoftAPAndDNS();
    if (apOk) {
        Serial.printf("[WIFI] Access Point '%s' uruchomiony!\n", AP_SSID);
        Serial.print("[WIFI] Adres IP: http://");
        Serial.println(WiFi.softAPIP());
    } else {
        Serial.println("[WIFI] Błąd startu Access Point!");
    }

#if defined(ESP32)
    configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org", "time.nist.gov");
    if (boilerSettings.bleEnabled) {
        bleSensor.init(boilerSettings.bleMac);
        bleSensor.setIntervalMin(boilerSettings.bleIntervalMin);
        bleSensor.setEnabled(true);
    }
    Serial.printf("[BLE] Zainicjalizowano BLE. Aktywny: %s, filtr MAC: %s, interwał: %d min\n",
                  boilerSettings.bleEnabled ? "TAK" : "NIE",
                  boilerSettings.bleMac[0] ? boilerSettings.bleMac : "(Auto-wykrywanie)",
                  boilerSettings.bleIntervalMin);
#endif

    setupWebRoutes();
    server.begin();
    Serial.printf("[HTTP] Serwer WWW uruchomiony na porcie 80 (WebUI gzip: %u B)\n", (unsigned)INDEX_HTML_GZ_LEN);

#if defined(ESP32)
    setupArduinoOTA();
#endif
}

void pollTechSerial() {
#if defined(ESP8266)
    if (techSerial.overflow()) {
        parser.data.overflowCount++;
        parser.data.lastOverflowMs = millis();
        Serial.println("[TECH WARN] Przepełnienie bufora SoftwareSerial RX!");
    }
#endif

    static uint32_t rawRxCount = 0;
    static uint32_t lastRawLogMs = 0;
    static uint8_t lastRawByte = 0;
    while (techSerial.available() > 0) {
        uint8_t b = techSerial.read();
        rawRxCount++;
        lastRawByte = b;

        // Przekazanie bajtu do analizatora protokołu
        if (parser.processByte(b)) {
            // Krótki log na USB Serial (bez drukowania całego 400-bajtowego HEX, aby nie blokować pętli!)
            Serial.printf("[TECH RX #%lu ADDR:%04X]\n",
                          (unsigned long)parser.data.frameCount,
                          parser.data.lastAddr);

            uint32_t now = millis();

            // 1. Jeśli kocioł odpytuje regulator pokojowy (0xFFFA) lub moduł GSM (0xFFF8) i emulacja jest włączona:
            if ((parser.data.lastAddr == TECH_ADDR_ROOM_REG || parser.data.lastAddr == TECH_ADDR_GSM) && emulateRoomReg) {
                activeMasterAddr = parser.data.lastAddr;
                needRoomRegReply = true;
                nextRoomRegReplyTime = now + TECH_INTERFRAME_DELAY_MS; // Precyzyjny inter-frame delay 20 ms
            } else if (parser.data.isEthernetPoll) {
                // 2. Jeśli kocioł wysyła zapytanie bootstrap modułu Ethernet (FFF4 17 88 00 00):
                needEthernetReply = true;
                nextEthernetReplyTime = now + TECH_INTERFRAME_DELAY_MS;
            } else if (cmdQueueCount > 0) {
                // 3. Bezpośrednie rozkazy wysyłamy w wyznaczonym oknie po ramce statusowej:
                needCmdSend = true;
                nextCmdSendTime = now + TECH_INTERFRAME_DELAY_MS;
            }
        }
    }
    if (rawRxCount > 0 && (millis() - lastRawLogMs >= 5000UL)) {
        lastRawLogMs = millis();
        if (parser.data.frameCount == 0) {
            Serial.printf("[TECH RAW] Odebrano %lu B (brak poprawnej ramki), ostatni bajt: 0x%02X\n",
                          (unsigned long)rawRxCount, lastRawByte);
        }
    }
    parser.checkTimeout();
}

void loop() {
#if defined(ESP32)
    esp_task_wdt_reset();
#endif

    // 1. Odbiór danych z bufora RS przed obsługą sieci
    {
        StateLock lock(50);
        pollTechSerial();
    }

    // Obsługa zdalnego restartu modułu ze strony WWW
    if (needReboot && millis() >= rebootTime) {
        Serial.printf("[SYSTEM] Restartowanie modułu %s na żądanie użytkownika...\n", DEVICE_CHIP_NAME);
        {
            StateLock lock(200);
            flushErrorsToFlash(true);
        }
        delay(100);
        ESP.restart();
    }

    // Ochrona pętli i magistrali przed kolizjami:
    if (!needRoomRegReply && !needEthernetReply && !needCmdSend) {
        dnsServer.processNextRequest();
#if !defined(ESP32)
        server.handleClient();
#endif
        StateLock lock(50);
        pollTechSerial();
    }

    // 2. Automatyczna odpowiedź regulatora pokojowego TECH (najwyższy priorytet przed innymi rozkazami)
    if (needRoomRegReply && millis() >= nextRoomRegReplyTime) {
        bool canSend = false;
        uint8_t txBuf[64];
        size_t len = 0;
        uint16_t logAddr = activeMasterAddr;

        {
            StateLock lock(50);
            if (!lock.locked) {
                // Muteks chwilowo zajęty przez AsyncWebServer — spróbujemy w kolejnym obiegu loop()
            } else if (millis() < lastTxEndTime) {
                nextRoomRegReplyTime = lastTxEndTime + 2;
            } else {
                if (techSerial.available() > 0) {
                    pollTechSerial();
                }
                if (needRoomRegReply && millis() < nextRoomRegReplyTime) {
                    // pollTechSerial() odebrał świeże zapytanie i wyznaczył nowe okno opóźnienia międzyramkowego
                } else if (parser.inFrame) {
                    needRoomRegReply = false;
                    Serial.println("[TECH BUS COLLISION PREVENTED] Anulowano TX regulatora — kocioł rozpoczął nową ramkę");
                } else {
                    needRoomRegReply = false;
                    int coToSend = -1;
                    if (targetCOSet > 0) {
                        if (parser.data.isConnected && (int)parser.data.tempCOSet == targetCOSet) {
                            Serial.printf("[TECH SYNC] Kocioł potwierdził zadaną CO=%d°C\n", targetCOSet);
                            targetCOSet = -1;
                        } else if (millis() > targetCOExpiry) {
                            Serial.printf("[TECH TIMEOUT] Wygasł czas oczekiwania na CO=%d°C\n", targetCOSet);
                            targetCOSet = -1;
                        } else {
                            coToSend = targetCOSet;
                        }
                    }

                    int cwuToSend = -1;
                    if (targetCWUSet > 0) {
                        if (parser.data.isConnected && (int)parser.data.tempCWUSet == targetCWUSet) {
                            Serial.printf("[TECH SYNC] Kocioł potwierdził zadaną CWU=%d°C\n", targetCWUSet);
                            targetCWUSet = -1;
                        } else if (millis() > targetCWUExpiry) {
                            Serial.printf("[TECH TIMEOUT] Wygasł czas oczekiwania na CWU=%d°C\n", targetCWUSet);
                            targetCWUSet = -1;
                        } else {
                            cwuToSend = targetCWUSet;
                        }
                    }

                    int valve1ToSend = -1;
                    if (targetValve1Set > 0) {
                        if (parser.data.isConnected && (int)parser.data.tempZawor1Set == targetValve1Set) {
                            Serial.printf("[TECH SYNC] Kocioł potwierdził zadaną Zaworu 1=%d°C\n", targetValve1Set);
                            targetValve1Set = -1;
                        } else if (millis() > targetValve1Expiry) {
                            Serial.printf("[TECH TIMEOUT] Wygasł czas oczekiwania na Zawór 1=%d°C\n", targetValve1Set);
                            targetValve1Set = -1;
                        } else {
                            valve1ToSend = targetValve1Set;
                        }
                    }

                    int pumpModeToSend = -1;
                    if (targetPumpMode >= 0) {
                        if (parser.data.isConnected && parser.data.trybPomp == (uint8_t)targetPumpMode) {
                            Serial.printf("[TECH SYNC] Kocioł potwierdził tryb pomp: %d\n", targetPumpMode);
                            targetPumpMode = -1;
                        } else if (millis() > targetPumpModeExpiry) {
                            Serial.printf("[TECH TIMEOUT] Wygasł czas oczekiwania na tryb pomp: %d\n", targetPumpMode);
                            targetPumpMode = -1;
                        } else {
                            pumpModeToSend = targetPumpMode;
                        }
                    }

                    len = TechProtocolParser::buildRoomRegulatorResponse(
                        txBuf,
                        (uint16_t)(virtualRoomTemp * 10.0f),
                        (uint16_t)(virtualRoomTempSet * 10.0f),
                        coToSend,
                        cwuToSend,
                        activeMasterAddr,
                        valve1ToSend,
                        pumpModeToSend
                    );
                    logAddr = activeMasterAddr;
                    canSend = true;
                }
            }
        }

        if (canSend) {
            sendTechRaw(txBuf, len);
            {
                StateLock lock(50);
                logTxFrame(logAddr, (logAddr == TECH_ADDR_GSM ? "[TX GSM] " : "[TX REGULATOR] "), txBuf, len);
                if (cmdQueueCount > 0) {
                    needCmdSend = true;
                    nextCmdSendTime = millis() + 45;
                }
            }
            Serial.printf("[TECH TX %s %uB]\n", (logAddr == TECH_ADDR_GSM ? "GSM" : "REGULATOR"), len);
        }
    }

    // 3. Automatyczna odpowiedź modułu Ethernet (likwiduje błąd modułu internetowego)
    if (needEthernetReply && millis() >= nextEthernetReplyTime) {
        bool canSend = false;
        uint8_t txBuf[16];
        size_t len = 0;

        {
            StateLock lock(50);
            if (!lock.locked) {
                // Ponowienie w kolejnym obiegu loop()
            } else if (millis() < lastTxEndTime) {
                nextEthernetReplyTime = lastTxEndTime + 2;
            } else {
                if (techSerial.available() > 0) {
                    pollTechSerial();
                }
                if (parser.inFrame) {
                    needEthernetReply = false;
                    Serial.println("[TECH BUS COLLISION PREVENTED] Anulowano TX Ethernet — kocioł rozpoczął nową ramkę");
                } else {
                    needEthernetReply = false;
                    len = TechProtocolParser::buildEthernetBootstrapResponse(txBuf);
                    canSend = true;
                }
            }
        }

        if (canSend) {
            sendTechRaw(txBuf, len);
            {
                StateLock lock(50);
                logTxFrame(TECH_ADDR_ETHERNET, "[TX ETHERNET] ", txBuf, len);
            }
            Serial.printf("[TECH TX ETHERNET %uB]\n", len);
        }
    }

    // 4. Wysłanie zaplanowanych bezpośrednich rozkazów do kotła (po obsłudze odpowiedzi statusowych)
    if (!needRoomRegReply && !needEthernetReply) {
        StateLock lock(50);
        if (lock.locked) {
            executePendingCommands();
        }
    }

    // 5. Automatyczne ponowienie rozkazu zmiany trybu pomp (tylko w trybie direct bez emulacji regulatora)
    if (targetPumpMode >= 0 && !emulateRoomReg) {
        StateLock lock(50);
        if (parser.data.isConnected && parser.data.trybPomp == (uint8_t)targetPumpMode) {
            Serial.printf("[TECH SYNC] Kocioł potwierdził tryb pomp: %d\n", targetPumpMode);
            targetPumpMode = -1;
        } else if (millis() > targetPumpModeExpiry) {
            Serial.printf("[TECH TIMEOUT] Wygasł czas oczekiwania na tryb pomp: %d\n", targetPumpMode);
            targetPumpMode = -1;
        } else if (millis() > targetPumpModeRetry && cmdQueueCount == 0) {
            queueWriteCommand(REG_WRITE_PUMP_MODE_DIRECT, (uint16_t)targetPumpMode, REG_WRITE_PUMP_MODE_REG, (uint16_t)targetPumpMode);
            targetPumpModeRetry = millis() + 2500;
        }
    }

    // 6. Okresowy zrzut błędów CRC do LittleFS w oknie ciszy na magistrali (wstrzymany podczas OTA)
#if defined(ESP32)
    ArduinoOTA.handle();
    if (!otaInProgress) {
        StateLock lock(50);
        flushErrorsToFlash(false);
    }
#else
    {
        StateLock lock(50);
        flushErrorsToFlash(false);
    }
#endif

    // 7. Cykliczny nadzór czujnika bezprzewodowego Xiaomi BLE i watchdogi (ESP32-C3)
#if defined(ESP32)
    if (!otaInProgress && boilerSettings.bleEnabled) {
        bleSensor.poll(millis());
        BleSensorData bData;
        bleSensor.getDataCopy(bData);
        if (bData.hasData && bData.isConnected) {
            StateLock lock(50);
            virtualRoomTemp = bData.temperature;
        }
    }
    if (!otaInProgress) {
        runSystemWatchdogs(millis());
    }
    // 7b. Zarządzanie połączeniem z domowym WiFi STA (jednocześnie z aktywnym Access Pointem WIFI_AP_STA)
    if (pendingWifiApplyMs > 0 && millis() >= pendingWifiApplyMs) {
        pendingWifiApplyMs = 0;
        connectHomeWiFi();
    }
    static uint32_t lastStaRetryMs = 0;
    if (!otaInProgress && boilerSettings.wifiStaEnabled && strlen(boilerSettings.wifiSsid) > 0 && WiFi.status() != WL_CONNECTED) {
        if (millis() - lastStaRetryMs >= 60000UL) {
            lastStaRetryMs = millis();
            Serial.printf("[WIFI STA] Ponowna próba połączenia z '%s'...\n", boilerSettings.wifiSsid);
            WiFi.disconnect(false);
            delay(20);
            WiFi.begin(boilerSettings.wifiSsid, boilerSettings.wifiPass);
        }
    }
#endif

    // 8. Cykliczny watchdog połączenia z kotłem i ewaluacja harmonogramu
    static uint32_t lastCheck = 0;
    if (millis() - lastCheck > 5000) {
        lastCheck = millis();
        StateLock lock(50);
        if (lock.locked) {
            if (parser.data.isConnected && (millis() - parser.data.lastFrameTime > 10000)) {
                parser.data.isConnected = false;
                Serial.println("[TECH WARN] Brak ramek od kotła przez ponad 10 sekund.");
            }
            applyScheduleNow(false);
        }
    }

#if defined(ESP32)
    // Oddanie czasu procesora dla zadania IDLE0, stosu WiFi/LWIP oraz AsyncWebServer, gdy magistrala RS jest wolna
    if (!parser.inFrame && !needRoomRegReply && !needEthernetReply && !needCmdSend && techSerial.available() == 0) {
        delay(1);
    }
#endif
}
