# Fehler, Sackgassen und Lektionen

Eine ehrliche Liste dessen, was schiefging — damit du (und andere) es schneller haben.

## Hardware / Verdrahtung

1. **Falsche Transistor-Pinbelegung angenommen.** Der Cirkit-Schaltplan war für BC547
   gezeichnet (C-B-E), ich hatte aber 2N2222A (E-B-C) — spiegelverkehrt. Immer das
   Datenblatt des **konkreten** Transistors prüfen, nicht „gleiche Reihenfolge" annehmen.

2. **Der KI-Schaltplan (Cirkit) war selbst falsch.** Er hatte zwei unterschiedliche
   Transistortypen und legte Radio-TX **und** einen Arduino-Pin auf dieselbe Basis —
   elektrisch Unsinn. Lektion: generierte Schaltpläne nicht blind nachbauen, sondern
   die Topologie selbst verstehen (zwei getrennte, identische Inverter).

3. **Basiswiderstand fehlte/überbrückt.** Einmal lag 5 V quasi direkt auf der Basis
   → Fast-Kurzschluss, die ON-LED dimmte. Der 10k **muss** in Reihe liegen.

4. **10 kΩ Kollektor-Pull-up zu langsam für 115200.** Mit 10k kamen nur
   Zeichen-Salat/Fragezeichen. **1 kΩ** macht steile Flanken → lesbar.

5. **Gemeinsame Masse / Erdschleife.** Als nur Pin 14 + Signal dranhingen, ging das
   Radio in einen Reboot-Loop; **abgeklemmt lief es stabil.** Lektion: eine saubere,
   einzige gemeinsame Masse (Netzteil-GND, Arduino-GND, Radio Pin 14 auf einem Punkt).
   **Trick, der half: erst Radio booten, dann die Serial-Kabel einstecken.**

6. **5 V waren nur 3,68 V.** Schwaches USB-Kabel/Port → Unterspannung → alles
   unzuverlässig. Anderes Kabel/Port, oder (beim R4) DC-Jack mit 9 V.

## Board-Wahl

7. **Uno R4 Minima & Nano 33 BLE = nativer USB → Tool friert ein.** Stundenlang gegen
   „USB-Gerät nicht erkannt" und einfrierende COM-Ports gekämpft. **Lösung: Board mit
   separatem USB-Chip (CH340), hier der Mega 2560.**

8. **Beim R4 den „RESET auf GND"-Trick erwogen** — funktioniert nur als dummer Adapter
   und **vertauscht D0/D1**. Beim Mega mit `Serial1` unnötig.

## Software / Protokoll

9. **Auf „Hash valid" gewartet, obwohl das Radio `value = 0 = 0x0` schickt.** „Hash
   valid/invalid" steht zwar auch in der Antwort, aber das Timing/Parsing muss stimmen.
   Erst durch das **rohe Mitlesen** sah ich das echte Format.

10. **String-Operationen pro Byte waren zu langsam für 115200.** Der Empfangspuffer
    (64 Byte) lief über → Antworten gingen verloren → Dauer-Timeouts. **Fix: Bytes
    zuerst schnell in ein Char-Array holen, erst danach `strstr` suchen.**

11. **Zu schnelles Senden ohne auf den `->`-Prompt zu warten.** Die ersten paar Codes
    gingen, dann kam die Shell aus dem Takt → Timeouts. **Fix: erst weiter, wenn
    Entscheidung UND `-> `-Prompt da sind.**

12. **Tool fror beim `WriteLine` ein**, weil der Dauer-Debug-Log den USB-Puffer
    staute. Erst ein nicht-blockierender Bridge-Sketch (`availableForWrite`) half —
    und letztlich der Wechsel auf den CH340-Mega.

13. **6-Sekunden-Timeout war unnötig lang.** Eine echte Antwort kommt in < 1 s. Auf
    **2 s** gesenkt → Skips viel schneller. Retry-Anzahl von 6 auf 3 → noch schneller.

14. **Reset-Zeile im Sketch nicht auskommentiert.** Dadurch fing der Brute-Forcer bei
    **jedem Upload/Reset wieder bei 0** an. Lektion: die einmalige EEPROM-Reset-Zeile
    nach dem ersten Lauf mit `//` deaktivieren.

## Betrieb

15. **Radio schläft auf dem Tisch nach ~1,5–30 Min ein** (keine CAN-Bus-Aktivität).
    Es gibt keinen einfachen Schalter dagegen; echtes Wachhalten bräuchte eine
    **CAN-Keep-Alive-Einspeisung**. Gegenmittel: in Etappen arbeiten, **EEPROM-Resume**
    nutzen, Radio bei vielen Skips frisch neu booten (dann ist die Shell wieder fix).

16. **Serial Monitor hält den COM-Port** — vor jedem Upload schließen, sonst
    „Zugriff verweigert / getsync failed".

## Die größte Lektion

Der eigentliche Engpass war die ganze Zeit der **wacklige −3,9-V-Link über die
Transistoren bei 115200**. Alles andere (einfrierendes Tool, Timeouts) war Folge davon.
**Ein MAX3232-Modul (2–3 €) oder ein USB-RS232-Adapter (5–8 €) hätte alles in Minuten
sauber gelöst** — das Originaltool macht es damit in ~5 Sekunden. Der Eigenbau war
lehrreich und hat funktioniert, aber für ein „einfach erledigen" ist das 3-€-Teil der
Weg.
