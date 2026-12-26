# Modbus Desktop

**A modern desktop console for reading industrial devices over Modbus.**
Connect over TCP or Serial, keep many devices open at once, and watch register values update on demand or on a timer.

![Modbus Desktop – choose your connecting method](Resource/docs/images/main-window.png)

<p align="center">
  <img alt="Qt Quick / QML" src="https://img.shields.io/badge/Qt-Quick%20%2F%20QML-41CD52?logo=qt&logoColor=white">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white">
  <img alt="CMake" src="https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white">
  <img alt="Windows" src="https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white">
</p>

---

## System overview

Modbus Desktop runs on one PC as the **Modbus master**. It connects to many field devices (energy meters, sensors, PLCs) over **Ethernet (Modbus TCP)** or an **RS-485 serial bus (Modbus RTU)** and reads their registers.

![Modbus Desktop is the master on the operator PC, talking to field devices over Modbus TCP or Modbus RTU (RS-485).](Resource/docs/images/system-overview.png)

---

## Table of contents

1. [Highlights](#highlights)
2. [Use cases](#use-cases)
   - [1. Pick a connection method](#1-pick-a-connection-method)
   - [2. Manage several devices](#2-manage-several-devices)
   - [3. Configure a TCP device](#3-configure-a-tcp-device)
   - [4. Connect and read manually](#4-connect-and-read-manually)
   - [5. Read automatically on a timer](#5-read-automatically-on-a-timer)
3. [Feature summary](#feature-summary)
4. [Getting started](#getting-started)
5. [Project status and roadmap](#project-status-and-roadmap)
6. [Engineering notes](#engineering-notes)
7. [Links](#links)

---

## Highlights

| | |
|---|---|
| **One window, many devices** | A device list on the left keeps every meter one click away. Add or remove devices without leaving the screen. |
| **TCP or Serial** | Choose the connection method up front, each with its own setup screen. |
| **Manual or automatic reading** | Read once with **Update**, or let the table refresh on a period you choose. |
| **Always know what is happening** | Every step has a visible state: empty, filled, loading, connected, updating, stopped. |
| **Safe by design** | Settings lock while connected, so a running session cannot be changed by accident. |
| **Looks like a product** | Dark sidebar, light work area, green accent, smooth card hover and a custom frameless window. Designed in Figma first. |

---

## Use cases

> All screens below are taken from the product's Figma design.
> [Open the design on Figma](https://www.figma.com/design/euoCthFaCNAFgb3EKLUrBy/Modbus?node-id=3-130&p=f)

### 1. Pick a connection method

**Goal:** start working with a device in one click.

The start screen offers two large cards, **TCP Connect** and **Serial Connect**. A sidebar gives access to **Connect method**, **History**, **Settings** and **Help**.

![Choose your connecting method](Resource/docs/images/main-window.png)

- Each card opens its own device window.
- Cards react to hover, so the active choice is always clear.
- The same window chrome (minimise, close, drag) is used everywhere, so the app feels consistent.

---

### 2. Manage several devices

**Goal:** monitor more than one meter without juggling windows.

Inside the TCP window, a sidebar lists every device (**Device 01**, **Device 02**, …). The **+** button adds a device; the bin button removes the selected one. Each device keeps its own address, mode and results.

![Device list and add device](Resource/docs/images/devices.png)

| Left | Right |
|---|---|
| A long list scrolls inside the sidebar. | After **+**, a new blank device is created and selected. |

---

### 3. Configure a TCP device

**Goal:** describe the device you want to reach.

Fill in four fields and pick how you want to read:

| Field | Description |
|---|---|
| **IP Address** | Four separate boxes, one per octet, so typing is quick and errors are easy to spot. |
| **Port** | Modbus TCP port, for example `502`. |
| **Slave ID** | Number field with up and down arrows. |
| **Update mode** | `Manually` or `Auto with a period time`. |

Empty required fields are outlined in red, so a missing value is obvious before you connect.

![Empty form and field validation](Resource/docs/images/validation.png)

---

### 4. Connect and read manually

**Goal:** connect, then read the registers when you decide.

1. Enter IP address, port and Slave ID. Keep **Update mode** on *Manually*.
2. Press **Connect**. The button turns into a green **Loading…** state.
3. When connected, the button becomes a red **Disconnect** and the form locks. **Update** becomes available.
4. Press **Update** to fill the **Table result** with *Address*, *Name* and *Value* rows, for example `0x0 · Voltage_00`.

![Filled form and loading state](Resource/docs/images/manual-connect.png)

![Connected, then results updated](Resource/docs/images/manual-read.png)

---

### 5. Read automatically on a timer

**Goal:** keep the table live without clicking.

1. Choose **Auto with a period time**. A period box with a **Start** button appears above the table.
2. Fill in the device settings and press **Connect**.
3. Type a period (for example `500`) and press **Start**.
4. The button changes to **Stop** and the table refreshes by itself. Press **Stop** at any time to pause updates.

![Auto mode: set up, connect, ready](Resource/docs/images/auto-setup.png)

![Auto mode: period entered, running, results updated](Resource/docs/images/auto-run.png)

---

## Feature summary

**Connection**
- TCP and Serial connection methods
- IP address entered per octet, port, Slave ID with stepper
- Clear connect, loading, connected and disconnect states
- Settings locked while a session is open

**Devices**
- Multiple devices in one window, with add and remove
- Per-device settings and results
- Scrollable device list

**Reading data**
- Manual read with one click
- Automatic read with a user-defined period, with Start and Stop
- Result table with *Address*, *Name* and *Value*

**Interface**
- Custom frameless window with resizer
- Sidebar navigation: Connect method, History, Settings, Help
- Reusable QML controls: buttons, dropdown, spin box, text field, list, scroll bar
- Colours, fonts, sizes and spacing come from Figma-exported style files

---

## Getting started

**Requirements:** Qt 5.15 or Qt 6 (Quick, Quick Controls 2), CMake 3.16 or newer, a C++17 compiler (MSVC on Windows).

```bash
git clone https://github.com/ModBus2024/ModBus.git
cd ModBus
git checkout develop_qtquick
cmake -S . -B build
cmake --build build --config Release
```

Then run the generated `ModBus` executable from the `build` folder.

---

## Project status and roadmap

| Area | Status |
|---|---|
| Application framework (events, threads, timers, monitors) | Done |
| Qt Quick / QML interface: main window, connect method, TCP settings, device list | Done |
| Read-mode state machine (manual and periodic) | Done |
| Device communication over TCP and Serial RTU (`QModbusClient`) | In progress |
| Live register table with database logging | Planned |
| Serial settings window, History and Settings pages | Planned |
| Linux and macOS builds | Planned |
| Unit tests and CI | Planned |

---

## Engineering notes

For readers who want to look under the hood. The full design lives in a separate repository.

- **Layered, event-driven C++ core** with managed worker threads and timers, so the UI thread only draws.
- **Thin QML front end:** views contain layout and animation; behaviour comes from C++ through a small bridge.
- **Cross-platform build:** CMake with Qt 5 and Qt 6, platform code behind `Q_OS_*` guards.
- **Documentation:** architecture document, per-module high-level designs and PlantUML sequence diagrams in [ModBus_Documents](https://github.com/ModBus2024/ModBus_Documents).

**Tech stack:** C++17 · Qt Quick / QML · CMake · spdlog · PlantUML · Figma

---

## Links

- Source code: https://github.com/ModBus2024/ModBus
- Design documents: https://github.com/ModBus2024/ModBus_Documents
- UI design: https://www.figma.com/design/euoCthFaCNAFgb3EKLUrBy/Modbus?node-id=3-130&p=f
