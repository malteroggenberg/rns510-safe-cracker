# Der Ablauf chronologisch — was lief, was nicht

Kurzfassung der Reise, als Zeitstrahl. Nützlich fürs Video und als „so lief's wirklich".

1. **Idee & Recherche.** Kein USB-RS232 da → Arduino als Brücke. Recherche ergab:
   RNS 510 hat eine reine RS232-Verbindung, Code-Auslesen per `RNS510_code_finder`.

2. **Pins gefunden.** Nicht am Quadlock, sondern am **26-pol AV-Stecker**:
   Pin 2 = TX, Pin 1 = RX, Pin 14 = GND. Mit dem Multimeter bestätigt (Pin 2 ~ −3,9 V).

3. **Pegelwandler gebaut** — zwei NPN-Inverter (erst mit falschem Pinout/falschem
   KI-Schaltplan, mehrfach neu aufgebaut und einzeln durchgemessen, bis beide Stufen
   im Loopback echoten). 10k-Pull-ups gegen 1k getauscht wegen 115200.

4. **Board-Odyssee.** Uno R4 Minima → Tool friert ein, USB wird „nicht erkannt".
   Nano 33 BLE = auch nativer USB. **Wechsel auf Elegoo Mega 2560 (CH340)** → stabiler
   Port, `Serial1`.

5. **Protokoll geknackt.** `.exe` analysiert (Baud 115200, Befehle `version`,
   `TpPvVerifyPin`). Radio ist VxWorks mit `->`-Shell. **`version` lieferte sauber
   Made-on/Kernel** → ganze Kette steht.

6. **Tool vs. Eigenbau.** Das Tool hing am wackligen Link (Timeouts, „Kernel: Error",
   Einfrieren). Entscheidung: **eigenen Brute-Forcer** auf dem Mega schreiben.

7. **Brute-Forcer debuggt.** Reihe von Fixes: nicht-blockierend, Char-Array statt
   String (Puffer-Überlauf!), `->`-Prompt-Sync, Timeout 6 s → 2 s, Retries 6 → 3,
   EEPROM-Resume + gespeicherte Skip-Liste + Fundcode.

8. **Stabilität.** Reboot-Loop durch Erdschleife erkannt → „erst booten, dann
   einstecken". Radio schläft ohne CAN → in Etappen mit EEPROM-Resume.

9. **Treffer.** Durchgelaufen bis **Code 1132 → `Hash valid` → GEFUNDEN.** 🎉

## Was gut funktioniert hat

- 26-pol-Pins + 115200 + VxWorks-`TpPvVerifyPin` — stimmte alles.
- Mega 2560 (CH340) als Board.
- Eigener Brute-Forcer mit schnellem Char-Puffer + Prompt-Sync + EEPROM-Resume.

## Was NICHT funktioniert hat

- Native-USB-Boards (R4 Minima, Nano 33 BLE) mit dem alten .NET-Tool.
- KI-generierter Schaltplan (Cirkit) — fehlerhaft.
- 10k-Pull-ups bei 115200 (zu langsam).
- Nur Pin 14 als Masse / Erdschleife → Reboot-Loop.
- String-pro-Byte-Parsing (Puffer-Überlauf → Timeouts).
- Transistor-Link **zuverlässig** bei 115200 — ging, aber grenzwertig (viele Skips).

## Verbesserungsideen (fürs Video / Repo)

- **MAX3232-Modul** oder **USB-RS232-Adapter** statt Transistoren → keine Skips,
  Tool in ~5 s durch.
- **CAN-Keep-Alive** (MCP2515), damit das Radio auf dem Tisch wach bleibt.
- Brute-Force-Reihenfolge klüger (z. B. zuerst 0–1999, Tool-Default-Bereich).
- Optional: Hash direkt auslesen (`d 0xfe959d64,16`) und offline cracken — nur sinnvoll,
  wenn der Hash-Algorithmus bekannt ist.
