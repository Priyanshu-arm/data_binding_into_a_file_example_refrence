# Temperature Monitoring System in C

A multi-sensor temperature monitoring system written in C, structured using the Model-View-Controller (MVC) design pattern. The program simulates reading from multiple temperature sensors, displays live readings, logs data to a file, and raises alerts when temperatures exceed defined thresholds.

---

## Table of Contents

- [Overview](#overview)
- [Architecture](#architecture)
- [File Structure](#file-structure)
- [Requirements](#requirements)
- [Building the Project](#building-the-project)
- [Running the Program](#running-the-program)
- [Configuration](#configuration)
- [How It Works](#how-it-works)
- [Use Cases](#use-cases)
- [Visualizing the Call Graph](#visualizing-the-call-graph)
- [Logging](#logging)
- [Limitations and Future Improvements](#limitations-and-future-improvements)

---

## Overview

This project demonstrates how to apply the MVC design pattern in plain C. It is intended as a reference implementation for:

- Structuring C programs using architectural patterns
- Separating data, display logic, and control flow into distinct components
- Logging sensor data to persistent storage
- Implementing threshold-based alerting in embedded-style C code

The sensor values are currently simulated using random number generation in the range of -10.0 to +40.0 degrees Celsius, making it easy to test without physical hardware.

---

## Architecture

The program is divided into three components following the MVC pattern:

### Model

The `Model` struct holds the program's state:

```c
typedef struct Model {
    float temperature[SENSOR_COUNT];
    float upperthreshold;
    float lowerthreshold;
} Model;
```

It stores the current temperature readings for all sensors and the user-defined alert thresholds.

### View

The view layer is implemented as a function pointer (`ViewUpdateFunc`) that the controller calls whenever the data changes. The default view function is `displayTemperature`, which prints current sensor readings to stdout.

The view is intentionally decoupled from the controller — you can swap it out for any function with the matching signature without changing any other part of the code.

### Controller

The `Controller` struct holds a pointer to the model and a pointer to the current view function:

```c
typedef struct Controller {
    Model *model;
    ViewUpdateFunc update;
} Controller;
```

It orchestrates the flow: reading sensor data, updating the model, notifying the view, logging to disk, and checking thresholds.

---

## File Structure

```
baremetal/
    main.c              - Full program source
    temperature.txt     - Log file (created at runtime)
    callgraph.svg       - Generated call graph (optional)
    cflow_to_dot.py     - Call graph converter script
    .vscode/
        tasks.json      - VS Code build and graph tasks
```

---

## Requirements

- GCC (or any C99-compatible compiler)
- Linux or Unix-based system (`unistd.h` is used for `sleep`)
- For call graph visualization: `cflow`, `graphviz`, Python 3

---

## Building the Project

```bash
gcc main.c -o main
```

To build with warnings enabled (recommended during development):

```bash
gcc main.c -o main -Wall -Wextra
```

---

## Running the Program

```bash
./main
```

On startup, you will be prompted to enter threshold values:

```
Enter upper threshold : 35
Enter the lower threshold : 5
```

The program then runs for 10 iterations, reading simulated sensor data once per second:

```
Starting temperature monitoring system...
Press Ctrl+C to exit

Current Temperatures :
Sensor 1 : 27.43
Sensor 2 : -3.81
Sensor 3 : 38.02

Temperature Alert: Sensor 3 is at 38.02 degrees Celsius
Temperature Warning: Sensor 2 is at -3.81 degrees Celsius
```

---

## Configuration

Two constants at the top of `main.c` control the program behavior:

| Constant | Default | Description |
|---|---|---|
| `SENSOR_COUNT` | `3` | Number of temperature sensors to simulate |
| `LOG_FILE` | `"temperature.txt"` | Path to the log file |

To change the number of sensors or the log file path, edit these defines and recompile.

The number of monitoring iterations (currently 10) and the polling interval (currently 1 second) are set in the `main()` loop and can be adjusted directly.

---

## How It Works

1. The random seed is initialized using the current time so each run produces different readings.
2. A `Model` is created and initialized with zero temperatures.
3. A `Controller` is created, linked to the model, and assigned `displayTemperature` as the view.
4. The user sets the upper and lower thresholds via `setThreshold`.
5. The main loop runs 10 times:
   - `readTemperatureSensors` generates random values between -10.0 and +40.0 degrees Celsius.
   - `updateTempreratures` copies those values into the model, calls the view function, logs to file, and checks thresholds.
   - `sleep(1)` waits one second before the next iteration.

### Threshold Alerts

- If any sensor reading exceeds the upper threshold, a "Temperature Alert" message is printed.
- If any sensor reading falls below the lower threshold, a "Temperature Warning" message is printed.

Both checks are performed on every iteration for every sensor.

---

## Use Cases

### 1. Learning MVC in C

This project is a minimal, readable example of applying MVC in a non-object-oriented language. It shows how function pointers can simulate the observer pattern, and how structs can encapsulate state cleanly.

### 2. Embedded Systems Prototype

The overall structure — polling sensors, checking thresholds, logging data — mirrors how real embedded monitoring systems are built. Replacing `readTemperatureSensors` with actual hardware reads (I2C, SPI, ADC) makes this directly applicable to bare-metal embedded targets.

### 3. Data Logging Reference

`logTemperature` demonstrates opening a file in append mode and writing structured data per run. This pattern is directly reusable for any sensor or event logging scenario.

### 4. Threshold-Based Alerting

The `checkThreshold` function provides a clean template for bounds checking against a model. This pattern can be extended to trigger GPIO outputs, network alerts, or system calls in a real application.

### 5. View Swapping / Multiple Outputs

Because the view is a function pointer, you can assign a different display function at runtime:

```c
controller.update = logTemperature;   // log only, no display
controller.update = displayTemperature; // display only
```

This makes it straightforward to add multiple output targets (serial port, file, network socket) without changing the controller logic.

---

## Visualizing the Call Graph

A call graph shows which functions call which, giving a full picture of program flow.

### Setup (one-time)

```bash
sudo apt install cflow graphviz
```

The `cflow_to_dot.py` script and the `cgraph` command are included to automate graph generation.

### Generating the Graph

From any C project directory:

```bash
# Single file
cgraph main.c

# Auto-detect all .c files in current directory
cgraph

# Multiple files
cgraph src/main.c src/utils.c
```

This generates `callgraph.svg` in the current directory and opens it in VS Code automatically.

### VS Code Task

A VS Code task is configured in `.vscode/tasks.json`. To run it:

1. Open the Command Palette (`Ctrl+Shift+P`)
2. Select `Tasks: Run Task`
3. Choose `Generate Call Graph`

---

## Logging

Temperature readings are appended to `temperature.txt` on every iteration. Each line contains the readings from all sensors separated by spaces:

```
27.43 -3.81 38.02 
14.10 22.65 9.30 
```

The file is opened in append mode (`"a"`), so data accumulates across runs. To start fresh, delete the file:

```bash
rm temperature.txt
```

---

## Limitations and Future Improvements

- **Simulated sensors**: `readTemperatureSensors` uses `rand()`. Replace with actual hardware reads for real deployment.
- **Fixed iteration count**: The loop runs exactly 10 times. A production version would run indefinitely or until a signal is received.
- **Single log format**: The log file writes raw floats with no timestamps. Adding `time()` or `strftime()` output would make logs more useful.
- **No thread safety**: The model is modified directly in the main loop. A multi-threaded version would need mutex protection around model access.
- **Alert output**: Threshold alerts go to stdout only. A real system would route alerts to a separate log, a hardware pin, or a network endpoint.
