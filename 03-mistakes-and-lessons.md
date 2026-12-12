# Mistakes, dead ends and lessons

An honest list of what went wrong — so you (and others) get there faster.

## Hardware / wiring

1. **Assumed the wrong transistor pinout.** The Cirkit schematic was drawn for a BC547
   (C-B-E), but I had 2N2222A (E-B-C) — mirrored. Always check the datasheet of the
   **specific** transistor, don't assume "same order".

2. **The AI schematic (Cirkit) was itself wrong.** It had two different transistor
   types and tied radio TX **and** an Arduino pin to the same base — electrically
   nonsense. Lesson: don't blindly rebuild generated schematics; understand the topology
   yourself (two separate, identical inverters).

3. **Base resistor missing/bypassed.** At one point 5 V sat almost directly on the base
   → near short circuit, the ON LED dimmed. The 10k **must** be in series.

4. **10 kΩ collector pull-up too slow for 115200.** With 10k I only got garbage
   characters / question marks. **1 kΩ** gives steep edges → readable.

5. **Common ground / ground loop.** When only pin 14 + signal were connected, the radio
   went into a reboot loop; **disconnected it ran stable.** Lesson: one clean, single
   common ground (supply GND, Arduino GND, radio pin 14 at one point).
   **Trick that helped: boot the radio first, then plug in the serial wires.**

6. **5 V was only 3.68 V.** Weak USB cable/port → undervoltage → everything unreliable.
   Another cable/port, or (on the R4) the DC jack with 9 V.

## Board choice

7. **Uno R4 Minima & Nano 33 BLE = native USB → tool freezes.** Hours fighting "USB
   device not recognized" and freezing COM ports. **Fix: a board with a separate USB
   chip (CH340), here the Mega 2560.**

8. **Considered the "RESET to GND" trick on the R4** — only works as a dumb adapter and
   **swaps D0/D1**. Unnecessary on the Mega with `Serial1`.

## Software / protocol

9. **Waited for "Hash valid" even though the radio sends `value = 0 = 0x0`.** "Hash
   valid/invalid" is in the reply, but the timing/parsing has to be right. Only by
   **reading the raw stream** did I see the real format.

10. **Per-byte String operations were too slow for 115200.** The receive buffer
    (64 bytes) overflowed → replies were lost → constant timeouts. **Fix: pull the bytes
    into a char array fast first, then run `strstr`.**

11. **Sending too fast without waiting for the `->` prompt.** The first few codes went
    through, then the shell got out of step → timeouts. **Fix: only continue once both
    the decision AND the `-> ` prompt are present.**

12. **Tool froze on `WriteLine`**, because the constant debug log jammed the USB buffer.
    Only a non-blocking bridge sketch (`availableForWrite`) helped — and ultimately the
    switch to the CH340 Mega.

13. **The 6-second timeout was needlessly long.** A real reply comes in < 1 s. Lowered
    to **2 s** → skips much faster. Retry count from 6 to 3 → faster still.

14. **Didn't comment out the reset line in the sketch.** Because of that, the
    brute-forcer started over at 0 on **every upload/reset**. Lesson: disable the
    one-time EEPROM reset line with `//` after the first run.

## Operation

15. **The radio goes to sleep on the bench after ~1.5–30 min** (no CAN bus activity).
    There's no easy switch against it; really keeping it awake would need a **CAN
    keep-alive** feed. Workarounds: work in stages, use **EEPROM resume**, reboot the
    radio fresh after many skips (then the shell is responsive again).

16. **The Serial Monitor holds the COM port** — close it before every upload, otherwise
    "access denied / getsync failed".

## The biggest lesson

The real bottleneck the whole time was the **wobbly −3.9 V link through the transistors
at 115200**. Everything else (freezing tool, timeouts) followed from that. **A MAX3232
module (€2–3) or a USB-RS232 adapter (€5–8) would have solved it all cleanly in
minutes** — the original tool does it in ~5 seconds that way. The home build was
instructive and it worked, but for "just get it done" the €3 part is the way.
