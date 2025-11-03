# 💡 LED Blinker — F´ (F Prime) Component

## Overview
The **LED Blinker** project is an [NASA F´ (F Prime)](https://github.com/nasa/fprime)–based software component that toggles a GPIO-driven LED at a configurable rate.  
It demonstrates fundamental F´ concepts including:
- Active components
- Commands and parameters
- Telemetry and events
- Integration with a GPIO driver
- Unit testing and validation using F´’s testing framework

This example is modeled after the official [NASA F´ LED Blinker tutorial](https://fprime.jpl.nasa.gov/latest/tutorials-led-blinker/).

---

## ✨ Features
- **Command-based LED control**: Turn blinking ON or OFF from the ground system.
- **Configurable blink interval**: Parameterized rate adjustment.
- **Telemetry and events**: Reports LED state, transitions, and configuration updates.
- **Safe GPIO interaction**: Drives a GPIO pin only when connected.
- **Unit-test ready**: Fully testable with the F´ UT framework.

---

## 📁 Project Structure

led-blinker/
├── LedBlinker/
│ ├── Components/
│ │ └── Led/
│ │ ├── Led.fpp # FPP component definition
│ │ ├── Led.cpp # Component implementation
│ │ ├── Led.hpp # Component header
│ │ ├── CMakeLists.txt # Component build configuration
│ │ ├── sdd.md # Software Design Description
│ │ └── test/ut/ # Unit test sources
│ └── Topology/ # Example deployment topology
├── CMakeLists.txt
├── fprime-venv/ # Python virtual environment (optional)
└── README.md

## Building and Running the LedBlinker Application

In order to build the LedBlinker application, or any other F´ application, we first need to generate a build directory. This can be done with the following commands:

```
cd LedBlinker
fprime-util generate
```

The next step is to build the LedBlinker application's code.
```
fprime-util build
```

## Running the application and F' GDS

The following command will spin up the F' GDS as well as run the application binary and the components necessary for the GDS and application to communicate.

```
cd LedBlinker
fprime-gds
```


To run the ground system without starting the LedBlinker app:
```

cd LedBlinker
fprime-gds --no-app
```

The application binary may then be run independently from the created 'bin' directory.

```
cd LedBlinker/build-artifacts/<platform>/bin/
./LedBlinker -a 127.0.0.1 -p 50000
```


## This deployment uses F' **core subtopologies** for a modular, reusable architecture:

- **CdhCore**: Command & Data Handling
  - Command dispatching and event management
  - Event logging and telemetry collection  
  - Health monitoring system
  - Fatal error handling

- **ComCcsds**: CCSDS Communication Subsystem
  - CCSDS protocol implementation
  - Uplink/downlink data handling
  - Frame processing and routing

- **FileHandling**: File Transfer & Command Sequencing
  - File upload and download services
  - Parameter database management
  - File system operations

- **DataProducts**: Data Product Management
  - Data product cataloging
  - Storage and retrieval capabilities
  - Product metadata management