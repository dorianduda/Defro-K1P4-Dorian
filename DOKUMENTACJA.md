# Dokumentacja techniczna projektu DEFRO K1P4 (TechSterowniki)

Kompletna dokumentacja sprzętowa, protokołowa i programowa interfejsu WiFi/RS dla kotłów **DEFRO K1P4 / K1Pv4** (oraz pokrewnych sterowników TECH).

---

## 1. Architektura sprzętowa i piny

Projekt wspiera dwie platformy z jednego kodu źródłowego ([src/main.cpp](src/main.cpp)):

| Platforma | Środowisko PlatformIO | Port szeregowy | Piny (RX / TX) | Inwersja programowa (`USE_TRANSISTOR_INVERTER`) |
|---|---|---|---|---|
| **ESP32-C3 SuperMini** | `esp32c3_supermini` / `esp32c3_supermini_ota` | Sprzętowy `HardwareSerial(1)` (`UART1`, FIFO 512 B) | `GPIO20` (RX) / `GPIO21` (TX) | `true` (inwersja sprzętowa na `H11L1M` -> `TECH_SERIAL_INVERT = false`) |
| **Wemos D1 Mini (ESP8266)** | `d1_mini` | Programowy `SoftwareSerial` (bufor RX 384 B, ISR 1536) | `D5` (`GPIO14`, RX) / `D6` (`GPIO12`, TX) | `false` (dla konwertera 3.3V/5V -> `TECH_SERIAL_INVERT = true`; przy `H11L1M` zmienić na `true`) |

- **Uwaga dla ESP32-C3:** W `setup()` wyłączany jest `Serial0` (`Serial0.end()`), aby logi ESP-IDF nie zaśmiecały `GPIO21` (`TX` na magistralę kotła).
- **Warstwa fizyczna TECH RS:** Jednokońcówkowy odwrócony UART `9600 Bd`, `8N1`, izolacja galwaniczna na transoptorach **H11L1M** (`U3` odbiornik, `U4` nadajnik).

---

## 2. Protokół komunikacyjny TECH ([include/tech_protocol.h](include/tech_protocol.h))

- **Format ramki:** `02 26 [ADDR_HI ADDR_LO] [REG_HI REG_LO VAL_HI VAL_LO]... 02 18 [CRC_HI CRC_LO]`
- **Suma kontrolna:** `CRC-16/MCRF4XX` (wartość początkowa `0xFFFF`, wielomian odwrócony `0x8408`).
- **Adresy na magistrali:**
  - `0x0000` (`TECH_ADDR_BROADCAST`) — rozgłoszeniowy (zapisy bezpośrednie)
  - `0xFFF4` (`TECH_ADDR_ETHERNET`) — moduł internetowy (bootstrap `17 88 00 00` -> odpowiedź `17 88 01 01`)
  - `0xFFF8` (`TECH_ADDR_GSM`) — moduł GSM
  - `0xFFFA` (`TECH_ADDR_ROOM_REG`) — regulator pokojowy ST-280
- **Timing i arbitraż magistrali (CSMA):**
  - `TECH_INTERFRAME_DELAY_MS = 20` ms ciszy po zakończeniu ramki z kotła.
  - Odpowiedzi `needRoomRegReply` (`0xFFFA`/`0xFFF8`) i `needEthernetReply` (`0xFFF4`) mają **najwyższy priorytet** przed kolejką zapisów bezpośrednich (`executePendingCommands()`).
  - Przed nadaniem następuje sprawdzenie `StateLock`, `lastTxEndTime`, opróżnienie `pollTechSerial()` oraz kontrola `parser.inFrame`, co zapobiega kolizjom na linii.

### Kluczowe rejestry odczytu
- `0x157C` (`REG_READ_STATE`) / `0x01F4` — stan pracy i kod alarmu sterownika
- `0x157D` / `0x157E` — temp. CO zmierzona (`*10`) / zadana CO
- `0x166E` / `0x1616` — temp. CWU zmierzona (`*10`) / zadana CWU
- `0x15B7`, `0x16F8`, `0x16C1`, `0x1681` — spalin, podajnika, powrotu, zewnętrzna
- `0x1614`, `0x167F`, `0x15AC`, `0x1680`, `0x1624` — zawór 1 (temp., zadana, % otwarcia, stan, typ)
- `0x1589`, `0x158B`, `0x15AB`, `0x15AA`, `0x1587`, `0x1588`, `0x159B` — pompy, podajnik, dmuchawa
- `0x15CD` — tryb pracy pomp (`0` Dom, `1` Priorytet CWU, `2` Równoległe, `3` Letni)
- `0x157F` — aktywność regulatora pokojowego w menu kotła
- `0x1620` / `0x1621` — zegar sterownika kotła (`HB`=godzina, `LB`=minuta) oraz dzień tygodnia (`0`=Nd..`6`=Sb)

### Kluczowe rejestry zapisu
- Z poziomu regulatora (`0xFFFA`/`0xFFF8`): `0x0225` (kasowanie alarmu), `0x01F6` (zadana CO), `0x028E` (zadana CWU), `0x0367=0x0001` + `0x02F7` (zadana zaworu 1), `0x0245` (tryb pomp), `0x01F9=0x0001` (status aktywny), `0x0311` (temp. pokojowa `*10`), `0x0312` (zadana pokojowa `*10`).

---

## 3. Główne funkcjonalności

### 3.1. Emulacja regulatora ST-280 i zdalne nastawy
- Odpowiedź na każde zapytanie `0xFFFA` (lub `0xFFF8`) w oknie `20 ms`.
- Zmiana CO, CWU, Zaworu 1 i trybu pomp realizowana przez kolejkę bezpośrednią oraz (gdy emulacja włączona) równolegle w ramce `0xFFFA` z potwierdzeniem zwrotnym do `15 s`.

### 3.2. Czujnik pokojowy Xiaomi BLE ([include/ble_thermometer.h](include/ble_thermometer.h))
- Pasywne skanowanie `NimBLE-Arduino` v2 dla formatów **ATC1441** i **PVVX** (brak cyklicznego `deinit(true)` — stos BLE pozostaje zainicjalizowany dla stabilności pętli `loop()`).
- Okno koegzystencji: interwał `100 ms`, okno BLE `35 ms` (`35%` czasu dla BLE, `65%` dla WiFi STA/AP).
- Odczyt zasila `virtualRoomTemp` oraz aktualizuje na żywo pole `#roomTempInp` w WebUI.
- Bufor kołowy `1440` punktów pomiarowych dla wykresu 24h (`/api/ble/history`).

### 3.3. Harmonogram zmian nastawów ([include/schedule_manager.h](include/schedule_manager.h))
- Obsługa do `16` reguł (dni tygodnia `daysMask`, godziny `startMin`–`endMin` z obsługą przejścia przez północ np. `16:00–06:30`, docelowa temp. CO `40–85°C`, temp. Zaworu 1 `15–85°C`).
- Zapis trwały w LittleFS: `/schedule.json`.
- **Źródła czasu (`getCurrentClock`):** 1. NTP (`CET-1CEST,M3.5.0,M10.5.0/3`), 2. Zegar z kotła (`0x1620`/`0x1621`), 3. Czas z przeglądarki (`/api/time`).
- Nastawy wysyłane są przy wejściu w okno czasowe lub po zapisie harmonogramu (ręczne korekty użytkownika w trakcie okna nie są nadpisywane).

### 3.4. Alarmy kotła Defro K1Pv4
- Dekodowanie stanów alarmowych z `0x157C`/`0x01F4` (`tech_is_alarm_state()`, `tech_alarm_code_str()`, `tech_alarm_title_str()`), w tym kody `A9..A29`, `A200..A272` (`A10`, `A11`, `A13`, `A16`, `A17`, `A19`, `A24`, `A203`, `A235`, `A241`, `A242`, `A256`, `A268`, `A270`, `A271`, `A272`).
- Detekcja zwarcia/przerwy czujników (`0xFFFF`/`0x7FFF`) i przegrzania CO (`>= 90.0°C`).
- `AlarmLogger` (bufor 20 ostatnich alarmów w RAM) + baner `#alarmBanner`, historia sesji i przeszukiwalny przewodnik `K1PV4_ALARMS` w WebUI.

### 3.5. WiFi, OTA i pamięć LittleFS
- **Tryb równoległy `WIFI_AP_STA`:** Hotspot `DEFRO-K1P4-ESP32` (`192.168.4.1`) oraz klient domowego WiFi (np. `192.168.1.96`) działają jednocześnie.
- **Maksymalna moc nadawania:** `WiFi.setTxPower(WIFI_POWER_19_5dBm)`, `WiFi.setSleep(false)`, `WiFi.setAutoReconnect(true)`.
- **LittleFS:** `/boiler_settings.json` (nastawy + BLE + WiFi), `/schedule.json` (harmonogram), `/crc_errors.txt` + `/crc_errors.prev.txt` (rolling archiwum błędów CRC `2 x 256 KB`).
- **Aktualizacje OTA:** Web OTA (`/api/ota`) oraz `ArduinoOTA` (port `3232`, host `defro-k1p4-esp32.local`).

---

## 4. Endpointy HTTP API

- `GET /` — skompresowany interfejs WWW (`web_page_gz.h`, generowany przez `scripts/compress_webui.py`)
- `GET /api/status` — pełny JSON ze stanem kotła, temperaturami, BLE, WiFi, alarmami i harmonogramem
- `GET/POST /api/set` — zmiana nastaw (`temp_co`, `temp_cwu`, `temp_zawor1`, `mode`, `emulate_reg`, `temp_room`, `ble_enabled`, `ble_mac`, `ble_interval`, `wifi_enabled`, `wifi_ssid`, `wifi_pass`, `reboot`)
- `GET/POST /api/schedule` — odczyt i zapis harmonogramu (`/schedule.json`)
- `POST /api/time` — ręczna synchronizacja czasu z przeglądarki (`local_epoch`)
- `GET /api/alarms`, `POST /api/alarms/clear` — historia 20 alarmów z sesji
- `GET /api/frames?since=<id>` — strumień surowych ramek RS
- `GET /api/errors?since=<id>`, `POST /api/errors/clear`, `GET /api/errors/archive.txt` — diagnostyka CRC
- `GET/POST /api/ble/scan`, `GET /api/ble/history` — skanowanie i wykres BLE
- `POST /api/ota`, `ANY /api/reboot` — aktualizacja firmware i restart

---

## 5. Kompilacja i testy

- **Kompilacja wszystkich środowisk PlatformIO:**
  `/usr/local/bin/pio run -d /home/dorian/ANTIGRAVITY/Defro-K1P4 -e d1_mini -e esp32c3_supermini`
- **Testy jednostkowe C++ (parser, CRC, alarmy, zegar `0x1620`, harmonogram, BLE):**
  `g++ -std=c++17 -Wall -Wextra -IDefro-K1P4/test/mock -IDefro-K1P4/include Defro-K1P4/test/test_verification.cpp -o /tmp/test_verification && /tmp/test_verification`
