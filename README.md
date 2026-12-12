# RNS 510 Radio-Code auslesen — komplette Doku

Wie ich den SAFE-Code eines **VW RNS 510** (`1T0 035 680 B`, HW H02, SW 0800) ohne
Händler ausgelesen habe — mit einem selbstgebauten USB-auf-RS232-Zugang über einen
Arduino, einem Transistor-Pegelwandler und einem eigenen Brute-Forcer über die
VxWorks-Shell des Radios.

> **Ergebnis: Code `1132`** ✅ (12.12.2026, ~04:23 Uhr, nach einer langen Nacht)

![Radio-Label](bilder/01-radio-label-und-pinout.jpg)

## Ausgangslage

- Das RNS 510 war zu lange stromlos → verlangt den SAFE-Code.
- Ein fertiger USB-auf-RS232-Adapter war nicht da → Idee: Arduino als Brücke.
- Ein Tool (`RNS510_code_finder.exe`) kann den Code auslesen, braucht aber eine
  echte serielle (RS232/COM) Verbindung.

## Die kurze Zusammenfassung (was am Ende funktioniert hat)

1. **Serielle Schnittstelle** am Radio: der 26-polige AV-Stecker (nicht der Quadlock).
   - **Pin 2 = Radio-TX**, **Pin 1 = Radio-RX**, **Pin 14 = GND**.
   - **115200 Baud**, echtes RS232 (Ruhepegel ~ −3,9 V).
2. **Pegelwandler**: zwei NPN-Transistoren (2N2222) als invertierende Stufen zwischen
   dem 5-V-Arduino und dem RS232-Radio (Details in [01-hardware.md](01-hardware.md)).
3. **Arduino**: **Elegoo Mega 2560** (CH340-Chip = stabiler COM-Port, eigene
   Hardware-UART `Serial1`). **Nicht** der Uno R4 Minima oder Nano 33 BLE — deren
   nativer USB fror das Tool ein.
4. **Protokoll**: Das Radio läuft intern **VxWorks** mit einer Shell (`->`). Pro Code
   wird `TpPvVerifyPin(XXXX)` geschickt, die Antwort enthält `Hash invalid` / `Hash valid`.
5. **Brute-Force** am Ende nicht über das Tool, sondern mit einem **eigenen
   Arduino-Sketch** ([sketch/rns510_bruteforce.ino](sketch/rns510_bruteforce.ino)),
   der die Codes durchprobiert, Spam filtert und den Fund + übersprungene Codes im
   EEPROM speichert.

## Inhalt dieser Doku

| Datei | Inhalt |
|---|---|
| [01-hardware.md](01-hardware.md) | Schaltung, Bauteile, finale Verdrahtung |
| [02-protokoll.md](02-protokoll.md) | Pinbelegung, Baudrate, VxWorks-Befehle |
| [03-fehler-und-lektionen.md](03-fehler-und-lektionen.md) | Alle Fehler, Sackgassen und Lektionen |
| [04-ablauf.md](04-ablauf.md) | Der Weg chronologisch — was lief, was nicht |
| [sketch/rns510_bridge.ino](sketch/rns510_bridge.ino) | Transparente Brücke zum manuellen Testen im Serial Monitor |
| [sketch/rns510_bruteforce.ino](sketch/rns510_bruteforce.ino) | Der finale, funktionierende Brute-Force-Sketch |
| [bilder/](bilder/) | Alle Fotos & Screenshots |

## Das externe Tool

Das `RNS510_code_finder`-Tool (ein fremdes, von mir **nicht** geschriebenes Windows-
Programm) ist hier bewusst **nicht** enthalten — ich verteile fremde Binaries nicht mit.
Es findet sich über die einschlägigen VW-/Tech-Foren (RNS 510 / „code finder"). Bei mir
hat es wegen des wackligen Transistor-Links nicht zuverlässig funktioniert; der eigene
Arduino-Brute-Forcer in [sketch/](sketch/) war am Ende der Weg zum Ziel.

## Lizenz

Code und Doku stehen unter der [MIT-Lizenz](LICENSE). Bitte vor dem Nachbau den
[DISCLAIMER](DISCLAIMER.md) lesen — nur fürs **eigene** Gerät im **eigenen** Fahrzeug.

## Der ehrliche Schlusssatz

Der Transistor-Hack hat funktioniert, war aber für 115200 Baud **grenzwertig** —
daher viele Timeouts und ein zäher Durchlauf. **Die saubere Lösung** für das nächste
Mal: ein **USB-auf-RS232-Adapter (5–8 €)** oder ein **MAX3232-Modul (2–3 €)**. Damit
wäre das Originaltool in **Sekunden** durchgelaufen, ganz ohne Gebastel. Trotzdem: der
Eigenbau hat alles bewiesen und am Ende den Code geliefert.
