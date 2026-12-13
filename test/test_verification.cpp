#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <cassert>

#include "tech_protocol.h"
#include "ble_thermometer.h"
#include "schedule_manager.h"

int main() {
    std::cout << "Testing TechProtocolParser..." << std::endl;

    TechProtocolParser parser;

    // Test Room Regulator response builder with valve1 setpoint
    uint8_t outBuf[64];
    size_t len = TechProtocolParser::buildRoomRegulatorResponse(
        outBuf,
        215, // room temp 21.5C
        220, // room set 22.0C
        55,  // CO set 55C
        48,  // CWU set 48C
        TECH_ADDR_ROOM_REG,
        36   // Valve 1 set 36C
    );

    assert(len == 40);
    assert(outBuf[0] == 0x02 && outBuf[1] == 0x26);
    assert(outBuf[2] == 0xFF && outBuf[3] == 0xFA);
    assert(outBuf[4] == 0x02 && outBuf[5] == 0x25); // cancel alarm
    assert(outBuf[8] == 0x01 && outBuf[9] == 0xF6 && outBuf[10] == 0x00 && outBuf[11] == 55); // CO
    assert(outBuf[12] == 0x02 && outBuf[13] == 0x8E && outBuf[14] == 0x00 && outBuf[15] == 48); // CWU
    // Valve combo
    assert(outBuf[16] == 0x03 && outBuf[17] == 0x67 && outBuf[18] == 0x00 && outBuf[19] == 0x01);
    assert(outBuf[20] == 0x02 && outBuf[21] == 0xF7 && outBuf[22] == 0x00 && outBuf[23] == 36);

    // Verify CRC
    assert(outBuf[len - 4] == 0x02 && outBuf[len - 3] == 0x18);
    uint16_t expectedCrc = tech_crc16(outBuf, len - 4);
    uint16_t actualCrc = ((uint16_t)outBuf[len - 2] << 8) | outBuf[len - 1];
    assert(expectedCrc == actualCrc);

    std::cout << "Room Regulator response verified! (Len: " << len << "B, CRC: 0x" << std::hex << actualCrc << std::dec << ")" << std::endl;

    // Test buildRoomRegulatorResponse with ONLY valve1Set (no CO, no CWU)
    size_t lenValveOnly = TechProtocolParser::buildRoomRegulatorResponse(
        outBuf,
        215,
        220,
        -1, // no CO
        -1, // no CWU
        TECH_ADDR_ROOM_REG,
        37  // Valve 1 set 37C
    );
    assert(lenValveOnly == 32);
    // Valve combo is at outBuf[8]
    assert(outBuf[8] == 0x03 && outBuf[9] == 0x67 && outBuf[10] == 0x00 && outBuf[11] == 0x01);
    assert(outBuf[12] == 0x02 && outBuf[13] == 0xF7 && outBuf[14] == 0x00 && outBuf[15] == 37);
    expectedCrc = tech_crc16(outBuf, lenValveOnly - 4);
    actualCrc = ((uint16_t)outBuf[lenValveOnly - 2] << 8) | outBuf[lenValveOnly - 1];
    assert(expectedCrc == actualCrc);

    std::cout << "Valve-only Room Regulator response verified! (Len: " << lenValveOnly << "B, CRC: 0x" << std::hex << actualCrc << std::dec << ")" << std::endl;

    // Test buildRoomRegulatorResponse with pumpMode (0x0245)
    size_t lenWithPumpMode = TechProtocolParser::buildRoomRegulatorResponse(
        outBuf,
        215,
        220,
        55,
        48,
        TECH_ADDR_ROOM_REG,
        36,
        2 // Pompy równoległe
    );
    assert(lenWithPumpMode == 44);
    // 0x0245 at outBuf[24..27]
    assert(outBuf[24] == 0x02 && outBuf[25] == 0x45 && outBuf[26] == 0x00 && outBuf[27] == 0x02);
    expectedCrc = tech_crc16(outBuf, lenWithPumpMode - 4);
    actualCrc = ((uint16_t)outBuf[lenWithPumpMode - 2] << 8) | outBuf[lenWithPumpMode - 1];
    assert(expectedCrc == actualCrc);
    std::cout << "Room Regulator response with Pump Mode verified! (Len: " << lenWithPumpMode << "B, CRC: 0x" << std::hex << actualCrc << std::dec << ")" << std::endl;

    // Test buildRoomRegulatorResponse with ONLY pumpMode
    size_t lenPumpOnly = TechProtocolParser::buildRoomRegulatorResponse(
        outBuf,
        215,
        220,
        -1,
        -1,
        TECH_ADDR_ROOM_REG,
        -1,
        3 // Tryb letni
    );
    assert(lenPumpOnly == 28);
    assert(outBuf[8] == 0x02 && outBuf[9] == 0x45 && outBuf[10] == 0x00 && outBuf[11] == 0x03);
    expectedCrc = tech_crc16(outBuf, lenPumpOnly - 4);
    actualCrc = ((uint16_t)outBuf[lenPumpOnly - 2] << 8) | outBuf[lenPumpOnly - 1];
    assert(expectedCrc == actualCrc);
    std::cout << "Pump-only Room Regulator response verified! (Len: " << lenPumpOnly << "B, CRC: 0x" << std::hex << actualCrc << std::dec << ")" << std::endl;

    // Test buildRoomRegulatorResponse for GSM (0xFFF8)
    size_t lenGsm = TechProtocolParser::buildRoomRegulatorResponse(
        outBuf,
        215,
        220,
        50,
        45,
        TECH_ADDR_GSM,
        35,
        0
    );
    assert(lenGsm == 44);
    assert(outBuf[0] == 0x02 && outBuf[1] == 0x26);
    assert(outBuf[2] == 0xFF && outBuf[3] == 0xF8); // Target GSM
    expectedCrc = tech_crc16(outBuf, lenGsm - 4);
    actualCrc = ((uint16_t)outBuf[lenGsm - 2] << 8) | outBuf[lenGsm - 1];
    assert(expectedCrc == actualCrc);
    std::cout << "GSM response verified! (Target: 0xFFF8, Len: " << lenGsm << "B, CRC: 0x" << std::hex << actualCrc << std::dec << ")" << std::endl;

    // Test buildWriteComboFrame for Valve 1
    size_t comboLen = TechProtocolParser::buildWriteComboFrame(outBuf, 0x0367, 0x0001, 0x02F7, 36, TECH_ADDR_BROADCAST);
    assert(comboLen == 16);
    assert(outBuf[0] == 0x02 && outBuf[1] == 0x26);
    assert(outBuf[2] == 0x00 && outBuf[3] == 0x00);
    expectedCrc = tech_crc16(outBuf, comboLen - 4);
    actualCrc = ((uint16_t)outBuf[comboLen - 2] << 8) | outBuf[comboLen - 1];
    assert(expectedCrc == actualCrc);

    std::cout << "Write Combo Frame (Valve) verified! (Len: " << comboLen << "B)" << std::endl;

    // Test buildWriteComboFrame for Pump Mode (0x15CD direct + 0x0245 regulator)
    for (uint16_t mode = 0; mode <= 3; mode++) {
        size_t modeLen = TechProtocolParser::buildWriteComboFrame(outBuf, 0x15CD, mode, 0x0245, mode, TECH_ADDR_BROADCAST);
        assert(modeLen == 16);
        assert(outBuf[0] == 0x02 && outBuf[1] == 0x26);
        assert(outBuf[2] == 0x00 && outBuf[3] == 0x00);
        assert(outBuf[4] == 0x15 && outBuf[5] == 0xCD && outBuf[6] == 0x00 && outBuf[7] == mode);
        assert(outBuf[8] == 0x02 && outBuf[9] == 0x45 && outBuf[10] == 0x00 && outBuf[11] == mode);
        assert(outBuf[12] == 0x02 && outBuf[13] == 0x18);
        expectedCrc = tech_crc16(outBuf, modeLen - 4);
        actualCrc = ((uint16_t)outBuf[modeLen - 2] << 8) | outBuf[modeLen - 1];
        assert(expectedCrc == actualCrc);
    }
    std::cout << "Write Combo Frame (Pump Mode 0..3) verified! (Len: 16B, CRC OK)" << std::endl;

    // Test Burner & Fan registers in payload parser
    uint8_t samplePayload[] = {
        0x15, 0xA7, 0x00, 0x07, // Hold feeder work time K1P4: 7s
        0x15, 0x9B, 0x00, 0x1D, // Fan power: 29%
        0x04, 0x04, 0x00, 0x0C, // Feeder work time: 12s
        0x04, 0x05, 0x00, 0x46, // Feeder pause time: 70s
        0x04, 0x06, 0x00, 0x0A, // Purge blow work: 10s
        0x16, 0xF1, 0x00, 0x14  // Purge blow pause: 20m
    };
    parser.parsePayload(samplePayload, sizeof(samplePayload));
    assert(parser.data.pracaPodtrzymania == 7);
    assert(parser.data.hasFanData == true);
    assert(parser.data.nadmuchMoc == 29);
    assert(parser.data.hasBurnerSettings == true);
    assert(parser.data.czasPodawania == 12);
    assert(parser.data.czasPrzerwyPodawania == 70);
    assert(parser.data.czasPrzedmuchu == 10);
    assert(parser.data.przerwaPrzedmuchu == 20);
    std::cout << "Burner, Hold & Fan parameters parsing verified! (Hold: " << parser.data.pracaPodtrzymania
              << "s, Fan: " << parser.data.nadmuchMoc << "%, Feeder: "
              << parser.data.czasPodawania << "s/" << parser.data.czasPrzerwyPodawania << "s, Purge: "
              << parser.data.czasPrzedmuchu << "s/" << parser.data.przerwaPrzedmuchu << "m)" << std::endl;

    // Test FrameLogger chunking
    FrameLogger logger;
    for (int i = 0; i < 20; i++) {
        logger.addFrame(0x0000, 8, "0226000002180000");
    }
    String chunkJson = logger.getFramesJson(0, 8);
    // Count occurrences of "id":
    size_t occurrences = 0;
    std::string s = chunkJson.c_str();
    std::string target = "\"id\":";
    size_t pos = s.find(target, 0);
    while (pos != std::string::npos) {
        occurrences++;
        pos = s.find(target, pos + target.length());
    }
    assert(occurrences == 8);
    std::cout << "FrameLogger chunking verified! (8 frames emitted out of 20)" << std::endl;

    // Test buildWriteFrame for Hold Work and Feeder Work
    size_t holdLen = TechProtocolParser::buildWriteFrame(outBuf, REG_WRITE_HOLD_WORK_K1P4, 7, TECH_ADDR_BROADCAST);
    assert(holdLen == 12);
    assert(outBuf[4] == 0x15 && outBuf[5] == 0xA7 && outBuf[6] == 0x00 && outBuf[7] == 0x07);
    expectedCrc = tech_crc16(outBuf, holdLen - 4);
    actualCrc = ((uint16_t)outBuf[holdLen - 2] << 8) | outBuf[holdLen - 1];
    assert(expectedCrc == actualCrc);

    size_t feederLen = TechProtocolParser::buildWriteFrame(outBuf, REG_WRITE_FEEDER_WORK, 12, TECH_ADDR_BROADCAST);
    assert(feederLen == 12);
    assert(outBuf[4] == 0x04 && outBuf[5] == 0x04 && outBuf[6] == 0x00 && outBuf[7] == 0x0C);
    expectedCrc = tech_crc16(outBuf, feederLen - 4);
    actualCrc = ((uint16_t)outBuf[feederLen - 2] << 8) | outBuf[feederLen - 1];
    assert(expectedCrc == actualCrc);
    std::cout << "Write Frame for Hold Work and Feeder Work verified!" << std::endl;

    // Test Xiaomi BLE parsing (ATC1441 & PVVX) and stub class

    // 1. Format ATC1441 (13 bajtów): MAC[6], Temp (int16 BE / 10), Hum (uint8), Bat (uint8), BatMv (uint16 BE), Frame (uint8)
    // 21.4°C = 214 = 0x00D6, 48% hum = 0x30, 89% bat = 0x59, 2980 mV = 0x0BA4, frame #42 = 0x2A
    uint8_t atcPayload[13] = {
        0xA4, 0xC1, 0x38, 0x12, 0x34, 0x56, // MAC
        0x00, 0xD6,                         // Temp = 21.4°C
        0x30,                               // Hum = 48%
        0x59,                               // Bat = 89%
        0x0B, 0xA4,                         // Bat = 2980 mV
        0x2A                                // Frame #42
    };

    BleSensorData atcData;
    bool atcOk = parseMiThermometerData(atcPayload, sizeof(atcPayload), atcData);
    assert(atcOk == true);
    assert(std::fabs(atcData.temperature - 21.4f) < 0.05f);
    assert(atcData.humidity == 48);
    assert(atcData.battery == 89);
    assert(atcData.batteryMv == 2980);
    assert(atcData.counter == 42);
    std::cout << "Xiaomi BLE ATC1441 format parsing verified! (Temp: " << atcData.temperature
              << "°C, Hum: " << (int)atcData.humidity << "%, Bat: " << (int)atcData.battery
              << "%, " << atcData.batteryMv << "mV)" << std::endl;

    // 2. Format PVVX (15 bajtów): MAC[6], Temp (int16 LE / 100), Hum (uint16 LE / 100), BatMv (uint16 LE), Bat (uint8), Frame (uint8)
    // 22.35°C = 2235 = 0x08BB (LE: 0xBB, 0x08), 51.20% hum = 5120 = 0x1400 (LE: 0x00, 0x14)
    // 3012 mV = 0x0BC4 (LE: 0xC4, 0x0B), 94% bat = 0x5E, frame #88 = 0x58
    uint8_t pvvxPayload[15] = {
        0xA4, 0xC1, 0x38, 0xAA, 0xBB, 0xCC, // MAC
        0xBB, 0x08,                         // Temp = 22.35°C
        0x00, 0x14,                         // Hum = 51%
        0xC4, 0x0B,                         // Bat = 3012 mV
        0x5E,                               // Bat = 94%
        0x58,                               // Frame #88
        0x01                                // Extra flag
    };

    BleSensorData pvvxData;
    bool pvvxOk = parseMiThermometerData(pvvxPayload, sizeof(pvvxPayload), pvvxData);
    assert(pvvxOk == true);
    assert(std::fabs(pvvxData.temperature - 22.35f) < 0.05f);
    assert(pvvxData.humidity == 51);
    assert(pvvxData.battery == 94);
    assert(pvvxData.batteryMv == 3012);
    assert(pvvxData.counter == 88);
    std::cout << "Xiaomi BLE PVVX format parsing verified! (Temp: " << pvvxData.temperature
              << "°C, Hum: " << (int)pvvxData.humidity << "%, Bat: " << (int)pvvxData.battery
              << "%, " << pvvxData.batteryMv << "mV)" << std::endl;

    // 3. Test stub BleThermometer on non-ESP32
    BleThermometer stubBle;
    stubBle.init("A4:C1:38:12:34:56");
    stubBle.setEnabled(true);
    stubBle.setIntervalMin(10);
    stubBle.poll(1000);
    assert(stubBle.getIsScanning() == false);
    assert(stubBle.getData().isConnected == false);
    std::cout << "Stub BleThermometer compatibility verified!" << std::endl;

    // 4. Test alarm state detection, sensor faults & AlarmLogger
    assert(tech_is_alarm_state(0x0002) == false); // Praca
    assert(tech_is_alarm_state(0x0052) == false); // Nadzor
    assert(tech_is_alarm_state(0x0009) == true);  // Temperatura nie rosnie
    assert(tech_is_alarm_state(0x000B) == true);  // A11 Temp CO za duza
    assert(tech_is_alarm_state(0x0011) == true);  // A17 Nieudane rozpalanie
    assert(tech_is_alarm_state(0x010C) == true);  // A268 Obie grzalki uszkodzone
    assert(tech_is_alarm_state(0x0110) == true);  // A272 Brak obrotow

    uint8_t alarmPayload[] = {
        0x15, 0x7D, 0x03, 0x98, // Temp CO = 92.0C
        0x15, 0x7C, 0x00, 0x0B  // Stan = 0x000B (A11)
    };
    parser.parsePayload(alarmPayload, sizeof(alarmPayload));
    assert(parser.data.alarmActive == true);
    assert(parser.data.activeAlarmCode == 11);
    assert(parser.alarmLogger.getTotalCount() == 1);

    uint8_t clearPayload[] = {
        0x15, 0x7D, 0x02, 0x58, // Temp CO = 60.0C
        0x15, 0x7C, 0x00, 0x02  // Stan = 0x0002 (Praca)
    };
    parser.parsePayload(clearPayload, sizeof(clearPayload));
    assert(parser.data.alarmActive == false);
    assert(parser.data.activeAlarmCode == 0);
    assert(parser.alarmLogger.getTotalCount() == 1);

    // Fault on CO sensor (0xFFFF -> A10) even when 0x157C == 0x0002
    uint8_t faultPayload[] = {
        0x15, 0x7D, 0xFF, 0xFF,
        0x15, 0x7C, 0x00, 0x02
    };
    parser.parsePayload(faultPayload, sizeof(faultPayload));
    assert(parser.data.sensorFaultCO == true);
    assert(parser.data.alarmActive == true);
    assert(parser.data.activeAlarmCode == 10);
    assert(parser.alarmLogger.getTotalCount() == 2);
    std::string alarmsJson = parser.getAlarmsJson();
    assert(alarmsJson.find("\"label\":\"A10\"") != std::string::npos);
    assert(alarmsJson.find("\"label\":\"A11\"") != std::string::npos);
    std::cout << "Boiler alarm detection & AlarmLogger verified!" << std::endl;

    // 5. Test Boiler Clock (0x1620 / 0x1621) & ScheduleManager
    uint8_t clockPayload[] = {
        0x16, 0x20, 0x15, 0x1E, // 21:30
        0x16, 0x21, 0x00, 0x04  // Thursday (4)
    };
    parser.parsePayload(clockPayload, sizeof(clockPayload));
    assert(parser.data.boilerHour == 21);
    assert(parser.data.boilerMinute == 30);
    assert(parser.data.boilerWday == 4);

    ScheduleManager sched;
    std::string schedJson = "{\"enabled\":true,\"rules\":[{\"en\":true,\"days\":62,\"start\":390,\"end\":960,\"co\":50,\"v1\":34,\"lbl\":\"Poza domem\"},{\"en\":true,\"days\":127,\"start\":960,\"end\":390,\"co\":60,\"v1\":40,\"lbl\":\"W domu\"}]}";
    assert(sched.parseJsonPayload(schedJson) == true);
    assert(sched.scheduleEnabled == true);
    assert(sched.ruleCount == 2);
    // Pn-Pt (days=62 = Pn..Pt), 08:00 (480) -> rule 0 (50C / 34C)
    assert(sched.findActiveRuleIndex(1, 480) == 0);
    // Sobota (wday=6), 08:00 (480) -> rule 0 skipped (not Pn-Pt), rule 1 overnight active (08:00 >= 390? no, 480 >= 390 and < 960 -> inactive!)
    assert(sched.findActiveRuleIndex(6, 480) == -1);
    // Poniedzialek 21:30 (1290) -> rule 1 overnight active (60C / 40C)
    assert(sched.findActiveRuleIndex(1, 1290) == 1);
    // Niedziela 05:00 (300) -> rule 1 overnight tail from Saturday (days=127)
    assert(sched.findActiveRuleIndex(0, 300) == 1);
    std::string roundTrip = sched.serializeJson();
    assert(roundTrip.find("\"co\":50") != std::string::npos);
    assert(roundTrip.find("\"v1\":34") != std::string::npos);
    std::cout << "Boiler Clock (0x1620/0x1621) & ScheduleManager verified!" << std::endl;

    std::cout << "ALL TESTS PASSED SUCCESSFULLY!" << std::endl;
    return 0;
}
