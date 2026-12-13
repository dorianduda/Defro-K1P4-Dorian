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

    .alarm-banner {
      display: none;
      background: linear-gradient(135deg, rgba(127, 29, 29, 0.92), rgba(153, 27, 27, 0.85));
      border: 1px solid #ef4444;
      border-radius: 12px;
      padding: 14px 18px;
      margin-bottom: 18px;
      box-shadow: 0 6px 20px rgba(239, 68, 68, 0.25);
    }
    .alarm-banner.show { display: block; }
    .alarm-code-pill {
      display: inline-block;
      background: #ef4444;
      color: #fff;
      font-weight: 800;
      font-size: 0.82rem;
      padding: 3px 10px;
      border-radius: 999px;
      letter-spacing: 0.4px;
    }
    .alarm-hist-row {
      display: flex;
      justify-content: space-between;
      align-items: center;
      flex-wrap: wrap;
      gap: 8px;
      padding: 8px 10px;
      background: #0f172a;
      border-left: 3px solid #ef4444;
      border-radius: 6px;
      font-size: 0.82rem;
    }
    .alarm-hist-row.cleared { border-left-color: #22c55e; opacity: 0.85; }
    .alarm-cat-btn {
      background: #0f172a;
      border: 1px solid var(--card-border);
      color: var(--text-muted);
      padding: 4px 10px;
      border-radius: 999px;
      font-size: 0.76rem;
      font-weight: 600;
      cursor: pointer;
    }
    .alarm-cat-btn.active {
      background: rgba(249, 115, 22, 0.2);
      border-color: var(--primary);
      color: #fed7aa;
    }
    .alarm-guide-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));
      gap: 10px;
      max-height: 320px;
      overflow-y: auto;
      padding-right: 4px;
    }
    .alarm-guide-item {
      background: #0f172a;
      border: 1px solid var(--card-border);
      border-radius: 8px;
      padding: 10px 12px;
      font-size: 0.8rem;
      line-height: 1.45;
    }
    .sched-day-btn {
      background: #0f172a;
      border: 1px solid var(--card-border);
      color: var(--text-muted);
      padding: 5px 9px;
      border-radius: 6px;
      font-size: 0.78rem;
      font-weight: 700;
      cursor: pointer;
    }
    .sched-day-btn.active {
      background: rgba(59, 130, 246, 0.25);
      border-color: #3b82f6;
      color: #dbeafe;
    }
    .sched-row {
      display: flex;
      justify-content: space-between;
      align-items: center;
      flex-wrap: wrap;
      gap: 10px;
      padding: 10px 12px;
      background: #0f172a;
      border: 1px solid var(--card-border);
      border-left: 3px solid #475569;
      border-radius: 8px;
      font-size: 0.84rem;
    }
    .sched-row.active {
      border-left-color: #22c55e;
      background: rgba(20, 83, 45, 0.35);
      border-color: rgba(34, 197, 94, 0.45);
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

    <!-- Aktywny baner alarmowy pieca -->
    <div id="alarmBanner" class="alarm-banner">
      <div style="display: flex; justify-content: space-between; align-items: flex-start; flex-wrap: wrap; gap: 10px;">
        <div style="display: flex; align-items: center; gap: 10px; flex-wrap: wrap;">
          <span class="alarm-code-pill" id="alarmBannerCode">ALARM</span>
          <strong id="alarmBannerTitle" style="font-size: 1.05rem; color: #fff;">Wykryto alarm kotła</strong>
          <span id="alarmBannerMeta" style="font-size: 0.8rem; color: #fecaca;"></span>
        </div>
        <div style="display: flex; gap: 8px; flex-wrap: wrap;">
          <button type="button" class="log-btn" onclick="document.getElementById('alarmsCard').scrollIntoView({behavior:'smooth'})">📜 Szczegóły i wskazówki</button>
          <button type="button" class="log-btn" onclick="dismissAlarmBanner()">🔕 Ukryj baner</button>
        </div>
      </div>
      <div id="alarmBannerHint" style="margin-top: 8px; font-size: 0.84rem; color: #fee2e2; line-height: 1.45;"></div>
    </div>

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

      <!-- Harmonogram zmian nastawów C.O. i Zaworu 3-/4-dr. -->
      <div class="card" id="scheduleCard" style="grid-column: 1 / -1;">
        <div class="card-header">
          <span class="card-title">🕒 Harmonogram Zmian Nastawów (C.O. i Zawór 3-/4-dr.)</span>
          <div style="display: flex; align-items: center; gap: 8px; flex-wrap: wrap;">
            <span class="pill off" id="schedClockBadge">🕒 --:-- (Brak czasu)</span>
            <button type="button" class="log-btn" onclick="syncBrowserTime(true)" title="Ustaw zegar ze swojego telefonu/komputera">🕒 Ustaw czas z urządzenia</button>
          </div>
        </div>

        <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 10px; margin-bottom: 12px; background: rgba(15,23,42,0.6); padding: 10px 12px; border-radius: 8px; border: 1px solid var(--card-border);">
          <label style="display: inline-flex; align-items: center; gap: 8px; cursor: pointer; color: #fff; margin: 0;">
            <input type="checkbox" id="schedEnabledCheck" onchange="toggleMasterSchedule()">
            <strong>Włącz harmonogram automatyczny</strong>
          </label>
          <span id="schedActiveInfo" style="font-size: 0.82rem; color: var(--text-muted);">Harmonogram wyłączony</span>
        </div>

        <div style="background: rgba(15,23,42,0.45); padding: 12px; border-radius: 8px; border: 1px solid var(--card-border); margin-bottom: 12px;">
          <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 10px; margin-bottom: 10px;">
            <div class="form-group">
              <label for="schedStartInp" style="font-size: 0.8rem;">Godzina od:</label>
              <input type="time" id="schedStartInp" value="06:30" style="width:100%;height:36px;background:#0f172a;border:1px solid var(--card-border);border-radius:6px;color:#fff;padding:0 8px;">
            </div>
            <div class="form-group">
              <label for="schedEndInp" style="font-size: 0.8rem;">Godzina do (obsługuje noc np. 22:00-06:00):</label>
              <input type="time" id="schedEndInp" value="16:00" style="width:100%;height:36px;background:#0f172a;border:1px solid var(--card-border);border-radius:6px;color:#fff;padding:0 8px;">
            </div>
            <div class="form-group">
              <label for="schedCoInp" style="font-size: 0.8rem;">Zadana C.O. (40-85 °C, puste = bez zmian):</label>
              <input type="number" id="schedCoInp" min="40" max="85" step="1" placeholder="np. 50" style="width:100%;height:36px;background:#0f172a;border:1px solid var(--card-border);border-radius:6px;color:#fff;padding:0 8px;">
            </div>
            <div class="form-group">
              <label for="schedValveInp" style="font-size: 0.8rem;">Zadana Zaworu 1 (15-85 °C, puste = bez zmian):</label>
              <input type="number" id="schedValveInp" min="15" max="85" step="1" placeholder="np. 35" style="width:100%;height:36px;background:#0f172a;border:1px solid var(--card-border);border-radius:6px;color:#fff;padding:0 8px;">
            </div>
            <div class="form-group">
              <label for="schedLabelInp" style="font-size: 0.8rem;">Nazwa (opcjonalnie):</label>
              <input type="text" id="schedLabelInp" maxlength="20" placeholder="np. Poza domem" style="width:100%;height:36px;background:#0f172a;border:1px solid var(--card-border);border-radius:6px;color:#fff;padding:0 8px;">
            </div>
          </div>

          <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 10px;">
            <div style="display: flex; align-items: center; gap: 6px; flex-wrap: wrap;">
              <div id="schedDaysBar" style="display: flex; gap: 4px; flex-wrap: wrap;"></div>
              <button type="button" class="log-btn" onclick="setSchedDaysPreset(127)">Codziennie</button>
              <button type="button" class="log-btn" onclick="setSchedDaysPreset(62)">Pn-Pt</button>
              <button type="button" class="log-btn" onclick="setSchedDaysPreset(65)">Weekend</button>
            </div>
            <div style="display: flex; gap: 8px; flex-wrap: wrap;">
              <button type="button" id="schedCancelEditBtn" class="log-btn" style="display:none;" onclick="cancelEditScheduleRule()">Anuluj</button>
              <button type="button" id="schedSaveRuleBtn" class="btn-submit" style="margin-top:0;width:auto;padding:8px 16px;" onclick="addOrUpdateScheduleRule()">➕ Dodaj do harmonogramu</button>
            </div>
          </div>
        </div>

        <div id="schedList" style="display: flex; flex-direction: column; gap: 8px;">
          <div style="color: var(--text-muted); font-size: 0.82rem; padding: 6px 0;">Brak reguł w harmonogramie. Dodaj pierwszą regułę powyżej.</div>
        </div>
        <div id="schedToast" class="toast"></div>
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

      <!-- Alarmy Kotła i Przewodnik K1Pv4 -->
      <div class="card" id="alarmsCard" style="grid-column: 1 / -1;">
        <div class="card-header">
          <span class="card-title">🚨 Alarmy Kotła i Diagnostyka (Defro K1Pv4)</span>
          <div id="alarmCardBadge" class="status-badge">
            <span class="status-dot"></span>
            <span id="alarmCardBadgeText">OK — Brak aktywnych alarmów</span>
          </div>
        </div>

        <div id="activeAlarmBox" style="display: none; background: rgba(127, 29, 29, 0.35); border: 1px solid rgba(239, 68, 68, 0.55); border-radius: 8px; padding: 12px 14px; margin-bottom: 14px;">
          <div style="display: flex; align-items: center; gap: 10px; flex-wrap: wrap; margin-bottom: 6px;">
            <span class="alarm-code-pill" id="activeAlarmCode">ALARM</span>
            <strong id="activeAlarmTitle" style="color: #fff; font-size: 1rem;"></strong>
            <span id="activeAlarmRaw" style="font-size: 0.78rem; color: #fca5a5;"></span>
          </div>
          <div id="activeAlarmHint" style="font-size: 0.84rem; color: #fee2e2; line-height: 1.5;"></div>
        </div>

        <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 8px; margin-bottom: 8px;">
          <span style="font-size: 0.85rem; font-weight: 600; color: #e2e8f0;">
            📜 Historia alarmów z sesji (wykryto: <strong id="alarmTotalCount">0</strong>)
          </span>
          <div style="display: flex; gap: 8px; flex-wrap: wrap;">
            <button type="button" class="log-btn" onclick="toggleAlarmGuide()">📖 Przewodnik kodów K1Pv4</button>
            <button type="button" class="log-btn" onclick="clearAlarmsHistory()">🧹 Wyczyść historię</button>
          </div>
        </div>

        <div id="alarmHistoryList" style="display: flex; flex-direction: column; gap: 6px; margin-bottom: 12px; max-height: 200px; overflow-y: auto;">
          <div style="color: var(--text-muted); font-size: 0.82rem; padding: 8px 0;">Brak zarejestrowanych alarmów w tej sesji.</div>
        </div>

        <div id="alarmGuidePanel" style="display: none; border-top: 1px solid var(--card-border); padding-top: 12px;">
          <div style="display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 10px; margin-bottom: 10px;">
            <div id="alarmCatBar" style="display: flex; gap: 6px; flex-wrap: wrap;"></div>
            <input type="text" id="alarmSearchInp" oninput="renderAlarmGuide()" placeholder="Szukaj kodu lub objawu (np. K18, A268, turbinka, STB)..."
                   style="width: 280px; max-width: 100%; height: 34px; background: #0f172a; border: 1px solid var(--card-border); border-radius: 6px; color: #fff; padding: 0 10px; font-size: 0.82rem;">
          </div>
          <div id="alarmGuideGrid" class="alarm-guide-grid"></div>
        </div>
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

      <!-- WiFi Domowe & Access Point (ESP32-C3) -->
      <div class="card" id="cloudCard" style="grid-column: 1 / -1; display: none;">
        <div class="card-header">
          <span class="card-title">📶 Połączenie z Siecią WiFi (Hotspot + Sieć Domowa)</span>
          <div id="cloudStatusBadge" class="status-badge offline">
            <span class="status-dot"></span>
            <span id="cloudStatusText">Tylko Hotspot (192.168.4.1)</span>
          </div>
        </div>
        <form id="cloudForm" onsubmit="event.preventDefault(); submitCloudSettings();">
          <div style="margin-bottom: 12px;">
            <label style="display: inline-flex; align-items: center; gap: 8px; cursor: pointer; color: #fff; margin: 0;">
              <input type="checkbox" id="wifiEnabledCheck" checked>
              <strong>Włącz połączenie z domowym WiFi (Hotspot 192.168.4.1 pozostaje zawsze aktywny)</strong>
            </label>
          </div>
          <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(240px, 1fr)); gap: 12px; margin-bottom: 14px;">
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
          </div>
          <div style="display: flex; justify-content: flex-end; align-items: center;">
            <button type="submit" class="btn-submit" style="margin-top: 0; width: auto; padding: 10px 18px;">💾 Zapisz ustawienia WiFi</button>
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

    async function fetchWithTimeout(url, options = {}, timeoutMs = 6500) {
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
        if (d.alarm_active) {
          boilerPill.innerText = `${d.alarm_label || 'ALARM'}: ${d.alarm_title || d.stan_sterownika_nazwa}`;
          boilerPill.className = 'pill off';
        } else {
          boilerPill.innerText = d.stan_sterownika_nazwa;
          boilerPill.className = d.stan_sterownika === 2 ? 'pill on' : ((d.stan_sterownika === 82 || d.stan_sterownika === 0x0052) ? 'pill warn' : 'pill off');
        }
        updateAlarmUI(d);
        updateScheduleStatusUI(d);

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
        const roomTempEl = document.getElementById('roomTempInp');
        if (roomTempEl && d.ble_available && d.ble_enabled && d.ble_connected && d.ble_temp > -90) {
          if (document.activeElement !== roomTempEl) {
            roomTempEl.value = d.ble_temp.toFixed(1);
          }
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

        // Karta WiFi Domowego & Hotspotu (widoczna na ESP32-C3)
        const cloudCard = document.getElementById('cloudCard');
        if (cloudCard) {
          cloudCard.style.display = d.ota_available ? 'block' : 'none';
          if (d.ota_available) {
            const cBadge = document.getElementById('cloudStatusBadge');
            const cText = document.getElementById('cloudStatusText');
            if (d.sta_connected) {
              cBadge.className = 'status-badge';
              cBadge.style.background = '';
              cBadge.style.color = '';
              cText.innerText = `WiFi STA: ${d.sta_ip} | AP: 192.168.4.1`;
            } else {
              cBadge.className = 'status-badge offline';
              cBadge.style.background = '';
              cBadge.style.color = '';
              cText.innerText = (d.wifi_enabled === false)
                ? 'WiFi STA wył. • Aktywny AP (192.168.4.1)'
                : (d.wifi_ssid ? `Łączenie z '${d.wifi_ssid}'... • AP: 192.168.4.1` : 'Tylko Hotspot AP (192.168.4.1)');
            }
            if (!cloudLoaded) {
              document.getElementById('wifiEnabledCheck').checked = (d.wifi_enabled !== false);
              if (d.wifi_ssid) document.getElementById('wifiSsidInp').value = d.wifi_ssid;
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
            if (allErrorsList.length > 5000) allErrorsList.shift();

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
            if (errConsole.childElementCount > 250) {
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

    let errArchiveLoaded = false;

    async function fetchRecentErrorsArchive() {
      errArchiveLoaded = true;
      try {
        const res = await fetchWithTimeout('/api/errors/recent');
        if (!res.ok) return;
        const txt = await res.text();
        if (!txt || !txt.trim()) return;
        const lines = txt.split(/\r?\n/).filter(l => l.trim().length > 0);
        if (lines.length === 0) return;

        const errConsole = document.getElementById('errConsole');
        const placeholder = document.getElementById('errPlaceholder');
        if (placeholder) placeholder.remove();

        lines.forEach(line => {
          allErrorsList.push(line);
          if (allErrorsList.length > 5000) allErrorsList.shift();
          const el = document.createElement('div');
          if (line.startsWith('#')) {
            el.className = 'log-entry';
            el.style.borderLeftColor = '#94a3b8';
            el.style.background = '#0f172a';
            el.innerHTML = `<div class="log-meta" style="color:#cbd5e1;">${line}</div>`;
          } else {
            el.className = 'log-entry err-entry';
            el.innerHTML = `<div class="log-meta"><span>ARCHIWUM FLASH</span><span class="log-tag tag-err">POPRZEDNIA SESJA</span></div><div class="log-hex">${line}</div>`;
          }
          errConsole.appendChild(el);
          if (errConsole.childElementCount > 250) {
            errConsole.removeChild(errConsole.firstElementChild);
          }
        });
        document.getElementById('errTotalCount').innerText = allErrorsList.length;
      } catch (e) {}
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
      const toast = document.getElementById('cloudToast');

      toast.style.display = 'block';
      toast.className = 'toast';
      toast.innerText = 'Zapisywanie ustawień WiFi...';

      let q = `wifi_enabled=${wEn}&wifi_ssid=${encodeURIComponent(ssid)}`;
      if (pass.length > 0) q += `&wifi_pass=${encodeURIComponent(pass)}`;

      try {
        const res = await fetchWithTimeout('/api/set', {
          method: 'POST',
          headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
          body: q
        }, 8000);
        const result = await res.json();
        if (result.success) {
          toast.className = 'toast success';
          toast.innerText = 'Ustawienia WiFi zapisane w pamięci modułu!';
          cloudLoaded = false;
          document.getElementById('wifiPassInp').value = '';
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

    // ========================================================================
    // ALARMY KOTŁA DEFRO K1Pv4 — DETEKCJA, HISTORIA I PRZEWODNIK KODÓW
    // ========================================================================
    const K1PV4_ALARMS = [
      { code: 'A11', nums: [11, 104], cat: 'Temperatury', title: 'Temperatura CO za duża (fabrycznie 90°C)', check: 'Czy pompa CO działa i nie jest zapowietrzona, przepływ w instalacji, zawory mieszające i termostaty pokojowe, ustawienia ochrony powrotu.', replace: 'Pompę CO, uszkodzony zawór mieszający, czujnik temperatury CO.' },
      { code: 'A10', nums: [10], cat: 'Czujniki', title: 'Czujnik CO uszkodzony', check: 'Przewód (przecięcie/zwarcie), wtyczkę czujnika PT1000 i rezystancję (ok. 1000 Ω przy 0°C).', replace: 'Czujnik PT1000 CO, przewód czujnika, moduł wejść temperatury.' },
      { code: 'A13', nums: [13], cat: 'Czujniki', title: 'Czujnik CWU uszkodzony', check: 'Przewód i wtyczkę czujnika bojlera CWU oraz rezystancję PT1000.', replace: 'Czujnik PT1000 CWU lub jego przewód.' },
      { code: 'A29', nums: [29, 41], cat: 'Czujniki', title: 'Czujnik zaworu 1 uszkodzony (zawór wbudowany obwód 1)', check: 'Przewód i wtyczkę czujnika na wyjściu zaworu mieszającego 1.', replace: 'Czujnik PT1000 zaworu 1 lub przewód.' },
      { code: 'A256', nums: [256], cat: 'Czujniki', title: 'Czujnik zaworu 2 uszkodzony (zawór wbudowany obwód 2)', check: 'Przewód i wtyczkę czujnika na wyjściu zaworu mieszającego 2.', replace: 'Czujnik PT1000 zaworu 2 lub przewód.' },
      { code: 'A19', nums: [19], cat: 'Czujniki', title: 'Czujnik powrotu uszkodzony', check: 'Wtyczkę, przewód i rezystancję czujnika temperatury powrotu.', replace: 'Czujnik PT1000 powrotu lub przewód.' },
      { code: 'A241 / A242', nums: [241, 242], cat: 'Czujniki', title: 'Czujnik C1 / C2 uszkodzony', check: 'Przewody, wtyczki i rezystancję czujników C1/C2.', replace: 'Czujnik PT1000 C1/C2 lub przewód.' },
      { code: 'A235', nums: [235, 206], cat: 'Czujniki', title: 'Czujnik zewnętrzny uszkodzony', check: 'Połączenie czujnika pogodowego na zewnątrz budynku i przewód.', replace: 'Czujnik zewnętrzny / pogodowy.' },
      { code: 'A272', nums: [272], cat: 'Rozpalanie', title: 'Rozpalanie niemożliwe – brak obrotów turbinki', check: 'Czy turbinka/dmuchawa jest podłączona, wtyczka nie jest odwrotnie, brak zablokowania mechanicznego przez pył lub nagar.', replace: 'Czujnik obrotów (Halla) lub całą turbinkę / wentylator.' },
      { code: 'K37', nums: [], cat: 'Rozpalanie', title: 'Zanik ognia w rozpalaniu', check: 'Jakość pelletu, czystość palnika, dawkę startową oraz siłę nadmuchu.', replace: 'Grzałkę (zapalarkę) lub fotokomórkę (czujnik ognia).' },
      { code: 'A17', nums: [17, 9, 25], cat: 'Rozpalanie', title: 'Nieudane rozpalanie / Temperatura CO nie rośnie', check: 'Pobór prądu grzałki, obecność pelletu, czystość palnika, drożność kanałów powietrznych i dawkę startową.', replace: 'Grzałkę, czujnik płomienia (fotokomórkę).' },
      { code: 'K18', nums: [], cat: 'Grzałki', title: 'Grzałka 1 uszkodzona', check: 'Przewody zasilające grzałki nr 1, bezpiecznik na płycie, pobór prądu i ustawienie liczby grzałek w menu.', replace: 'Grzałkę 1, przewód zasilający, moduł sterujący grzałkami.' },
      { code: 'K19', nums: [], cat: 'Grzałki', title: 'Grzałka 2 uszkodzona', check: 'Przewody zasilające grzałki nr 2, bezpiecznik i przerwę w obwodzie.', replace: 'Grzałkę 2, przewód zasilający, moduł sterujący grzałkami.' },
      { code: 'A268', nums: [268], cat: 'Grzałki', title: 'Obie grzałki uszkodzone (lub zapalarka uszkodzona)', check: 'Bezpieczniki topikowe na płycie głównej, konektory grzałek oraz rezystancję obu zapalarek.', replace: 'Grzałki, przewody zasilające, moduł wykonawczy grzałek.' },
      { code: 'K29', nums: [], cat: 'Ruszt', title: 'Ruszt wymaga czyszczenia (oczyszczenia)', check: 'Czy ruszt nie jest zablokowany, czy magnes jest na miejscu i czy czujnik Halla jest czysty.', replace: 'Czujnik Halla lub siłownik rusztu.' },
      { code: 'A16', nums: [16], cat: 'Ruszt', title: 'Ruszt zablokowany (Linak)', check: 'Czy ruszt nie jest zapchany żużlem/spiekami, czy siłownik nie jest przeciążony i okablowanie jest całe.', replace: 'Siłownik Linak lub moduł sterujący rusztem.' },
      { code: 'A271', nums: [271], cat: 'Ruszt', title: 'Brak podłączenia rusztu', check: 'Wtyczkę rusztu i ciągłość przewodu siłownika.', replace: 'Siłownik rusztu lub moduł sterujący.' },
      { code: 'A0', nums: [21, 205], cat: 'Komunikacja', title: 'Błąd komunikacji (panel ↔ sterownik / moduł)', check: 'Czy przewód RS jest prosty (nie krosowany), czy wtyczki RJ12 są dociśnięte, brak uszkodzeń kabla.', replace: 'Przewód RS, panel sterujący lub moduł główny.' },
      { code: 'ETH', nums: [], cat: 'Komunikacja', title: 'Alarm komunikacji Ethernet', check: 'Kabel RJ45, router, diody na module Ethernet i ustawienia sieciowe.', replace: 'Przewód sieciowy lub moduł Ethernet.' },
      { code: 'K36', nums: [], cat: 'Powrót', title: 'Brak czujnika powrotu', check: 'Podłączenie i ciągłość przewodu czujnika temperatury powrotu.', replace: 'Czujnik powrotu lub przewód.' },
      { code: 'K34', nums: [], cat: 'Powrót', title: 'Niska temperatura powrotu', check: 'Pompę kotłową, pracę zaworu 3D/4D oraz nastawy ochrony powrotu.', replace: 'Pompę kotłową lub siłownik zaworu mieszającego.' },
      { code: 'A24', nums: [24], cat: 'Bezpieczeństwo', title: 'Termik rozwarty (STB)', check: 'Czy kocioł ostygł (< 50°C), czy pompy mają przepływ; po ostygnięciu wciśnij przycisk resetu termika STB pod osłoną.', replace: 'Termik STB (nigdy go nie mostkuj!), pompę CO.' },
      { code: '12V', nums: [], cat: 'Bezpieczeństwo', title: 'Zwarcie 12V', check: 'Wszystkie urządzenia peryferyjne i czujniki zasilane z szyny 12V oraz ich przewody.', replace: 'Uszkodzony moduł zewnętrzny lub przewód.' },
      { code: 'ZATOR', nums: [76, 211], cat: 'Podajnik', title: 'Zator pelletu / Zablokowany podajnik / Prealarm ślimaka', check: 'Czy ślimak jest czysty, brak spieków w rurze podajnika, stan zawleczki, czujnika Halla i kondensatora silnika.', replace: 'Ślimak, kondensator rozruchowy lub motoreduktor.' },
      { code: 'K3', nums: [22], cat: 'Podajnik', title: 'Brak paliwa w zasobniku', check: 'Poziom pelletu/opału w zasobniku oraz działanie czujnika poziomu.', replace: 'Czujnik poziomu paliwa (jeśli zasobnik pełny).' },
      { code: 'A203 / A270', nums: [200, 203, 270, 28], cat: 'MOSFET / Płomień', title: 'Temperatura MOSFET za duża / Błąd wentylatora', check: 'Czy wentylator jest właściwego typu, kondensator pracy nadmuchu (np. 1 µF) oraz drożność kanałów powietrznych.', replace: 'Wentylator, kondensator, moduł MOSFET na płycie.' },
      { code: 'K30 / FOTO', nums: [18, 12], cat: 'MOSFET / Płomień', title: 'Zanik ognia w pracy / Alarm fotokomórki / Czujnik spalin', check: 'Obecność paliwa, czystość palnika i okienka fotokomórki z popiołu, minimalny nadmuch.', replace: 'Fotokomórkę (czujnik jasności), czujnik spalin lub grzałkę.' },
      { code: 'DRZWI', nums: [23], cat: 'MOSFET / Płomień', title: 'Drzwi otwarte (kontaktron)', check: 'Domknięcie drzwiczek kotła/zasobnika oraz poprawność działania wyłącznika krańcowego (kontaktronu).', replace: 'Wyłącznik krańcowy / kontaktron.' }
    ];

    let activeAlarmCat = 'Wszystkie';
    let dismissedAlarmKey = '';
    let lastAlarmCount = -1;
    let lastAlarmActive = null;

    function findAlarmMeta(codeNum, codeLabel) {
      if (typeof codeNum === 'number' && codeNum > 0) {
        const byNum = K1PV4_ALARMS.find(a => a.nums.includes(codeNum));
        if (byNum) return byNum;
      }
      if (codeLabel) {
        const up = String(codeLabel).toUpperCase();
        const byCode = K1PV4_ALARMS.find(a => a.code.toUpperCase().includes(up));
        if (byCode) return byCode;
      }
      return null;
    }

    function dismissAlarmBanner() {
      const banner = document.getElementById('alarmBanner');
      if (banner) {
        dismissedAlarmKey = banner.dataset.alarmKey || 'dismissed';
        banner.classList.remove('show');
      }
    }

    function updateAlarmUI(d) {
      const banner = document.getElementById('alarmBanner');
      const cardBadge = document.getElementById('alarmCardBadge');
      const cardBadgeText = document.getElementById('alarmCardBadgeText');
      const activeBox = document.getElementById('activeAlarmBox');
      const totalEl = document.getElementById('alarmTotalCount');
      if (totalEl && typeof d.alarm_count === 'number') {
        totalEl.innerText = d.alarm_count;
      }

      if (d.alarm_active) {
        const meta = findAlarmMeta(d.alarm_code, d.alarm_label);
        const codeTxt = d.alarm_label || ('A' + d.alarm_code);
        const titleTxt = d.alarm_title || (meta ? meta.title : 'Alarm sterownika kotła');
        const hintHtml = meta
          ? `<strong>Najpierw sprawdź:</strong> ${meta.check}<br><strong>Jeśli nie pomaga — wymień:</strong> ${meta.replace}`
          : `Sprawdź ekran sterownika K1Pv4 (kod rejestru 0x157C = ${d.stan_sterownika} / 0x${Number(d.stan_sterownika || 0).toString(16).toUpperCase()}) oraz Przewodnik kodów poniżej.`;
        const tempPart = (typeof d.temp_co === 'number' && d.temp_co > -90) ? `CO: ${d.temp_co.toFixed(1)}°C` : '';
        const alarmKey = `${codeTxt}_${d.alarm_count || 0}`;

        if (banner) {
          banner.dataset.alarmKey = alarmKey;
          document.getElementById('alarmBannerCode').innerText = codeTxt;
          document.getElementById('alarmBannerTitle').innerText = titleTxt;
          document.getElementById('alarmBannerMeta').innerText = tempPart;
          document.getElementById('alarmBannerHint').innerHTML = hintHtml;
          if (dismissedAlarmKey !== alarmKey) {
            banner.classList.add('show');
          }
        }
        if (cardBadge && cardBadgeText) {
          cardBadge.className = 'status-badge offline';
          cardBadgeText.innerText = `ALARM: ${codeTxt}`;
        }
        if (activeBox) {
          activeBox.style.display = 'block';
          document.getElementById('activeAlarmCode').innerText = codeTxt;
          document.getElementById('activeAlarmTitle').innerText = titleTxt;
          document.getElementById('activeAlarmRaw').innerText = `Rejestr 0x157C: ${d.stan_sterownika} (0x${Number(d.stan_sterownika || 0).toString(16).toUpperCase()}) ${tempPart}`;
          document.getElementById('activeAlarmHint').innerHTML = hintHtml;
        }
      } else {
        dismissedAlarmKey = '';
        if (banner) banner.classList.remove('show');
        if (activeBox) activeBox.style.display = 'none';
        if (cardBadge && cardBadgeText) {
          cardBadge.className = 'status-badge';
          cardBadgeText.innerText = 'OK — Brak aktywnych alarmów';
        }
      }
    }

    async function fetchAlarms() {
      try {
        const res = await fetchWithTimeout('/api/alarms');
        if (!res.ok) return;
        const data = await res.json();
        const box = document.getElementById('alarmHistoryList');
        if (!box) return;
        if (!data.alarms || data.alarms.length === 0) {
          box.innerHTML = '<div style="color: var(--text-muted); font-size: 0.82rem; padding: 8px 0;">Brak zarejestrowanych alarmów w tej sesji.</div>';
          return;
        }
        box.innerHTML = data.alarms.map(a => {
          const sec = (a.t / 1000).toFixed(0);
          const coStr = (typeof a.temp_co === 'number' && a.temp_co > -90) ? ` • CO: ${a.temp_co.toFixed(1)}°C` : '';
          const stateBadge = a.cleared
            ? `<span class="pill on" style="font-size:0.68rem;">USTĄPIŁ (+${(a.ct/1000).toFixed(0)}s)</span>`
            : `<span class="pill off" style="font-size:0.68rem;">AKTYWNY</span>`;
          return `<div class="alarm-hist-row ${a.cleared ? 'cleared' : ''}">
            <div><strong style="color:#fca5a5;">${a.label}</strong> — <span style="color:#f8fafc;">${a.title}</span> <span style="color:var(--text-muted);font-size:0.75rem;">(+${sec}s${coStr})</span></div>
            <div>${stateBadge}</div>
          </div>`;
        }).join('');
      } catch (e) {}
    }

    async function clearAlarmsHistory() {
      try {
        const res = await fetchWithTimeout('/api/alarms/clear', { method: 'POST' });
        if (res.ok) {
          lastAlarmCount = 0;
          await fetchAlarms();
        }
      } catch (e) {}
    }

    function toggleAlarmGuide() {
      const panel = document.getElementById('alarmGuidePanel');
      if (!panel) return;
      const open = (panel.style.display === 'none');
      panel.style.display = open ? 'block' : 'none';
      if (open) renderAlarmGuide();
    }

    function setAlarmCat(cat) {
      activeAlarmCat = cat;
      renderAlarmGuide();
    }

    function renderAlarmGuide() {
      const catBar = document.getElementById('alarmCatBar');
      const grid = document.getElementById('alarmGuideGrid');
      if (!catBar || !grid) return;

      const cats = ['Wszystkie', ...Array.from(new Set(K1PV4_ALARMS.map(a => a.cat)))];
      catBar.innerHTML = cats.map(c =>
        `<button type="button" class="alarm-cat-btn ${c === activeAlarmCat ? 'active' : ''}" onclick="setAlarmCat('${c}')">${c}</button>`
      ).join('');

      const q = (document.getElementById('alarmSearchInp')?.value || '').trim().toLowerCase();
      const filtered = K1PV4_ALARMS.filter(a => {
        if (activeAlarmCat !== 'Wszystkie' && a.cat !== activeAlarmCat) return false;
        if (!q) return true;
        return `${a.code} ${a.cat} ${a.title} ${a.check} ${a.replace}`.toLowerCase().includes(q);
      });

      if (filtered.length === 0) {
        grid.innerHTML = '<div style="color:var(--text-muted);font-size:0.82rem;">Brak pasujących kodów alarmów.</div>';
        return;
      }

      grid.innerHTML = filtered.map(a => `
        <div class="alarm-guide-item">
          <div style="display:flex;justify-content:space-between;align-items:center;gap:6px;margin-bottom:4px;">
            <strong style="color:#fca5a5;">${a.code}</strong>
            <span style="font-size:0.7rem;color:#94a3b8;">${a.cat}</span>
          </div>
          <div style="font-weight:600;color:#f8fafc;margin-bottom:4px;">${a.title}</div>
          <div style="color:#cbd5e1;font-size:0.76rem;"><strong>Sprawdź:</strong> ${a.check}</div>
          <div style="color:#94a3b8;font-size:0.75rem;margin-top:2px;"><strong>Wymień:</strong> ${a.replace}</div>
        </div>
      `).join('');
    }

    // Sekwencyjny polling statusu, błędów CRC, alarmów, historii BLE i ramek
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
        if ((typeof statusData.alarm_count === 'number' && statusData.alarm_count !== lastAlarmCount) ||
            statusData.alarm_active !== lastAlarmActive) {
          lastAlarmCount = statusData.alarm_count;
          lastAlarmActive = !!statusData.alarm_active;
          await fetchAlarms();
        }
        if (!errArchiveLoaded) {
          await fetchRecentErrorsArchive();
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
        if (!schedLoaded) {
          await fetchSchedule();
        }
        lastServerFrameCount = statusData.frame_count;
        lastServerErrorCount = statusData.error_count;
      }
      await fetchFrames();
      setTimeout(pollDashboard, 2500);
    }

    // ========================================================================
    // HARMONOGRAM ZMIAN NASTAWÓW (C.O. ORAZ ZAWÓR 3-/4-DROŻNY)
    // ========================================================================
    const SCHED_DAYS = [
      { bit: 1, name: 'Pn' },
      { bit: 2, name: 'Wt' },
      { bit: 3, name: 'Śr' },
      { bit: 4, name: 'Cz' },
      { bit: 5, name: 'Pt' },
      { bit: 6, name: 'Sb' },
      { bit: 0, name: 'Nd' }
    ];
    let schedState = { enabled: false, rules: [], active_idx: -1 };
    let schedFormDaysMask = 127;
    let schedEditIdx = -1;
    let schedLoaded = false;
    let autoTimeSynced = false;

    function minToTimeStr(m) {
      const h = Math.floor(m / 60);
      const mm = m % 60;
      return `${h < 10 ? '0' : ''}${h}:${mm < 10 ? '0' : ''}${mm}`;
    }

    function timeStrToMin(s) {
      const parts = String(s || '').split(':');
      if (parts.length !== 2) return 0;
      return Math.min(1439, Math.max(0, parseInt(parts[0], 10) * 60 + parseInt(parts[1], 10)));
    }

    function renderSchedDaysBar() {
      const bar = document.getElementById('schedDaysBar');
      if (!bar) return;
      bar.innerHTML = SCHED_DAYS.map(d => {
        const on = (schedFormDaysMask & (1 << d.bit)) !== 0;
        return `<button type="button" class="sched-day-btn ${on ? 'active' : ''}" onclick="toggleSchedDay(${d.bit})">${d.name}</button>`;
      }).join('');
    }

    function toggleSchedDay(bit) {
      schedFormDaysMask ^= (1 << bit);
      renderSchedDaysBar();
    }

    function setSchedDaysPreset(mask) {
      schedFormDaysMask = mask;
      renderSchedDaysBar();
    }

    function formatDaysMask(mask) {
      if (mask === 127) return 'Codziennie';
      if (mask === 62) return 'Pn-Pt';
      if (mask === 65) return 'Weekend';
      const active = SCHED_DAYS.filter(d => (mask & (1 << d.bit)) !== 0).map(d => d.name);
      return active.length ? active.join(', ') : 'Brak dni';
    }

    function renderScheduleList() {
      const listEl = document.getElementById('schedList');
      const enChk = document.getElementById('schedEnabledCheck');
      if (enChk) enChk.checked = !!schedState.enabled;
      if (!listEl) return;

      if (!schedState.rules || schedState.rules.length === 0) {
        listEl.innerHTML = '<div style="color: var(--text-muted); font-size: 0.82rem; padding: 6px 0;">Brak reguł w harmonogramie. Dodaj pierwszą regułę powyżej.</div>';
        return;
      }

      listEl.innerHTML = schedState.rules.map((r, idx) => {
        const isAct = schedState.enabled && (idx === schedState.active_idx);
        const targets = [];
        if (r.co >= 40) targets.push(`C.O.: <strong>${r.co}°C</strong>`);
        if (r.v1 >= 15) targets.push(`Zawór: <strong>${r.v1}°C</strong>`);
        const lbl = r.lbl ? `<strong style="color:#f8fafc;">${r.lbl}</strong> &bull; ` : '';
        return `
          <div class="sched-row ${isAct ? 'active' : ''}" style="opacity:${r.en ? '1' : '0.55'};">
            <div>
              <div>${lbl}<span style="color:#93c5fd;font-weight:700;">${minToTimeStr(r.start)} – ${minToTimeStr(r.end)}</span> <span style="color:var(--text-muted);font-size:0.78rem;">(${formatDaysMask(r.days)})</span></div>
              <div style="margin-top:3px;color:#cbd5e1;font-size:0.8rem;">${targets.join(' &nbsp;|&nbsp; ')} ${isAct ? '&nbsp;<span class="pill on" style="font-size:0.68rem;">AKTYWNA TERAZ</span>' : ''}</div>
            </div>
            <div style="display:flex;gap:6px;flex-wrap:wrap;">
              <button type="button" class="log-btn" onclick="toggleScheduleRule(${idx})">${r.en ? '⏸️ Wył' : '▶️ Wł'}</button>
              <button type="button" class="log-btn" onclick="editScheduleRule(${idx})">✏️ Edytuj</button>
              <button type="button" class="log-btn" onclick="deleteScheduleRule(${idx})">🗑️ Usuń</button>
            </div>
          </div>`;
      }).join('');
    }

    function updateScheduleStatusUI(d) {
      const badge = document.getElementById('schedClockBadge');
      const info = document.getElementById('schedActiveInfo');
      if (badge && d.sched_time) {
        const ok = (d.sched_time !== '--:--');
        badge.className = ok ? 'pill on' : 'pill off';
        badge.innerText = `🕒 ${d.sched_time} (${d.sched_time_src || ''})`;
      }
      if (!autoTimeSynced && d.sched_time_src === 'Brak czasu') {
        autoTimeSynced = true;
        syncBrowserTime(false);
      }
      if (typeof d.sched_active_idx === 'number') {
        const changed = (schedState.active_idx !== d.sched_active_idx || schedState.enabled !== !!d.sched_enabled);
        schedState.active_idx = d.sched_active_idx;
        schedState.enabled = !!d.sched_enabled;
        if (info) {
          if (!d.sched_enabled) {
            info.innerText = 'Harmonogram wyłączony';
          } else if (d.sched_active_idx >= 0 && schedState.rules[d.sched_active_idx]) {
            const r = schedState.rules[d.sched_active_idx];
            info.innerHTML = `<span style="color:#4ade80;">Aktywna reguła #${d.sched_active_idx + 1}: ${r.lbl || (minToTimeStr(r.start) + '-' + minToTimeStr(r.end))}</span>`;
          } else {
            info.innerText = 'Oczekiwanie na okno czasowe z harmonogramu';
          }
        }
        if (changed && schedLoaded) renderScheduleList();
      }
    }

    async function fetchSchedule() {
      try {
        const res = await fetchWithTimeout('/api/schedule');
        if (!res.ok) return;
        const data = await res.json();
        schedState.enabled = !!data.enabled;
        schedState.rules = Array.isArray(data.rules) ? data.rules : [];
        schedState.active_idx = typeof data.active_idx === 'number' ? data.active_idx : -1;
        schedLoaded = true;
        renderScheduleList();
      } catch (e) {}
    }

    async function saveScheduleToDevice() {
      const toast = document.getElementById('schedToast');
      const payload = JSON.stringify({ enabled: schedState.enabled, rules: schedState.rules });
      try {
        const res = await fetchWithTimeout('/api/schedule', {
          method: 'POST',
          headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
          body: `data=${encodeURIComponent(payload)}`
        }, 6000);
        const r = await res.json();
        if (toast) {
          toast.style.display = 'block';
          toast.className = r.success ? 'toast success' : 'toast error';
          toast.innerText = r.success ? 'Harmonogram zapisany!' : (r.message || 'Błąd zapisu');
          setTimeout(() => { toast.style.display = 'none'; }, 4000);
        }
        if (r.success) await fetchSchedule();
      } catch (e) {}
    }

    async function toggleMasterSchedule() {
      schedState.enabled = !!document.getElementById('schedEnabledCheck').checked;
      await saveScheduleToDevice();
    }

    async function addOrUpdateScheduleRule() {
      const start = timeStrToMin(document.getElementById('schedStartInp').value);
      const end = timeStrToMin(document.getElementById('schedEndInp').value);
      const coRaw = document.getElementById('schedCoInp').value.trim();
      const v1Raw = document.getElementById('schedValveInp').value.trim();
      const lbl = document.getElementById('schedLabelInp').value.trim();
      const co = coRaw !== '' ? parseInt(coRaw, 10) : -1;
      const v1 = v1Raw !== '' ? parseInt(v1Raw, 10) : -1;

      if (start === end) {
        alert('Godzina od i godzina do nie mogą być identyczne.');
        return;
      }
      if (schedFormDaysMask === 0) {
        alert('Wybierz przynajmniej jeden dzień tygodnia.');
        return;
      }
      if (!(co >= 40 && co <= 85) && !(v1 >= 15 && v1 <= 85)) {
        alert('Podaj poprawną temperaturę C.O. (40-85°C) lub Zaworu (15-85°C).');
        return;
      }

      const rule = {
        en: true,
        days: schedFormDaysMask,
        start: start,
        end: end,
        co: (co >= 40 && co <= 85) ? co : -1,
        v1: (v1 >= 15 && v1 <= 85) ? v1 : -1,
        lbl: lbl
      };

      if (schedEditIdx >= 0 && schedEditIdx < schedState.rules.length) {
        rule.en = schedState.rules[schedEditIdx].en;
        schedState.rules[schedEditIdx] = rule;
      } else {
        if (schedState.rules.length >= 16) {
          alert('Maksymalna liczba reguł to 16.');
          return;
        }
        schedState.rules.push(rule);
        if (schedState.rules.length === 1) schedState.enabled = true;
      }
      cancelEditScheduleRule();
      await saveScheduleToDevice();
    }

    function editScheduleRule(idx) {
      const r = schedState.rules[idx];
      if (!r) return;
      schedEditIdx = idx;
      document.getElementById('schedStartInp').value = minToTimeStr(r.start);
      document.getElementById('schedEndInp').value = minToTimeStr(r.end);
      document.getElementById('schedCoInp').value = r.co >= 40 ? r.co : '';
      document.getElementById('schedValveInp').value = r.v1 >= 15 ? r.v1 : '';
      document.getElementById('schedLabelInp').value = r.lbl || '';
      schedFormDaysMask = r.days || 127;
      renderSchedDaysBar();
      document.getElementById('schedSaveRuleBtn').innerText = '💾 Zapisz zmianę';
      document.getElementById('schedCancelEditBtn').style.display = 'inline-block';
    }

    function cancelEditScheduleRule() {
      schedEditIdx = -1;
      document.getElementById('schedSaveRuleBtn').innerText = '➕ Dodaj do harmonogramu';
      document.getElementById('schedCancelEditBtn').style.display = 'none';
    }

    async function toggleScheduleRule(idx) {
      if (!schedState.rules[idx]) return;
      schedState.rules[idx].en = !schedState.rules[idx].en;
      await saveScheduleToDevice();
    }

    async function deleteScheduleRule(idx) {
      schedState.rules.splice(idx, 1);
      if (schedEditIdx === idx) cancelEditScheduleRule();
      await saveScheduleToDevice();
    }

    async function syncBrowserTime(showToast) {
      const localEpoch = Math.floor(Date.now() / 1000) - new Date().getTimezoneOffset() * 60;
      try {
        const res = await fetchWithTimeout('/api/time', {
          method: 'POST',
          headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
          body: `local_epoch=${localEpoch}`
        });
        if (res.ok && showToast) {
          const toast = document.getElementById('schedToast');
          if (toast) {
            toast.style.display = 'block';
            toast.className = 'toast success';
            toast.innerText = 'Zsynchronizowano czas z urządzenia!';
            setTimeout(() => { toast.style.display = 'none'; }, 3500);
          }
          await fetchStatus();
        }
      } catch (e) {}
    }

    renderSchedDaysBar();
    pollDashboard();
  </script>
</body>
</html>
)rawliteral";

#endif // WEB_PAGE_H
