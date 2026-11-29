# Dokumentacja Sprzętowa i Projekt PCB: DEFRO K1P4 WiFi RS-UART

Kompletny projekt dedykowanej płytki drukowanej (PCB) dla modułu **Wemos D1 Mini (ESP8266)** współpracującego ze sterownikami kotłów **DEFRO K1P4** oraz innymi sterownikami **Tech Sterowniki** wyposażonymi w port komunikacyjny RJ12.

Płytka rozwiązuje wszystkie problemy z poprawnym dopasowaniem poziomów napięć (5V / 3.3V), bezpiecznym zasilaniem układu bezpośrednio ze sterownika kotła (+12V DC) oraz umożliwia błyskawiczne dopasowanie pinoutu złącza RJ12 za pomocą zworek (jumperów).

---

## 📐 1. Parametry mechaniczne i elektryczne PCB

* **Wymiary płytki:** `70.0 mm x 50.0 mm` (pasuje do uniwersalnych obudów z tworzywa, np. Kradex Z-74, Gainta G201 lub obudów na szynę DIN).
* **Liczba warstw:** 2 warstwy (Top Layer + Bottom Layer z wylaną masą GND).
* **Laminat:** FR-4, grubość 1.6 mm, miedź 1 oz (35 µm).
* **Otwory montażowe:** 4x M3 (średnica 3.2 mm, pady 6.0 mm) w rogach:
  * Rozstaw otworów: `62.0 mm x 42.0 mm` (odsunięcie 4.0 mm od krawędzi).
* **Styl montażu:** **100% Modułowy / THT** – zero trudnego lutowania elementów SMD! Wszystkie układy scalone i przetwornice montowane są w postaci tanich, gotowych modułów wpinanych na listwy kołkowe (goldpiny).

---

## 🛠️ 2. Wykaz elementów (BOM - Bill of Materials)

| Oznaczenie | Element / Moduł | Opis / Parametry | Obudowa / Raster | Ilość |
| :--- | :--- | :--- | :--- | :--- |
| **MOD1** | **Wemos D1 Mini** | Mikrokontroler ESP8266 WiFi | 2x gniazdo goldpin żeńskie 1x8 (2.54 mm) | 1 szt. |
| **MOD2** | **Przetwornica Mini-360** | Miniaturowy konwerter Step-Down DC-DC (obniża 12V z pieca do 5.0V) | 4 pola lutownicze / goldpin (IN+, IN-, OUT+, OUT-) | 1 szt. |
| **MOD3** | **Konwerter poziomów 4CH** | Dwukierunkowy level-shifter 3.3V $\leftrightarrow$ 5V (I2C Logic Converter) | 2x gniazdo goldpin żeńskie 1x6 (2.54 mm) | 1 szt. |
| **J1** | **Gniazdo RJ12 6P6C** | Gniazdo kątowe PCB komunikacji ze sterownikiem pieca | 6 pinów (2.54 mm) + kołki ustalające | 1 szt. |
| **JP1 – JP4** | **Listwy kołkowe (Zworki)** | Listwy męskie goldpin 1x3 do wyboru pinoutu RJ12 | Raster 2.54 mm + 4 zworki (jumper caps) | 4 kpl. |
| **D1** | **Dioda Schottky 1N5819 / SS14** | Zabezpieczenie przed odwrotnym podłączeniem zasilania | DO-41 (THT) lub SMA (SMD) | 1 szt. |
| **C1** | **Kondensator 100 µF / 25V** | Filtr wejściowy linii +12V DC z pieca | Elektrolityczny pionowy (raster 2.5 mm) | 1 szt. |
| **C2** | **Kondensator 220 µF / 10V** | Bufor wyjściowy +5V (stabilizacja skoków prądu WiFi ESP8266) | Elektrolityczny pionowy (raster 2.5 mm) | 1 szt. |
| **R1** | **Rezystor 1 kΩ** | Rezystor ograniczający prąd diody LED | Rezystor 0.25W (THT) lub 0805 (SMD) | 1 szt. |
| **LED1** | **Dioda LED zielona** | Sygnalizacja obecności zasilania +5.0V | Średnica 3 mm lub 5 mm (THT) | 1 szt. |
| **J_AUX** | **Złącze rozszerzeń I2C** | 4-pinowe złącze goldpin (3V3, GND, SCL/D1, SDA/D2) pod czujniki | Listwa goldpin 1x4 (2.54 mm) | 1 szt. |

---

## 🔀 3. Konfiguracja zworek (Jumper Guide)

Kable RJ12 na rynku bywają zaciskane w dwojaki sposób: **prosty (straight)** lub **odwrócony (cross/reversed)**. Ponadto różne serie sterowników Tech mają zasilanie 12V i wejście RX na skrajnych pinach (Pin 1 lub Pin 6).

Dzięki zastosowaniu 4 zworek 3-pinowych na płytce, **nie musisz ciąć ścieżek ani lutować przewodów na nowo** – konfiguracja zajmuje 5 sekund:

```text
       [ 1 ] [ 2 ] [ 3 ]
         |     |     |
         +-- Zworka -+
```

### Domyślna konfiguracja (Zalecana dla DEFRO K1P4 z kablem prostym 6P6C):

| Zworka | Nazwa obwodu | Pozycja zworki | Rola |
| :--- | :--- | :---: | :--- |
| **JP1** | **Zasilanie 12V** | **1 – 2** | Pobiera zasilanie +12V z **Pinu 1** gniazda RJ12 |
| **JP2** | **RX Kotła (Wejście)**| **1 – 2** | Kieruje sygnał z TX Wemosa na **Pin 6** (pull-up +5V..+7V) |
| **JP3** | **TX Kotła (Wyjście)** | **1 – 2** | Odbiera dane statusowe kotła z **Pinu 4** gniazda RJ12 |
| **JP4** | **Masa (GND)** | **1 – 2** | Łączy masę układu z **Pinem 3** gniazda RJ12 |

> [!TIP]
> **Jeśli używasz kabla o odwróconych parach (lustrzane odbicie):**  
> Wystarczy przełożyć wszystkie 4 zworki w pozycję **2 – 3**!

---

## 💻 4. Jak otworzyć i edytować projekt w EasyEDA?

Projekt został wygenerowany w formacie natywnym oraz w pełni kompatybilnym z przeglądarkowym edytorem **EasyEDA** (bez konieczności instalowania oprogramowania na komputerze):

1. Otwórz w przeglądarce: [EasyEDA Editor (Standard)](https://easyeda.com/editor).
2. Wybierz z górnego menu: **File** $\rightarrow$ **Import** $\rightarrow$ **KiCad...**
3. Wybierz plik: [`pcb/defro_k1p4_interface.kicad_pcb`](file:///home/dorian/ANTIGRAVITY/defro_k1p4_wemos/pcb/defro_k1p4_interface.kicad_pcb).
4. EasyEDA automatycznie wczyta wszystkie warstwy, ścieżki, obrys płytki, pady oraz podpisy.
5. W EasyEDA możesz kliknąć ikonę **3D View**, aby obejrzeć fotorealistyczny model 3D gotowej płytki!

*(Alternatywnie możesz użyć pliku źródłowego [`pcb/defro_k1p4_easyeda.json`](file:///home/dorian/ANTIGRAVITY/defro_k1p4_wemos/pcb/defro_k1p4_easyeda.json) wybierając `File` $\rightarrow$ `EasyEDA Source`).*

---

## 🏭 5. Jak zamówić gotowe płytki w JLCPCB / PCBWay?

W katalogu `pcb/` znajduje się gotowa, spakowana paczka produkcyjna:  
👉 [`defro_k1p4_gerbers_jlcpcb.zip`](file:///home/dorian/ANTIGRAVITY/defro_k1p4_wemos/pcb/defro_k1p4_gerbers_jlcpcb.zip)

1. Wejdź na stronę [JLCPCB.com](https://jlcpcb.com) (lub PCBWay).
2. Kliknij przycisk **"Add Gerber file"** i przeciągnij plik `defro_k1p4_gerbers_jlcpcb.zip`.
3. System automatycznie rozpozna:
   * Wymiary: `70 x 50 mm`
   * Liczba warstw: `2 Layers`
   * Grubość: `1.6 mm`
4. Wybierz swój ulubiony kolor solder maski (np. **Zielony klasyczny**, **Elegancki czarny mat** lub **Niebieski**).
5. Koszt wykonania 5 sztuk profesjonalnych płytek PCB wynosi zazwyczaj **~2 USD** (+ wysyłka).

---

## 🔧 6. Instrukcja montażu krok po kroku

1. **Lutowanie elementów pasywnych:**  
   * Wlutuj diodę Schottky D1 (pamiętaj o pasku na obudowie oznaczającym katodę).
   * Wlutuj rezystor R1 oraz diodę LED1 (dłuższa nóżka to anoda +).
   * Wlutuj kondensatory elektrolityczne C1 i C2 (pasek z minusem do masy).
2. **Lutowanie złączy i gniazda:**  
   * Wlutuj gniazdo RJ12 (J1).
   * Wlutuj listwy kołkowe zworek JP1–JP4 oraz złącze I2C AUX.
   * Wlutuj żeńskie gniazda goldpin pod moduł Wemos D1 Mini oraz konwerter poziomów.
3. **Kalibracja przetwornicy Mini-360 (BARDZO WAŻNE!):**  
   * **Przed włożeniem modułu Wemos D1 Mini**, podłącz zasilanie 12V (lub zasilacz laboratoryjny 12V na złącze IN+/IN- modułu Mini-360).
   * Zmierz miernikiem napięcie na wyjściu `OUT+` / `OUT-`.
   * Małym śrubokrętem obracaj miniaturowym potencjometrem przetwornicy, aż uzyskasz **dokładnie 5.00V DC**!
   * Po wyregulowaniu przylutuj moduł na stałe lub wklej kroplą kleju na potencjometr, aby nastawa się nie przestawiła.
4. **Wpięcie modułów:**  
   * Wepnij zaprogramowany wcześniej moduł Wemos D1 Mini oraz 4-kanałowy konwerter poziomów.
   * Załóż zworki w pozycjach 1-2.
   * Podłącz moduł przewodem 6P6C do gniazda RJ12 pieca DEFRO K1P4. Dioda LED zaświeci się na zielono, Wemos uruchomi sieć WiFi `DEFRO-K1P4-WEMOS`, a w konsoli WWW pojawią się ramki telemetryczne!
