// Transparente Bruecke USB <-> Radio (Mega 2560, Serial1).
// Zum MANUELLEN Testen im Serial Monitor (115200, Zeilenende "Neue Zeile"):
//   version
//   TpPvVerifyPin(0000)
// Nicht-blockierend, damit der Dauer-Debug-Log nichts staut.

#define BAUD 115200
void setup() {
  Serial.begin(BAUD);
  Serial1.begin(BAUD);
}
void loop() {
  while (Serial1.available() && Serial.availableForWrite() > 0)
    Serial.write(Serial1.read());
  while (Serial.available() && Serial1.availableForWrite() > 0)
    Serial1.write(Serial.read());
}
