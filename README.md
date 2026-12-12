# 🤖 ICM-20948 DMA SPI STM32 Driver

A custom register-level C++ driver for the **ICM-20948 9-axis IMU**, initially targeting the **STM32F411RE** microcontroller.

The project implements low-level SPI communication and DMA-based data acquisition without relying on STM32 HAL or CubeMX-generated peripheral configuration.



## Features

- [x] Register-level SPI1 configuration
- [x] DMA2 configuration for SPI1
- [x] Full-duplex SPI communication using DMA
- [x] Accelerometer data acquisition
- [x] Gyroscope data acquisition
- [x] DMA transfer-completion monitoring
- [x] DMA error detection
- [x] Transfer timeout handling
- [x] Buffer-capacity validation
- [x] SPI error handling
- [ ] non-blocking DMA interrupt-based transfers
- [ ] Sensor calibration
- [ ] Orientation estimation
      
## 🖥️ Hardware

| Component | Description |
|---|---|
| Microcontroller | STM32 Nucleo-F411RE |
| IMU | Adafruit ICM-20948 9-DoF IMU |
| Communication | SPI |
| DMA controller | DMA2 |

### 📌 SPI Pin Configuration

| STM32 Pin | SPI Function | Connection |
|---|---|---|
| PA5 | SPI1_SCK | IMU SCK |
| PA6 | SPI1_MISO | IMU MISO |
| PA7 | SPI1_MOSI | IMU MOSI |
| PA4 | Chip Select | IMU CS |

## 🔄 DMA Configuration

The driver uses two DMA2 streams to implement full-duplex SPI communication.

| DMA Stream | Channel | Direction | Function |
|---|---|---|---|
| DMA2 Stream 0 | 3 | Peripheral-to-memory | SPI1 RX |
| DMA2 Stream 3 | 3 | Memory-to-peripheral | SPI1 TX |

The TX stream transmits dummy bytes when receiving sensor data, generating the SPI clock required for the RX stream.

## 📁 Project Structure

```text
.
├── Inc/
│   ├── cmsis/
│   ├── dma.hpp
│   ├── i2c.hpp
│   ├── icm20948.hpp
│   ├── spi.hpp
│   └── sysclock.hpp
│
├── Src/
│   ├── dma.cpp
│   ├── i2c.cpp
│   ├── icm20948.cpp
│   ├── main.cpp
│   ├── spi.cpp
│   ├── syscalls.c
│   ├── sysmem.c
│   ├── sysclock.cpp
│   └── system_stm32f4xx.c
│
├── Startup/
│   └── startup_stm32f411retx.s
│
├── STM32F411RETX_FLASH.ld
├── STM32F411RETX_RAM.ld
├── README.md
├── .cproject
└── .project
```

## 📸 Hardware Demonstration

The driver has been tested with the STM32F411RE and ICM-20948 sensor.

<img width="1713" height="2361" alt="stm" src="https://github.com/user-attachments/assets/406800ed-7498-4b6d-bbe3-6001ef8b8fbe" />


## 🏗️ Architecture

The project is organized into separate hardware and sensor-specific components.

```text
Application
    |
    v
ICM-20948 Driver
    |
    v
SPI Interface
    |
    v
DMA Controller
    |
    v
STM32F411RE Hardware
```

## 🤝 Contributing

Contributions, suggestions and bug reports are welcome.

If you find an issue or have an idea for improvement, feel free to open an issue or submit a pull request.

## 📄 License

This project is distributed under the MIT license.
