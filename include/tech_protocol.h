#ifndef TECH_PROTOCOL_H
#define TECH_PROTOCOL_H

#include <Arduino.h>

// ============================================================================
// DEFINICJE REJESTRÓW STEROWNIKÓW TECH / DEFRO K1P4
// Źródło: https://dzien.net/tech/?baza=slownik oraz analizy zrzutów ramek
// ============================================================================

// Rejestry ODCZYTU (wysyłane przez sterownik kotła w ramkach statusowych)
#define REG_READ_TEMP_CO            0x157D  // Zmierzona temperatura CO [°C * 10]
#define REG_READ_TEMP_CO_SET        0x157E  // Ustawiona temperatura CO [°C]
#define REG_READ_TEMP_CWU           0x166E  // Zmierzona temperatura CWU (bojlera) [°C * 10]
#define REG_READ_TEMP_CWU_SET       0x1616  // Ustawiona temperatura CWU [°C]
#define REG_READ_TEMP_SPALIN        0x15B7  // Temperatura spalin w K1P4 [°C * 10]
#define REG_READ_TEMP_SPALIN_ALT    0x022F  // Alternatywna temp. spalin
#define REG_READ_TEMP_SPALIN_ALT2   0x15C3  // Starsza wersja spalin
#define REG_READ_TEMP_PODAJNIK      0x16F8  // Temperatura podajnika w K1P4 [°C * 10]
#define REG_READ_TEMP_PODAJNIK_ALT  0x0370  // Alternatywna temp. podajnika
#define REG_READ_TEMP_POWROT        0x16C1  // Temperatura powrotu w K1P4 [°C * 10]
#define REG_READ_TEMP_POWROT_ALT    0x15C7  // Alternatywna temp. powrotu
#define REG_READ_TEMP_ZEWNETRZNA    0x1681  // Temperatura zewnętrzna w K1P4 [°C * 10]
#define REG_READ_TEMP_ZEWN_ALT      0x02F9  // Alternatywna temp. zewn
#define REG_READ_TEMP_ZAWOR1        0x1614  // Temperatura zaworu 1 [°C * 10]
#define REG_READ_TEMP_ZAWOR1_ALT    0x028C  // Alternatywna temp. zaworu
#define REG_READ_TEMP_ZAWOR1_SET    0x167F  // Ustawiona temperatura zaworu 1 [°C]
// Uwaga: 0x02F7 to ustawienie zaworu od regulatora pokojowego (0 = brak nadpisania, analogicznie jak 0x01F6/0x028E)

// Elementy wykonawcze
#define REG_READ_VALVE_OPENING      0x15AC  // Zawór mieszający: % otwarcia zaworu wbudowanego (0-100%)
#define REG_READ_VALVE_OPENING_ALT  0x0224  // Zawór mieszający: % otwarcia (alternatywny)
#define REG_READ_VALVE_STATE        0x1680  // Stan zaworu (0 = stop, 1 = praca)
#define REG_READ_VALVE_TYPE         0x1624  // Typ zaworu (0 = mieszający, 1 = C.O., 2 = podłogowy)
#define REG_READ_VALVE_TYPE_ALT     0x029C  // Alternatywny typ zaworu
#define REG_READ_VALVE_INDEX        0x16EF  // Numer zestawu danych zaworu (1, 2, 3...)
#define REG_READ_VALVE_ADDR         0x16C2  // Adres zaworu (0xFFFF = wbudowany aktywny, 0x0000 = brak)

#define REG_READ_HOLD_WORK_K1P4     0x15A7  // Praca podtrzymania w K1P4 [sekundy, np. 7s]
#define REG_READ_FAN_POWER          0x159B  // Dmuchawa: bieg / moc wentylatora nadmuchu [%]
#define REG_READ_FAN_RPM            0x0213  // Dmuchawa: obroty wentylatora [%]
#define REG_READ_FAN_STATE          0x1588  // Wentylator nadmuchu (0 = stop, 1 = praca)
#define REG_READ_FEEDER_WORK_TIME   0x0404  // Czas pracy podajnika [sekundy]
#define REG_READ_FEEDER_PAUSE_TIME  0x0405  // Czas przerwy podajnika [sekundy]
#define REG_READ_BLOW_WORK_TIME     0x0406  // Czas przedmuchu w podtrzymaniu [sekundy]
#define REG_READ_BLOW_PAUSE_TIME    0x16F1  // Przerwa przedmuchu w podtrzymaniu [minuty/sekundy]
#define REG_READ_BLOW_PAUSE_ALT     0x16F2  // Przerwa przedmuchu alt
#define REG_READ_PUMP_CO            0x1589  // Pompa CO (0 = stop, 1 = praca)
#define REG_READ_PUMP_CO_ALT        0x0201  // Pompa CO alt
#define REG_READ_PUMP_CWU           0x158B  // Pompa CWU (0 = stop, 1 = praca)
#define REG_READ_PUMP_CWU_ALT       0x0203  // Pompa CWU alt
#define REG_READ_PUMP_FLOOR         0x15AB  // Pompa podłogowa (0 = stop, 1 = praca)
#define REG_READ_PUMP_FLOOR_ALT     0x0223  // Pompa podłogowa alt
#define REG_READ_PUMP_CIRC          0x15AA  // Pompa cyrkulacyjna CWU (0 = stop, 1 = praca)
#define REG_READ_PUMP_CIRC_ALT      0x16B6  // Pompa cyrkulacyjna alt
#define REG_READ_PUMP_CIRC_ALT2     0x16AE  // Pompa dodatkowa / cyrkulacyjna (0 = stop, 1 = praca)
#define REG_READ_PUMP_CIRC_ALT3     0x0222  // Pompa cyrkulacyjna (0 = stop, 1 = praca)
#define REG_READ_PUMP_AUX_STATUS    0x16B0  // Dodatkowa pompa (0x0003 = włączona, 0x0005 = wyłączona)
#define REG_READ_FEEDER_WORK        0x1587  // Podajnik (0 = stop, 1 = praca)
#define REG_READ_FEEDER_WORK_ALT    0x1585  // Podajnik alt
#define REG_READ_IGNITION           0x0209  // Rozpalanie (0 = stop, 1 = praca)
#define REG_READ_EXTINGUISH         0x020A  // Wygaszanie (0 = stop, 1 = start)
#define REG_READ_PUMP_MODE          0x15CD  // Tryb pracy pomp (0: Dom, 1: Bojler, 2: Równoległe, 3: Letni)
#define REG_READ_ROOM_REG_ACTIVE    0x157F  // Regulator pokojowy TECH włączony w menu kotła (0=nie, 1=tak)
#define REG_READ_STATE              0x157C  // Stan sterownika (2=praca, 82=nadzór, 9+=alarmy)
#define REG_READ_STATE_ALT          0x01F4  // Klasyczny rejestr stanu/alarmu sterownika (TECH 500)
#define REG_READ_DIAG_16B4          0x16B4  // Rejestr diagnostyczny z ramki GSM K1P4
#define REG_READ_DIAG_183C          0x183C  // Rejestr diagnostyczny z ramki FFFA/FFF8 K1P4
#define REG_READ_TIME               0x1620  // Zegar sterownika kotła (HB=godzina 0..23, LB=minuta 0..59)
#define REG_READ_DAY                0x1621  // Dzień tygodnia sterownika (0=Nd, 1=Pn .. 6=Sb)

// Rejestry ZAPISU (wysyłane do sterownika kotła)
#define REG_WRITE_CANCEL_ALARM      0x0225  // Kasowanie alarmu (np. błędu braku transmisji)
#define REG_WRITE_TEMP_CO_DIRECT    0x157E  // Bezpośredni zapis zadanej CO (tryb standard / bez regulatora)
#define REG_WRITE_TEMP_CO_ALT       0x02FC  // Zmiana ustawionej temperatury CO
#define REG_WRITE_TEMP_CO_REG       0x01F6  // Zadana CO z poziomu regulatora pokojowego
#define REG_WRITE_TEMP_CWU_DIRECT   0x1616  // Bezpośredni zapis zadanej CWU
#define REG_WRITE_TEMP_CWU_REG      0x028E  // Zadana CWU z poziomu regulatora pokojowego
#define REG_WRITE_PUMP_MODE_DIRECT  0x15CD  // Tryb pracy pomp bezpośredni
#define REG_WRITE_PUMP_MODE_REG     0x0245  // Tryb pracy pomp z regulatora
#define REG_WRITE_VALVE_INDEX       0x0367  // Indeks zaworu przy zapisie z regulatora (0x0001 = Zawór 1)
#define REG_WRITE_TEMP_VALVE1_REG   0x02F7  // Zadana temp. zaworu 1 z poziomu regulatora
#define REG_WRITE_TEMP_VALVE1_DIR   0x167F  // Bezpośredni zapis zadanej zaworu 1
#define REG_WRITE_HOLD_WORK_K1P4    0x15A7  // Zapis pracy podtrzymania w K1P4 [s, np. 7s]
#define REG_WRITE_FAN_POWER_K1P4    0x15A7  // Zapis biegu / podtrzymania w K1P4
#define REG_WRITE_FAN_POWER         0x159B  // Zapis mocy wentylatora standard [%]
#define REG_WRITE_FEEDER_WORK       0x0404  // Zapis czasu pracy podajnika [s]
#define REG_WRITE_FEEDER_PAUSE      0x0405  // Zapis czasu przerwy podajnika [s]
#define REG_WRITE_BLOW_WORK         0x0406  // Zapis czasu przedmuchu [s]
#define REG_WRITE_BLOW_PAUSE        0x16F1  // Zapis przerwy przedmuchu [min/s]

// Stałe protokołu
#define TECH_FRAME_HEADER_1         0x02
#define TECH_FRAME_HEADER_2         0x26
#define TECH_FRAME_FOOTER_1         0x02
#define TECH_FRAME_FOOTER_2         0x18
#define TECH_ADDR_BROADCAST         0x0000
#define TECH_ADDR_ETHERNET          0xFFF4
#define TECH_ADDR_GSM               0xFFF8
#define TECH_ADDR_ROOM_REG          0xFFFA

// ============================================================================
// STRUKTURA PRZECHOWUJĄCA STAN KOTŁA
// ============================================================================
struct TechBoilerData {
    // Temperatury (-99.9f = brak odczytu / czujnik nieobecny)
    float tempCO = -99.9f;
    float tempCOSet = -99.9f;
    float tempCWU = -99.9f;
    float tempCWUSet = -99.9f;
    float tempSpalin = -99.9f;
    float tempPodajnik = -99.9f;
    float tempPowrot = -99.9f;
    float tempZewnetrzna = -99.9f;
    float tempZawor1 = -99.9f;
    float tempZawor1Set = -99.9f;

    // Elementy wykonawcze
    int zaworOtwarcie = 0;           // Zawór 3-/4-drożny: % otwarcia (0 - 100%)
    bool zaworPraca = false;         // Stan zaworu (0 = stop, 1 = praca)
    int zaworTyp = 0;                // Typ zaworu (0 = mieszający, 1 = CO, 2 = podłogowy)
    bool hasValveData = false;       // Czy otrzymano dane zaworu w ramkach

    int nadmuchMoc = 0;              // Dmuchawa 0 - 100%
    bool nadmuchPraca = false;
    bool hasFanData = false;         // Czy otrzymano dane dmuchawy w ramkach

    // Parametry palnika i podtrzymania
    int pracaPodtrzymania = 0;       // Praca podtrzymania [s, z rejestru 0x15A7]
    int czasPodawania = 0;           // Czas pracy podajnika [s]
    int czasPrzerwyPodawania = 0;    // Czas przerwy podajnika [s]
    int czasPrzedmuchu = 0;          // Czas przedmuchu w podtrzymaniu [s]
    int przerwaPrzedmuchu = 0;       // Przerwa przedmuchu w podtrzymaniu [min]
    bool hasBurnerSettings = false;  // Czy sterownik raportuje nastawy palnika

    bool pompaCO = false;
    bool pompaCWU = false;
    bool pompaPodlogowa = false;
    bool pompaCyrkulacja = false;
    bool hasFloorPump = false;       // Czy sterownik raportuje pompę podłogową
    bool hasCircPump = false;        // Czy sterownik raportuje pompę cyrkulacyjną / dodatkową
    bool podajnikPraca = false;

    // Tryb pracy i stan
    int trybPomp = 0;
    uint16_t stanSterownika = 0;
    bool hasState157C = false;
    bool regulatorTechWlaczony = false; // Czy piec ma włączony regulator TECH

    // Zegar z kotła (0x1620 / 0x1621)
    int boilerHour = -1;
    int boilerMinute = -1;
    int boilerWday = -1;
    uint32_t lastBoilerTimeMs = 0;

    // Diagnostyka alarmów i błędów czujników (0xFFFF / 0x7FFF)
    uint16_t rawReg16B4 = 0;
    uint16_t rawReg183C = 0;
    bool sensorFaultCO = false;
    bool sensorFaultCWU = false;
    bool sensorFaultPodajnik = false;
    bool sensorFaultZawor1 = false;
    bool alarmActive = false;
    uint16_t activeAlarmCode = 0;
    uint16_t lastLoggedAlarmCode = 0;

    // Diagnostyka połączenia
    uint32_t lastFrameTime = 0;
    uint32_t frameCount = 0;
    uint32_t errorCount = 0;
    uint32_t overflowCount = 0;
    uint32_t lastOverflowMs = 0;
#if defined(ESP32)
    char lastRawHex[408] = "";
#else
    char lastRawHex[264] = "";
#endif
    bool isConnected = false;
    uint16_t lastAddr = 0;
    bool isEthernetPoll = false;
};

// ============================================================================
// ALGORYTM CRC-16/MCRF4XX
// Wielomian: 0x8408 (odwrócony 0x1021), Wartość początkowa: 0xFFFF
// ============================================================================
inline uint16_t tech_crc16(const uint8_t *data, size_t length) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc = (crc >> 1) ^ 0x8408;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

// Funkcja pomocnicza: inteligentne skalowanie temperatury
inline float tech_parse_temp(uint16_t raw_val, bool is_exhaust = false) {
    if (raw_val == 0xFFFF || raw_val == 0x7FFF || raw_val == 0xF830) {
        return -99.9f; // Czujnik odłączony / błąd
    }
    if (is_exhaust) {
        if (raw_val > 400) {
            return (float)raw_val / 10.0f;
        }
        return (float)raw_val;
    } else {
        if (raw_val > 150) {
            return (float)raw_val / 10.0f;
        }
        return (float)raw_val;
    }
}

// Tekstowy opis trybu pomp
inline const char* tech_pump_mode_str(int mode) {
    switch (mode) {
        case 0: return "Ogrzewanie domu";
        case 1: return "Priorytet bojlera (CWU)";
        case 2: return "Pompy równoległe";
        case 3: return "Tryb letni";
        default: return "Nieznany";
    }
}

// Rozpoznawanie stanów alarmowych w rejestrze 0x157C / 0x01F4 (TECH / Defro K1Pv4)
inline bool tech_is_alarm_state(uint16_t state) {
    if (state >= 0x0009 && state <= 0x0019) return true; // A9..A25 (w tym A10, A11, A13, A16, A17, A19, A24)
    if (state >= 0x001B && state <= 0x001D) return true; // A27..A29 (czujnik podłogi, zwarcie wentylatora, zawór)
    if (state == 0x0027 || state == 0x0029) return true; // #157C: czujnik podłogi / zaworu uszkodzony
    if (state == 0x004C || state == 0x004D) return true; // Prealarm ślimaka, błędny wybór wentylatora
    if (state == 0x0068) return true;                    // Przegrzanie kotła
    if (state >= 0x00C8) return true;                    // Kody 200+ (A203, A235, A241, A242, A256, A268, A270-A272...)
    return false;
}

// Krótki kod alarmu (np. A10, A11, A17, A268, A272)
inline void tech_alarm_code_str(uint16_t code, char *out, size_t outLen) {
    if (!out || outLen == 0) return;
    if (code == 0) {
        snprintf(out, outLen, "OK");
    } else if (code == 0x004C) {
        snprintf(out, outLen, "K-SLIMAK");
    } else {
        snprintf(out, outLen, "A%u", (unsigned int)code);
    }
}

// Czytelna nazwa alarmu wg słownika TECH 0x157C/0x01F4 oraz Defro K1Pv4
inline const char* tech_alarm_title_str(uint16_t code) {
    switch (code) {
        case 0x0000: return "Brak alarmu";
        case 0x0009: return "Temperatura CO nie rośnie";
        case 0x000A: return "Czujnik CO uszkodzony";
        case 0x000B: return "Temperatura CO za duża";
        case 0x000C: return "Temperatura CWU za duża";
        case 0x000D: return "Czujnik CWU uszkodzony";
        case 0x000E: return "Czujnik podajnika / CO uszkodzony";
        case 0x000F: return "Zbyt wysoka temperatura podajnika";
        case 0x0010: return "Ruszt zablokowany (Linak)";
        case 0x0011: return "Nieudane rozpalanie";
        case 0x0012: return "Uszkodzony czujnik spalin";
        case 0x0013: return "Czujnik powrotu uszkodzony";
        case 0x0014: return "Termik silnika";
        case 0x0015: return "Brak komunikacji (panel - sterownik)";
        case 0x0016: return "Brak paliwa";
        case 0x0017: return "Drzwi / klapa otwarta (kontaktron)";
        case 0x0018: return "Termik rozwarty (STB)";
        case 0x0019: return "Nieudana faza przejścia";
        case 0x001B: return "Uszkodzony czujnik podłogowy";
        case 0x001C: return "Zwarcie wentylatora";
        case 0x001D: return "Czujnik zaworu 1 uszkodzony";
        case 0x0027: return "Czujnik podłogi uszkodzony";
        case 0x0029: return "Czujnik zaworu uszkodzony";
        case 0x004C: return "Prealarm ślimaka (podajnika)";
        case 0x004D: return "Błędny wybór wentylatora";
        case 0x0068: return "Przegrzanie kotła";
        case 0x00C8: return "Uszkodzony czujnik sterowania wentylatorem (MOSFET)";
        case 0x00C9: return "Błąd hallotronu rusztu";
        case 0x00CA: return "Uszkodzony czujnik pompy dodatkowej";
        case 0x00CB: return "Temperatura MOSFET za duża";
        case 0x00CC: return "Alarm sterownika (204)";
        case 0x00CD: return "Brak komunikacji z zaworem";
        case 0x00CE: return "Czujnik pogodowy / zewnętrzny uszkodzony";
        case 0x00CF: return "Zbyt wysoka temperatura podłogówki";
        case 0x00D0: return "Uszkodzony drugi czujnik bufora";
        case 0x00D1: return "Uszkodzony czujnik regulatora pokojowego";
        case 0x00D2: return "Uszkodzony czujnik bufora";
        case 0x00D3: return "Błąd hallotronu podajnika";
        case 0x00EB: return "Czujnik zewnętrzny uszkodzony";
        case 0x00F1: return "Czujnik C1 uszkodzony";
        case 0x00F2: return "Czujnik C2 uszkodzony";
        case 0x0100: return "Czujnik zaworu 2 uszkodzony";
        case 0x010C: return "Obie grzałki uszkodzone";
        case 0x010E: return "Temperatura MOSFET za duża";
        case 0x010F: return "Brak podłączenia rusztu";
        case 0x0110: return "Rozpalanie niemożliwe - brak obrotów turbinki";
        default:     return "Alarm sterownika kotła";
    }
}

// Tekstowy opis stanu sterownika kotła
inline const char* tech_boiler_state_str(uint16_t state) {
    if (tech_is_alarm_state(state)) {
        return tech_alarm_title_str(state);
    }
    switch (state) {
        case 0x0000: return "Stop / Wyłączony";
        case 0x0001: return "Test";
        case 0x0002:
        case 0x0049: return "Praca";
        case 0x0003:
        case 0x0022:
        case 0x0028:
        case 0x003A: return "Wygaszanie";
        case 0x0004:
        case 0x0005:
        case 0x0045:
        case 0x0046:
        case 0x004A:
        case 0x004B:
        case 0x0050: return "Podtrzymanie";
        case 0x0006:
        case 0x001E:
        case 0x0053:
        case 0x0054:
        case 0x0055: return "Praca ręczna";
        case 0x0007:
        case 0x0008:
        case 0x002E:
        case 0x002F: return "Modulacja / Praca";
        case 0x001A: return "Wygaszony";
        case 0x001F:
        case 0x0023:
        case 0x0024:
        case 0x002D:
        case 0x0031:
        case 0x003F:
        case 0x0040:
        case 0x004E:
        case 0x004F:
        case 0x005D: return "Rozpalanie";
        case 0x0020: return "Zasyp";
        case 0x0021: return "Wyłączony";
        case 0x0025: return "Oczyszczanie rusztu";
        case 0x002A: return "Standby / Czuwanie";
        case 0x002B:
        case 0x002C:
        case 0x005E: return "Faza przejścia";
        case 0x0051: return "Komunikat sterownika";
        case 0x0052:
        case 0x0082: return "Nadzór / Podtrzymanie";
        case 0x0060: return "Wstrzymanie";
        default:     return "Aktywny";
    }
}

// ============================================================================
// REJESTR OSTATNICH 20 ALARMÓW KOTŁA W PAMIĘCI RAM (ZERO ALOKACJI HEAP)
// ============================================================================
struct LoggedAlarm {
    uint32_t id = 0;
    uint32_t timeMs = 0;
    uint32_t clearTimeMs = 0;
    uint16_t code = 0;
    uint16_t stateRaw = 0;
    int16_t tempCoTimes10 = -999;
    bool cleared = false;
};

class AlarmLogger {
public:
    static const size_t CAPACITY = 20;
    LoggedAlarm entries[CAPACITY];
    size_t count = 0;
    size_t head = 0;
    uint32_t nextId = 1;

    void recordAlarm(uint16_t code, uint16_t stateRaw, float tempCO) {
        LoggedAlarm &a = entries[head];
        a.id = nextId++;
        a.timeMs = millis();
        a.clearTimeMs = 0;
        a.code = code;
        a.stateRaw = stateRaw;
        a.tempCoTimes10 = (tempCO > -90.0f) ? (int16_t)(tempCO * 10.0f) : -999;
        a.cleared = false;
        head = (head + 1) % CAPACITY;
        if (count < CAPACITY) count++;
    }

    void markLastCleared() {
        if (count == 0) return;
        size_t lastIdx = (head == 0) ? (CAPACITY - 1) : (head - 1);
        if (!entries[lastIdx].cleared) {
            entries[lastIdx].cleared = true;
            entries[lastIdx].clearTimeMs = millis();
        }
    }

    void clear() {
        count = 0;
        head = 0;
    }

    uint32_t getTotalCount() const {
        return nextId - 1;
    }

    String getAlarmsJson() const {
        String json;
        json.reserve(1024);
        json = "{\"alarms\":[";
        if (count > 0) {
            bool first = true;
            size_t startIdx = (count == CAPACITY) ? head : 0;
            // Od najnowszego do najstarszego
            for (size_t offset = count; offset > 0; offset--) {
                size_t idx = (startIdx + offset - 1) % CAPACITY;
                const LoggedAlarm &a = entries[idx];
                char codeBuf[16];
                tech_alarm_code_str(a.code, codeBuf, sizeof(codeBuf));
                char item[192];
                snprintf(item, sizeof(item),
                         "%s{\"id\":%lu,\"t\":%lu,\"ct\":%lu,\"code\":%u,\"label\":\"%s\",\"title\":\"%s\",\"state_raw\":%u,\"temp_co\":%.1f,\"cleared\":%s}",
                         first ? "" : ",",
                         (unsigned long)a.id,
                         (unsigned long)a.timeMs,
                         (unsigned long)a.clearTimeMs,
                         (unsigned int)a.code,
                         codeBuf,
                         tech_alarm_title_str(a.code),
                         (unsigned int)a.stateRaw,
                         a.tempCoTimes10 > -900 ? (a.tempCoTimes10 / 10.0f) : -99.9f,
                         a.cleared ? "true" : "false");
                first = false;
                json += item;
            }
        }
        json += "]}";
        return json;
    }
};

// ============================================================================
// STRUKTURA PRZECHOWUJĄCA HISTORIĘ ZALOGOWANYCH RAMEK (RING BUFFER - ZERO HEAP)
// ============================================================================
struct LoggedFrame {
    uint32_t id = 0;
    uint32_t timeMs = 0;
    uint16_t addr = 0;
    uint16_t length = 0;
#if defined(ESP32)
    static const size_t MAX_HEX = 408;
#else
    static const size_t MAX_HEX = 264;
#endif
    char hex[MAX_HEX] = "";
};

class FrameLogger {
public:
#if defined(ESP32)
    static const size_t CAPACITY = 12;
#else
    static const size_t CAPACITY = 10;
#endif
    LoggedFrame frames[CAPACITY];
    size_t count = 0;
    size_t head = 0;
    uint32_t nextId = 1;

    void addFrame(uint16_t addr, uint16_t length, const char *hexStr) {
        frames[head].id = nextId++;
        frames[head].timeMs = millis();
        frames[head].addr = addr;
        frames[head].length = length;
        if (hexStr) {
            strncpy(frames[head].hex, hexStr, LoggedFrame::MAX_HEX - 1);
            frames[head].hex[LoggedFrame::MAX_HEX - 1] = '\0';
        } else {
            frames[head].hex[0] = '\0';
        }

        head = (head + 1) % CAPACITY;
        if (count < CAPACITY) count++;
    }

    void addFrame(uint16_t addr, uint16_t length, const String &hexStr) {
        addFrame(addr, length, hexStr.c_str());
    }

    String getFramesJson(uint32_t sinceId, size_t maxItems = 10) const {
        String json;
        json.reserve(3072);
        json = "{\"frames\":[";
        bool first = true;
        size_t emitted = 0;

        size_t startIdx = (count == CAPACITY) ? head : 0;

        for (size_t i = 0; i < count; i++) {
            size_t idx = (startIdx + i) % CAPACITY;
            const LoggedFrame &f = frames[idx];

            if (f.id > sinceId) {
                if (emitted >= maxItems) break;
                char metaBuf[96];
                snprintf(metaBuf, sizeof(metaBuf),
                         "%s{\"id\":%lu,\"t\":%lu,\"addr\":\"%04X\",\"len\":%u,\"hex\":\"",
                         first ? "" : ",",
                         (unsigned long)f.id,
                         (unsigned long)f.timeMs,
                         f.addr,
                         (unsigned int)f.length);
                first = false;
                json += metaBuf;
                json += f.hex;
                json += "\"}";
                emitted++;
            }
        }

        json += "]}";
        return json;
    }
};

// ============================================================================
// DEDYKOWANY BUFOR BŁĘDÓW CRC / RAMEK (NIE NADPISYWANY PRZEZ NORMALNY RUCH RS)
// ============================================================================
enum TechErrorReason : uint8_t {
    TECH_ERR_UNKNOWN      = 0,
    TECH_ERR_BAD_CRC      = 1,
    TECH_ERR_TIMEOUT      = 2,
    TECH_ERR_RESYNC       = 3,
    TECH_ERR_BUF_OVERFLOW = 4
};

inline const char* tech_error_reason_str(uint8_t reason) {
    switch (reason) {
        case TECH_ERR_BAD_CRC:      return "BAD_CRC";
        case TECH_ERR_TIMEOUT:      return "TIMEOUT";
        case TECH_ERR_RESYNC:       return "RESYNC";
        case TECH_ERR_BUF_OVERFLOW: return "OVERFLOW_512B";
        default:                    return "UNKNOWN";
    }
}

// Wspólna konwersja bajtów ramki na czytelny HEX bez zbędnych realokacji String
inline void tech_append_hex(String &out, const uint8_t *data, size_t length) {
    out.reserve(out.length() + length * 3 + 1);
    for (size_t i = 0; i < length; i++) {
        char h[4];
        snprintf(h, sizeof(h), "%02X ", data[i]);
        out += h;
    }
}

inline void tech_format_hex_buf(char *out, size_t outCap, const uint8_t *data, size_t length) {
    if (!out || outCap == 0) return;
    static const char HEX_DIGITS[] = "0123456789ABCDEF";
    size_t pos = 0;
    for (size_t i = 0; i < length && (pos + 3) < outCap; i++) {
        out[pos++] = HEX_DIGITS[(data[i] >> 4) & 0x0F];
        out[pos++] = HEX_DIGITS[data[i] & 0x0F];
        out[pos++] = ' ';
    }
    out[pos] = '\0';
}

struct LoggedError {
    uint32_t id = 0;
    uint32_t timeMs = 0;
    uint16_t addr = 0;
    uint16_t fullLen = 0;
    uint8_t dumpLen = 0;
    uint8_t reason = 0;
    uint8_t flags = 0; // bit 0 = niedawne przepełnienie RX SoftwareSerial
    uint8_t data[136];
};

class ErrorLogger {
public:
#if defined(ESP32)
    static const size_t CAPACITY = 28;
#else
    static const size_t CAPACITY = 20;
#endif
    static const size_t MAX_DUMP = 136;
    LoggedError entries[CAPACITY];
    size_t count = 0;
    size_t head = 0;
    uint32_t nextId = 1;

    void addError(uint16_t addr, const uint8_t *buf, size_t fullLen, uint8_t reason, bool rxOverflow) {
        LoggedError &e = entries[head];
        e.id = nextId++;
        e.timeMs = millis();
        e.addr = addr;
        e.fullLen = (uint16_t)((fullLen > 0xFFFF) ? 0xFFFF : fullLen);
        size_t copyLen = (fullLen < MAX_DUMP) ? fullLen : MAX_DUMP;
        e.dumpLen = (uint8_t)copyLen;
        e.reason = reason;
        e.flags = rxOverflow ? 0x01 : 0x00;
        if (copyLen > 0 && buf != nullptr) {
            memcpy(e.data, buf, copyLen);
        }

        head = (head + 1) % CAPACITY;
        if (count < CAPACITY) count++;
    }

    void clear() {
        count = 0;
        head = 0;
        nextId = 1;
    }

    static void formatErrorLine(const LoggedError &e, String &out) {
        char headBuf[128];
        unsigned long sec = (unsigned long)(e.timeMs / 1000);
        unsigned int tenth = (unsigned int)((e.timeMs % 1000) / 100);
        snprintf(headBuf, sizeof(headBuf),
                 "[+%lu.%us] ERR#%lu | ADDR:%04X | LEN:%uB (dump %uB) | %s%s | ",
                 sec, tenth,
                 (unsigned long)e.id,
                 e.addr,
                 (unsigned int)e.fullLen,
                 (unsigned int)e.dumpLen,
                 tech_error_reason_str(e.reason),
                 (e.flags & 0x01) ? " | RX_OVERFLOW" : "");
        out += headBuf;
        tech_append_hex(out, e.data, e.dumpLen);
        if (e.fullLen > e.dumpLen) {
            out += "...";
        }
        out += "\n";
    }

    size_t pendingCount(uint32_t lastFlushedId) const {
        size_t pending = 0;
        size_t startIdx = (count == CAPACITY) ? head : 0;
        for (size_t i = 0; i < count; i++) {
            size_t idx = (startIdx + i) % CAPACITY;
            if (entries[idx].id > lastFlushedId) pending++;
        }
        return pending;
    }

    size_t formatPendingLines(uint32_t lastFlushedId, String &out, uint32_t &newLastFlushedId, size_t maxItems = 4) const {
        size_t written = 0;
        newLastFlushedId = lastFlushedId;
        out.reserve(out.length() + maxItems * 460);

        size_t startIdx = (count == CAPACITY) ? head : 0;
        for (size_t i = 0; i < count; i++) {
            size_t idx = (startIdx + i) % CAPACITY;
            const LoggedError &e = entries[idx];
            if (e.id > lastFlushedId) {
                formatErrorLine(e, out);
                newLastFlushedId = e.id;
                written++;
                if (written >= maxItems) break;
            }
        }
        return written;
    }

    void dumpAllLines(String &out) const {
        size_t startIdx = (count == CAPACITY) ? head : 0;
        out.reserve(out.length() + count * 460);
        for (size_t i = 0; i < count; i++) {
            size_t idx = (startIdx + i) % CAPACITY;
            formatErrorLine(entries[idx], out);
        }
    }

    String getErrorsJson(uint32_t sinceId, uint32_t totalErrors, size_t maxItems = 4) const {
        String json;
        json.reserve(2400);
        size_t emitted = 0;
        bool hasMore = false;

        String items;
        items.reserve(2048);

        size_t startIdx = (count == CAPACITY) ? head : 0;
        for (size_t i = 0; i < count; i++) {
            size_t idx = (startIdx + i) % CAPACITY;
            const LoggedError &e = entries[idx];

            if (e.id > sinceId) {
                if (emitted >= maxItems) {
                    hasMore = true;
                    break;
                }
                char metaBuf[128];
                snprintf(metaBuf, sizeof(metaBuf),
                         "%s{\"id\":%lu,\"t\":%lu,\"addr\":\"%04X\",\"len\":%u,\"dump_len\":%u,\"reason\":\"%s\",\"rx_ov\":%u,\"hex\":\"",
                         (emitted == 0) ? "" : ",",
                         (unsigned long)e.id,
                         (unsigned long)e.timeMs,
                         e.addr,
                         (unsigned int)e.fullLen,
                         (unsigned int)e.dumpLen,
                         tech_error_reason_str(e.reason),
                         (unsigned int)(e.flags & 0x01));
                items += metaBuf;
                tech_append_hex(items, e.data, e.dumpLen);
                if (e.fullLen > e.dumpLen) {
                    items += "...";
                }
                items += "\"}";
                emitted++;
            }
        }

        char headerBuf[96];
        snprintf(headerBuf, sizeof(headerBuf),
                 "{\"total_errors\":%lu,\"buffered\":%u,\"has_more\":%s,\"errors\":[",
                 (unsigned long)totalErrors,
                 (unsigned int)count,
                 hasMore ? "true" : "false");
        json = headerBuf;
        json += items;
        json += "]}";
        return json;
    }
};

// ============================================================================
// PARSER STRUMIENIA PROTOKOŁU TECH
// ============================================================================
class TechProtocolParser {
public:
    static const size_t MAX_FRAME_SIZE = 512;
    uint8_t buffer[MAX_FRAME_SIZE];
    size_t bufIndex = 0;
    bool inFrame = false;
    bool sawBadCrcFooter = false;
    uint32_t lastByteTime = 0;

    TechBoilerData data;
    FrameLogger logger;
    ErrorLogger errorLogger;
    AlarmLogger alarmLogger;
    bool seenValidCWU = false;
    bool seenValidPodajnik = false;
    bool seenValidZawor1 = false;

    TechProtocolParser() {
        bufIndex = 0;
        inFrame = false;
        sawBadCrcFooter = false;
        lastByteTime = 0;
    }

    // Pomocnicza konwersja bajtów ramki na czytelny HEX (alias dla main.cpp)
    static void appendHex(String &out, const uint8_t *data, size_t length) {
        tech_append_hex(out, data, length);
    }

    String getErrorsJson(uint32_t sinceId, size_t maxItems = 8) const {
        return errorLogger.getErrorsJson(sinceId, data.errorCount, maxItems);
    }

    void clearErrors() {
        errorLogger.clear();
        data.errorCount = 0;
        data.overflowCount = 0;
    }

    String getAlarmsJson() const {
        return alarmLogger.getAlarmsJson();
    }

    void clearAlarms() {
        alarmLogger.clear();
        data.lastLoggedAlarmCode = 0;
    }

    void evaluateAlarms() {
        uint16_t code = 0;
        if (tech_is_alarm_state(data.stanSterownika)) {
            code = data.stanSterownika;
        } else if (data.sensorFaultCO) {
            code = 10; // A10: Czujnik CO uszkodzony
        } else if (data.tempCO >= 90.0f) {
            code = 11; // A11: Temperatura CO za duża
        } else if (data.sensorFaultCWU) {
            code = 13; // A13: Czujnik CWU uszkodzony
        } else if (data.sensorFaultPodajnik) {
            code = 14; // Czujnik podajnika uszkodzony
        } else if (data.sensorFaultZawor1) {
            code = 29; // A29: Czujnik zaworu 1 uszkodzony
        }

        data.alarmActive = (code != 0);
        data.activeAlarmCode = code;

        if (code != data.lastLoggedAlarmCode) {
            if (data.lastLoggedAlarmCode != 0 && code == 0) {
                alarmLogger.markLastCleared();
            } else if (code != 0) {
                if (data.lastLoggedAlarmCode != 0) {
                    alarmLogger.markLastCleared();
                }
                alarmLogger.recordAlarm(code, data.stanSterownika, data.tempCO);
            }
            data.lastLoggedAlarmCode = code;
        }
    }

    // Weryfikacja długości i sumy kontrolnej CRC-16 ramki zaczynającej się pod `frame`
    static bool verifyFrameCrc(const uint8_t *frame, size_t frameLen) {
        if (frameLen < 8) return false;
        size_t payloadEnd = frameLen - 4;
        size_t payloadLen = payloadEnd - 4; // bez nagłówka (2) i adresu (2)
        if (payloadLen % 4 != 0) return false;

        uint8_t crc_rx_hi = frame[frameLen - 2];
        uint8_t crc_rx_lo = frame[frameLen - 1];
        uint16_t crc_rx_be = ((uint16_t)crc_rx_hi << 8) | crc_rx_lo;
        uint16_t crc_rx_le = ((uint16_t)crc_rx_lo << 8) | crc_rx_hi;

        uint16_t crc_calc = tech_crc16(frame, payloadEnd);
        uint16_t crc_calc_with_footer = tech_crc16(frame, payloadEnd + 2);

        return (crc_calc == crc_rx_be || crc_calc == crc_rx_le ||
                crc_calc_with_footer == crc_rx_be || crc_calc_with_footer == crc_rx_le);
    }

    // Rejestruje uszkodzony fragment/ramkę w dedykowanym ErrorLogger i w logu bieżącym
    void logCorruptedBuffer(const uint8_t *buf, size_t len, uint8_t reason) {
        if (len < 6) return;
        data.errorCount++;

        uint16_t errAddr = (len >= 4) ? (((uint16_t)buf[2] << 8) | buf[3]) : 0;
        bool rxOverflow = (data.overflowCount > 0) && ((millis() - data.lastOverflowMs) <= 300);

        // Zawsze zapisuj pełną ramkę (do 136B) do dedykowanego bufora błędów CRC
        errorLogger.addError(errAddr, buf, len, reason, rxOverflow);

        // Równolegle oznacz błąd w bieżącym strumieniu ramek WWW bez alokacji sterty
        char errHex[LoggedFrame::MAX_HEX];
        int hdrLen = snprintf(errHex, sizeof(errHex), "[ERR CRC|%s%s] ",
                              tech_error_reason_str(reason),
                              rxOverflow ? "|OV" : "");
        if (hdrLen < 0) hdrLen = 0;
        size_t dumpLen = (len < ErrorLogger::MAX_DUMP) ? len : ErrorLogger::MAX_DUMP;
        if ((size_t)hdrLen < sizeof(errHex)) {
            tech_format_hex_buf(errHex + hdrLen, sizeof(errHex) - (size_t)hdrLen, buf, dumpLen);
        }
        if (len > dumpLen) {
            strncat(errHex, "...", sizeof(errHex) - strlen(errHex) - 1);
        }
        logger.addFrame(errAddr, len, errHex);
    }

    // Finalizuje poprawnie zweryfikowaną ramkę i aktualizuje stan kotła
    void commitValidFrame(const uint8_t *frame, size_t frameLen) {
        size_t payloadLen = frameLen - 8;
        uint16_t addr = ((uint16_t)frame[2] << 8) | frame[3];
        data.lastAddr = addr;

        parsePayload(frame + 4, payloadLen);

        data.lastFrameTime = millis();
        data.frameCount++;
        data.isConnected = true;

        if (addr == TECH_ADDR_ROOM_REG) {
            data.regulatorTechWlaczony = true;
        }

        // Wykrycie odpytania bootstrap modułu Ethernet (17 88 00 00)
        data.isEthernetPoll = (addr == TECH_ADDR_ETHERNET && payloadLen == 4 &&
                               frame[4] == 0x17 && frame[5] == 0x88 &&
                               frame[6] == 0x00 && frame[7] == 0x00);

        tech_format_hex_buf(data.lastRawHex, sizeof(data.lastRawHex), frame, frameLen);
        logger.addFrame(addr, frameLen, data.lastRawHex);

        bufIndex = 0;
        inFrame = false;
        sawBadCrcFooter = false;
    }

    // Resynchronizacja: jeśli przed poprawną ramką skleiły się bajty z uszkodzonej ramki
    bool tryInnerResync() {
        if (bufIndex < 14) return false;
        for (size_t startIdx = 2; startIdx + 12 <= bufIndex; startIdx++) {
            if (buffer[startIdx] == TECH_FRAME_HEADER_1 && buffer[startIdx + 1] == TECH_FRAME_HEADER_2) {
                size_t subLen = bufIndex - startIdx;
                if (verifyFrameCrc(buffer + startIdx, subLen)) {
                    logCorruptedBuffer(buffer, startIdx, TECH_ERR_RESYNC);
                    commitValidFrame(buffer + startIdx, subLen);
                    return true;
                }
            }
        }
        return false;
    }

    // Zamyka uszkodzoną / przerwaną ramkę po przekroczeniu czasu ciszy na linii
    void abortIncompleteFrame(uint8_t reason = TECH_ERR_TIMEOUT) {
        logCorruptedBuffer(buffer, bufIndex, reason);
        bufIndex = 0;
        inFrame = false;
        sawBadCrcFooter = false;
    }

    // Wywoływane PO opróżnieniu bufora UART w pollTechSerial(), aby nie urywać zbuforowanych ramek po pracy WiFi/HTTP
    void checkTimeout() {
        if (inFrame || bufIndex > 0) {
            uint32_t elapsed = millis() - lastByteTime;
            if (sawBadCrcFooter && elapsed >= 25) {
                abortIncompleteFrame(TECH_ERR_BAD_CRC);
            } else if (elapsed >= 200) {
                abortIncompleteFrame(TECH_ERR_TIMEOUT);
            }
        }
    }

    // Przetwarzanie pojedynczego odebranego bajtu
    bool processByte(uint8_t b) {
        // Celowo nie sprawdzamy tu timeoutu zegarowego millis() - podczas obsługi HTTP
        // bajty kolejnych fragmentów ramki bezpiecznie czekają w buforze SoftwareSerial.
        lastByteTime = millis();

        if (!inFrame) {
            if (bufIndex == 0) {
                if (b == TECH_FRAME_HEADER_1) {
                    buffer[bufIndex++] = b;
                }
            } else if (bufIndex == 1) {
                if (b == TECH_FRAME_HEADER_2) {
                    buffer[bufIndex++] = b;
                    inFrame = true;
                    sawBadCrcFooter = false;
                } else if (b == TECH_FRAME_HEADER_1) {
                    bufIndex = 1;
                } else {
                    bufIndex = 0;
                }
            }
            return false;
        }

        // Dodanie bajtu do bufora
        if (bufIndex < MAX_FRAME_SIZE) {
            buffer[bufIndex++] = b;
            sawBadCrcFooter = false;
        } else {
            abortIncompleteFrame(TECH_ERR_BUF_OVERFLOW);
            if (b == TECH_FRAME_HEADER_1) {
                buffer[bufIndex++] = b;
            }
            return false;
        }

        // Sprawdzamy czy odebraliśmy znacznik końca 0x02 0x18 oraz 2 bajty CRC
        if (bufIndex >= 8) {
            if (buffer[bufIndex - 4] == TECH_FRAME_FOOTER_1 && buffer[bufIndex - 3] == TECH_FRAME_FOOTER_2) {
                if (verifyFrameCrc(buffer, bufIndex)) {
                    commitValidFrame(buffer, bufIndex);
                    return true;
                }
                if (tryInnerResync()) {
                    return true;
                }
                // Możliwy błąd CRC lub wartość 0x0218 wewnątrz payloadu - poczekaj na dalsze bajty / checkTimeout()
                sawBadCrcFooter = true;
            }
        }

        return false;
    }

    // Dekodowanie par rejestr -> wartość
    void parsePayload(const uint8_t *payload, size_t len) {
        uint16_t currentValveAddr = 0xFFFF; // Zabezpieczenie przed nadpisaniem nieaktywnego zaworu 2/3

        for (size_t i = 0; i + 3 < len; i += 4) {
            uint16_t reg = ((uint16_t)payload[i] << 8) | payload[i + 1];
            uint16_t val = ((uint16_t)payload[i + 2] << 8) | payload[i + 3];

            switch (reg) {
                case REG_READ_TEMP_CO:
                    data.sensorFaultCO = (val == 0xFFFF || val == 0x7FFF);
                    data.tempCO = tech_parse_temp(val, false);
                    break;
                case REG_READ_TEMP_CO_SET:
                    data.tempCOSet = tech_parse_temp(val, false);
                    break;
                case REG_READ_TEMP_CWU:
                    data.tempCWU = tech_parse_temp(val, false);
                    if (data.tempCWU > -90.0f) seenValidCWU = true;
                    data.sensorFaultCWU = seenValidCWU && (val == 0xFFFF || val == 0x7FFF);
                    break;
                case REG_READ_TEMP_CWU_SET:
                    data.tempCWUSet = tech_parse_temp(val, false);
                    break;
                case REG_READ_TEMP_SPALIN:
                case REG_READ_TEMP_SPALIN_ALT:
                case REG_READ_TEMP_SPALIN_ALT2:
                    data.tempSpalin = tech_parse_temp(val, true);
                    break;
                case REG_READ_TEMP_PODAJNIK:
                case REG_READ_TEMP_PODAJNIK_ALT:
                    data.tempPodajnik = tech_parse_temp(val, false);
                    if (data.tempPodajnik > -90.0f) seenValidPodajnik = true;
                    data.sensorFaultPodajnik = seenValidPodajnik && (val == 0xFFFF || val == 0x7FFF);
                    break;
                case REG_READ_TEMP_POWROT:
                case REG_READ_TEMP_POWROT_ALT:
                    data.tempPowrot = tech_parse_temp(val, false);
                    break;
                case REG_READ_TEMP_ZEWNETRZNA:
                case REG_READ_TEMP_ZEWN_ALT:
                    if (val != 0xF830 && val != 0xFFFF && val != 0x7FFF) {
                        data.tempZewnetrzna = tech_parse_temp(val, false);
                    }
                    break;

                // Dane zaworu mieszającego 3-/4-drożnego
                case REG_READ_VALVE_ADDR:
                    currentValveAddr = val;
                    break;
                case REG_READ_TEMP_ZAWOR1:
                case REG_READ_TEMP_ZAWOR1_ALT:
                    if (currentValveAddr != 0x0000) {
                        data.tempZawor1 = tech_parse_temp(val, false);
                        if (data.tempZawor1 > -90.0f) seenValidZawor1 = true;
                        data.sensorFaultZawor1 = seenValidZawor1 && (val == 0xFFFF || val == 0x7FFF);
                        data.hasValveData = true;
                    }
                    break;
                case REG_READ_TEMP_ZAWOR1_SET:
                    if (currentValveAddr != 0x0000) {
                        data.tempZawor1Set = tech_parse_temp(val, false);
                        data.hasValveData = true;
                    }
                    break;
                case REG_READ_VALVE_OPENING:
                case REG_READ_VALVE_OPENING_ALT:
                    if (currentValveAddr != 0x0000) {
                        data.zaworOtwarcie = (val > 100) ? 100 : (int)val;
                        data.hasValveData = true;
                    }
                    break;
                case REG_READ_VALVE_STATE:
                    if (currentValveAddr != 0x0000) {
                        data.zaworPraca = (val > 0);
                        data.hasValveData = true;
                    }
                    break;
                case REG_READ_VALVE_TYPE:
                case REG_READ_VALVE_TYPE_ALT:
                    if (currentValveAddr != 0x0000) {
                        data.zaworTyp = val;
                    }
                    break;

                // Praca podtrzymania (rejestr 0x15A7 w DEFRO K1P4 = 7s)
                case REG_READ_HOLD_WORK_K1P4:
                    data.pracaPodtrzymania = val;
                    break;
                case REG_READ_FAN_POWER:
                case REG_READ_FAN_RPM:
                    data.nadmuchMoc = val;
                    data.hasFanData = true;
                    break;
                case REG_READ_FAN_STATE:
                    data.nadmuchPraca = (val > 0);
                    data.hasFanData = true;
                    break;

                // Nastawy palnika (czas podawania, przerwa, przedmuch)
                case REG_READ_FEEDER_WORK_TIME:
                    if (val > 0 && val < 600) {
                        data.czasPodawania = val;
                        data.hasBurnerSettings = true;
                    }
                    break;
                case REG_READ_FEEDER_PAUSE_TIME:
                    if (val > 0 && val < 3600) {
                        data.czasPrzerwyPodawania = val;
                        data.hasBurnerSettings = true;
                    }
                    break;
                case REG_READ_BLOW_WORK_TIME:
                    if (val > 0 && val < 600) {
                        data.czasPrzedmuchu = val;
                        data.hasBurnerSettings = true;
                    }
                    break;
                case REG_READ_BLOW_PAUSE_TIME:
                case REG_READ_BLOW_PAUSE_ALT:
                    if (val > 0 && val < 3600) {
                        data.przerwaPrzedmuchu = val;
                        data.hasBurnerSettings = true;
                    }
                    break;

                // Pompy i podajnik
                case REG_READ_PUMP_CO:
                case REG_READ_PUMP_CO_ALT:
                    data.pompaCO = (val > 0);
                    break;
                case REG_READ_PUMP_CWU:
                case REG_READ_PUMP_CWU_ALT:
                    data.pompaCWU = (val > 0);
                    break;
                case REG_READ_PUMP_FLOOR:
                case REG_READ_PUMP_FLOOR_ALT:
                    data.pompaPodlogowa = (val > 0);
                    data.hasFloorPump = true;
                    break;
                case REG_READ_PUMP_CIRC:
                case REG_READ_PUMP_CIRC_ALT:
                case REG_READ_PUMP_CIRC_ALT2:
                case REG_READ_PUMP_CIRC_ALT3:
                    data.pompaCyrkulacja = (val > 0);
                    data.hasCircPump = true;
                    break;
                case REG_READ_PUMP_AUX_STATUS:
                    data.pompaCyrkulacja = (val == 0x0003 || val == 0x0001);
                    data.hasCircPump = true;
                    break;
                case REG_READ_FEEDER_WORK:
                case REG_READ_FEEDER_WORK_ALT:
                    data.podajnikPraca = (val > 0);
                    break;

                case REG_READ_PUMP_MODE:
                    data.trybPomp = val;
                    break;
                case REG_READ_ROOM_REG_ACTIVE:
                    data.regulatorTechWlaczony = (val > 0);
                    break;
                case REG_READ_STATE:
                    data.hasState157C = true;
                    data.stanSterownika = val;
                    break;
                case REG_READ_STATE_ALT:
                    if (!data.hasState157C) {
                        data.stanSterownika = val;
                    }
                    break;
                case REG_READ_DIAG_16B4:
                    data.rawReg16B4 = val;
                    break;
                case REG_READ_DIAG_183C:
                    data.rawReg183C = val;
                    break;
                case REG_READ_TIME: {
                    uint8_t h = (val >> 8) & 0xFF;
                    uint8_t m = val & 0xFF;
                    if (h <= 23 && m <= 59) {
                        data.boilerHour = (int)h;
                        data.boilerMinute = (int)m;
                        data.lastBoilerTimeMs = millis();
                    }
                    break;
                }
                case REG_READ_DAY:
                    if (val <= 6) {
                        data.boilerWday = (int)val;
                    }
                    break;
                default:
                    break;
            }
        }
        evaluateAlarms();
    }

    String getFramesJson(uint32_t sinceId, size_t maxItems = 10) const {
        return logger.getFramesJson(sinceId, maxItems);
    }

    // Budowanie pojedynczej ramki zapisu rejestru do kotła (Adres: 0x0000 lub 0xFFF4)
    static size_t buildWriteFrame(uint8_t *outBuf, uint16_t reg, uint16_t value, uint16_t targetAddr = TECH_ADDR_BROADCAST) {
        size_t idx = 0;
        outBuf[idx++] = TECH_FRAME_HEADER_1;
        outBuf[idx++] = TECH_FRAME_HEADER_2;
        outBuf[idx++] = (targetAddr >> 8) & 0xFF;
        outBuf[idx++] = targetAddr & 0xFF;
        outBuf[idx++] = (reg >> 8) & 0xFF;
        outBuf[idx++] = reg & 0xFF;
        outBuf[idx++] = (value >> 8) & 0xFF;
        outBuf[idx++] = value & 0xFF;

        uint16_t crc = tech_crc16(outBuf, idx);

        outBuf[idx++] = TECH_FRAME_FOOTER_1;
        outBuf[idx++] = TECH_FRAME_FOOTER_2;
        outBuf[idx++] = (crc >> 8) & 0xFF;
        outBuf[idx++] = crc & 0xFF;

        return idx;
    }

    // Budowanie podwójnej ramki zapisu (np. indeks zaworu 0x0367=0001 + zadana 0x02F7=temp)
    static size_t buildWriteComboFrame(
        uint8_t *outBuf,
        uint16_t reg1, uint16_t val1,
        uint16_t reg2, uint16_t val2,
        uint16_t targetAddr = TECH_ADDR_BROADCAST
    ) {
        size_t idx = 0;
        outBuf[idx++] = TECH_FRAME_HEADER_1;
        outBuf[idx++] = TECH_FRAME_HEADER_2;
        outBuf[idx++] = (targetAddr >> 8) & 0xFF;
        outBuf[idx++] = targetAddr & 0xFF;
        outBuf[idx++] = (reg1 >> 8) & 0xFF;
        outBuf[idx++] = reg1 & 0xFF;
        outBuf[idx++] = (val1 >> 8) & 0xFF;
        outBuf[idx++] = val1 & 0xFF;
        outBuf[idx++] = (reg2 >> 8) & 0xFF;
        outBuf[idx++] = reg2 & 0xFF;
        outBuf[idx++] = (val2 >> 8) & 0xFF;
        outBuf[idx++] = val2 & 0xFF;

        uint16_t crc = tech_crc16(outBuf, idx);

        outBuf[idx++] = TECH_FRAME_FOOTER_1;
        outBuf[idx++] = TECH_FRAME_FOOTER_2;
        outBuf[idx++] = (crc >> 8) & 0xFF;
        outBuf[idx++] = crc & 0xFF;

        return idx;
    }

    // Odpowiedź rejestracyjna modułu Ethernet (ST-505) do kotła
    // Kocioł pyta: 02 26 FF F4 17 88 00 00 02 18 5D 9F
    // Moduł odpowiada: 02 26 FF F4 17 88 01 01 02 18 55 CE
    static size_t buildEthernetBootstrapResponse(uint8_t *outBuf) {
        static const uint8_t ethResp[] = {
            0x02, 0x26, 0xFF, 0xF4, 0x17, 0x88, 0x01, 0x01, 0x02, 0x18, 0x55, 0xCE
        };
        memcpy(outBuf, ethResp, sizeof(ethResp));
        return sizeof(ethResp);
    }

    // Budowanie pełnej ramki odpowiedzi regulatora pokojowego TECH (ST-280 / SPK Lux)
    // Likwiduje błąd "Brak transmisji z regulatorem pokojowym" oraz przekazuje zadane nastawy!
    static size_t buildRoomRegulatorResponse(
        uint8_t *outBuf,
        uint16_t roomTempTimes10 = 215, // np. 21.5 °C
        uint16_t roomSetTimes10 = 220,  // np. 22.0 °C
        int16_t coSet = -1,             // opcjonalna zadana CO (-1 = brak zmiany)
        int16_t cwuSet = -1,            // opcjonalna zadana CWU (-1 = brak zmiany)
        uint16_t targetAddr = TECH_ADDR_ROOM_REG, // Domyślnie FFFA
        int16_t valve1Set = -1,         // opcjonalna zadana zaworu 1 (-1 = brak zmiany)
        int16_t pumpMode = -1           // opcjonalny tryb instalacji / pomp 0..3 (-1 = brak zmiany)
    ) {
        size_t idx = 0;
        outBuf[idx++] = TECH_FRAME_HEADER_1;
        outBuf[idx++] = TECH_FRAME_HEADER_2;
        outBuf[idx++] = (targetAddr >> 8) & 0xFF;
        outBuf[idx++] = targetAddr & 0xFF;

        // 0x0225 0000 = Kasowanie alarmu (Cancel Alarm)
        outBuf[idx++] = 0x02; outBuf[idx++] = 0x25;
        outBuf[idx++] = 0x00; outBuf[idx++] = 0x00;

        // Zadana CO z regulatora pokojowego
        if (coSet > 0) {
            outBuf[idx++] = 0x01; outBuf[idx++] = 0xF6;
            outBuf[idx++] = (coSet >> 8) & 0xFF; outBuf[idx++] = coSet & 0xFF;
        }

        // Zadana CWU z regulatora pokojowego
        if (cwuSet > 0) {
            outBuf[idx++] = 0x02; outBuf[idx++] = 0x8E;
            outBuf[idx++] = (cwuSet >> 8) & 0xFF; outBuf[idx++] = cwuSet & 0xFF;
        }

        // Zadana zaworu 1 (3-/4-drożnego) z regulatora pokojowego (0x0367=0001 + 0x02F7=temp)
        if (valve1Set > 0) {
            outBuf[idx++] = 0x03; outBuf[idx++] = 0x67;
            outBuf[idx++] = 0x00; outBuf[idx++] = 0x01;
            outBuf[idx++] = 0x02; outBuf[idx++] = 0xF7;
            outBuf[idx++] = (valve1Set >> 8) & 0xFF; outBuf[idx++] = valve1Set & 0xFF;
        }

        // Zadany tryb pracy instalacji z regulatora pokojowego (0x0245 = mode)
        if (pumpMode >= 0 && pumpMode <= 3) {
            outBuf[idx++] = 0x02; outBuf[idx++] = 0x45;
            outBuf[idx++] = 0x00; outBuf[idx++] = (uint8_t)pumpMode;
        }

        // 0x01F9 = Status regulatora: Aktywny (0x0001)
        outBuf[idx++] = 0x01; outBuf[idx++] = 0xF9;
        outBuf[idx++] = 0x00; outBuf[idx++] = 0x01;

        // 0x0311 = Temperatura pokojowa zmierzona
        outBuf[idx++] = 0x03; outBuf[idx++] = 0x11;
        outBuf[idx++] = (roomTempTimes10 >> 8) & 0xFF; outBuf[idx++] = roomTempTimes10 & 0xFF;

        // 0x0312 = Ustawiona temperatura pokojowa
        outBuf[idx++] = 0x03; outBuf[idx++] = 0x12;
        outBuf[idx++] = (roomSetTimes10 >> 8) & 0xFF; outBuf[idx++] = roomSetTimes10 & 0xFF;

        uint16_t crc = tech_crc16(outBuf, idx);

        outBuf[idx++] = TECH_FRAME_FOOTER_1;
        outBuf[idx++] = TECH_FRAME_FOOTER_2;
        outBuf[idx++] = (crc >> 8) & 0xFF;
        outBuf[idx++] = crc & 0xFF;

        return idx;
    }
};

#endif // TECH_PROTOCOL_H
