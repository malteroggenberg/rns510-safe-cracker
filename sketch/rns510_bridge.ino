// Transparent bridge USB <-> radio (Mega 2560, Serial1).
// For MANUAL testing in the Serial Monitor (115200, line ending "Newline"):
//   version
//   TpPvVerifyPin(0000)
// Non-blocking, so the constant debug log never jams the buffer.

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
