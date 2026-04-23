# Firmware

This folder contains the embedded firmware used in the surveillance robot prototype.

## Sketches

- `esp32_cam_streaming/` - ESP32-CAM HTTP endpoints for image capture and MJPEG streaming.
- `iot_sensor_monitoring/` - ESP32 sensor monitoring with Blynk alerts and servo control.
- `robot_receiver/` - nRF24L01 receiver that drives the robot stepper motors.
- `remote_transmitter/` - nRF24L01 transmitter that sends joystick movement commands.

## Setup Notes

Before uploading the ESP32 sketches, replace placeholder values such as
`YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, and `YOUR_BLYNK_AUTH_TOKEN` with your
local test credentials. Do not commit real credentials to the repository.

## Main Libraries

- ESP32 Arduino core
- `esp32cam`
- `BlynkSimpleEsp32`
- `ESP32Servo`
- `DHT`
- `RF24`
