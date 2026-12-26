**Lingua / Language / Язык:** 🇮🇹 Italiano | [🇬🇧 English](README_en.md) | [🇷🇺 Русский](README_ru.md)

# GMV-esp32 — Gestione Meccanica Ventilazione Garage (Deumidificatore Psicrometrico)

Sistema autonomo basato su **ESP32** per il controllo intelligente dell'umidità in garage, cantine o locali interrati tramite un estrattore d'aria comandato a relè.

<p align="center">
  <img src="Doc/Pictures/photo_2026-12-17_15-39-19.jpg" alt="GMV-esp32 display OLED EST/INT" width="48%">
  <img src="Doc/Pictures/photo_2026-12-17_15-39-37.jpg" alt="GMV-esp32 sistema completo" width="48%">
</p>

---

## A cosa serve e come funziona

In un garage o in una cantina non basta misurare l'**umidità relativa (UR%)** per decidere se arieggiare: se l'aria esterna è calda e umida, immetterla in un locale più fresco può far salire la condensa anziché ridurla.

**GMV-esp32** misura costantemente temperatura, umidità relativa e pressione atmosferica sia **all'interno** sia **all'esterno** (tramite due sensori **AHT20 + BMP280**), calcola la reale **umidità assoluta ($UA$, in $\text{kg/kg}$ di aria secca)** nei due ambienti e attiva la ventola di estrazione **solo quando**:
1. l'umidità assoluta interna supera la soglia di guardia (`Ua_INT_TRIGGER`, default $10.0\text{ g/kg}$);
2. l'aria esterna è effettivamente più asciutta di quella interna di almeno un margine minimo (`INTEXT_Ua_AHT20`, default $1.4\text{ g/kg}$).

Lo spegnimento avviene con **isteresi** (`Ua_INT_HYSTERESIS`, default $0.5\text{ g/kg}$) per evitare continui attacca/stacca del relè.

### Funzionalità principali
- **Doppio display OLED 128×64** (SSD1306) collegati via multiplexer I2C **PCA9548A**: uno dedicato ai dati interni e uno ai dati esterni.
- **Data logging su microSD** in formato CSV ogni 10 minuti (e ad ogni cambio di stato della ventola), con data e ora mantenute da un orologio hardware **RTC DS3231**.
- **Access Point Wi-Fi offline (`GMV-esp32`)** attivabile su richiesta tramite pulsante:
  - dashboard web responsive raggiungibile da smartphone o PC (default `http://192.168.4.1`);
  - grafico storico delle ultime **24 ore** (umidità assoluta interna/esterna e intervalli di accensione ventola);
  - sincronizzazione data/ora dell'RTC DS3231 direttamente dal browser;
  - aggiornamento firmware wireless **OTA** tramite caricamento di `firmware.bin`.
- **Hardware interamente documentato**: PCB monofaccia fresabile a CNC e contenitore + protezioni sensori stampabili in 3D.

---

## Uso del pulsante (Display OLED e Access Point)

Il pulsante fisico collegato al pin `TRIGGER_PIN` (`GPIO 2`) gestisce sia la visualizzazione sui display OLED (per preservarli dal burn-in) sia l'attivazione dell'Access Point Wi-Fi:

| Durata pressione | Condizione | Azione eseguita |
| :--- | :--- | :--- |
| **Breve** (`50 ms` – `1 s`) | OLED spenti | Accende temporaneamente gli OLED per **8 secondi** (`DT_OLED`), poi li spegne automaticamente. |
| **Intermedia** (`1 s` – `5 s`) | Fuori da modalità AP | Commuta permanentemente gli OLED tra **sempre accesi** (`OLEDON`) e **sempre spenti** (`OLEDOFF`). |
| **Lunga** (`> 5 s`) | Qualsiasi stato | **Attiva o disattiva** la modalità **Access Point Wi-Fi (`APMODE`)** per accedere alla pagina web, sincronizzare l'orario e fare aggiornamenti OTA. |

*(I tempi di riferimento `VERY_SHORT_PRESS_TIME`, `SHORT_PRESS_TIME`, `LONG_PRESS_TIME` sono definiti in `include/config/hw_settings.h`, mentre `DT_OLED` è in `include/config/parametri_funzionamento.h`.)*

---

## Dove trovare file, parametri e documentazione

### Firmware e Configurazione (PlatformIO)
- **Parametri di funzionamento, soglie psicrometriche e Access Point**: [`include/config/parametri_funzionamento.h`](include/config/parametri_funzionamento.h)
  - Tempi di campionamento (`DT_SAMPLINGS`), durata accensione OLED (`DT_OLED`), intervallo scrittura SD (`MINUTITRAWRITESD`).
  - Soglie ventola (`Ua_INT_TRIGGER`, `INTEXT_Ua_AHT20`, `Ua_INT_HYSTERESIS`).
  - Credenziali Access Point (`AP_SSID` e `AP_PASSWORD`).
- **Pinout hardware, indirizzi I2C, canali multiplexer e tempi pulsante**: [`include/config/hw_settings.h`](include/config/hw_settings.h)
- **Flag di compilazione** (es. `#define DEBUG`): [`include/config/define.h`](include/config/define.h)
- **Configurazione PlatformIO**: [`platformio.ini`](platformio.ini) e note sui comandi in [`Comandi_Pio.txt`](Comandi_Pio.txt)
- **Librerie locali**: [`lib/`](lib/) *(incluse nel repository per garantire la compilazione offline e la riproducibilità nel tempo)*.

### Documentazione Hardware, PCB e 3D
- **Riepilogo collegamenti e note elettriche** (incluso collegamento relè HIGH/LOW trigger): [`Doc/pinout.txt`](Doc/pinout.txt)
- **Schemi elettrici, PCB e file CNC**: [`Doc/Drawings/Schematics/`](Doc/Drawings/Schematics/)
  - Schema Fritzing (`schema_con_spinotti.fzz`) e PDF (`schema_schem.pdf`, `basetta-esp32-nodemcu.pdf`).
  - File DXF per incisione CNC (`basetta-esp32-nodemcu_path_cnc.dxf`) e per fotoincisione/acido (`basetta-esp32-nodemcu_path_acido.dxf`).
  - G-code pronti per fresatura separata fori/piste (`*-FORI.nc`, `*-PISTE.nc`).
- **Modelli 3D della custodia e protezioni sensori**: [`Doc/Drawings/3dModels/UmiditaGarage/`](Doc/Drawings/3dModels/UmiditaGarage/)
  - Sorgenti FreeCAD (`UmiditaGarage.FCStd`).
  - File esportati `.step` in `stp/`.
  - File `.3mf` pronti per stampa in `BambulabP1S/`.
- **Foto della realizzazione**: [`Doc/Pictures/`](Doc/Pictures/)

---

## Compilazione e Upload

Il progetto è strutturato per **PlatformIO** (scheda `esp32dev`, framework Arduino):

```bash
# Compilazione firmware
pio run

# Upload via USB
pio run -t upload

# Monitor seriale (115200 baud)
pio device monitor
```

Per l'aggiornamento **OTA**, dopo aver compilato con `pio run`, attivare l'AP con una pressione lunga del pulsante, collegarsi alla rete `GMV-esp32`, aprire `http://192.168.4.1` e caricare il file `.pio/build/esp32dev/firmware.bin`.

---

## Licenza

Questo progetto è distribuito sotto licenza **GNU General Public License v3.0 (GPLv3)**.  
Consulta il testo completo nel file [`LICENSE`](LICENSE).
