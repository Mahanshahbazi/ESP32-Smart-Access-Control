# ESP32 Smart Laboratory Access Control

**Embedded Systems · IoT · Laboratory Automation**

An academic prototype for managing laboratory door access using contactless cards/tags and a matrix keypad, with timestamped access records and a relay-operated solenoid lock.

**Project team:** Mahan Shahbazi, Mohammad Parvizi, Darya Khataminejad.

## Hardware prototype

| Prototype view 1 | Prototype view 2 |
| --- | --- |
| ![Prototype view 1](assets/images/prototype-01.jpg) | ![Prototype view 2](assets/images/prototype-02.jpg) |

## System architecture

```mermaid
flowchart LR
    RFID[MFRC522 RFID reader] --> ESP[ESP32]
    KP[4x4 keypad] --> ESP
    RTC[DS1302 RTC] --> ESP
    ESP --> R[Relay]
    R --> L[Solenoid lock]
    ESP --> SD[SD card]
    ESP --> WIFI[Wi-Fi reporting]
```

Conceptual architecture of the academic project; not a verified integrated wiring diagram.

## Repository contents

| Component | Available material |
| --- | --- |
| RFID and keypad | [Standalone NFC sketch](firmware/module-tests/NFC/NFC.ino) |
| Real-time clock | [DS1302 test sketch](firmware/module-tests/RTC/RTC.ino) |
| Local storage | [SD card initialization test](firmware/module-tests/SD_CARD/SD_CARD.ino) |
| Hardware | [Prototype photographs](assets/images/) |

The project presentation documents a physical prototype, serial-monitor access records, and an example of email reporting. The public sketches are individual module examples, not the complete integrated firmware. SD-card initialization is demonstrated; persistent offline access logging and synchronization are not verified by these sketches.

## Development environment

- ESP32 board using the Arduino framework
- SPI, MFRC522 and Keypad libraries for the RFID/keypad example
- ThreeWire and RtcDS1302 libraries for the clock example
- SD library for storage initialization

Open each sketch separately in Arduino IDE, select the appropriate ESP32 board and install its dependencies. Check actual wiring and pin assignments before testing; the independent sketches use overlapping GPIO assignments and are not intended to be combined unchanged. Some original inline pin comments differ from the actual constants; use the constants as the sketch configuration and verify against your hardware. The DS1302 uses a dedicated three-wire interface. Compilation and hardware operation have not been independently retested for this portfolio revision. The original source attribution in the example sketches is retained.

## Security and project scope

This repository is an educational prototype, not a production-ready access-control system. The public RFID/keypad example has been sanitized: real credentials are omitted, placeholder credentials do not authorize access, and keypad values and rejected card identifiers are not logged. Do not deploy UID-only authentication for a real facility. Use isolated bench hardware for testing. The redundant PROJECT.rar archive was removed from the current branch after byte-for-byte comparison confirmed that it contained only the original versions of the three module sketches. A public edition of the project presentation has been prepared separately, with credential and operational-log screenshots omitted. No live access records or credentials should be committed. Previously exposed credentials must be rotated or revoked if still active; removing files from the current branch does not erase Git history.
