# Hardware: circuit, components, wiring

## Bill of materials (final, working build)

| Part | Value / type | Qty | Purpose |
|---|---|---|---|
| Arduino | **Elegoo Mega 2560** (CH340) | 1 | Bridge USB ↔ radio, uses `Serial1` |
| NPN transistor | **2N2222A** (BC547 works too, different pinout!) | 2 | Inverting level-shifter stages |
| Resistor | **10 kΩ** | 2 | Base resistors |
| Resistor | **1 kΩ** | 2 | Collector pull-ups (fast edges for 115200!) |
| Diode | 1N4148 (optional) | 1 | Clamp against the −3.9 V on the receive line |
| Power supply | Bench supply **12 V / ≥5 A** | 1 | Powers the radio |
| Dupont wires, breadboard | — | — | Assembly |

Not used, but the cleaner alternative: a **MAX3232 module** (replaces both transistor
stages) or a **USB-RS232 adapter** straight away (replaces the whole Arduino).

## Why the Mega 2560 (and not the R4 Minima / Nano 33 BLE)

- The **R4 Minima** and **Nano 33 BLE** have **native USB** (USB runs through the main
  chip). The old .NET tool hung on that: the COM port froze, "USB device not
  recognized", constant unplugging/replugging.
- The **Mega 2560 (clone)** has a **separate CH340 USB chip** → rock-solid COM port.
  And it has a **real second hardware UART** (`Serial1` on **pin 18 = TX1**,
  **pin 19 = RX1**), so the bridge/brute-force sketch runs cleanly there at 115200.
- A **classic Nano** (CH340) would have worked too, but only with the RESET-to-GND
  trick as a dumb USB-serial adapter (and with D0/D1 swapped).

![Mega 2560](images/08-arduino-mega-elegoo.jpg)

## The two inverter stages (level shifter 5 V TTL ↔ RS232)

The radio speaks **true RS232**: negative idle level (~ −3.9 V measured), inverted
logic. A 5 V Arduino can't drive that directly — ±12 V would destroy it, and the
polarity is backwards. Solution: one inverting transistor stage per direction.

**2N2222 pinout** (flat side facing you, legs down): **1 = emitter, 2 = base,
3 = collector**. Watch out: this is **mirrored relative to the BC547** (C-B-E)!

![2N2222 pinout](images/05-2n2222-pinout.png)

**Both stages are built identically; only input/output differ:**

```
Per stage:
  Emitter   (leg 1) -> GND
  Base      (leg 2) -> 10 kΩ -> input
  Collector (leg 3) -> 1 kΩ  -> +5 V      (pull-up, 1k because of 115200!)
  Collector (leg 3) -> output
```

| Stage | Input | Output |
|---|---|---|
| **A — receive** (radio → PC) | radio TX (**pin 2**) via 10k to base | collector → **Mega pin 19 (RX1)** |
| **B — transmit** (PC → radio) | **Mega pin 18 (TX1)** via 10k to base | collector → radio RX (**pin 1**) |

**Common ground:** radio **pin 14** ↔ Mega **GND** ↔ supply GND — all at one point.
(A bad/missing common ground was one of the failure sources, see
[03-mistakes-and-lessons.md](03-mistakes-and-lessons.md).)

**Optional clamp diode** on stage A: 1N4148 from base to GND, **cathode (ring) at the
base**, anode to GND — catches the −3.9 V. Not strictly required for short runs.

![Breadboard build](images/07-breadboard-build.jpg)

## ASCII schematic (one stage)

```
          +5V
           |
          [1k]
           |
 input---[10k]--+--- B    C ---+--- output
                |      \  /
               (2N2222) E
                        |
                       GND
```

## Power — important points

- Radio on **12 V**, current limit **≥ 5 A** (boot current can be high).
- **Boot the radio first, then plug in the serial wires** — otherwise the setup
  destabilizes the radio (reboot loop).
- The Arduino 5V pin must actually deliver ~5 V. With a weak USB cable/port I only got
  **3.68 V** — which made everything unreliable. Fix: another cable/port, or (on the R4)
  power it from the DC jack with 9 V.
