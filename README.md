# Computer Vision and IoT Enabled Bot for Surveillance

An M.Tech embedded systems project that combines computer vision, IoT sensing,
wireless robot control, and mobile alerts for surveillance and environmental
monitoring in forests and large farms.

The prototype uses an ESP32-CAM for video capture, OpenCV for intruder detection,
ESP32-based sensor monitoring for environmental alerts, and nRF24L01 wireless
communication for robot movement control.

## Demo

Project demo videos are stored externally to keep this repository lightweight:

[View demo videos on Google Drive](https://drive.google.com/drive/folders/1slzZcuKx86Y6OTVafQ9uEzXUo-4Omb4I?usp=sharing)

![IoT dashboard screenshot](assets/screenshots/iot-dashboard.jpg)

![Bot and intruder detection screenshot](assets/screenshots/bot-intruder-detection.jpg)

## System Overview

```mermaid
flowchart LR
    A["ESP32-CAM"] --> B["OpenCV Vision Module"]
    B --> C["Intruder Detection Alert"]
    D["ESP32 Sensor Node"] --> E["Blynk IoT Dashboard"]
    E --> F["Mobile Notifications"]
    G["Remote Transmitter"] --> H["nRF24L01 Wireless Link"]
    H --> I["Robot Receiver"]
    I --> J["Stepper Motor Drive"]
```

## Features

- ESP32-CAM image capture and MJPEG video streaming.
- OpenCV Haar cascade based intruder/person detection.
- Gas/smoke sensing using MQ2.
- Temperature and humidity monitoring using DHT11.
- Obstacle distance sensing using ultrasonic sensor.
- Sound/noise event monitoring using microphone input.
- Blynk dashboard integration with mobile alerts.
- Servo control through Blynk virtual pins.
- Wireless robot motion control using nRF24L01 modules.

## Repository Structure

```text
assets/
  screenshots/                  Project screenshots used in this README

docs/
  papers/                       Published paper and IEEE-format draft
  presentation/                 Final review presentation
  report/                       Complete M.Tech project report

firmware/
  esp32_cam_streaming/          ESP32-CAM web streaming sketch
  iot_sensor_monitoring/        ESP32 sensor and Blynk monitoring sketch
  remote_transmitter/           nRF24L01 transmitter sketch
  robot_receiver/               nRF24L01 receiver and robot drive sketch

vision/
  intruder_detection.py         OpenCV detection script
  intruder_detection.ipynb      Original development notebook
  haarcascade_frontalface_default.xml
```

## Hardware Used

- ESP32-CAM module
- ESP32 development board
- Arduino-compatible controller boards
- nRF24L01 wireless modules
- MQ2 gas/smoke sensor
- DHT11 temperature and humidity sensor
- Ultrasonic distance sensor
- Microphone/sound sensor
- Servo motors
- Stepper motors and motor driver circuitry

## Software Stack

- Arduino IDE / ESP32 Arduino core
- OpenCV
- Python
- Blynk IoT platform
- nRF24L01 RF communication

## Running The Vision Module

Install Python dependencies:

```bash
pip install -r vision/requirements.txt
```

Run the detector after replacing the URL with the ESP32-CAM IP address:

```bash
python vision/intruder_detection.py --url http://192.168.1.100/cam-hi.jpg
```

Press `q` to close the video window.

## Firmware Setup

Before uploading ESP32 firmware, replace placeholders in the sketches:

- `YOUR_WIFI_SSID`
- `YOUR_WIFI_PASSWORD`
- `YOUR_BLYNK_AUTH_TOKEN`

Real Wi-Fi credentials and Blynk tokens should never be committed to the
repository.

## Academic References

- [Complete project report](docs/report/project-report.pdf)
- [Published paper](docs/papers/published-paper.pdf)
- [IEEE-format paper draft](docs/papers/ieee-format-draft.pdf)
- [Final review presentation](docs/presentation/final-review-presentation.pptx)

## Project Context

This repository documents an academic prototype built as part of an M.Tech
project in VLSI Design and Embedded Systems. The project is maintained as a
portfolio archive to present the architecture, implementation approach, and
working demonstration material.

## License

The source code in this repository is released under the MIT License.

Academic documents, presentation files, videos, and other non-code materials are
included for portfolio and reference purposes only, unless explicitly stated
otherwise. Third-party assets retain their original licenses.
