
# ESP32-Based Smart Laboratory Access Control

**Embedded Systems | Internet of Things | Laboratory Automation**

## Overview

This project focuses on the design and implementation of an ESP32-based smart access control system for laboratory environments.

Our objective was to develop a compact and cost-effective solution that integrates contactless identification, password-based authentication, electronic locking, timestamped access records, and wireless reporting.

The project combines embedded programming, hardware interfacing, digital communication protocols, and electromechanical actuation within a laboratory automation prototype.

## Hardware Prototype

| Prototype — View I | Prototype — View II |
| :---: | :---: |
| ![Hardware Prototype](assets/images/prototype-01.jpg) | ![Hardware Assembly](assets/images/prototype-02.jpg) |

## Project Objectives

- Develop an embedded access control system for laboratory environments.
- Integrate RFID/NFC identification and password-based authentication.
- Implement an electronically controlled door-locking mechanism.
- Associate access events with user identification and timestamps.
- Investigate local data storage and wireless reporting capabilities.
- Integrate multiple hardware modules within an ESP32-based architecture.

## Key Features

- RFID/NFC card and tag identification
- Password-based authentication using a 4×4 matrix keypad
- User-specific access identification
- Relay-controlled solenoid locking mechanism
- Real-time date and time acquisition
- SD card interfacing and local storage
- Wi-Fi connectivity and email-based access reporting
- Modular embedded hardware architecture

## System Architecture

```mermaid
flowchart TD
    A[RFID / NFC Reader] --> C[ESP32 Controller]
    B[Matrix Keypad] --> C
    D[DS1302 Real-Time Clock] --> C
    C --> E[Relay Module]
    E --> F[Solenoid Lock]
    C --> G[SD Card Module]
    C --> H[Wi-Fi Communication]
    H --> I[Email Reporting]
```

The ESP32 acts as the central processing unit, coordinating user identification, access decisions, actuator commands, time acquisition, and communication.

The diagram illustrates the conceptual architecture of the complete laboratory prototype.

## Hardware Components

| Component | Description | Function |
| --- | --- | --- |
| ESP32-WROOM-32D | Microcontroller with integrated Wi-Fi | Central processing and communication |
| MFRC522 | RFID/NFC reader | Contactless card and tag identification |
| 4×4 Matrix Keypad | Sixteen-button input interface | Password-based authentication |
| DS1302 RTC | Battery-backed real-time clock | Date and time acquisition |
| SD Card Module | External storage interface | Local data storage |
| Relay Module | Electrically controlled switch | Lock actuation |
| Solenoid Lock | Electromechanical actuator | Physical door locking |
| Power Supply | External electrical supply | Hardware power distribution |

## Operating Principle

The access control system is designed around the following operational sequence:

1. The user presents an RFID card or tag, or enters a password using the matrix keypad.
2. The ESP32 processes the received identification information.
3. The authentication logic determines whether access is authorized.
4. For authorized access, the relay operates the solenoid locking mechanism.
5. The real-time clock provides the corresponding date and time.
6. Access information can be recorded and transmitted through the system's communication interfaces.
7. The locking mechanism returns to its normal operating state.

## Firmware Modules

The repository contains individual firmware examples used during subsystem development and hardware integration.

### RFID/NFC and Keypad

The RFID/NFC subsystem combines contactless identification with keypad-based authentication and relay control.

Main functionalities:

- RFID card and tag detection
- UID acquisition and comparison
- Matrix keypad scanning
- Password verification
- Relay-controlled lock actuation

**Source code:** [NFC.ino](firmware/module-tests/NFC/NFC.ino)

### Real-Time Clock

The DS1302 module provides date and time information independently of the main system's power cycle through its backup battery.

Main functionalities:

- RTC initialization
- Date and time configuration
- Continuous timestamp acquisition
- RTC status monitoring

**Source code:** [RTC.ino](firmware/module-tests/RTC/RTC.ino)

### SD Card Interface

The SD card subsystem investigates the initialization and basic file-management capabilities of external storage on the ESP32 platform.

Main functionalities:

- SD card initialization
- Storage availability verification
- File creation
- File existence verification

**Source code:** [SD_CARD.ino](firmware/module-tests/SD_CARD/SD_CARD.ino)

## Development Environment

### Programming and Software

- C/C++
- Arduino IDE
- ESP32 Arduino Core

### Libraries

| Library | Application |
| --- | --- |
| SPI | Serial peripheral communication |
| MFRC522 | RFID/NFC reader interface |
| Keypad | Matrix keypad scanning |
| ThreeWire | DS1302 communication interface |
| RtcDS1302 | Real-time clock management |
| SD | External storage and file management |

### Communication Interfaces

- SPI
- DS1302 three-wire interface
- Digital GPIO
- Wi-Fi

## Getting Started

### Prerequisites

- Arduino IDE
- ESP32 board support package
- Required libraries
- ESP32 development board
- Corresponding hardware modules

### Running the Firmware

1. Clone or download this repository.
2. Open the desired module sketch in Arduino IDE.
3. Select the appropriate ESP32 board and communication port.
4. Install the required libraries.
5. Configure the GPIO assignments according to the hardware connections.
6. Upload the sketch to the ESP32.
7. Open the Serial Monitor at the configured baud rate of 9600.

The firmware modules are intended for independent subsystem testing. GPIO assignments and communication interfaces must be coordinated before integrating the modules into a single application.

Use locally configured test credentials when evaluating the authentication subsystem.

## Experimental Results

The physical laboratory prototype demonstrated the integration of embedded hardware, authentication methods, and electronic locking mechanisms.

The experimental demonstrations included:

- Identification of registered RFID cards and tags
- Password-based access control
- Electronic lock actuation
- Timestamped access events
- Serial monitoring of system operation
- Wi-Fi-based email reporting

The individual firmware examples also demonstrate RTC operation and SD card initialization.

The prototype provides a practical demonstration of embedded systems integration and laboratory access automation.

## Project Documentation

The project presentation covers the design objectives, hardware selection, communication interfaces, implementation process, physical prototype, and experimental results.

[View or Download Project Presentation](documentation/Project-Presentation.pptx)

The identifiers, passwords, and access records displayed in the presentation are experimental examples used during prototype evaluation.

## Repository Structure

```text
ESP32-Smart-Access-Control/
│
├── README.md
│
├── assets/
│   └── images/
│       ├── prototype-01.jpg
│       └── prototype-02.jpg
│
├── documentation/
│   └── Project-Presentation.pptx
│
└── firmware/
    └── module-tests/
        ├── NFC/
        │   └── NFC.ino
        ├── RTC/
        │   └── RTC.ino
        └── SD_CARD/
            └── SD_CARD.ino
```

## Engineering Scope

This project was developed as an academic laboratory automation prototype, with an emphasis on embedded hardware integration, subsystem functionality, and practical implementation.

The available firmware examples represent individual subsystem tests rather than the complete integrated application.

Production deployment would require additional security measures, fault handling, reliable data management, and system-level validation.

## Project Team

- **Mahan Shahbazi**
- **Mohammad Parvizi**
- **Darya Khataminejad**

### Academic Affiliation

Faculty of Mechanical Engineering  
K. N. Toosi University of Technology  
Tehran, Iran

## References and Acknowledgments

The project incorporates hardware interfacing examples and technical resources from:

- [Espressif Systems — ESP32](https://www.espressif.com/en/products/socs/esp32)
- [Arduino Documentation](https://docs.arduino.cc/)
- [ESP32IO](https://esp32io.com/)
- [Newbiely](https://newbiely.com/)

Original source-code attributions are retained within the corresponding firmware files.

## Technical Areas

`Embedded Systems` · `Mechatronics` · `IoT` · `ESP32` · `RFID/NFC` · `C/C++` · `Hardware Integration` · `Digital Communication` · `Electromechanical Systems` · `Laboratory Automation`

---

**Mahan Shahbazi | Engineering & Research Portfolio**

[GitHub](https://github.com/Mahanshahbazi) · [LinkedIn](https://www.linkedin.com/in/mahan-shahbazi-8b942828a)
