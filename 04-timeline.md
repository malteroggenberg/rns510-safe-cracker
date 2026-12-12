# The timeline — what worked, what didn't

A short version of the journey, as a timeline. Useful as a "how it actually went".

1. **Idea & research.** No USB-RS232 on hand → Arduino as the bridge. Research showed:
   the RNS 510 has a pure RS232 connection, code read-out via `RNS510_code_finder`.

2. **Found the pins.** Not on the Quadlock, but on the **26-pin AV connector**:
   pin 2 = TX, pin 1 = RX, pin 14 = GND. Confirmed with the multimeter (pin 2 ~ −3.9 V).

3. **Built the level shifter** — two NPN inverters (first with the wrong pinout / wrong
   AI schematic, rebuilt several times and measured each stage until both echoed in
   loopback). Swapped the 10k pull-ups for 1k because of 115200.

4. **Board odyssey.** Uno R4 Minima → tool freezes, USB "not recognized". Nano 33 BLE =
   also native USB. **Switched to the Elegoo Mega 2560 (CH340)** → stable port,
   `Serial1`.

5. **Cracked the protocol.** Analyzed the `.exe` (baud 115200, commands `version`,
   `TpPvVerifyPin`). The radio is VxWorks with a `->` shell. **`version` returned a
   clean Made-on/Kernel** → the whole chain stands.

6. **Tool vs. home build.** The tool hung on the wobbly link (timeouts, "Kernel: Error",
   freezing). Decision: **write my own brute-forcer** on the Mega.

7. **Debugged the brute-forcer.** A series of fixes: non-blocking, char array instead of
   String (buffer overflow!), `->` prompt sync, timeout 6 s → 2 s, retries 6 → 3, EEPROM
   resume + stored skip list + found code.

8. **Stability.** Reboot loop from a ground loop identified → "boot first, then plug
   in". Radio sleeps without CAN → work in stages with EEPROM resume.

9. **Hit.** Ran up to **code 1132 → `Hash valid` → FOUND.** 🎉

## What worked well

- 26-pin pins + 115200 + VxWorks `TpPvVerifyPin` — all correct.
- Mega 2560 (CH340) as the board.
- Own brute-forcer with a fast char buffer + prompt sync + EEPROM resume.

## What did NOT work

- Native-USB boards (R4 Minima, Nano 33 BLE) with the old .NET tool.
- AI-generated schematic (Cirkit) — faulty.
- 10k pull-ups at 115200 (too slow).
- Only pin 14 as ground / ground loop → reboot loop.
- Per-byte String parsing (buffer overflow → timeouts).
- The transistor link **reliably** at 115200 — it worked, but was marginal (many skips).

## Ideas for improvement

- **MAX3232 module** or **USB-RS232 adapter** instead of transistors → no skips, tool
  done in ~5 s.
- **CAN keep-alive** (MCP2515) so the radio stays awake on the bench.
- Smarter brute-force order (e.g. 0–1999 first, the tool's default range).
- Optionally: read the hash directly (`d 0xfe959d64,16`) and crack it offline — only
  worthwhile if the hash algorithm is known.
