# XIAO STM32C5 mit Arduino IDE und STM32duino

GitHub: https://github.com/stm32duino/Arduino_Core_STM32

## 1. Board Manager URL hinzufügen

`File → Preferences → Additional Boards Manager URLs`

```text
https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json
```

## 2. Board installieren und auswählen

- `Tools → Board → Boards Manager`
- `STM32 MCU based boards` ab Version 3.1.0 installieren
- Board: `Seeed Studio`
- Board part number: `Seeed XIAO STM32C5`
- Upload method: `STM32CubeProgrammer (SWD)`

## 3. Binary-Datei erstellen

- `Sketch → Export Compiled Binary` (Strg + Alt + S)
- `Sketch → Show Sketch Folder`
- Die kompilierte `.bin`-Datei befindet sich im Unterordner `build`.


## 4. Upload über ST-Link V2

STM32CubeProgrammer installieren:
https://www.st.com/en/development-tools/stm32cubeprog.html

| ST-Link V2 | XIAO STM32C5 |
|---|---|
| SWDIO | PA13 |
| SWCLK | PA14 |
| GND | GND |
| RST (optional) | NRST |

XIAO über USB-C mit Strom versorgen und `Upload` anklicken.

## 5. Alternativ: Upload über USB mit UF2

`Sketch → Export Compiled Binary`

Python-Konverter herunterladen:
https://github.com/Seeed-Studio/micropython-seeed-boards/blob/master/tools/uf2conv.py

```bash
python uf2conv.py -i Blink.ino.bin -o blink.uf2 -b 0x08008000 -f 0x00C5C5C5
```

| Parameter          | Bedeutung                                          |
| ------------------ | -------------------------------------------------- |
| `uf2conv.py`       | Python-Skript zur Konvertierung                    |
| `-i Blink.ino.bin` | Eingabedatei (Firmware)                            |
| `-o blink.uf2`     | Ausgabedatei im UF2-Format                         |
| `-b 0x08008000`    | Startadresse der Firmware im Flash-Speicher        |
| `-f 0x00C5C5C5`    | UF2 Family-ID zur Identifikation der Zielplattform |

Die Startadresse berücksichtigt den reservierten Speicherbereich für den Bootloader.

**Wichtig:** Die Firmware wird hier nicht neu kompiliert, sondern lediglich in ein anderes Dateiformat verpackt.


- Reset zweimal schnell drücken
- Laufwerk `XIAOC5BOOT` öffnen
- `blink.uf2` auf das Laufwerk kopieren

Voraussetzung: UF2-Bootloader vorhanden.

## Dokumentation

- https://stm32duino.github.io/latest/Getting-Started/
- https://stm32duino.github.io/latest/supported-boards/
- https://wiki.seeedstudio.com/xiao_stm32c5_getting_started/
