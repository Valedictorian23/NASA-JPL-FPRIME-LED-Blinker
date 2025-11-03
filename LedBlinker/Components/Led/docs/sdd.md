## Components::Led — Software Design Description (SDD)
## Author: Daniel Simmons (ds4222@columbia.edu)

## 1. Component Overview
The `Led` component blinks an LED using a GPIO pin that is driven by a rate group. It can be turned ON or OFF via a command and its blink rate can be adjusted using a parameter.

**Purpose:**  
Provide a reusable software module that toggles a GPIO pin to blink an LED at a defined rate.

**Scope:**  
- Operates under a scheduler (rate group).  
- Controls GPIO output to a hardware LED driver.  
- Supports ground commands, telemetry, parameters, and events.  
- Integrates into F´ topologies as a standard active component.

---

## 2. Usage Example
Typical use in a deployment:
1. System initializes the `Led` component and connects it to a GPIO driver via the `gpioSet` port.  
2. Ground sends the command `led.BLINKING_ON_OFF(ON)` to start blinking.  
3. The component toggles the LED output every `BLINK_INTERVAL` ticks of the rate group.   
4. Sending `led.BLINKING_ON_OFF(OFF)` stops blinking and forces the LED off.

---

## 3. Ports

| Port Name | Direction | Type | Description |
|------------|-----------|------|-------------|
| `run` | Input | `Svc.Sched` | Called by the rate group each tick to execute blinking logic. |
| `gpioSet` | Output | `Drv.GpioWrite` | Drives the LED GPIO pin HIGH or LOW. |
| `cmdIn` | Input | Command | Receives the `BLINKING_ON_OFF` command from ground or sequence. |
| `cmdResponseOut` | Output | Command | Sends command responses. |
| `tlmOut` | Output | Telemetry | Sends telemetry data to downlink. |
| `prmGetOut` | Output | Parameter | Returns parameter values when requested. |
| `prmSetOut` | Output | Parameter | Accepts parameter updates. |
| `logOut` | Output | Event | Sends events to downlink. |
| `logTextOut` | Output | Text Event | Sends formatted event strings for logging. |

---

## 4. Parameters

| Name | Type | Default | Description |
|-------|------|----------|-------------|
| `BLINK_INTERVAL` | `U32` | `1` | Number of rate-group ticks per LED toggle. When 0, blinking is disabled. |

---

## 5. Commands

| Name | Arguments | Description |
|-------|------------|-------------|
| `BLINKING_ON_OFF` | `onOff: Fw.On` | Enables or disables LED blinking. When ON, toggles occur at `BLINK_INTERVAL`. When OFF, LED is turned LOW and blinking stops. |

---

## 6. Events and Telemetry

### Events

| Name | Arguments | Severity | Format | Description |
|-------|------------|-----------|---------|-------------|
| `SetBlinkingState` | `state: Fw.On` | activity high | "Set blinking state to {}" | Issued when blinking mode is changed via command. |
| `BlinkIntervalSet` | `interval: U32` | activity high | "LED blink interval set to {}" | Issued when blink interval parameter changes. |
| `LedState` | `onOff: Fw.On` | activity low | "LED is {}" | Issued whenever the LED’s hardware state changes. |

### Telemetry

| Name | Type | Description |
|-------|------|-------------|
| `BlinkingState` | `Fw.On` | Reports whether blinking is active (ON/OFF). |
| `LedTransitions` | `U64` | Counts total LED state transitions since boot. |

---

## 7. Unit Testing

### 7.1 Overview
Unit tests validate that:
- Commands properly enable and disable blinking.
- The LED toggles at the correct interval.
- GPIO driver calls are correct (HIGH/LOW).
- Events and telemetry are emitted correctly.

### 7.2 Test Cases

| Test Name | Description | Expected Result |
|------------|-------------|-----------------|
| `Led_EnableDisable` | Verifies enabling/disabling blinking changes internal state and LED output. | LED stops blinking when disabled; GPIO LOW. |
| `Led_RunHandlerBehavior` | Simulates rate ticks to confirm LED toggles each `interval` ticks. | LED toggles ON/OFF; transitions count increments. |

