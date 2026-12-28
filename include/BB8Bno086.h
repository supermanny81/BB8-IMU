#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <SparkFun_BNO08x_Arduino_Library.h>
#include "BalanceSample.h"

class BB8Bno086 {
  BNO08x chip;
  bool connected = false, reporting = false;
  uint32_t attempt = 0;
  uint8_t sequence = 0;
  bool haveSequence = false;

  void configure() {
    data.valid = false;
    haveSequence = false;
    reporting = chip.enableGameRotationVector(10);
    attempt = millis();
  }

public:
  BalanceSample data;
  uint32_t resets = 0, samples = 0;

  void begin() {
    Wire1.begin();
    Wire1.setClock(100000);
    connected = chip.begin(0x4B, Wire1);
    if (connected) {
      chip.wasReset();
      configure();
    }
    attempt = millis();
  }

  bool fresh() const { return data.fresh(millis()); }

  void task() {
    uint32_t now = millis();
    if (!connected) {
      if (uint32_t(now - attempt) >= 1000) begin();
      return;
    }
    if (!data.fresh(now)) data.valid = false;
    bool event = chip.getSensorEvent();
    if (chip.wasReset()) {
      ++resets;
      configure();
      return;
    }
    if (reporting && event && chip.getSensorEventID() == SH2_GAME_ROTATION_VECTOR) {
      const uint8_t next = chip.sensorValue.sequence;
      if (!haveSequence || next != sequence) {
        sequence = next;
        haveSequence = true;
        if (data.update(millis(), chip.getGameQuatReal(), chip.getGameQuatI(),
                        chip.getGameQuatJ(), chip.getGameQuatK())) {
          ++samples;
          attempt = millis();
        }
      }
    }
    if (!fresh() && uint32_t(millis() - attempt) >= 1000) configure();
  }
};
