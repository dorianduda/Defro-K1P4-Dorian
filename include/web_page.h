#ifndef WEB_PAGE_H
#define WEB_PAGE_H

#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pl">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>DEFRO K1P4 - Sterownik Kotła</title>
  <style>
    :root {
      --primary: #f97316;
      --primary-hover: #ea580c;
      --bg: #0f172a;
      --card-bg: #1e293b;
      --card-border: #334155;
      --text: #f8fafc;
      --text-muted: #94a3b8;
      --success: #22c55e;
      --danger: #ef4444;
      --warning: #eab308;
      --info: #38bdf8;
      --co: #ef4444;
      --cwu: #06b6d4;
    }
    * { box-sizing: border-box; margin: 0; padding: 0; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif; }
    body { background-color: var(--bg); color: var(--text); padding: 16px; min-height: 100vh; }
    .container { max-width: 1440px; width: 100%; margin: 0 auto; }
    @media (max-width: 640px) {
      body { padding: 10px 8px; }
      header { flex-direction: column; align-items: flex-start !important; gap: 10px; }
      .grid { grid-template-columns: 1fr !important; gap: 12px !important; }
      .card { padding: 14px !important; }
      .temp-val { font-size: 2.2rem !important; }
      .btn-submit { width: 100% !important; }
    }
    header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 20px;
      padding-bottom: 12px;
      border-bottom: 1px solid var(--card-border);
      flex-wrap: wrap;
      gap: 12px;
    }
    .title-box h1 { font-size: 1.5rem; font-weight: 800; color: #fff; letter-spacing: -0.5px; }
    .title-box p { font-size: 0.85rem; color: var(--text-muted); }
    .status-badge {
      display: inline-flex;
      align-items: center;
      gap: 8px;
      padding: 6px 14px;
      border-radius: 9999px;
      font-size: 0.85rem;
      font-weight: 600;
      background: rgba(34, 197, 94, 0.15);
      color: var(--success);
      border: 1px solid rgba(34, 197, 94, 0.3);
    }
    .status-badge.offline {
      background: rgba(239, 68, 68, 0.15);
      color: var(--danger);
      border-color: rgba(239, 68, 68, 0.3);
    }
    .status-dot {
      width: 10px; height: 10px; border-radius: 50%;
      background-color: currentColor;
      box-shadow: 0 0 8px currentColor;
    }
    .grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));
      gap: 16px;
      margin-bottom: 20px;
    }
    .card {
      background-color: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 12px;
      padding: 18px;
      box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.2);
    }
    .card-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 14px;
    }
    .card-title {
      font-size: 1.05rem;
      font-weight: 600;
      color: var(--text);
      display: flex;
      align-items: center;
      gap: 8px;
    }
    .temp-large {
      font-size: 2.8rem;
      font-weight: 800;
      letter-spacing: -1px;
      line-height: 1;
      margin: 8px 0;
      display: flex;
      align-items: baseline;
    }
    .temp-unit { font-size: 1.3rem; font-weight: 500; color: var(--text-muted); margin-left: 4px; }
    .temp-sub { font-size: 0.9rem; color: var(--text-muted); }
    .co-color { color: var(--co); }
    .cwu-color { color: var(--cwu); }
    .device-row {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 8px 0;
      border-bottom: 1px solid rgba(255,255,255,0.05);
    }
    .device-row:last-child { border-bottom: none; }
    .device-name { font-size: 0.95rem; color: var(--text); }
    .pill {
      font-size: 0.75rem;
      font-weight: 700;
      padding: 4px 10px;
      border-radius: 6px;
      text-transform: uppercase;
    }
    .pill.on { background: #15803d; color: #bbf7d0; }
    .pill.off { background: #334155; color: #94a3b8; }
    .pill.warn { background: #854d0e; color: #fef08a; }
    .progress-bar-bg {
      width: 100%;
      height: 8px;
      background: #334155;
      border-radius: 4px;
      overflow: hidden;
      margin-top: 6px;
    }
    .progress-bar-fill {
      height: 100%;
      background: var(--primary);
      width: 0%;
      transition: width 0.3s;
    }

    /* Formularz nastaw */
    .form-group { margin-bottom: 16px; }
    label { display: block; font-size: 0.9rem; color: var(--text-muted); margin-bottom: 6px; }
    .input-stepper {
      display: flex;
      align-items: center;
      gap: 8px;
    }
    .stepper-btn {
      background: #334155;
      color: #fff;
      border: 1px solid #475569;
      width: 42px;
      height: 42px;
      border-radius: 8px;
      font-size: 1.3rem;
      cursor: pointer;
      display: flex;
      align-items: center;
      justify-content: center;
    }
    .stepper-btn:hover { background: #475569; }
    input[type="number"], select {
      flex: 1;
      height: 42px;
      background: #0f172a;
      border: 1px solid var(--card-border);
      border-radius: 8px;
      color: #fff;
      padding: 0 12px;
      font-size: 1.1rem;
      text-align: center;
      font-weight: 600;
    }
    input[type="checkbox"] {
      width: 18px;
      height: 18px;
      accent-color: var(--primary);
    }
    .btn-submit {
      width: 100%;
      background: var(--primary);
      color: #fff;
      border: none;
      padding: 14px;
      font-size: 1.05rem;
      font-weight: 700;
      border-radius: 8px;
      cursor: pointer;
      transition: background 0.2s;
      margin-top: 10px;
    }
    .btn-submit:hover { background: var(--primary-hover); }
    .toast {
      margin-top: 12px;
      padding: 10px;
      border-radius: 6px;
      font-size: 0.9rem;
      text-align: center;
      display: none;
    }
    .toast.success { background: rgba(34, 197, 94, 0.2); color: #86efac; border: 1px solid rgba(34, 197, 94, 0.4); }
    .toast.info { background: rgba(56, 189, 248, 0.2); color: #7dd3fc; border: 1px solid rgba(56, 189, 248, 0.4); }
    .toast.error { background: rgba(239, 68, 68, 0.2); color: #fca5a5; border: 1px solid rgba(239, 68, 68, 0.4); }

    /* Konsola ramek */
    .log-toolbar {
      display: flex;
      align-items: center;
      gap: 10px;
      margin-bottom: 10px;
      flex-wrap: wrap;
    }
    .log-btn {
      background: #334155;
      border: 1px solid #475569;
      color: #f1f5f9;
      padding: 5px 12px;
      border-radius: 6px;
      font-size: 0.78rem;
      font-weight: 600;
      cursor: pointer;
    }
    .log-btn:hover { background: #475569; }
    .log-container {
      background: #020617;
      border: 1px solid #1e293b;
      border-radius: 8px;
      padding: 10px;
      height: 280px;
      overflow-y: auto;
      font-family: monospace;
      font-size: 0.78rem;
      display: flex;
      flex-direction: column;
      gap: 6px;
    }
    .err-console {
      height: 150px;
      margin-bottom: 12px;
      border-color: rgba(239, 68, 68, 0.35);
    }
    .log-entry {
      background: #111827;
      border-left: 3px solid #38bdf8;
      border-radius: 4px;
      padding: 6px 8px;
      display: flex;
      flex-direction: column;
      gap: 2px;
    }
    .log-entry.tx-entry {
      border-left-color: #22c55e;
      background: #052e16;
    }
    .log-entry.err-entry {
      border-left-color: #ef4444;
      background: #450a0a;
    }
    .log-meta {
      display: flex;
      justify-content: space-between;
      align-items: center;
      color: #94a3b8;
      font-size: 0.72rem;
    }
    .log-hex {
      color: #38bdf8;
      word-break: break-all;
      line-height: 1.35;
    }
    .log-entry.tx-entry .log-hex {
      color: #4ade80;
    }
    .log-entry.err-entry .log-hex {
      color: #fca5a5;
    }
    .log-tag {
      display: inline-block;
      padding: 1px 6px;
      border-radius: 4px;
      font-size: 0.68rem;
      font-weight: 700;
    }
    .tag-gsm { background: #854d0e; color: #fef08a; }
    .tag-eth { background: #1e3a8a; color: #93c5fd; }
    .tag-room { background: #581c87; color: #e9d5ff; }
    .tag-tx { background: #14532d; color: #86efac; }
    .tag-err { background: #7f1d1d; color: #fecaca; }
    .tag-bcast { background: #374151; color: #e5e7eb; }
    .tag-other { background: #312e81; color: #c7d2fe; }

    .btn-reboot {
      background: rgba(239, 68, 68, 0.15);
      border: 1px solid rgba(239, 68, 68, 0.4);
      color: #fca5a5;
      padding: 7px 14px;
      border-radius: 8px;
      font-size: 0.82rem;
      font-weight: 600;
      cursor: pointer;
      transition: all 0.2s;
      display: inline-flex;
      align-items: center;
      gap: 6px;
    }
    .btn-reboot:hover {
      background: rgba(239, 68, 68, 0.3);
      border-color: #ef4444;
      color: #fff;
    }
    .ver-badge {
      display: inline-block;
      background: rgba(59, 130, 246, 0.18);
      border: 1px solid rgba(59, 130, 246, 0.4);
      color: #93c5fd;
      padding: 2px 8px;
      border-radius: 6px;
      font-size: 0.75rem;
      font-weight: 600;
      letter-spacing: 0.3px;
    }

    footer {
      text-align: center;
      font-size: 0.8rem;
      color: var(--text-muted);
      margin-top: 24px;
      padding-top: 16px;
      border-top: 1px solid var(--card-border);
    }
  </style>
</head>
<body>
  <div class="container">
    <header>
      <div class="title-box">
        <div style="display: flex; align-items: center; gap: 10px; flex-wrap: wrap;">
          <h1>DEFRO K1P4 (Tech)</h1>
          <span class="ver-badge">v3.6.5G / 1.6.1</span>
        </div>
        <p>Bezprzewodowy interfejs WiFi / RS &bull; Oprogramowanie DEFRO K1P4 3.6.5G/1.6.1</p>
      </div>
      <div style="display: flex; align-items: center; gap: 10px; flex-wrap: wrap;">
        <button type="button" class="btn-reboot" onclick="rebootWemos()" title="Zrestartuj moduł">🔄 Reboot</button>
        <div id="statusBadge" class="status-badge offline">
          <span class="status-dot"></span>
          <span id="statusText">Łączenie ze sterownikiem...</span>
        </div>
      </div>
    </header>

    <div class="grid">
      <!-- Kocioł CO -->
      <div class="card">
        <div class="card-header">
          <span class="card-title">🔥 Kocioł C.O.</span>
          <span class="pill off" id="feederPill">Podajnik: Postój</span>
        </div>
        <div class="temp-large co-color">
          <span id="tempCO">--</span><span class="temp-unit">°C</span>
        </div>
        <div class="temp-sub">Zadana: <strong id="tempCOSet">--</strong> °C</div>
      </div>

      <!-- Bojler CWU -->
      <div class="card">
        <div class="card-header">
          <span class="card-title">💧 Bojler C.W.U.</span>
          <span class="pill off" id="cwuPumpPill">Pompa: Wył</span>
        </div>
        <div class="temp-large cwu-color">
          <span id="tempCWU">--</span><span class="temp-unit">°C</span>
        </div>
        <div class="temp-sub">Zadana: <strong id="tempCWUSet">--</strong> °C</div>
      </div>

      <!-- Pompy i osprzęt -->
      <div class="card">
        <div class="card-header">
          <span class="card-title">⚙️ Stan Osprzętu</span>
          <span class="pill off" id="boilerStatePill">--</span>
        </div>
        <div class="device-row">
          <span class="device-name">Pompa C.O.</span>
          <span class="pill off" id="pumpCO">WYŁĄCZONA</span>
        </div>
        <div class="device-row">
          <span class="device-name">Pompa C.W.U.</span>
          <span class="pill off" id="pumpCWU">WYŁĄCZONA</span>
        </div>
        <div class="device-row" id="rowPumpFloor" style="display: none;">
          <span class="device-name">Pompa Podłogowa</span>
          <span class="pill off" id="pumpFloor">WYŁĄCZONA</span>
        </div>
        <div class="device-row" id="rowPumpCirc" style="display: none;">
          <span class="device-name">Pompa Dodatkowa / Cyrk.</span>
          <span class="pill off" id="pumpCirc">WYŁĄCZONA</span>
        </div>
        <div class="device-row" style="flex-direction: column; align-items: stretch; margin-top: 6px;">
          <div style="display: flex; justify-content: space-between; align-items: center;">
            <span class="device-name">Otwarcie zaworu (3-/4-dr.)</span>
            <div style="display: flex; align-items: center; gap: 6px;">
              <span class="pill off" id="valveStatePill" style="font-size: 0.68rem; padding: 2px 6px;">STOP</span>
              <span id="valveOpenVal" style="font-weight: 700; color: var(--primary);">0%</span>
            </div>
          </div>
          <div class="progress-bar-bg">
            <div id="valveOpenBar" class="progress-bar-fill"></div>
          </div>
        </div>
        <div class="device-row" id="rowFan" style="display: none; flex-direction: column; align-items: stretch; margin-top: 6px;">
          <div style="display: flex; justify-content: space-between; align-items: center;">
            <span class="device-name">Dmuchawa</span>
            <div style="display: flex; align-items: center; gap: 6px;">
              <span class="pill off" id="fanPill" style="font-size: 0.68rem; padding: 2px 6px;">STOP</span>
              <span id="fanVal" style="font-weight: 700; color: var(--info);">0%</span>
            </div>
          </div>
          <div class="progress-bar-bg">
            <div id="fanBar" class="progress-bar-fill" style="background: var(--info);"></div>
          </div>
        </div>
      </div>

      <!-- Dodatkowe temperatury i czujniki -->
      <div class="card">
        <div class="card-header">
          <span class="card-title">🌡️ Czujniki Pomocnicze</span>
          <span class="pill off" id="roomRegPill">Pokojówka: Wył</span>
        </div>
        <div class="device-row">
          <span class="device-name">Temperatura spalin</span>
          <strong id="tempSpalin">-- °C</strong>
        </div>
        <div class="device-row">
          <span class="device-name">Temperatura podajnika</span>
          <strong id="tempPodajnik">-- °C</strong>
        </div>
        <div class="device-row">
          <span class="device-name">Temperatura powrotu</span>
          <strong id="tempPowrot">-- °C</strong>
        </div>
        <div class="device-row">
          <span class="device-name">Temperatura zewnętrzna</span>
          <strong id="tempZewn">-- °C</strong>
        </div>
        <div class="device-row">
          <span class="device-name">Zawór 3-/4-dr. (akt / zad)</span>
          <strong id="tempZawor">-- / -- °C</strong>
        </div>
        <div class="device-row">
          <span class="device-name">Otwarcie zaworu mieszającego</span>
          <strong id="valveOpenVal2" style="color: var(--primary);">-- %</strong>
        </div>
      </div>

      <!-- Bezprzewodowy Czujnik Pokojowy Xiaomi BLE -->
      <div class="card" id="bleCard" style="grid-column: 1 / -1;">
        <div class="card-header">
          <span class="card-title">📶 Bezprzewodowy Czujnik Pokojowy Xiaomi BLE (LYWSD03MMC / ATC / PVVX)</span>
          <div id="bleStatusBadge" class="status-badge offline">
            <span class="status-dot"></span>
            <span id="bleStatusText">Oczekiwanie na dane...</span>
          </div>
        </div>

        <div id="bleNotAvailableNotice" style="display: none; background: rgba(234, 179, 8, 0.15); border: 1px solid rgba(234, 179, 8, 0.3); color: #fef08a; padding: 10px 14px; border-radius: 8px; margin-bottom: 12px; font-size: 0.85rem;">
          ℹ️ Odbiór danych Bluetooth LE (BLE) jest aktywny po uruchomieniu oprogramowania na płytce <strong>ESP32-C3 SuperMini</strong>. Na Wemos D1 Mini (ESP8266) temperatura pokojowa jest wprowadzana wirtualnie w poniższym formularzu.
        </div>

        <div id="bleContentGrid" style="display: grid; grid-template-columns: repeat(auto-fit, minmax(280px, 1fr)); gap: 16px; align-items: start;">
          <!-- Telemetria na żywo -->
          <div style="background: rgba(15, 23, 42, 0.5); padding: 14px; border-radius: 8px; border: 1px solid var(--card-border);">
            <div style="font-size: 0.82rem; color: var(--text-muted); margin-bottom: 4px; font-weight: 600; text-transform: uppercase;">Aktualna temperatura z czujnika</div>
            <div class="temp-large" style="color: #38bdf8; margin: 4px 0 10px 0;">
              <span id="bleTemp">--</span><span class="temp-unit">°C</span>
            </div>

            <div class="device-row">
              <span class="device-name">Wilgotność względna</span>
              <strong id="bleHum" style="color: #38bdf8;">-- %</strong>
            </div>
            <div class="device-row">
              <span class="device-name">Bateria czujnika</span>
              <div style="display: flex; align-items: center; gap: 6px;">
                <span class="pill off" id="bleBatPill" style="font-size: 0.72rem; padding: 2px 6px;">--</span>
                <span id="bleBatMv" style="font-size: 0.8rem; color: var(--text-muted);">-- mV</span>
              </div>
            </div>
            <div class="device-row">
              <span class="device-name">Siła sygnału (RSSI)</span>
              <div style="display: flex; align-items: center; gap: 6px;">
                <span class="pill off" id="bleRssiPill" style="font-size: 0.72rem; padding: 2px 6px;">--</span>
                <span id="bleRssiDbm" style="font-size: 0.8rem; color: var(--text-muted);">-- dBm</span>
              </div>
            </div>
            <div class="device-row">
              <span class="device-name">Ostatni odebrany pakiet</span>
              <strong id="bleLastSeen" style="font-size: 0.85rem; color: var(--text-muted);">Nigdy</strong>
            </div>
            <div class="device-row">
              <span class="device-name">Wykryty adres MAC</span>
              <strong id="bleActiveMac" style="font-family: monospace; font-size: 0.82rem; color: var(--primary);">Brak</strong>
            </div>
          </div>

          <!-- Konfiguracja MAC i interwału -->
          <div style="background: rgba(15, 23, 42, 0.5); padding: 14px; border-radius: 8px; border: 1px solid var(--card-border);">
            <form id="bleForm" onsubmit="event.preventDefault(); submitBleSettings();">
              <div class="form-group" style="margin-bottom: 12px;">
                <label style="display: flex; align-items: center; gap: 8px; cursor: pointer; color: #fff; margin-bottom: 6px;">
                  <input type="checkbox" id="bleEnabledCheck" checked>
                  <strong>Włącz odbiór BLE z czujnika Xiaomi</strong>
                </label>
                <div style="font-size: 0.78rem; color: var(--text-muted); line-height: 1.35;">
                  Gdy włączone, temperatura z czujnika zasila wirtualny regulator pokojowy TECH (rejestr 0x0311) przekazywany do kotła DEFRO K1P4.
                </div>
              </div>

              <div class="form-group" style="margin-bottom: 12px;">
                <label for="bleMacInp" style="font-size: 0.82rem;">Adres MAC czujnika (zostaw puste dla auto-wykrywania):</label>
                <input type="text" id="bleMacInp" placeholder="np. A4:C1:38:12:34:56 lub puste" maxlength="17"
                       style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; font-family: monospace; font-size: 0.95rem; padding: 0 10px; text-transform: uppercase;">
              </div>

              <div class="form-group" style="margin-bottom: 14px;">
                <label for="bleIntervalSel" style="font-size: 0.82rem;">Interwał nasłuchu BLE (oszczędzanie energii & WiFi):</label>
                <select id="bleIntervalSel" style="width: 100%; height: 38px; font-size: 0.9rem;">
                  <option value="1">Co 1 minutę (testowy)</option>
                  <option value="5">Co 5 minut</option>
                  <option value="10" selected>Co 10 minut (Zalecane - optymalne dla baterii i WiFi)</option>
                  <option value="15">Co 15 minut</option>
                  <option value="30">Co 30 minut</option>
                </select>
              </div>

              <div style="display: flex; gap: 8px; flex-wrap: wrap;">
                <button type="submit" class="btn-submit" style="margin-top: 0; flex: 1; padding: 10px;">💾 Zapisz konfigurację MAC</button>
                <button type="button" class="log-btn" onclick="triggerBleScan()" style="padding: 10px 14px; background: #1e3a8a; border-color: #3b82f6; font-size: 0.85rem;">🔍 Skanuj teraz</button>
              </div>
              <div id="bleToast" class="toast"></div>
            </form>
          </div>
        </div>

        <!-- Wykres liniowy historii temperatury BLE -->
        <div id="bleChartBox" style="margin-top: 16px; background: rgba(15, 23, 42, 0.5); padding: 14px; border-radius: 8px; border: 1px solid var(--card-border);">
          <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 10px; margin-bottom: 10px;">
            <div>
              <div style="font-size: 0.9rem; font-weight: 600; color: #fff;">📈 Wykres temperatury z czujnika BLE</div>
              <div id="bleChartStats" style="font-size: 0.78rem; color: var(--text-muted); margin-top: 2px;">Oczekiwanie na pierwsze odczyty...</div>
            </div>
            <div style="display: flex; align-items: center; gap: 8px; flex-wrap: wrap;">
              <label for="bleChartLimit" style="font-size: 0.78rem; color: var(--text-muted); margin: 0;">Liczba odczytów:</label>
              <select id="bleChartLimit" onchange="onBleChartLimitChange()" style="height: 32px; padding: 0 8px; font-size: 0.82rem; background: #0f172a; color: #fff; border: 1px solid var(--card-border); border-radius: 6px; width: auto;">
                <option value="30">30 odczytów</option>
                <option value="60">60 odczytów</option>
                <option value="120" selected>120 odczytów</option>
                <option value="360">360 odczytów</option>
                <option value="720">720 odczytów</option>
                <option value="1440">1440 odczytów (maks.)</option>
              </select>
            </div>
          </div>
          <div style="position: relative; width: 100%; height: 220px;">
            <canvas id="bleChartCanvas" style="width: 100%; height: 100%; display: block; cursor: crosshair;"></canvas>
            <div id="bleChartTooltip" style="display: none; position: absolute; pointer-events: none; background: rgba(15, 23, 42, 0.95); border: 1px solid #38bdf8; color: #f8fafc; padding: 6px 10px; border-radius: 6px; font-size: 0.76rem; white-space: nowrap; box-shadow: 0 4px 12px rgba(0,0,0,0.45); z-index: 10;"></div>
          </div>
        </div>
      </div>

      <!-- Sterowanie / Zmiana nastaw -->
      <div class="card" style="grid-column: 1 / -1;">
        <div class="card-header">
          <span class="card-title">🎛️ Zmiana Nastaw i Ustawień</span>
          <span id="activeModeBadge" style="font-size: 0.85rem; color: var(--text-muted);">Tryb: Ogrzewanie domu</span>
        </div>
        <form id="controlForm" onsubmit="event.preventDefault(); submitSettings();">
          <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(220px, 1fr)); gap: 16px;">
            <!-- Nastawa CO -->
            <div class="form-group">
              <label for="setCO">Zadana temperatura C.O. (45 - 80 °C)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setCO', -1)">-</button>
                <input type="number" id="setCO" min="40" max="85" step="1" value="55">
                <button type="button" class="stepper-btn" onclick="stepVal('setCO', 1)">+</button>
              </div>
            </div>

            <!-- Nastawa CWU -->
            <div class="form-group">
              <label for="setCWU">Zadana temperatura C.W.U. (35 - 65 °C)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setCWU', -1)">-</button>
                <input type="number" id="setCWU" min="30" max="70" step="1" value="48">
                <button type="button" class="stepper-btn" onclick="stepVal('setCWU', 1)">+</button>
              </div>
            </div>

            <!-- Nastawa Zaworu 3-/4-drożnego -->
            <div class="form-group">
              <label for="setValve1">Zadana zaworu 3-/4-dr. (15 - 80 °C)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setValve1', -1)">-</button>
                <input type="number" id="setValve1" min="15" max="80" step="1" value="" placeholder="--">
                <button type="button" class="stepper-btn" onclick="stepVal('setValve1', 1)">+</button>
              </div>
            </div>

            <!-- Tryb pomp -->
            <div class="form-group">
              <label for="setMode">Tryb pracy instalacji</label>
              <select id="setMode">
                <option value="0">Ogrzewanie domu</option>
                <option value="1">Priorytet bojlera (CWU)</option>
                <option value="2">Pompy równoległe</option>
                <option value="3">Tryb letni</option>
              </select>
            </div>
          </div>

          <!-- Opcje emulacji regulatora pokojowego -->
          <div style="background: rgba(15, 23, 42, 0.6); padding: 12px 14px; border-radius: 8px; border: 1px solid var(--card-border); margin-top: 10px;">
            <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 8px;">
              <label style="display: flex; align-items: center; gap: 8px; margin-bottom: 0; cursor: pointer; color: #fff;">
                <input type="checkbox" id="emulateRegCheck" checked>
                <strong>Emulacja regulatora TECH ST-280</strong> (likwiduje komunikat „Brak transmisji”)
              </label>
              <div style="display: flex; align-items: center; gap: 6px; font-size: 0.85rem; color: var(--text-muted);">
                Wirtualna temp. w pokoju:
                <input type="number" id="roomTempInp" value="21.5" step="0.1" min="10" max="35" style="width: 70px; height: 32px; font-size: 0.9rem; text-align: center;"> °C
              </div>
            </div>
          </div>

          <button type="submit" class="btn-submit">💾 Zapisz nowe nastawy w piecu</button>
          <div id="toast" class="toast"></div>
        </form>
      </div>

      <!-- Parametry Palnika, Podtrzymania i Kotła K1P4 -->
      <div class="card" style="grid-column: 1 / -1;">
        <div class="card-header">
          <span class="card-title">⚙️ Nastawy Pracy, Podtrzymania i Kotła</span>
          <span id="burnerStateBadge" style="font-size: 0.85rem; color: var(--text-muted);">DEFRO K1P4 v3.6.5G/1.6.1</span>
        </div>
        <div style="font-size: 0.82rem; color: var(--text-muted); margin-bottom: 14px; line-height: 1.4; padding: 6px 10px; background: rgba(255,255,255,0.03); border-radius: 6px;">
          ℹ️ Profil nastaw kotła przechowywany trwale w pamięci Wemos. Sterownik DEFRO K1P4 ze względów bezpieczeństwa (ochrona przed pożarem zasobnika) fizyczną zmianę czasów podajnika i obrotów nadmuchu przyjmuje w Menu Instalatora/Palnika.
        </div>
        <form id="burnerForm" onsubmit="event.preventDefault(); submitBurnerSettings();">
          <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(210px, 1fr)); gap: 14px;">
            <!-- 1. Czas podawania -->
            <div class="form-group">
              <label for="setFeederWork">Czas podawania (1 - 120 s)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setFeederWork', -1)">-</button>
                <input type="number" id="setFeederWork" min="1" max="120" step="1" value="12">
                <button type="button" class="stepper-btn" onclick="stepVal('setFeederWork', 1)">+</button>
              </div>
            </div>

            <!-- 2. Przerwa podawania -->
            <div class="form-group">
              <label for="setFeederPause">Przerwa podawania (5 - 300 s)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setFeederPause', -5)">-5</button>
                <input type="number" id="setFeederPause" min="5" max="300" step="1" value="70">
                <button type="button" class="stepper-btn" onclick="stepVal('setFeederPause', 5)">+5</button>
              </div>
            </div>

            <!-- 3. Siła nadmuchu -->
            <div class="form-group">
              <label for="setFanPower">Siła nadmuchu (1 - 100 %)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setFanPower', -1)">-</button>
                <input type="number" id="setFanPower" min="1" max="100" step="1" value="29">
                <button type="button" class="stepper-btn" onclick="stepVal('setFanPower', 1)">+</button>
              </div>
            </div>

            <!-- 4. Praca podtrzymania -->
            <div class="form-group">
              <label for="setHoldWork">Praca podtrzymania (1 - 60 s)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setHoldWork', -1)">-</button>
                <input type="number" id="setHoldWork" min="1" max="60" step="1" value="7">
                <button type="button" class="stepper-btn" onclick="stepVal('setHoldWork', 1)">+</button>
              </div>
            </div>

            <!-- 5. Przerwa podtrzymania -->
            <div class="form-group">
              <label for="setHoldPause">Przerwa podtrzymania (1 - 180 min)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setHoldPause', -5)">-5</button>
                <input type="number" id="setHoldPause" min="1" max="180" step="1" value="80">
                <button type="button" class="stepper-btn" onclick="stepVal('setHoldPause', 5)">+5</button>
              </div>
            </div>

            <!-- 6. Wentylator w podtrzymaniu - praca -->
            <div class="form-group">
              <label for="setBlowWork">Wentylator podtrzymanie: praca (1 - 120 s)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setBlowWork', -1)">-</button>
                <input type="number" id="setBlowWork" min="1" max="120" step="1" value="10">
                <button type="button" class="stepper-btn" onclick="stepVal('setBlowWork', 1)">+</button>
              </div>
            </div>

            <!-- 7. Wentylator w podtrzymaniu - przerwa -->
            <div class="form-group">
              <label for="setBlowPause">Wentylator podtrzymanie: przerwa (1 - 120 min)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setBlowPause', -1)">-</button>
                <input type="number" id="setBlowPause" min="1" max="120" step="1" value="20">
                <button type="button" class="stepper-btn" onclick="stepVal('setBlowPause', 1)">+</button>
              </div>
            </div>

            <!-- 8. Histereza kotła -->
            <div class="form-group">
              <label for="setHystCO">Histereza kotła C.O. (1 - 10 °C)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setHystCO', -1)">-</button>
                <input type="number" id="setHystCO" min="1" max="10" step="1" value="2">
                <button type="button" class="stepper-btn" onclick="stepVal('setHystCO', 1)">+</button>
              </div>
            </div>

            <!-- 9. Histereza CWU -->
            <div class="form-group">
              <label for="setHystCWU">Histereza C.W.U. (1 - 15 °C)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setHystCWU', -1)">-</button>
                <input type="number" id="setHystCWU" min="1" max="15" step="1" value="5">
                <button type="button" class="stepper-btn" onclick="stepVal('setHystCWU', 1)">+</button>
              </div>
            </div>

            <!-- 10. Temperatura załączenia pomp -->
            <div class="form-group">
              <label for="setPumpStart">Temp. załączenia pomp (30 - 65 °C)</label>
              <div class="input-stepper">
                <button type="button" class="stepper-btn" onclick="stepVal('setPumpStart', -1)">-</button>
                <input type="number" id="setPumpStart" min="30" max="65" step="1" value="45">
                <button type="button" class="stepper-btn" onclick="stepVal('setPumpStart', 1)">+</button>
              </div>
            </div>
          </div>

          <button type="submit" class="btn-submit">💾 Zapisz nastawy pracy, podtrzymania i kotła</button>
          <div id="burnerToast" class="toast"></div>
        </form>
      </div>

      <!-- Diagnostyka i Pełny Rejestr Ramek RS -->
      <div class="card" style="grid-column: 1 / -1;">
        <div class="card-header">
          <span class="card-title">📜 Rejestr Odebranych i Wysłanych Ramek RS</span>
          <span id="diagStats" style="font-size: 0.85rem; color: var(--text-muted);">Ramki: 0 | Błędy: 0</span>
        </div>

        <div class="log-toolbar" style="margin-bottom: 6px;">
          <span style="font-size: 0.82rem; font-weight: 600; color: #fca5a5;">
            ❌ Rejestr Błędów CRC (sesja: <strong id="errTotalCount">0</strong> | Flash: <strong id="errFlashSize">0.0 KB</strong>)
          </span>
          <a href="/api/errors/archive.txt" class="log-btn" style="text-decoration: none;">🗄️ Archiwum Flash (.txt)</a>
          <button type="button" class="log-btn" onclick="downloadErrorLogs()">⚠️ Błędy z sesji (.txt)</button>
          <button type="button" class="log-btn" onclick="clearErrorLogs()">🧹 Reset błędów</button>
        </div>

        <div id="errConsole" class="log-container err-console">
          <div id="errPlaceholder" style="color: var(--text-muted); text-align: center; padding: 14px 0;">
            Brak zapisanych błędów CRC. Każdy wykryty błąd jest zachowywany osobno.
          </div>
        </div>

        <div class="log-toolbar">
          <label style="display: inline-flex; align-items: center; gap: 6px; font-size: 0.82rem; color: var(--text); cursor: pointer; margin-bottom: 0;">
            <input type="checkbox" id="autoScrollCheck" checked> Auto-przewijanie
          </label>
          <button type="button" class="log-btn" onclick="copyAllLogs()">📋 Kopiuj log</button>
          <button type="button" class="log-btn" onclick="downloadLogs()">💾 Pobierz .txt</button>
          <button type="button" class="log-btn" onclick="clearLogView()">🗑️ Wyczyść podgląd</button>
          <span style="font-size: 0.8rem; color: var(--text-muted); margin-left: auto;">
            W pamięci: <strong id="logTotalCount" style="color: var(--primary);">0</strong> ramek
          </span>
        </div>

        <div id="logConsole" class="log-container">
          <div id="logPlaceholder" style="color: var(--text-muted); text-align: center; padding: 20px 0;">
            Oczekiwanie na pierwsze ramki ze sterownika...
          </div>
        </div>
      </div>

      <!-- Chmura Firebase & WiFi Domowe (ESP32-C3) -->
      <div class="card" id="cloudCard" style="grid-column: 1 / -1; display: none;">
        <div class="card-header">
          <span class="card-title">☁️ Zdalny Dostęp przez Internet (Firebase + MQTT)</span>
          <div id="cloudStatusBadge" class="status-badge offline">
            <span class="status-dot"></span>
            <span id="cloudStatusText">Rozłączono</span>
          </div>
        </div>
        <form id="cloudForm" onsubmit="event.preventDefault(); submitCloudSettings();">
          <div style="margin-bottom: 12px;">
            <label style="display: inline-flex; align-items: center; gap: 8px; cursor: pointer; color: #fff; margin: 0;">
              <input type="checkbox" id="wifiEnabledCheck" checked>
              <strong>Włącz połączenie z domowym WiFi (tryb klienta STA)</strong>
            </label>
          </div>
          <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(240px, 1fr)); gap: 12px; margin-bottom: 12px;">
            <div class="form-group">
              <label for="wifiSsidInp" style="font-size: 0.82rem;">Nazwa domowego WiFi (SSID):</label>
              <input type="text" id="wifiSsidInp" placeholder="np. MojeWiFi_2.4G" maxlength="32"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
            <div class="form-group">
              <label for="wifiPassInp" style="font-size: 0.82rem;">Hasło domowego WiFi (zostaw puste, by nie zmieniać):</label>
              <input type="password" id="wifiPassInp" placeholder="••••••••" maxlength="64"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
            <div class="form-group">
              <label for="fbUrlInp" style="font-size: 0.82rem;">Firebase Realtime Database URL:</label>
              <input type="text" id="fbUrlInp" placeholder="https://twoj-projekt-default-rtdb.europe-west1.firebasedatabase.app" maxlength="127"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px; font-size: 0.85rem;">
            </div>
            <div class="form-group">
              <label for="fbSecretInp" style="font-size: 0.82rem;">Firebase Auth / Secret (zostaw puste, by nie zmieniać):</label>
              <input type="password" id="fbSecretInp" placeholder="opcjonalny klucz bazy" maxlength="63"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
          </div>
          <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 12px; margin-bottom: 14px;">
            <label style="display: inline-flex; align-items: center; gap: 8px; cursor: pointer; color: #fff; margin: 0;">
              <input type="checkbox" id="cloudEnabledCheck">
              <strong>Włącz synchronizację z chmurą Firebase</strong>
            </label>
            <div style="display: inline-flex; align-items: center; gap: 8px;">
              <label for="fbHistIntervalInp" style="font-size: 0.82rem; margin: 0;">Zapis historii (wykres 24/7):</label>
              <select id="fbHistIntervalInp" style="height: 34px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 8px;">
                <option value="1">Co 1 minutę</option>
                <option value="5">Co 5 minut</option>
                <option value="10">Co 10 minut</option>
                <option value="15">Co 15 minut</option>
                <option value="30">Co 30 minut</option>
                <option value="0">Wyłączony</option>
              </select>
            </div>
          </div>
          <hr style="border: 0; border-top: 1px solid var(--card-border); margin: 12px 0;">
          <div style="font-size: 0.88rem; font-weight: 600; color: #cbd5e1; margin-bottom: 10px;">📡 Broker MQTT (np. Home Assistant / Mosquitto / HiveMQ)</div>
          <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 12px; margin-bottom: 12px;">
            <div class="form-group">
              <label for="mqttHostInp" style="font-size: 0.82rem;">Adres brokera MQTT (Host / IP):</label>
              <input type="text" id="mqttHostInp" placeholder="np. 192.168.1.50 lub broker.hivemq.com" maxlength="64"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
            <div class="form-group">
              <label for="mqttPortInp" style="font-size: 0.82rem;">Port MQTT (1883 TCP / 8883 TLS):</label>
              <input type="number" id="mqttPortInp" placeholder="1883" min="1" max="65535" value="1883"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
            <div class="form-group">
              <label for="mqttUserInp" style="font-size: 0.82rem;">Użytkownik MQTT (opcjonalny):</label>
              <input type="text" id="mqttUserInp" placeholder="opcjonalnie" maxlength="32"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
            <div class="form-group">
              <label for="mqttPassInp" style="font-size: 0.82rem;">Hasło MQTT (zostaw puste, by nie zmieniać):</label>
              <input type="password" id="mqttPassInp" placeholder="••••••••" maxlength="64"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
            <div class="form-group">
              <label for="mqttPrefixInp" style="font-size: 0.82rem;">Prefiks tematów MQTT:</label>
              <input type="text" id="mqttPrefixInp" placeholder="defro_k1p4" maxlength="32" value="defro_k1p4"
                     style="width: 100%; height: 38px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px;">
            </div>
          </div>
          <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 12px;">
            <div style="display: flex; gap: 18px; flex-wrap: wrap;">
              <label style="display: inline-flex; align-items: center; gap: 8px; cursor: pointer; color: #fff; margin: 0;">
                <input type="checkbox" id="mqttEnabledCheck">
                <strong>Włącz MQTT</strong>
              </label>
              <label style="display: inline-flex; align-items: center; gap: 8px; cursor: pointer; color: #fff; margin: 0;">
                <input type="checkbox" id="mqttTlsCheck">
                <strong>Użyj TLS/SSL</strong>
              </label>
            </div>
            <button type="submit" class="btn-submit" style="margin-top: 0; width: auto; padding: 10px 18px;">💾 Zapisz ustawienia WiFi, Chmury & MQTT</button>
          </div>
          <div id="cloudToast" class="toast"></div>
        </form>
      </div>

      <!-- Aktualizacja OTA (ESP32-C3) -->
      <div class="card" id="otaCard" style="grid-column: 1 / -1; display: none;">
        <div class="card-header">
          <span class="card-title">🔄 Bezprzewodowa Aktualizacja Oprogramowania (OTA)</span>
          <span id="otaSpaceInfo" style="font-size: 0.82rem; color: var(--text-muted);">Partycja OTA: --</span>
        </div>
        <div style="font-size: 0.82rem; color: var(--text-muted); margin-bottom: 12px; line-height: 1.45;">
          Wybierz plik binarny <code>firmware.bin</code> (z folderu <code>.pio/build/esp32c3_supermini/firmware.bin</code>), aby zaktualizować moduł przez WiFi bez podłączania kabla USB. Moduł akceptuje także wgrywanie bezpośrednio z PlatformIO (<code>esp32c3_supermini_ota</code>, adres <code>192.168.4.1</code>).
        </div>
        <div style="display: flex; gap: 10px; flex-wrap: wrap; align-items: center;">
          <input type="file" id="otaFileInp" accept=".bin"
                 style="flex: 1; min-width: 220px; padding: 8px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #f8fafc; font-size: 0.85rem;">
          <button type="button" id="otaUploadBtn" class="btn-submit" onclick="startOtaUpload()" style="margin-top: 0; width: auto; padding: 10px 18px;">🚀 Wgraj aktualizację (.bin)</button>
        </div>
        <div id="otaProgressWrap" style="display: none; margin-top: 12px;">
          <div style="display: flex; justify-content: space-between; font-size: 0.8rem; margin-bottom: 4px;">
            <span id="otaProgressLabel" style="color: var(--info);">Wysyłanie pliku...</span>
            <strong id="otaProgressPct" style="color: #fff;">0%</strong>
          </div>
          <div class="progress-bar-bg">
            <div id="otaProgressBar" class="progress-bar-fill" style="width: 0%; background: var(--info);"></div>
          </div>
        </div>
        <div id="otaToast" class="toast"></div>
      </div>
    </div>

    <footer id="footerDevice">
      DEFRO K1P4 WiFi Interfejs &bull; Port RS (9600 Bd, Inverted UART) &bull; Wemos D1 Mini / ESP32-C3
    </footer>
  </div>

  <script>
    let firstLoad = true;
    let boilerLoaded = false;
    let valveLoaded = false;
    let burnerLoaded = false;
    let bleLoaded = false;
    let cloudLoaded = false;
    let lastFrameId = 0;
    let lastErrorId = 0;
    let lastServerFrameCount = -1;
    let lastServerErrorCount = -1;
    const allFramesList = [];
    const allErrorsList = [];
    const seenErrorIds = new Set();

    function stepVal(id, delta) {
      const el = document.getElementById(id);
      let curr = parseInt(el.value, 10);
      if (isNaN(curr)) curr = (id === 'setValve1') ? 38 : parseInt(el.min, 10);
      let v = curr + delta;
      if (v >= parseInt(el.min, 10) && v <= parseInt(el.max, 10)) {
        el.value = v;
      }
    }

    async function fetchWithTimeout(url, options = {}, timeoutMs = 4500) {
      const controller = new AbortController();
      const timer = setTimeout(() => controller.abort(), timeoutMs);
      try {
        return await fetch(url, { ...options, signal: controller.signal });
      } finally {
        clearTimeout(timer);
      }
    }

    async function fetchStatus() {
      try {
        const res = await fetchWithTimeout('/api/status');
        if (!res.ok) throw new Error();
        const d = await res.json();

        // Status badge
        const badge = document.getElementById('statusBadge');
        const stText = document.getElementById('statusText');
        if (d.connected) {
          badge.className = 'status-badge';
          stText.innerText = 'ONLINE - Połączono (' + d.stan_sterownika_nazwa + ')';
        } else {
          badge.className = 'status-badge offline';
          stText.innerText = 'OFFLINE - Brak ramek';
        }

        // Stan kotła
        const boilerPill = document.getElementById('boilerStatePill');
        boilerPill.innerText = d.stan_sterownika_nazwa;
        boilerPill.className = d.stan_sterownika === 2 ? 'pill on' : (d.stan_sterownika === 82 ? 'pill warn' : 'pill off');

        // Regulator pokojowy stan
        const roomPill = document.getElementById('roomRegPill');
        if (d.last_addr === 0xFFF8) {
          roomPill.innerText = 'Moduł GSM: Połączono';
          roomPill.className = 'pill on';
        } else if (d.regulator_wlaczony) {
          roomPill.innerText = d.emulacja_regulatora ? 'Pokojówka: Emulacja ON' : 'Pokojówka: TECH Wł';
          roomPill.className = 'pill on';
        } else {
          roomPill.innerText = 'Pokojówka: Wył';
          roomPill.className = 'pill off';
        }

        // Temperatury
        document.getElementById('tempCO').innerText = d.temp_co > -90 ? d.temp_co.toFixed(1) : '--';
        document.getElementById('tempCOSet').innerText = d.temp_co_set > -90 ? d.temp_co_set.toFixed(0) : '--';
        document.getElementById('tempCWU').innerText = d.temp_cwu > -90 ? d.temp_cwu.toFixed(1) : '--';
        document.getElementById('tempCWUSet').innerText = d.temp_cwu_set > -90 ? d.temp_cwu_set.toFixed(0) : '--';

        document.getElementById('tempSpalin').innerText = (d.temp_spalin > 0) ? d.temp_spalin.toFixed(1) + ' °C' : (d.last_addr === 0xFFF8 ? 'Oczekiwanie na dane...' : 'Brak w ramce pokojówki (wymaga GSM)');
        document.getElementById('tempPodajnik').innerText = d.temp_podajnik > -90 ? d.temp_podajnik.toFixed(1) + ' °C' : 'Brak';
        document.getElementById('tempPowrot').innerText = d.temp_powrot > -90 ? d.temp_powrot.toFixed(1) + ' °C' : 'Brak w ramce pokojówki (wymaga GSM)';
        document.getElementById('tempZewn').innerText = d.temp_zewn > -90 ? d.temp_zewn.toFixed(1) + ' °C' : 'Brak';
        document.getElementById('tempZawor').innerText = (d.temp_zawor1 > -90 ? d.temp_zawor1.toFixed(1) : '--') + ' / ' + (d.temp_zawor1_set > -90 ? d.temp_zawor1_set.toFixed(0) : '--') + ' °C';
        document.getElementById('valveOpenVal2').innerText = d.has_valve ? (d.zawor_otwarcie + ' %') : '-- %';

        // Osprzęt
        setSwitch('pumpCO', d.pompa_co);
        setSwitch('pumpCWU', d.pompa_cwu);

        if (d.has_floor_pump) {
          document.getElementById('rowPumpFloor').style.display = 'flex';
          setSwitch('pumpFloor', d.pompa_podlogowa);
        } else {
          document.getElementById('rowPumpFloor').style.display = 'none';
        }

        if (d.has_circ_pump) {
          document.getElementById('rowPumpCirc').style.display = 'flex';
          setSwitch('pumpCirc', d.pompa_cyrkulacja);
        } else {
          document.getElementById('rowPumpCirc').style.display = 'none';
        }

        const cwuPill = document.getElementById('cwuPumpPill');
        cwuPill.className = d.pompa_cwu ? 'pill on' : 'pill off';
        cwuPill.innerText = d.pompa_cwu ? 'Pompa: Praca' : 'Pompa: Wył';

        const feederPill = document.getElementById('feederPill');
        feederPill.className = d.podajnik ? 'pill on' : 'pill off';
        feederPill.innerText = d.podajnik ? 'Podajnik: Podaje' : 'Podajnik: Postój';

        // Zawór mieszający (otwarcie %)
        const valvePill = document.getElementById('valveStatePill');
        valvePill.className = d.zawor_praca ? 'pill on' : 'pill off';
        valvePill.innerText = d.zawor_praca ? 'PRACA' : 'STOP';
        const vOpen = d.has_valve ? d.zawor_otwarcie : 0;
        document.getElementById('valveOpenVal').innerText = vOpen + '%';
        document.getElementById('valveOpenBar').style.width = vOpen + '%';

        // Dmuchawa (wyświetlana tylko jeśli sterownik raportuje rejestr wentylatora)
        if (d.has_fan) {
          document.getElementById('rowFan').style.display = 'flex';
          const fanPill = document.getElementById('fanPill');
          fanPill.className = d.nadmuch_praca ? 'pill on' : 'pill off';
          fanPill.innerText = d.nadmuch_praca ? 'PRACA' : 'STOP';
          document.getElementById('fanVal').innerText = d.nadmuch + '%';
          document.getElementById('fanBar').style.width = d.nadmuch + '%';
        } else {
          document.getElementById('rowFan').style.display = 'none';
        }

        // Tryb pracy
        document.getElementById('activeModeBadge').innerText = 'Tryb: ' + d.tryb_pomp_nazwa;

        // Inicjalizacja pól formularza kotła przy pierwszym poprawnym odczycie
        if (!boilerLoaded && (d.connected || d.temp_co_set > 20)) {
          document.getElementById('setCO').value = Math.round(d.temp_co_set);
          document.getElementById('setCWU').value = Math.round(d.temp_cwu_set);
          document.getElementById('setMode').value = d.tryb_pomp;
          document.getElementById('emulateRegCheck').checked = d.emulacja_regulatora;
          document.getElementById('roomTempInp').value = d.temp_pokojowa.toFixed(1);
          boilerLoaded = true;
          firstLoad = false;
        }
        if (!valveLoaded && d.temp_zawor1_set > 10) {
          document.getElementById('setValve1').value = Math.round(d.temp_zawor1_set);
          valveLoaded = true;
        }

        if (!burnerLoaded) {
          if (typeof d.czas_podawania === 'number' && d.czas_podawania > 0) document.getElementById('setFeederWork').value = d.czas_podawania;
          if (typeof d.przerwa_podawania === 'number' && d.przerwa_podawania > 0) document.getElementById('setFeederPause').value = d.przerwa_podawania;
          if (typeof d.sila_nadmuchu === 'number' && d.sila_nadmuchu > 0) document.getElementById('setFanPower').value = d.sila_nadmuchu;
          if (typeof d.praca_podtrzymania === 'number' && d.praca_podtrzymania > 0) document.getElementById('setHoldWork').value = d.praca_podtrzymania;
          if (typeof d.przerwa_podtrzymania === 'number' && d.przerwa_podtrzymania > 0) document.getElementById('setHoldPause').value = d.przerwa_podtrzymania;
          if (typeof d.wentylator_praca === 'number' && d.wentylator_praca > 0) document.getElementById('setBlowWork').value = d.wentylator_praca;
          if (typeof d.wentylator_przerwa === 'number' && d.wentylator_przerwa > 0) document.getElementById('setBlowPause').value = d.wentylator_przerwa;
          if (typeof d.histereza_co === 'number' && d.histereza_co > 0) document.getElementById('setHystCO').value = d.histereza_co;
          if (typeof d.histereza_cwu === 'number' && d.histereza_cwu > 0) document.getElementById('setHystCWU').value = d.histereza_cwu;
          if (typeof d.temp_zalaczenia_pomp === 'number' && d.temp_zalaczenia_pomp > 0) document.getElementById('setPumpStart').value = d.temp_zalaczenia_pomp;
          burnerLoaded = true;
        }

        // Diagnostyka
        const ovSuffix = d.overflow_count ? (' | Ov: ' + d.overflow_count) : '';
        const total = (d.frame_count || 0) + (d.error_count || 0);
        const quality = total > 0 ? (((d.frame_count || 0) / total) * 100).toFixed(2) : '100.0';
        let uptimePart = '';
        if (typeof d.uptime_sec === 'number' && d.uptime_sec > 0) {
          const h = Math.floor(d.uptime_sec / 3600);
          const m = Math.floor((d.uptime_sec % 3600) / 60);
          uptimePart = `Czas: ${h}h ${m < 10 ? '0' : ''}${m}m | `;
        }
        document.getElementById('diagStats').innerText = `${uptimePart}Ramki: ${d.frame_count} | Błędy: ${d.error_count} (Jakość: ${quality}%)${ovSuffix}`;
        if (typeof d.flash_bytes === 'number') {
          document.getElementById('errFlashSize').innerText = (d.flash_bytes / 1024).toFixed(1) + ' KB';
        }
        if (d.device) {
          const fDev = document.getElementById('footerDevice');
          if (fDev) {
            let extra = '';
            if (typeof d.free_heap === 'number') extra += ` • Wolny RAM: ${(d.free_heap / 1024).toFixed(0)} KB`;
            if (typeof d.wifi_stations === 'number') extra += ` • Klienci AP: ${d.wifi_stations}`;
            if (d.reset_reason) extra += ` • Start: ${d.reset_reason}`;
            if (d.wifi_recoveries || d.ble_resets) extra += ` • Auto-naprawy WiFi/BLE: ${d.wifi_recoveries || 0}/${d.ble_resets || 0}`;
            fDev.innerText = `DEFRO K1P4 WiFi Interfejs • Port RS (9600 Bd) • ${d.device}${extra}`;
          }
        }

        // Karta Chmury Firebase & WiFi STA (widoczna na ESP32-C3)
        const cloudCard = document.getElementById('cloudCard');
        if (cloudCard) {
          cloudCard.style.display = d.ota_available ? 'block' : 'none';
          if (d.ota_available) {
            const cBadge = document.getElementById('cloudStatusBadge');
            const cText = document.getElementById('cloudStatusText');
            if (d.sta_connected && (d.fb_connected || d.mqtt_connected)) {
              cBadge.className = 'status-badge';
              cBadge.style.background = '';
              cBadge.style.color = '';
              let parts = [];
              if (d.fb_connected) parts.push('Firebase OK');
              if (d.mqtt_connected) parts.push('MQTT OK');
              cText.innerText = `Online (${d.sta_ip}) • ` + parts.join(' | ');
            } else if (d.sta_connected) {
              cBadge.className = 'status-badge';
              cBadge.style.background = 'rgba(234, 179, 8, 0.15)';
              cBadge.style.color = '#fef08a';
              let errs = [];
              if (d.cloud_enabled) errs.push(d.fb_err || 'Łączenie Firebase...');
              if (d.mqtt_enabled) errs.push(d.mqtt_err || 'Łączenie MQTT...');
              cText.innerText = errs.length ? `WiFi OK (${d.sta_ip}) • ` + errs.join(' | ') : `WiFi OK (${d.sta_ip}) • Chmura/MQTT wył.`;
            } else {
              cBadge.className = 'status-badge offline';
              cBadge.style.background = '';
              cBadge.style.color = '';
              cText.innerText = (d.wifi_enabled === false) ? 'WiFi STA wyłączone (tylko lokalny AP)' : (d.wifi_ssid ? `Łączenie z '${d.wifi_ssid}'...` : 'Tylko lokalny AP (brak WiFi STA)');
            }
            if (!cloudLoaded) {
              document.getElementById('wifiEnabledCheck').checked = (d.wifi_enabled !== false);
              if (d.wifi_ssid) document.getElementById('wifiSsidInp').value = d.wifi_ssid;
              if (d.fb_url) document.getElementById('fbUrlInp').value = d.fb_url;
              document.getElementById('cloudEnabledCheck').checked = !!d.cloud_enabled;
              if (typeof d.fb_hist_interval === 'number') document.getElementById('fbHistIntervalInp').value = String(d.fb_hist_interval);
              if (d.mqtt_host) document.getElementById('mqttHostInp').value = d.mqtt_host;
              if (d.mqtt_port) document.getElementById('mqttPortInp').value = d.mqtt_port;
              if (d.mqtt_user) document.getElementById('mqttUserInp').value = d.mqtt_user;
              if (d.mqtt_prefix) document.getElementById('mqttPrefixInp').value = d.mqtt_prefix;
              document.getElementById('mqttEnabledCheck').checked = !!d.mqtt_enabled;
              document.getElementById('mqttTlsCheck').checked = !!d.mqtt_tls;
              cloudLoaded = true;
            }
          }
        }

        // Karta OTA (widoczna na ESP32-C3)
        const otaCard = document.getElementById('otaCard');
        if (otaCard) {
          otaCard.style.display = d.ota_available ? 'block' : 'none';
          if (d.ota_available && typeof d.free_sketch_space === 'number') {
            document.getElementById('otaSpaceInfo').innerText = `Partycja OTA: ${(d.free_sketch_space / 1024).toFixed(0)} KB`;
          }
        }

        // Obsługa czujnika Xiaomi BLE
        const bleCard = document.getElementById('bleCard');
        if (bleCard) {
          if (!d.ble_available) {
            document.getElementById('bleNotAvailableNotice').style.display = 'block';
            document.getElementById('bleContentGrid').style.opacity = '0.5';
            document.getElementById('bleChartBox').style.display = 'none';
            const bBadge = document.getElementById('bleStatusBadge');
            bBadge.className = 'status-badge offline';
            document.getElementById('bleStatusText').innerText = 'Wymaga ESP32-C3';
          } else {
            document.getElementById('bleNotAvailableNotice').style.display = 'none';
            document.getElementById('bleContentGrid').style.opacity = '1';
            document.getElementById('bleChartBox').style.display = 'block';

            const bBadge = document.getElementById('bleStatusBadge');
            const bText = document.getElementById('bleStatusText');
            if (d.ble_scanning) {
              bBadge.className = 'status-badge';
              bBadge.style.background = 'rgba(56, 189, 248, 0.2)';
              bBadge.style.color = '#38bdf8';
              bText.innerText = '🔍 Skanowanie BLE (12s)...';
            } else if (!d.ble_enabled) {
              bBadge.className = 'status-badge offline';
              bBadge.style.background = '';
              bBadge.style.color = '';
              bText.innerText = 'Wyłączony';
            } else if (d.ble_connected) {
              bBadge.className = 'status-badge';
              bBadge.style.background = 'rgba(34, 197, 94, 0.15)';
              bBadge.style.color = 'var(--success)';
              bText.innerText = 'ONLINE - Połączono';
            } else {
              bBadge.className = 'status-badge offline';
              bBadge.style.background = '';
              bBadge.style.color = '';
              bText.innerText = 'OFFLINE - Oczekiwanie na pakiet';
            }

            // Pomiary
            document.getElementById('bleTemp').innerText = (d.ble_connected && d.ble_temp > -90) ? d.ble_temp.toFixed(1) : '--';
            document.getElementById('bleHum').innerText = (d.ble_connected && d.ble_hum > 0) ? (d.ble_hum + ' %') : '-- %';
            
            const batPill = document.getElementById('bleBatPill');
            if (d.ble_connected && d.ble_bat > 0) {
              batPill.innerText = d.ble_bat + ' %';
              batPill.className = d.ble_bat > 30 ? 'pill on' : (d.ble_bat > 15 ? 'pill warn' : 'pill off');
              document.getElementById('bleBatMv').innerText = d.ble_bat_mv > 0 ? (d.ble_bat_mv + ' mV') : '';
            } else {
              batPill.innerText = '--';
              batPill.className = 'pill off';
              document.getElementById('bleBatMv').innerText = '-- mV';
            }

            const rssiPill = document.getElementById('bleRssiPill');
            if (d.ble_connected && typeof d.ble_rssi === 'number' && d.ble_rssi < 0) {
              if (d.ble_rssi >= -65) {
                rssiPill.innerText = 'Bardzo dobry';
                rssiPill.className = 'pill on';
              } else if (d.ble_rssi >= -78) {
                rssiPill.innerText = 'Dobry (stabilny)';
                rssiPill.className = 'pill on';
              } else if (d.ble_rssi >= -88) {
                rssiPill.innerText = 'Słaby (oddalony)';
                rssiPill.className = 'pill warn';
              } else {
                rssiPill.innerText = 'Krytyczny';
                rssiPill.className = 'pill off';
              }
              document.getElementById('bleRssiDbm').innerText = d.ble_rssi + ' dBm';
            } else {
              rssiPill.innerText = '--';
              rssiPill.className = 'pill off';
              document.getElementById('bleRssiDbm').innerText = '-- dBm';
            }

            let lastSeenStr = 'Nigdy';
            if (d.ble_connected && typeof d.ble_last_sec === 'number') {
              if (d.ble_last_sec < 60) lastSeenStr = d.ble_last_sec + ' s temu';
              else lastSeenStr = Math.floor(d.ble_last_sec / 60) + ' min temu';
            }
            document.getElementById('bleLastSeen').innerText = lastSeenStr;

            let macLabel = 'Brak';
            if (d.ble_mac && d.ble_mac.length > 0) {
              macLabel = d.ble_mac;
            } else if (d.ble_target_mac && d.ble_target_mac.length > 0) {
              macLabel = 'Filtr: ' + d.ble_target_mac;
            } else {
              macLabel = 'Auto-wykrywanie (dowolny czujnik ATC/PVVX)';
            }
            document.getElementById('bleActiveMac').innerText = macLabel;

            // Inicjalizacja formularza BLE tylko raz przy załadowaniu danych z modułu (nigdy nie nadpisuj w trakcie edycji)
            if (!bleLoaded && typeof d.ble_enabled !== 'undefined') {
              if (d.ble_target_mac) document.getElementById('bleMacInp').value = d.ble_target_mac;
              if (d.ble_interval) document.getElementById('bleIntervalSel').value = d.ble_interval;
              document.getElementById('bleEnabledCheck').checked = !!d.ble_enabled;
              bleLoaded = true;
            }
          }
        }

        return d;

      } catch (e) {
        document.getElementById('statusBadge').className = 'status-badge offline';
        document.getElementById('statusText').innerText = 'Błąd komunikacji z modułem';
        return null;
      }
    }

    async function fetchErrors() {
      try {
        for (let step = 0; step < 10; step++) {
          const res = await fetchWithTimeout(`/api/errors?since=${lastErrorId}`);
          if (!res.ok) return;
          const d = await res.json();
          if (!d.errors || d.errors.length === 0) break;

          const errConsole = document.getElementById('errConsole');
          const placeholder = document.getElementById('errPlaceholder');
          if (placeholder) placeholder.remove();

          d.errors.forEach(e => {
            if (e.id <= lastErrorId && seenErrorIds.has(e.id)) return;
            if (seenErrorIds.has(e.id)) return;
            seenErrorIds.add(e.id);
            lastErrorId = Math.max(lastErrorId, e.id);

            const timeSec = (e.t / 1000).toFixed(1);
            const ovText = e.rx_ov ? ' | RX_OVERFLOW' : '';
            const errLine = `[+${timeSec}s] ERR#${e.id} | ADDR:${e.addr} | LEN:${e.len}B (dump ${e.dump_len}B) | ${e.reason}${ovText} | ${e.hex}`;
            allErrorsList.push(errLine);
            if (allErrorsList.length > 25000) allErrorsList.shift();

            const el = document.createElement('div');
            el.className = 'log-entry err-entry';
            el.innerHTML = `
              <div class="log-meta">
                <span><strong>ERR#${e.id}</strong> (+${timeSec}s) &bull; ${e.len} B (${e.addr})</span>
                <span class="log-tag tag-err">${e.reason}${ovText}</span>
              </div>
              <div class="log-hex">${e.hex}</div>
            `;
            errConsole.appendChild(el);
            if (errConsole.childElementCount > 300) {
              errConsole.removeChild(errConsole.firstElementChild);
            }
          });

          document.getElementById('errTotalCount').innerText = allErrorsList.length;
          if (document.getElementById('autoScrollCheck').checked) {
            errConsole.scrollTop = errConsole.scrollHeight;
          }
          if (!d.has_more) break;
        }
      } catch (e) {}
    }

    async function fetchFrames() {
      try {
        for (let step = 0; step < 4; step++) {
          const res = await fetchWithTimeout(`/api/frames?since=${lastFrameId}`);
          if (!res.ok) return;
          const d = await res.json();
          if (!d.frames || d.frames.length === 0) break;

          const logConsole = document.getElementById('logConsole');
          const placeholder = document.getElementById('logPlaceholder');
          if (placeholder) placeholder.remove();

          const autoScroll = document.getElementById('autoScrollCheck').checked;

          d.frames.forEach(f => {
            if (f.id <= lastFrameId) return;
            lastFrameId = Math.max(lastFrameId, f.id);

            const timeSec = (f.t / 1000).toFixed(1);
            let tagClass = 'tag-other';
            let tagName = 'ADDR: ' + f.addr;
            const isTx = f.hex.includes('[TX');
            const isErr = f.hex.includes('[ERR');

            if (isErr) {
              tagClass = 'tag-err';
              tagName = 'BŁĄD RAMKI / CRC';
            } else if (isTx) {
              tagClass = 'tag-tx';
              tagName = 'NADAWANIE WEMOS (TX)';
            } else if (f.addr === 'FFF4') {
              tagClass = 'tag-eth';
              tagName = 'ETHERNET (FFF4)';
            } else if (f.addr === 'FFF8') {
              tagClass = 'tag-gsm';
              tagName = 'GSM (FFF8)';
            } else if (f.addr === 'FFFA') {
              tagClass = 'tag-room';
              tagName = 'REGULATOR POKOJOWY (FFFA)';
            } else if (f.addr === '0000') {
              tagClass = 'tag-bcast';
              tagName = 'KOCIOŁ (0000)';
            }

            const logLine = `[+${timeSec}s] #${f.id} | ${tagName} | ${f.len}B | ${f.hex}`;
            allFramesList.push(logLine);
            if (allFramesList.length > 2000) allFramesList.shift();

            const el = document.createElement('div');
            el.className = 'log-entry' + (isErr ? ' err-entry' : (isTx ? ' tx-entry' : ''));
            el.innerHTML = `
              <div class="log-meta">
                <span><strong>#${f.id}</strong> (+${timeSec}s) &bull; Długość: ${f.len} B</span>
                <span class="log-tag ${tagClass}">${tagName}</span>
              </div>
              <div class="log-hex">${f.hex}</div>
            `;
            logConsole.appendChild(el);
            if (logConsole.childElementCount > 400) {
              logConsole.removeChild(logConsole.firstElementChild);
            }
          });

          document.getElementById('logTotalCount').innerText = allFramesList.length;

          if (autoScroll) {
            logConsole.scrollTop = logConsole.scrollHeight;
          }

          if (d.frames.length < 8) break;
        }
      } catch (e) {}
    }

    function buildExportText(includeFrames) {
      const statsText = document.getElementById('diagStats').innerText;
      const lines = [
        `# DEFRO K1P4 Wemos Log (${new Date().toISOString()})`,
        `# ${statsText} | Zapisane błędy CRC: ${allErrorsList.length}`,
        '',
        `=== REJESTR BŁĘDÓW CRC (${allErrorsList.length}) ===`,
        ...(allErrorsList.length ? allErrorsList : ['(brak zapisanych błędów CRC)'])
      ];
      if (includeFrames) {
        lines.push('', `=== REJESTR RAMEK RS (${allFramesList.length}) ===`);
        lines.push(...(allFramesList.length ? allFramesList : ['(brak ramek w bieżącym podglądzie)']));
      }
      return lines.join('\n');
    }

    function triggerTxtDownload(prefix, text) {
      const blob = new Blob([text], { type: 'text/plain;charset=utf-8' });
      const a = document.createElement('a');
      a.href = URL.createObjectURL(blob);
      a.download = `${prefix}_${new Date().toISOString().slice(0, 19).replace(/:/g, '-')}.txt`;
      a.click();
    }

    function copyAllLogs() {
      if (allFramesList.length === 0 && allErrorsList.length === 0) {
        alert('Brak ramek ani błędów do skopiowania.');
        return;
      }
      navigator.clipboard.writeText(buildExportText(true))
        .then(() => alert(`Skopiowano ${allErrorsList.length} błędów CRC i ${allFramesList.length} ramek do schowka!`))
        .catch(() => alert('Nie udało się skopiować do schowka.'));
    }

    function downloadLogs() {
      if (allFramesList.length === 0 && allErrorsList.length === 0) {
        alert('Brak zalogowanych ramek ani błędów do pobrania.');
        return;
      }
      triggerTxtDownload('defro_k1p4_log', buildExportText(true));
    }

    function downloadErrorLogs() {
      if (allErrorsList.length === 0) {
        alert('Brak zapisanych błędów CRC do pobrania.');
        return;
      }
      triggerTxtDownload('defro_k1p4_crc_errors', buildExportText(false));
    }

    function clearLogView() {
      allFramesList.length = 0;
      document.getElementById('logConsole').innerHTML = '<div id="logPlaceholder" style="color: var(--text-muted); text-align: center; padding: 20px 0;">Podgląd ramek wyczyszczony (błędy CRC zachowane). Oczekiwanie na nowe ramki...</div>';
      document.getElementById('logTotalCount').innerText = '0';
    }

    async function clearErrorLogs() {
      try {
        await fetch('/api/errors/clear', { method: 'POST' });
      } catch (e) {}
      allErrorsList.length = 0;
      seenErrorIds.clear();
      lastErrorId = 0;
      lastServerErrorCount = 0;
      document.getElementById('errConsole').innerHTML = '<div id="errPlaceholder" style="color: var(--text-muted); text-align: center; padding: 14px 0;">Brak zapisanych błędów CRC. Każdy wykryty błąd jest zachowywany osobno.</div>';
      document.getElementById('errTotalCount').innerText = '0';
      document.getElementById('errFlashSize').innerText = '0.0 KB';
    }

    function setSwitch(id, state) {
      const el = document.getElementById(id);
      if (state) {
        el.className = 'pill on';
        el.innerText = 'WŁĄCZONA';
      } else {
        el.className = 'pill off';
        el.innerText = 'WYŁĄCZONA';
      }
    }

    async function submitSettings() {
      const co = document.getElementById('setCO').value;
      const cwu = document.getElementById('setCWU').value;
      const valve1 = document.getElementById('setValve1').value;
      const mode = document.getElementById('setMode').value;
      const emuReg = document.getElementById('emulateRegCheck').checked ? '1' : '0';
      const rTemp = document.getElementById('roomTempInp').value;
      const toast = document.getElementById('toast');

      toast.style.display = 'block';
      toast.className = 'toast';
      toast.innerText = 'Wysyłanie do sterownika K1P4...';

      try {
        let url = `/api/set?temp_co=${encodeURIComponent(co)}&temp_cwu=${encodeURIComponent(cwu)}&mode=${encodeURIComponent(mode)}&emulate_reg=${emuReg}&temp_room=${encodeURIComponent(rTemp)}`;
        if (valve1 !== '') {
          url += `&temp_zawor1=${encodeURIComponent(valve1)}`;
        }
        const res = await fetch(url, { method: 'POST' });
        const result = await res.json();

        if (result.success) {
          const isInfo = result.message && result.message.includes('aktualne');
          toast.className = isInfo ? 'toast info' : 'toast success';
          toast.innerText = result.message || 'Rozkaz wysłany pomyślnie! Kocioł zaktualizuje nastawy w ciągu kilku sekund.';
        } else {
          toast.className = 'toast error';
          toast.innerText = 'Błąd sterownika: ' + (result.message || 'Niepowodzenie');
        }
      } catch (e) {
        toast.className = 'toast error';
        toast.innerText = 'Błąd połączenia z modułem Wemos!';
      }

      setTimeout(() => { toast.style.display = 'none'; }, 5000);
    }

    async function submitBleSettings() {
      const mac = document.getElementById('bleMacInp').value.trim();
      const interval = document.getElementById('bleIntervalSel').value;
      const en = document.getElementById('bleEnabledCheck').checked ? '1' : '0';
      const toast = document.getElementById('bleToast');

      toast.style.display = 'block';
      toast.className = 'toast';
      toast.innerText = 'Zapisywanie ustawień BLE w pamięci modułu...';

      try {
        const url = `/api/set?ble_mac=${encodeURIComponent(mac)}&ble_interval=${encodeURIComponent(interval)}&ble_enabled=${en}`;
        const res = await fetch(url, { method: 'POST' });
        const result = await res.json();
        if (result.success) {
          toast.className = 'toast success';
          toast.innerText = 'Konfiguracja BLE zapisana pomyślnie!';
          bleLoaded = true;
        } else {
          toast.className = 'toast error';
          toast.innerText = 'Błąd zapisu BLE: ' + (result.message || '');
        }
      } catch (e) {
        toast.className = 'toast error';
        toast.innerText = 'Błąd połączenia z modułem!';
      }
      setTimeout(() => { toast.style.display = 'none'; }, 4500);
    }

    async function triggerBleScan() {
      const toast = document.getElementById('bleToast');
      toast.style.display = 'block';
      toast.className = 'toast info';
      toast.innerText = 'Wysyłanie polecenia skanowania BLE...';

      try {
        const res = await fetch('/api/ble/scan', { method: 'POST' });
        const result = await res.json();
        toast.className = result.success ? 'toast success' : 'toast error';
        toast.innerText = result.message || 'Skanowanie rozpoczęte';
        setTimeout(fetchStatus, 400);
      } catch (e) {
        toast.className = 'toast error';
        toast.innerText = 'Błąd wywołania skanowania BLE!';
      }
      setTimeout(() => { toast.style.display = 'none'; }, 5000);
    }

    async function rebootWemos() {
      if (!confirm("Czy na pewno chcesz zrestartować moduł?")) return;
      try {
        const res = await fetch('/api/reboot', { method: 'POST' });
        const d = await res.json();
        alert(d.message || "Restartowanie modułu...");
        setTimeout(() => { location.reload(); }, 6000);
      } catch (e) {
        alert("Wysłano polecenie restartu. Ponowne łączenie za 6 sekund...");
        setTimeout(() => { location.reload(); }, 6000);
      }
    }

    async function submitBurnerSettings() {
      const fWork = document.getElementById('setFeederWork').value;
      const fPause = document.getElementById('setFeederPause').value;
      const fan = document.getElementById('setFanPower').value;
      const hWork = document.getElementById('setHoldWork').value;
      const hPause = document.getElementById('setHoldPause').value;
      const bWork = document.getElementById('setBlowWork').value;
      const bPause = document.getElementById('setBlowPause').value;
      const hystCO = document.getElementById('setHystCO').value;
      const hystCWU = document.getElementById('setHystCWU').value;
      const pStart = document.getElementById('setPumpStart').value;
      const toast = document.getElementById('burnerToast');

      toast.style.display = 'block';
      toast.className = 'toast';
      toast.innerText = 'Zapisywanie nastaw w sterowniku i pamięci Wemos...';

      let params = [];
      if (fWork !== '') params.push(`czas_podawania=${encodeURIComponent(fWork)}`);
      if (fPause !== '') params.push(`przerwa_podawania=${encodeURIComponent(fPause)}`);
      if (fan !== '') params.push(`sila_nadmuchu=${encodeURIComponent(fan)}`);
      if (hWork !== '') params.push(`praca_podtrzymania=${encodeURIComponent(hWork)}`);
      if (hPause !== '') params.push(`przerwa_podtrzymania=${encodeURIComponent(hPause)}`);
      if (bWork !== '') params.push(`wentylator_praca=${encodeURIComponent(bWork)}`);
      if (bPause !== '') params.push(`wentylator_przerwa=${encodeURIComponent(bPause)}`);
      if (hystCO !== '') params.push(`histereza_co=${encodeURIComponent(hystCO)}`);
      if (hystCWU !== '') params.push(`histereza_cwu=${encodeURIComponent(hystCWU)}`);
      if (pStart !== '') params.push(`temp_zalaczenia_pomp=${encodeURIComponent(pStart)}`);

      if (params.length === 0) {
        toast.className = 'toast info';
        toast.innerText = 'Brak parametrów do zapisu.';
        setTimeout(() => { toast.style.display = 'none'; }, 4000);
        return;
      }

      try {
        const res = await fetch(`/api/set?${params.join('&')}`, { method: 'POST' });
        const result = await res.json();
        if (result.success) {
          toast.className = 'toast success';
          toast.innerText = result.message || 'Nastawy zapisane pomyślnie!';
        } else {
          toast.className = 'toast error';
          toast.innerText = 'Błąd zapisu: ' + (result.message || 'Niepowodzenie');
        }
      } catch (e) {
        toast.className = 'toast error';
        toast.innerText = 'Błąd połączenia z modułem Wemos!';
      }

      setTimeout(() => { toast.style.display = 'none'; }, 5000);
    }

    // ========================================================================
    // WYKRES LINIOWY HISTORII TEMPERATURY BLE (OFFLINE HTML5 CANVAS)
    // ========================================================================
    let lastBleHistoryCount = -1;
    let bleHistoryData = null;
    let bleHoverIdx = -1;
    let bleChartCoords = [];

    try {
      const savedLim = localStorage.getItem('bleChartLimit');
      if (savedLim && document.getElementById('bleChartLimit').querySelector(`option[value="${savedLim}"]`)) {
        document.getElementById('bleChartLimit').value = savedLim;
      }
    } catch (e) {}

    function onBleChartLimitChange() {
      const lim = document.getElementById('bleChartLimit').value;
      try { localStorage.setItem('bleChartLimit', lim); } catch (e) {}
      bleHoverIdx = -1;
      fetchBleHistory();
    }

    async function fetchBleHistory() {
      try {
        const lim = document.getElementById('bleChartLimit').value || '120';
        const res = await fetchWithTimeout(`/api/ble/history?limit=${encodeURIComponent(lim)}`);
        if (!res.ok) return;
        const d = await res.json();
        d._fetchedAtMs = Date.now();
        bleHistoryData = d;
        drawBleChart();
      } catch (e) {}
    }

    function formatClockTime(uptimeSec, serverNowSec, fetchedAtMs, withSeconds = false) {
      if (typeof serverNowSec === 'number' && fetchedAtMs) {
        const dt = new Date(fetchedAtMs - Math.max(0, serverNowSec - uptimeSec) * 1000);
        const hh = String(dt.getHours()).padStart(2, '0');
        const mm = String(dt.getMinutes()).padStart(2, '0');
        if (!withSeconds) return `${hh}:${mm}`;
        const ss = String(dt.getSeconds()).padStart(2, '0');
        return `${hh}:${mm}:${ss}`;
      }
      const m = Math.floor(uptimeSec / 60);
      return `${m}m`;
    }

    function drawBleChart() {
      const canvas = document.getElementById('bleChartCanvas');
      const statsEl = document.getElementById('bleChartStats');
      const tooltipEl = document.getElementById('bleChartTooltip');
      if (!canvas || !canvas.getContext) return;

      const rect = canvas.parentElement.getBoundingClientRect();
      if (rect.width < 20 || rect.height < 20) return;

      const dpr = Math.min(window.devicePixelRatio || 1, 2);
      canvas.width = Math.round(rect.width * dpr);
      canvas.height = Math.round(rect.height * dpr);

      const ctx = canvas.getContext('2d');
      ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
      const w = rect.width;
      const h = rect.height;
      ctx.clearRect(0, 0, w, h);

      const d = bleHistoryData;
      const vals = (d && Array.isArray(d.v)) ? d.v : [];
      const times = (d && Array.isArray(d.t)) ? d.t : [];
      const hums = (d && Array.isArray(d.h)) ? d.h : [];

      if (vals.length === 0) {
        bleChartCoords = [];
        if (tooltipEl) tooltipEl.style.display = 'none';
        if (statsEl) statsEl.innerText = 'Brak zapisanych odczytów BLE w bieżącej sesji (pierwszy odczyt za ok. 20 s od startu).';
        ctx.fillStyle = '#94a3b8';
        ctx.font = '13px -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif';
        ctx.textAlign = 'center';
        ctx.textBaseline = 'middle';
        ctx.fillText('Oczekiwanie na pierwsze odczyty z czujnika Xiaomi BLE...', w / 2, h / 2);
        return;
      }

      let minV = vals[0], maxV = vals[0], sumV = 0;
      for (let i = 0; i < vals.length; i++) {
        if (vals[i] < minV) minV = vals[i];
        if (vals[i] > maxV) maxV = vals[i];
        sumV += vals[i];
      }
      const avgV = sumV / vals.length;
      if (statsEl) {
        statsEl.innerText = `Min: ${minV.toFixed(1)}°C • Śr: ${avgV.toFixed(1)}°C • Maks: ${maxV.toFixed(1)}°C | Wyświetlono: ${vals.length} z ${d.total || vals.length} (bufor maks. ${d.capacity || 1440})`;
      }

      // Margines wykresu
      const padL = 44, padR = 14, padT = 14, padB = 26;
      const plotW = Math.max(10, w - padL - padR);
      const plotH = Math.max(10, h - padT - padB);

      // Zaokrąglony zakres osi Y (minimum 1.5°C rozpiętości dla czytelności)
      let yMin = Math.floor((minV - 0.4) * 2) / 2;
      let yMax = Math.ceil((maxV + 0.4) * 2) / 2;
      if (yMax - yMin < 1.5) {
        const mid = (yMin + yMax) / 2;
        yMin = Math.floor((mid - 0.8) * 2) / 2;
        yMax = Math.ceil((mid + 0.8) * 2) / 2;
      }

      // Siatka pozioma + opisy osi Y
      const yTicks = 4;
      ctx.font = '11px -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif';
      ctx.textAlign = 'right';
      ctx.textBaseline = 'middle';
      for (let i = 0; i <= yTicks; i++) {
        const frac = i / yTicks;
        const y = padT + plotH - frac * plotH;
        const vLabel = (yMin + frac * (yMax - yMin)).toFixed(1) + '°';

        ctx.strokeStyle = 'rgba(148, 163, 184, 0.16)';
        ctx.lineWidth = 1;
        ctx.setLineDash([4, 4]);
        ctx.beginPath();
        ctx.moveTo(padL, y);
        ctx.lineTo(w - padR, y);
        ctx.stroke();

        ctx.fillStyle = '#94a3b8';
        ctx.fillText(vLabel, padL - 6, y);
      }
      ctx.setLineDash([]);

      // Wyliczenie współrzędnych punktów
      bleChartCoords = [];
      for (let i = 0; i < vals.length; i++) {
        const x = (vals.length === 1)
          ? (padL + plotW / 2)
          : (padL + (i / (vals.length - 1)) * plotW);
        const y = padT + plotH - ((vals[i] - yMin) / (yMax - yMin)) * plotH;
        bleChartCoords.push({ x, y, v: vals[i], t: times[i], h: hums[i] });
      }

      // Wypełnienie pod linią
      if (bleChartCoords.length > 1) {
        const grad = ctx.createLinearGradient(0, padT, 0, padT + plotH);
        grad.addColorStop(0, 'rgba(56, 189, 248, 0.28)');
        grad.addColorStop(1, 'rgba(56, 189, 248, 0.01)');
        ctx.fillStyle = grad;
        ctx.beginPath();
        ctx.moveTo(bleChartCoords[0].x, padT + plotH);
        for (let i = 0; i < bleChartCoords.length; i++) {
          ctx.lineTo(bleChartCoords[i].x, bleChartCoords[i].y);
        }
        ctx.lineTo(bleChartCoords[bleChartCoords.length - 1].x, padT + plotH);
        ctx.closePath();
        ctx.fill();

        // Główna linia wykresu
        ctx.strokeStyle = '#38bdf8';
        ctx.lineWidth = 2.4;
        ctx.lineJoin = 'round';
        ctx.lineCap = 'round';
        ctx.beginPath();
        ctx.moveTo(bleChartCoords[0].x, bleChartCoords[0].y);
        for (let i = 1; i < bleChartCoords.length; i++) {
          ctx.lineTo(bleChartCoords[i].x, bleChartCoords[i].y);
        }
        ctx.stroke();
      }

      // Punkty pomiarowe (gdy jest <= 90 odczytów)
      if (bleChartCoords.length <= 90) {
        for (let i = 0; i < bleChartCoords.length; i++) {
          ctx.fillStyle = '#0f172a';
          ctx.strokeStyle = '#38bdf8';
          ctx.lineWidth = 2;
          ctx.beginPath();
          ctx.arc(bleChartCoords[i].x, bleChartCoords[i].y, bleChartCoords.length === 1 ? 5 : 3, 0, Math.PI * 2);
          ctx.fill();
          ctx.stroke();
        }
      }

      // Etykiety osi X (czas)
      ctx.fillStyle = '#94a3b8';
      ctx.font = '11px -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif';
      ctx.textBaseline = 'top';
      const xLabelCount = Math.min(5, bleChartCoords.length);
      for (let i = 0; i < xLabelCount; i++) {
        const idx = (xLabelCount === 1) ? 0 : Math.round((i / (xLabelCount - 1)) * (bleChartCoords.length - 1));
        const pt = bleChartCoords[idx];
        const lbl = formatClockTime(pt.t, d.now, d._fetchedAtMs, false);
        ctx.textAlign = (i === 0 && xLabelCount > 1) ? 'left' : ((i === xLabelCount - 1 && xLabelCount > 1) ? 'right' : 'center');
        ctx.fillText(lbl, pt.x, padT + plotH + 7);
      }

      // Podświetlenie wybranego punktu (hover / dotyk)
      if (bleHoverIdx >= 0 && bleHoverIdx < bleChartCoords.length) {
        const pt = bleChartCoords[bleHoverIdx];
        ctx.strokeStyle = 'rgba(249, 115, 22, 0.7)';
        ctx.lineWidth = 1.2;
        ctx.setLineDash([3, 3]);
        ctx.beginPath();
        ctx.moveTo(pt.x, padT);
        ctx.lineTo(pt.x, padT + plotH);
        ctx.stroke();
        ctx.setLineDash([]);

        ctx.fillStyle = '#f97316';
        ctx.strokeStyle = '#ffffff';
        ctx.lineWidth = 2;
        ctx.beginPath();
        ctx.arc(pt.x, pt.y, 5, 0, Math.PI * 2);
        ctx.fill();
        ctx.stroke();

        if (tooltipEl) {
          const timeStr = formatClockTime(pt.t, d.now, d._fetchedAtMs, true);
          const humStr = (typeof pt.h === 'number' && pt.h > 0) ? ` • ${pt.h}%` : '';
          tooltipEl.innerHTML = `<strong>${pt.v.toFixed(2)} °C</strong>${humStr}<br><span style="color:#94a3b8">${timeStr}</span>`;
          tooltipEl.style.display = 'block';
          const tx = (pt.x > w * 0.65) ? Math.max(8, pt.x - 115) : Math.min(w - 115, pt.x + 12);
          const ty = Math.max(6, Math.min(h - 52, pt.y - 24));
          tooltipEl.style.left = tx + 'px';
          tooltipEl.style.top = ty + 'px';
        }
      } else if (tooltipEl) {
        tooltipEl.style.display = 'none';
      }
    }

    function handleBleChartPointer(clientX) {
      if (!bleChartCoords || bleChartCoords.length === 0) return;
      const canvas = document.getElementById('bleChartCanvas');
      if (!canvas) return;
      const rect = canvas.getBoundingClientRect();
      const relX = clientX - rect.left;
      let bestIdx = 0;
      let bestDist = Infinity;
      for (let i = 0; i < bleChartCoords.length; i++) {
        const dist = Math.abs(bleChartCoords[i].x - relX);
        if (dist < bestDist) {
          bestDist = dist;
          bestIdx = i;
        }
      }
      if (bleHoverIdx !== bestIdx) {
        bleHoverIdx = bestIdx;
        drawBleChart();
      }
    }

    (function initBleChartEvents() {
      const canvas = document.getElementById('bleChartCanvas');
      if (!canvas) return;
      canvas.addEventListener('mousemove', (e) => handleBleChartPointer(e.clientX));
      canvas.addEventListener('touchstart', (e) => {
        if (e.touches && e.touches[0]) handleBleChartPointer(e.touches[0].clientX);
      }, { passive: true });
      canvas.addEventListener('touchmove', (e) => {
        if (e.touches && e.touches[0]) handleBleChartPointer(e.touches[0].clientX);
      }, { passive: true });
      canvas.addEventListener('mouseleave', () => {
        bleHoverIdx = -1;
        drawBleChart();
      });
      window.addEventListener('resize', drawBleChart);
    })();

    async function submitCloudSettings() {
      const wEn = document.getElementById('wifiEnabledCheck').checked ? '1' : '0';
      const ssid = document.getElementById('wifiSsidInp').value.trim();
      const pass = document.getElementById('wifiPassInp').value;
      const url = document.getElementById('fbUrlInp').value.trim();
      const sec = document.getElementById('fbSecretInp').value.trim();
      const en = document.getElementById('cloudEnabledCheck').checked ? '1' : '0';
      const fbHist = document.getElementById('fbHistIntervalInp').value || '1';
      const mHost = document.getElementById('mqttHostInp').value.trim();
      const mPort = document.getElementById('mqttPortInp').value.trim() || '1883';
      const mUser = document.getElementById('mqttUserInp').value.trim();
      const mPass = document.getElementById('mqttPassInp').value;
      const mPrefix = document.getElementById('mqttPrefixInp').value.trim() || 'defro_k1p4';
      const mEn = document.getElementById('mqttEnabledCheck').checked ? '1' : '0';
      const mTls = document.getElementById('mqttTlsCheck').checked ? '1' : '0';
      const toast = document.getElementById('cloudToast');

      toast.style.display = 'block';
      toast.className = 'toast';
      toast.innerText = 'Zapisywanie ustawień WiFi, chmury Firebase i MQTT...';

      let q = `wifi_enabled=${wEn}&wifi_ssid=${encodeURIComponent(ssid)}&cloud_enabled=${en}&fb_url=${encodeURIComponent(url)}&fb_hist_interval=${encodeURIComponent(fbHist)}`;
      q += `&mqtt_enabled=${mEn}&mqtt_host=${encodeURIComponent(mHost)}&mqtt_port=${encodeURIComponent(mPort)}&mqtt_tls=${mTls}&mqtt_user=${encodeURIComponent(mUser)}&mqtt_prefix=${encodeURIComponent(mPrefix)}`;
      if (pass.length > 0) q += `&wifi_pass=${encodeURIComponent(pass)}`;
      if (sec.length > 0) q += `&fb_secret=${encodeURIComponent(sec)}`;
      if (mPass.length > 0) q += `&mqtt_pass=${encodeURIComponent(mPass)}`;

      try {
        const res = await fetchWithTimeout('/api/set', {
          method: 'POST',
          headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
          body: q
        }, 8000);
        const result = await res.json();
        if (result.success) {
          toast.className = 'toast success';
          toast.innerText = 'Ustawienia zapisane w pamięci modułu!';
          cloudLoaded = false;
          document.getElementById('wifiPassInp').value = '';
          document.getElementById('fbSecretInp').value = '';
          document.getElementById('mqttPassInp').value = '';
          setTimeout(fetchStatus, 350);
        } else {
          toast.className = 'toast error';
          toast.innerText = 'Błąd zapisu: ' + (result.message || '');
        }
      } catch (e) {
        toast.className = 'toast error';
        toast.innerText = 'Błąd komunikacji z modułem!';
      }
      setTimeout(() => { toast.style.display = 'none'; }, 5000);
    }

    // ========================================================================
    // BEZPRZEWODOWA AKTUALIZACJA FIRMWARE (WEB OTA)
    // ========================================================================
    let otaUploading = false;

    function startOtaUpload() {
      if (otaUploading) return;
      const fileInp = document.getElementById('otaFileInp');
      const toast = document.getElementById('otaToast');
      const progWrap = document.getElementById('otaProgressWrap');
      const progBar = document.getElementById('otaProgressBar');
      const progPct = document.getElementById('otaProgressPct');
      const progLbl = document.getElementById('otaProgressLabel');
      const btn = document.getElementById('otaUploadBtn');

      if (!fileInp || !fileInp.files || fileInp.files.length === 0) {
        toast.style.display = 'block';
        toast.className = 'toast error';
        toast.innerText = 'Najpierw wybierz plik firmware.bin z dysku!';
        setTimeout(() => { toast.style.display = 'none'; }, 4000);
        return;
      }

      const file = fileInp.files[0];
      if (!file.name.toLowerCase().endsWith('.bin')) {
        if (!confirm(`Wybrany plik "${file.name}" nie ma rozszerzenia .bin. Czy na pewno kontynuować?`)) return;
      }

      otaUploading = true;
      btn.disabled = true;
      btn.style.opacity = '0.6';
      toast.style.display = 'none';
      progWrap.style.display = 'block';
      progBar.style.width = '0%';
      progBar.style.background = 'var(--info)';
      progPct.innerText = '0%';
      progLbl.innerText = `Wysyłanie (${(file.size / 1024).toFixed(0)} KB)... Nie wyłączaj zasilania!`;

      const formData = new FormData();
      formData.append('firmware', file, file.name);

      const xhr = new XMLHttpRequest();
      xhr.open('POST', '/api/ota', true);
      xhr.timeout = 120000;

      xhr.upload.onprogress = function (e) {
        if (e.lengthComputable && e.total > 0) {
          const pct = Math.min(100, Math.round((e.loaded / e.total) * 100));
          progBar.style.width = pct + '%';
          progPct.innerText = pct + '%';
          if (pct >= 100) {
            progLbl.innerText = 'Zapisywanie i weryfikacja sumy kontrolnej w pamięci Flash...';
          }
        }
      };

      xhr.onload = function () {
        otaUploading = false;
        btn.disabled = false;
        btn.style.opacity = '1';
        let resJson = null;
        try { resJson = JSON.parse(xhr.responseText); } catch (err) {}

        if (xhr.status === 200 && resJson && resJson.success) {
          progBar.style.width = '100%';
          progBar.style.background = 'var(--success)';
          progPct.innerText = '100%';
          progLbl.innerText = 'Gotowe! Trwa ponowne uruchamianie ESP32-C3...';
          toast.style.display = 'block';
          toast.className = 'toast success';
          toast.innerText = (resJson.message || 'Aktualizacja wgrana!') + ' Strona odświeży się automatycznie za 10 s.';
          setTimeout(() => { location.reload(); }, 10000);
        } else {
          progBar.style.background = 'var(--danger)';
          progLbl.innerText = 'Aktualizacja nie powiodła się';
          toast.style.display = 'block';
          toast.className = 'toast error';
          toast.innerText = (resJson && resJson.message) ? resJson.message : ('Błąd HTTP ' + xhr.status);
        }
      };

      xhr.onerror = xhr.ontimeout = function () {
        otaUploading = false;
        btn.disabled = false;
        btn.style.opacity = '1';
        progBar.style.background = 'var(--danger)';
        progLbl.innerText = 'Przerwano transmisję';
        toast.style.display = 'block';
        toast.className = 'toast error';
        toast.innerText = 'Utracono połączenie podczas wysyłania aktualizacji OTA.';
      };

      xhr.send(formData);
    }

    // Sekwencyjny polling statusu, błędów CRC, historii BLE i ramek
    async function pollDashboard() {
      if (otaUploading) {
        setTimeout(pollDashboard, 2500);
        return;
      }
      const statusData = await fetchStatus();
      if (statusData) {
        if (lastServerFrameCount >= 0 && statusData.frame_count < lastServerFrameCount) {
          lastFrameId = 0;
        }
        if (lastServerErrorCount >= 0 && statusData.error_count < lastServerErrorCount) {
          lastErrorId = 0;
          seenErrorIds.clear();
        }
        if ((lastErrorId === 0 && statusData.error_count > 0) ||
            (lastServerErrorCount >= 0 && statusData.error_count !== lastServerErrorCount)) {
          await fetchErrors();
        }
        if (statusData.ble_available && typeof statusData.ble_history_count === 'number' &&
            statusData.ble_history_count !== lastBleHistoryCount) {
          lastBleHistoryCount = statusData.ble_history_count;
          await fetchBleHistory();
        }
        lastServerFrameCount = statusData.frame_count;
        lastServerErrorCount = statusData.error_count;
      }
      await fetchFrames();
      setTimeout(pollDashboard, 2500);
    }
    pollDashboard();
  </script>
</body>
</html>
)rawliteral";

#endif // WEB_PAGE_H
