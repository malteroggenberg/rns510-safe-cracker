# Protocol: pinout, baud rate, VxWorks shell

## Where the serial interface is

**Not** on the big Quadlock (that only carries speakers, CAN, CD changer, SAFE signal,
etc.). The serial debug interface is on the **26-pin AV connector** (the lower connector
on the pinout sticker, the one with green/red/blue sync).

Embossed on the connector: **"14" at bottom left, "1" at bottom right.**

![AV connector close-up](images/04-av-connector-26pin-closeup.jpg)

| Pin | Signal | Measured (idle, vs GND) |
|---|---|---|
| **2** | **Radio TX** (radio sends) | ~ **−3.9 V** (true RS232, idle negative) |
| **1** | **Radio RX** (radio receives) | ~ 0.9 V |
| **14** | **GND** | 0 V |

- **Baud rate: 115200** (confirmed: readable VxWorks boot log; and the tool .exe also
  sets 115200 internally).
- It is **true, inverted RS232** → a 5 V board needs a level shifter + inversion.

![Tool wiring diagram (26-pin → DB9)](images/03-tool-wiring-db9.png)

### TX/RX mnemonic (don't mix them up!)

A transmitter always goes to a receiver:
- Radio **TX** (pin 2) → Arduino **RX**
- Arduino **TX** → radio **RX** (pin 1)

## The radio runs VxWorks internally

From the boot log (`version` command):

```
VxWorks (for MPC5200B-HABANERO (Mask B3, 0x0022)- 1.2/26 (256MB)) version 5.5.1.
Kernel: WIND version 2.6.
Made on Nov 19 2008, 15:49:26.
```

There is a **target shell (tShell)** with the prompt **`->`**. Over serial you can type
shell commands.

## The commands (extracted from the tool .exe)

| Purpose | Command / reply |
|---|---|
| Get version/info | `version` → returns `Made on …`, `Kernel: …` |
| Check PIN | `TpPvVerifyPin(XXXX)` (XXXX = 4 digits, e.g. `0000`) |
| Reply on wrong code | `…Theft Protection:TpPvVerifyPin(): entered PIN/Hash invalid` + `value = 0 = 0x0` |
| Reply on correct code | `…Hash valid` + `value` ≠ 0 |
| Prompt (shell ready again) | `-> ` |

> Important: "Hash valid/invalid" is **the radio's own reply**, not just something the
> tool displays. You have to parse for it.

The radio **continuously writes debug log** to the same console (heartbeats, timers,
memory monitor …). These lines must be **ignored** when parsing — the brute-force sketch
only looks for `invalid` or `Hash valid`.

## Testing manually (without the tool)

With a transparent bridge sketch and the Serial Monitor (115200, line ending "Newline"):

```
version
TpPvVerifyPin(0000)
```

If the VxWorks text / `…Hash invalid` comes back, the whole chain works.
