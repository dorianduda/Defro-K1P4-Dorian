# Interfejs WiFi DEFRO K1P4 (Tech Sterowniki) na Wemos D1 Mini (ESP8266)

Kompletny, niezależny projekt bezprzewodowego interfejsu WiFi dla sterowników kotłów **DEFRO K1P4** oraz innych sterowników firmy **Tech Sterowniki** (m.in. AG LUX, ST-480 itp.) wyposażonych w port komunikacyjny RJ12 RS / Moduł Internetowy / GSM.

Układ oparty o **Wemos D1 Mini (ESP8266)** tworzy własną sieć Wi-Fi (Access Point) z mechanizmem Captive Portal i serwuje responsywną stronę WWW w HTML5/CSS/JS (z pamięci `PROGMEM`). Umożliwia podgląd parametrów na żywo, sterowanie zadanymi temperaturami, symulację regulatora pokojowego ST-280 oraz rejestrację surowych ramek transmisyjnych (Hex Logger).

---

## 🚀 Główne funkcjonalności

* **Własny punkt dostępowy WiFi (SoftAP):** `DEFRO-K1P4-WEMOS` (hasło: `defro1234`, IP: `192.168.4.1`) z serwerem DNS Captive Portal.
* **Nowoczesny Dashboard WWW:**
  * Pomiary temperatur: CO (aktualna/zadana), CWU (aktualna/zadana), spalin, podajnika, powrotu, zewnętrznej.
  * Pomiary procentowego otwarcia zaworu mieszającego 3-/4-drożnego (`0x15AC`), stanu zaworu oraz temperatur.
  * Wskaźniki stanu pomp: Obiegowa CO, Bojler CWU (oraz opcjonalnie pompy dodatkowe, jeśli sterownik je wysyła).
  * Aktualny stan kotła (Rozpalanie, Praca, Nadzór, Wygaszanie, Alarm itp.).
  * Zmiana nastaw: zadana CO, zadana CWU, tryb instalacji (Dom, Priorytet CWU, Równoległe, Letni).
* **Emulacja regulatora pokojowego (ST-280):**
  * Obsługa odpowiedzi na ramki odpytujące `0xFFFA`.
  * Kasowanie alarmu braku łączności (`0x0225 0000`) i aktywacja (`0x01F9 0001`).
  * Możliwość ustawienia wirtualnej temperatury w pokoju i zadanej z poziomu panelu WWW.
* **Bootstrap modułu internetowego (ST-505):**
  * Automatyczna odpowiedź parująca (`02 26 FF F4 17 88 01 01 02 18 55 CE`) po wykryciu zapytania kotła `0xFFF4 17 88 00 00`.
* **Wbudowany Hex Frame Logger:**
  * Bufor ostatnich 30 ramek przesyłanych i odbieranych z dokładnymi znacznikami czasu i kierunkiem (RX / TX).
  * Możliwość pobrania zrzutu logu do pliku tekstowego jednym kliknięciem.

---

## ⚠️ 1. Ważne informacje sprzętowe (Port RJ12 i Odwrócony UART)

Sterowniki Tech / Defro w gnieździe RJ12 wykorzystują **odwróconą logikę UART (Inverted UART 9600 Bd, 8N1)** oraz napięcia 5V (i zasilanie 12V w gnieździe).

> [!CRITICAL]
> **Wymagany przewód 6-żyłowy (RJ12 6P6C):**
> Standardowe płaskie kable telefoniczne (RJ11 / 6P4C) posiadają zazwyczaj tylko 4 środkowe żyły (piny 2, 3, 4, 5). 
> W sterownikach Tech linia odbiorcza kotła (**RX Pieca**) znajduje się na skrajnym pinie (Pin 6 lub Pin 1 w zależności od numeracji).
> Aby kocioł odbierał polecenia z Wemosa (TX), **musisz zastosować kabel 6-żyłowy (6P6C)**!

### Identyfikacja pinów w gnieździe RJ12 pieca:

| Numer styku (standard) | Funkcja w sterowniku Tech | Uwagi diagnostyczne |
| :--- | :--- | :--- |
| **Pin 1** (skrajny) | **+12V DC / +14V DC** | Zasilanie ze sterownika pieca |
| **Pin 2** | Wolny / GND | - |
| **Pin 3** | **GND (Wspólna masa)** | Punkt odniesienia dla pomiarów |
| **Pin 4** | **TX Pieca** | Wyjście danych kotła $\rightarrow$ Podłącz do **Wemos RX (D5)** przez konwerter |
| **Pin 5** | Wolny / GND | - |
| **Pin 6** (skrajny) | **RX Pieca** | Wejście danych kotła $\leftarrow$ Podłącz do **Wemos TX (D6)** przez konwerter |

*(W niektórych gniazdach/wtykach kolejność może być numerowana odwrotnie: 1=RX, 3=TX, 4=GND, 6=+12V).*
**Pewna metoda weryfikacji miernikiem (względem masy GND):**
* Pin z napięciem **+12V do +14V DC** $\rightarrow$ Zasilanie przetwornicy.
* Pin ze stałym napięciem podciągającym (pull-up) **+5.0V do +6.7V DC** $\rightarrow$ **Wejście RX Pieca** (tutaj podłączamy wyjście TX Wemosa).
* Pin z impulsami 0-5V podczas pracy kotła $\rightarrow$ **Wyjście TX Pieca** (tutaj podłączamy wejście RX Wemosa).

---

## 🔌 2. Schemat podłączenia elektrycznego

### Wykaz elementów:
1. **Wemos D1 Mini** (ESP8266).
2. **Konwerter poziomów logicznych 3.3V / 5V** (dwukierunkowy 4-kanałowy na tranzystorach MOSFET).
3. **Przetwornica Step-Down DC-DC** (np. `Mini-360` lub `MP1584`) – obniża 12V z pieca do stabilnego 5.0V dla Wemosa.
4. **Kabel RJ12 6P6C** (6-żyłowy).

### Schemat połączeń:

```text
[ Gniazdo RJ12 Pieca ]                 [ Konwerter 4CH ]                [ Wemos D1 Mini ]

+12V DC (skrajny pin) --+
                        |
                      [IN+] Przetwornica Step-Down (np. Mini-360)
                      [IN-] Ustawiona dokładnie na: 5.0V
GND (wspólna masa) ----+----+-- [OUT-] ------- GND -------------------------- GND
                            |
                            +-- [OUT+] ------- HV --------------------------- Pin 5V
                                               LV --------------------------- Pin 3V3

TX Pieca (wyjście kotła) --------------------- HV1 <=======> LV1 ------------ Pin D5 (RX)
RX Pieca (+5V..+7V pullup) <------------------ HV2 <=======> LV2 <----------- Pin D6 (TX)
```

---

## ⚙️ 3. Konfiguracja w sterowniku kotła

1. Wejdź w: `Menu` $\rightarrow$ `Menu instalatora` $\rightarrow$ `Moduł internetowy` (lub `Moduł GSM` / `Komunikacja RS`).
2. Ustaw stan na **WŁĄCZONY** / **Załączony** (lub wybierz opcję *Rejestracja*).
3. Opcjonalnie włącz obsługę **Regulatora pokojowego** (wybór typu: *Regulator Tech / RS*).

---

## 🛠️ 4. Kompilacja i wgranie firmware (VS Code + PlatformIO)

1. Sklonuj repozytorium:
   ```bash
   git clone https://github.com/TWOJA_NAZWA/defro_k1p4_wemos.git
   ```
2. Otwórz katalog projektu w **Visual Studio Code** z zainstalowanym rozszerzeniem **PlatformIO**.
3. Podłącz płytkę Wemos D1 Mini kablem USB.
4. Kliknij ikonę **PlatformIO: Build** (ptaszek w dolnym pasku), a następnie **PlatformIO: Upload** (strzałka).
5. Otwórz **PlatformIO: Serial Monitor** (115200 baud), aby podejrzeć proces uruchamiania.

---

## 📱 5. Obsługa interfejsu WWW

1. Połącz się ze smartfona lub komputera z siecią Wi-Fi:
   * **SSID:** `DEFRO-K1P4-WEMOS`
   * **Hasło:** `defro1234`
2. Okno przeglądarki z panelem otworzy się automatycznie (Captive Portal), lub przejdź ręcznie pod adres:
   👉 **`http://192.168.4.1`**
3. Dane telemetryczne odświeżają się automatycznie na żywo co 1.5 sekundy.
4. Na dole strony znajduje się konsola surowych ramek transmisyjnych (**Hex Frame Logger**) z przyciskiem eksportu logu.

---

## 📜 Licencja i podziękowania
Projekt oparty o analizę i inżynierię wsteczną protokołu Tech Sterowniki (m.in. dokumentacja dzien.net/tech/ oraz społeczność elektroda.pl).
Oprogramowanie udostępnione na licencji MIT do celów edukacyjnych i hobbystycznych.
