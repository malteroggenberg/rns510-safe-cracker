# VW RNS 510 — Reading the SAFE code (full write-up)

How I read the **SAFE code** of a **VW RNS 510** (`1T0 035 680 B`, HW H02, SW 0800)
without a dealer — using a home-made USB-to-RS232 bridge built from an Arduino, a
transistor level shifter, and my own brute-forcer running against the radio's VxWorks
shell.

> **Result: code `1132`** ✅ (2026-12-12, ~04:23, after a long night)

![Radio label](images/01-radio-label-and-pinout.jpg)

## Starting point

- The RNS 510 had been without power for too long → it now demands the SAFE code.
- No ready-made USB-to-RS232 adapter on hand → idea: use an Arduino as the bridge.
- A tool (`RNS510_code_finder`) can read the code, but it needs a real serial
  (RS232/COM) connection.

## The short version (what worked in the end)

1. **Serial interface** on the radio: the 26-pin AV connector (not the Quadlock).
   - **Pin 2 = radio TX**, **Pin 1 = radio RX**, **Pin 14 = GND**.
   - **115200 baud**, true RS232 (idle level ~ −3.9 V).
2. **Level shifter**: two NPN transistors (2N2222) as inverting stages between the
   5 V Arduino and the RS232 radio (details in [01-hardware.md](01-hardware.md)).
3. **Arduino**: **Elegoo Mega 2560** (CH340 chip = stable COM port, dedicated
   hardware UART `Serial1`). **Not** the Uno R4 Minima or Nano 33 BLE — their native
   USB froze the tool.
4. **Protocol**: the radio runs **VxWorks** internally with a shell (`->`). For each
   code it sends `TpPvVerifyPin(XXXX)`; the reply contains `Hash invalid` / `Hash valid`.
5. **Brute force** in the end not via the tool, but with my own **Arduino sketch**
   ([sketch/rns510_bruteforce.ino](sketch/rns510_bruteforce.ino)) that walks the codes,
   filters the debug spam, and stores the hit + skipped codes in EEPROM.

## Contents

| File | What's in it |
|---|---|
| [01-hardware.md](01-hardware.md) | Circuit, components, final wiring |
| [02-protocol.md](02-protocol.md) | Pinout, baud rate, VxWorks commands |
| [03-mistakes-and-lessons.md](03-mistakes-and-lessons.md) | Every mistake, dead end and lesson |
| [04-timeline.md](04-timeline.md) | The journey in order — what worked, what didn't |
| [sketch/rns510_bridge.ino](sketch/rns510_bridge.ino) | Transparent bridge for manual testing in the Serial Monitor |
| [sketch/rns510_bruteforce.ino](sketch/rns510_bruteforce.ino) | The final, working brute-force sketch |
| [images/](images/) | All photos & screenshots |

## The code-finder tool

I used an existing Windows program called `RNS510_code_finder` (a .NET GUI tool that
circulates on VW/tech forums). It is **not** mine and is **not** included here — I don't
redistribute third-party binaries. In my case it never ran reliably because of the shaky
transistor link, which is why I ended up writing my own Arduino brute-forcer in
[sketch/](sketch/).

The open-source equivalent is worth a look and does the same job in Python:

- **[SlashGordon/rns510-code-finder](https://github.com/SlashGordon/rns510-code-finder)** (MIT) — Python brute-forcer over a serial port.
- Author's write-up: [slashgordon.link — How I Resurrected My RNS 510](https://www.slashgordon.link/post/rns510_code_finder/).

## The honest closing note

The transistor hack worked, but it was **marginal** at 115200 baud — hence the many
timeouts and a sluggish run. **The clean solution** for next time: a **USB-to-RS232
adapter (€5–8)** or a **MAX3232 module (€2–3)**. With either, the original tool would
have finished in **seconds**, no tinkering. Still: the home build proved everything and
delivered the code in the end.

## License

Code and docs are under the [MIT License](LICENSE). Please read the
[DISCLAIMER](DISCLAIMER.md) before rebuilding — for your **own** device in your **own**
vehicle only.
