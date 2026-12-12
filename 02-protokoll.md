# Protokoll: Pinbelegung, Baudrate, VxWorks-Shell

## Wo die serielle Schnittstelle liegt

**Nicht** am großen Quadlock (dort sind nur Lautsprecher, CAN, CD-Wechsler, SAFE-Signal
usw.). Die serielle Debug-Schnittstelle liegt am **26-poligen AV-Stecker** (der untere
Stecker auf dem Belegungsaufkleber, mit green/red/blue sync).

Auf dem Stecker eingeprägt: **„14" unten links, „1" unten rechts.**

![AV-Stecker Nahaufnahme](bilder/04-av-stecker-26pol-nah.jpg)

| Pin | Signal | Gemessen (Ruhe, gegen GND) |
|---|---|---|
| **2** | **Radio-TX** (Radio sendet) | ~ **−3,9 V** (echtes RS232, Ruhe negativ) |
| **1** | **Radio-RX** (Radio empfängt) | ~ 0,9 V |
| **14** | **GND** | 0 V |

- **Baudrate: 115200** (bestätigt: lesbarer VxWorks-Boot-Log; und die Tool-.exe setzt
  intern ebenfalls 115200).
- Es ist **echtes, invertiertes RS232** → 5-V-Board braucht Pegelwandler + Invertierung.

![Tool-Anschlussdiagramm (26-pol → DB9)](bilder/03-tool-anschluss-db9.png)

### Merkhilfe TX/RX (nicht verwechseln!)

Sender geht immer auf Empfänger:
- Radio-**TX** (Pin 2) → Arduino-**RX**
- Arduino-**TX** → Radio-**RX** (Pin 1)

## Das Radio ist intern VxWorks

Aus dem Boot-Log (`version`-Befehl):

```
VxWorks (for MPC5200B-HABANERO (Mask B3, 0x0022)- 1.2/26 (256MB)) version 5.5.1.
Kernel: WIND version 2.6.
Made on Nov 19 2008, 15:49:26.
```

Es gibt eine **Target-Shell (tShell)** mit dem Prompt **`->`**. Über die Serielle kann
man Shell-Befehle eingeben.

## Die Befehle (aus der Tool-.exe extrahiert)

| Zweck | Befehl / Antwort |
|---|---|
| Version/Infos holen | `version` → liefert `Made on …`, `Kernel: …` |
| PIN prüfen | `TpPvVerifyPin(XXXX)` (XXXX = 4-stellig, z. B. `0000`) |
| Antwort bei falschem Code | `…Theft Protection:TpPvVerifyPin(): entered PIN/Hash invalid` + `value = 0 = 0x0` |
| Antwort bei richtigem Code | `…Hash valid` + `value` ≠ 0 |
| Prompt (Shell wieder bereit) | `-> ` |

> Wichtig: „Hash valid/invalid" ist **die Antwort des Radios**, nicht nur eine
> Tool-Anzeige. Danach muss man parsen.

Das Radio schreibt **dauerhaft Debug-Log** auf dieselbe Konsole (Heartbeats, Timer,
Speicher-Monitor …). Diese Zeilen müssen beim Parsen **ignoriert** werden — der
Brute-Force-Sketch sucht nur nach `invalid` bzw. `Hash valid`.

## Manuell testen (ohne Tool)

Mit einem transparenten Brücken-Sketch und dem Serial Monitor (115200, Zeilenende
„Neue Zeile"):

```
version
TpPvVerifyPin(0000)
```

Kommt der VxWorks-Text bzw. `…Hash invalid`, funktioniert die ganze Kette.
