#pragma once
#include <stdint.h>
#include <math.h>

struct BalanceSample {
  float pitch = 0, roll = 0;
  uint32_t received = 0;
  bool valid = false;

  bool fresh(uint32_t now) const {
    return valid && uint32_t(now - received) < 50;
  }

  // Gravity convention used by the previous MPU6050 DMP receiver.
  bool update(uint32_t now, float w, float x, float y, float z) {
    const float norm = w*w + x*x + y*y + z*z;
    if (!isfinite(norm) || fabsf(norm - 1) > 0.05f) return valid = false;
    const float gx = 2 * (x*z - w*y);
    const float gy = 2 * (w*x + y*z);
    const float gz = w*w - x*x - y*y + z*z;
    if (gz <= 0) return valid = false; // outside upright operating range
    const float degrees = 57.2957795f;
    pitch = atan2f(gx, sqrtf(gy*gy + gz*gz)) * degrees;
    roll = atan2f(gy, gz) * degrees;
    received = now;
    return valid = true;
  }
};
