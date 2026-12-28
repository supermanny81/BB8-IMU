# BB8 IMU

For the UNO R4 WiFi, plug the SparkFun SEN-22857 into the 3.3 V Qwiic port
(Wire1, default address 0x4B). Run `pio run -e uno_r4_wifi` and monitor USB at
115200 baud. This target runs on the UNO itself. It does not require a second
microcontroller or the old EasyTransfer serial link. The original Pro 16 MHz
MPU6050 sketch remains a separate build.

The header-only driver requests the BNO086 game rotation vector every 10 ms.
It reports gravity-based pitch and roll in degrees. No magnetometer or absolute
yaw is used. On reset the report is requested again. Invalid, inverted or stale
samples must inhibit balance control. The 50 ms check measures host arrival
time and cannot detect a stalled main loop or guarantee the age of queued data.

With motor power disconnected, verify near-zero readings on level ground.
Rotate one axis at a time. Positive X rotation should increase roll and positive
Y rotation should decrease pitch. Verify how those signs map to the installed
tray before driving. Check for about 100 new samples per second. Test startup
without the sensor, resets, disconnects and reconnects. Monitor for STALE and
verify recovery. Check timing again under load before closing the control loop.

Host checks from the repository root:

    c++ -std=c++11 -Iinclude tests/sample.cpp -o /tmp/bb8-sample && /tmp/bb8-sample
