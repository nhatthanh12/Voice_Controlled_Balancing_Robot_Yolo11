# Voice_Controlled_Balancing_Robot_Yolo11


# Two-Wheeled Self-Balancing Robot (XiaoZhi MCP + YOLO/NCNN)

A hand-wired two-wheeled self-balancing robot combining real-time stabilization, expressive 8x8 LED matrix eyes, conversational voice control via XiaoZhi MCP, and edge object detection with spoken feedback on a Raspberry Pi[cite: 2, 3].

## Hardware & Media

<p align="center">
  <img src="docs/media/hero-robot.jpg" alt="Robot overview" width="48%" />
  <img src="docs/media/wiring-handwired.jpg" alt="Hand-wired electronics" width="48%" />
</p>

- **Balance & Expressions:** ESP32, MPU6050 IMU, dual stepper drivers (`FastAccelStepper`), and dual 8x8 MAX7219 (`FC-16`) LED matrices[cite: 2, 3].
- **Voice & MCP:** ESP32 DevKit V1 running XiaoZhi firmware (ESP-IDF 5.5.3) paired with `xiaozhi.me`[cite: 2, 3].
- **Vision & Audio:** Raspberry Pi running Ultralytics YOLO/NCNN with `espeak` output over MAX98357[cite: 2, 3].

## Repository Layout

```text
├── firmware/esp32-balance-mcp/   # Modular Arduino sketch & headers (keep secrets.h local)
├── vision/raspberry-pi-yolo/     # YOLO/NCNN inference script, requirements & notes
├── hardware/                     # Pinout table, power notes & real assembly photos
└── docs/                         # Architecture, setup guides, overview DOCX & media/
