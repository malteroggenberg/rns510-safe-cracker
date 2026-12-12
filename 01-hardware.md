# Hardware: Schaltung, Bauteile, Verdrahtung

## Bauteilliste (finaler, funktionierender Aufbau)

| Teil | Wert / Typ | Anzahl | Zweck |
|---|---|---|---|
| Arduino | **Elegoo Mega 2560** (CH340) | 1 | Brücke USB ↔ Radio, nutzt `Serial1` |
| NPN-Transistor | **2N2222A** (BC547 ginge auch, anderer Pinout!) | 2 | invertierende Pegelwandler-Stufen |
| Widerstand | **10 kΩ** | 2 | Basiswiderstände |
| Widerstand | **1 kΩ** | 2 | Kollektor-Pull-ups (schnelle Flanken für 115200!) |
| Diode | 1N4148 (optional) | 1 | Clamp gegen die −3,9 V am Empfang |
| Netzteil | Labornetzteil **12 V / ≥5 A** | 1 | Versorgung des Radios |
| Dupont-Kabel, Breadboard | — | — | Aufbau |

Nicht gebraucht, aber die sauberere Alternative: **MAX3232-Modul** (ersetzt beide
Transistorstufen) oder gleich ein **USB-RS232-Adapter** (ersetzt den ganzen Arduino).

## Warum der Mega 2560 (und nicht R4 Minima / Nano 33 BLE)

- **R4 Minima** und **Nano 33 BLE** haben **nativen USB** (USB läuft über den Hauptchip).
  Das alte .NET-Tool hängte sich daran auf, der COM-Port fror ein, „USB-Gerät nicht
  erkannt", ständiges Ab-/Anstecken.
- Der **Mega 2560 (Klon)** hat einen **separaten CH340-USB-Chip** → bockstabiler
  COM-Port. Und er hat eine **echte zweite Hardware-UART** (`Serial1` auf **Pin 18 = TX1**,
  **Pin 19 = RX1**), sodass der Brücken-/Brute-Force-Sketch dort bei 115200 sauber läuft.
- Ein **klassischer Nano** (CH340) hätte auch gereicht, dann aber nur mit dem
  RESET-auf-GND-Trick als reiner USB-Seriell-Adapter (und D0/D1 vertauscht).

![Mega 2560](bilder/08-arduino-mega-elegoo.jpg)

## Die zwei Inverter-Stufen (Pegelwandler 5 V TTL ↔ RS232)

Das Radio spricht **echtes RS232**: Ruhepegel negativ (~ −3,9 V gemessen), invertierte
Logik. Ein 5-V-Arduino kann das nicht direkt — ±12 V würden ihn zerstören, und die
Polarität ist verkehrt. Lösung: pro Richtung eine invertierende Transistorstufe.

**2N2222-Pinbelegung** (flache Seite zu dir, Beine nach unten): **1 = Emitter,
2 = Basis, 3 = Kollektor**. Achtung: das ist **spiegelverkehrt zum BC547** (C-B-E)!

![2N2222 Pinout](bilder/05-2n2222-pinout.png)

**Beide Stufen sind identisch aufgebaut, nur Ein-/Ausgang unterscheiden sich:**

```
Pro Stufe:
  Emitter (Bein 1)  -> GND
  Basis   (Bein 2)  -> 10 kΩ -> Eingang
  Kollektor (Bein 3)-> 1 kΩ  -> +5 V      (Pull-up, 1k wegen 115200!)
  Kollektor (Bein 3)-> Ausgang
```

| Stufe | Eingang | Ausgang |
|---|---|---|
| **A — Empfang** (Radio → PC) | Radio-TX (**Pin 2**) über 10k an Basis | Kollektor → **Mega Pin 19 (RX1)** |
| **B — Senden** (PC → Radio) | **Mega Pin 18 (TX1)** über 10k an Basis | Kollektor → Radio-RX (**Pin 1**) |

**Gemeinsame Masse:** Radio **Pin 14** ↔ Mega **GND** ↔ Netzteil-GND — alle auf einem
Punkt. (Eine schlechte/fehlende gemeinsame Masse war eine der Fehlerquellen, siehe
[03-fehler-und-lektionen.md](03-fehler-und-lektionen.md).)

**Optionale Clamp-Diode** an Stufe A: 1N4148 von Basis nach GND, **Kathode (Ring) an
der Basis**, Anode an GND — fängt die −3,9 V ab. Für kurzen Betrieb nicht zwingend.

![Breadboard-Aufbau](bilder/07-breadboard-aufbau.jpg)

## ASCII-Schaltbild (eine Stufe)

```
          +5V
           |
          [1k]
           |
 Eingang--[10k]--+--- B    C ---+--- Ausgang
                 |      \  /     
                (2N2222) E       
                         |       
                        GND      
```

## Stromversorgung — wichtige Punkte

- Radio an **12 V**, Strombegrenzung **≥ 5 A** (Boot-Strom kann hoch sein).
- **Erst das Radio booten, dann die Serial-Kabel einstecken** — sonst destabilisiert
  der Aufbau das Radio (Reboot-Loop).
- Der Arduino-5V-Pin muss wirklich ~5 V liefern. Bei einem schwachen USB-Kabel/Port
  kamen nur **3,68 V** — das machte alles unzuverlässig. Abhilfe: anderes Kabel/Port,
  oder (beim R4) über den DC-Jack mit 9 V versorgen.
