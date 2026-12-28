#include <BB8Bno086.h>
BB8Bno086 imu;

void setup() {
  Serial.begin(115200);
  imu.begin();
}

void loop() {
  imu.task();
  static uint32_t last = 0;
  if (millis() - last < 100) return;
  last = millis();
  Serial.print("samples="); Serial.print(imu.samples);
  Serial.print(" resets="); Serial.print(imu.resets);
  if (!imu.fresh()) {
    Serial.println(" STALE");
    return;
  }
  Serial.print(" pitch="); Serial.print(imu.data.pitch);
  Serial.print(" roll="); Serial.println(imu.data.roll);
}
