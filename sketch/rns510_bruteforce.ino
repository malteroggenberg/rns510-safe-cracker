// =====================================================================
// RNS 510 SAFE-Code Brute-Forcer  (Arduino Mega 2560, CH340)
// =====================================================================
// Nur fuer das EIGENE Radio im EIGENEN Fahrzeug (legitime Code-Recovery).
//
// Board:  Arduino Mega 2560 (CH340-Klon) -> stabiler COM-Port, Serial1.
// UART:   Serial1 = Pin 18 (TX1) / Pin 19 (RX1) -> Pegelwandler -> Radio.
// Radio:  26-pol AV-Stecker, Pin 2 = Radio-TX, Pin 1 = Radio-RX, Pin 14 = GND.
// Baud:   115200. Radio laeuft VxWorks, Shell-Befehl TpPvVerifyPin(XXXX).
//
// Antwort falsch: "...Hash invalid" / "value = 0 = 0x0"
// Antwort richtig: "...Hash valid"
//
// Eigenschaften:
//  - schnelles Char-Puffer-Lesen (kein String pro Byte -> kein Pufferueberlauf)
//  - wartet auf den "-> " Prompt (Shell wieder bereit) bevor der naechste Code geht
//  - EEPROM-Resume (Position), speichert Fundcode + uebersprungene Codes
//  - ueberspringt einen Code nach N Timeouts, damit es nie haengen bleibt
//
// Ergebnis dieses Projekts: Code 1132.
// =====================================================================

#include <EEPROM.h>

#define BAUD        115200
#define STOP_CODE   9999
#define TIMEOUT_MS  2000   // pro Versuch; echte Antwort kommt < 1 s
#define MAX_TRIES   3      // Timeouts bis ein Code uebersprungen wird

#define ADDR_POS       0   // int: aktuelle Position
#define ADDR_FOUND     4   // int: gefundener Code
#define ADDR_SKIPCNT   8   // int: Anzahl uebersprungener Codes
#define ADDR_SKIPLIST 12   // int[]: Liste uebersprungener Codes

int  code = 0;
bool done = false;
int  tries = 0;
int  skipCount = 0;
char buf[200];

// sendet TpPvVerifyPin(c) und wertet die Antwort aus.
// return: 0 = invalid, 1 = valid, -1 = Timeout
int checkCode(int c) {
  while (Serial1.available()) Serial1.read();          // Eingang schnell leeren
  char cmd[32];
  sprintf(cmd, "TpPvVerifyPin(%04d)\n", c);
  Serial1.print(cmd);

  int bl = 0; buf[0] = 0; int result = -1;
  unsigned long t0 = millis();
  while (millis() - t0 < TIMEOUT_MS) {
    while (Serial1.available()) {                       // ALLE Bytes sofort holen
      char ch = Serial1.read();
      if (bl >= (int)sizeof(buf) - 1) { memmove(buf, buf + 80, bl - 80); bl -= 80; }
      buf[bl++] = ch; buf[bl] = 0;
    }
    if (result < 0) {                                  // erst nach dem Holen suchen
      if (strstr(buf, "invalid"))         result = 0;
      else if (strstr(buf, "Hash valid")) result = 1;
    }
    if (result >= 0 && strstr(buf, "-> ")) return result;  // Shell wieder bereit
  }
  return result;
}

void saveSkip(int c) {
  if (skipCount < 1000) {
    EEPROM.put(ADDR_SKIPLIST + skipCount * 2, c);
    skipCount++;
    EEPROM.put(ADDR_SKIPCNT, skipCount);
  }
}

void setup() {
  Serial.begin(BAUD);
  Serial1.begin(BAUD);
  delay(500);

  // ==== EINMALIGER NEUSTART VON 0: beim 1. Upload aktiv lassen, danach mit // davor ====
  // EEPROM.put(ADDR_POS, 0); EEPROM.put(ADDR_SKIPCNT, 0);
  // =====================================================================================

  int saved; EEPROM.get(ADDR_POS, saved);
  if (saved > 0 && saved <= STOP_CODE) code = saved;
  EEPROM.get(ADDR_SKIPCNT, skipCount);
  if (skipCount < 0 || skipCount > 1000) skipCount = 0;

  Serial.print("Start ab Code "); Serial.println(code);
  int f; EEPROM.get(ADDR_FOUND, f);
  if (f > 0 && f <= STOP_CODE) { Serial.print("Frueher GEFUNDEN: "); Serial.println(f); }
  Serial.print("Uebersprungen bisher: "); Serial.println(skipCount);
  for (int i = 0; i < skipCount && i < 300; i++) {
    int s; EEPROM.get(ADDR_SKIPLIST + i * 2, s);
    Serial.print("  skip "); Serial.println(s);
  }
  Serial.println("---");
}

void loop() {
  if (done) return;
  int r = checkCode(code);

  if (r == 1) {                                 // moeglicher Treffer -> 3x bestaetigen
    if (checkCode(code) == 1 && checkCode(code) == 1) {
      char b[8]; sprintf(b, "%04d", code);
      Serial.print("\n*** CODE GEFUNDEN: "); Serial.print(b); Serial.println(" ***");
      EEPROM.put(ADDR_FOUND, code);
      done = true; return;
    }
    code++; tries = 0;                          // war nur ein Glitch
  } else if (r == 0) {                          // falsch -> weiter
    code++; tries = 0; EEPROM.put(ADDR_POS, code);
    char b[8]; sprintf(b, "%04d", code); Serial.print("ok bis "); Serial.println(b);
  } else {                                      // Timeout
    tries++;
    if (tries >= MAX_TRIES) {
      char b[8]; sprintf(b, "%04d", code);
      Serial.print(">> uebersprungen: "); Serial.println(b);
      saveSkip(code);
      code++; tries = 0; EEPROM.put(ADDR_POS, code);
    }
  }

  if (code > STOP_CODE) { Serial.println("Bereich durch."); done = true; }
  delay(80);
}
