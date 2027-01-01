# 🐱 Selective Pet Access

*Firmware for a cat feeder that closes its lid when the wrong cat shows up. ESP32-S3 · C++20 · FreeRTOS · ESP-IDF.*

[![CI](https://github.com/JoaoBerlese/selective_pet_access/actions/workflows/ci.yml/badge.svg)](https://github.com/JoaoBerlese/selective_pet_access/actions/workflows/ci.yml)
[![Platform](https://img.shields.io/badge/MCU-ESP32--S3--N16R8-E7352C?logo=espressif)](https://www.espressif.com/en/products/socs/esp32-s3)
[![Framework](https://img.shields.io/badge/ESP--IDF-v5.3.4-E7352C)](https://docs.espressif.com/projects/esp-idf/en/v5.3.4/esp32s3/index.html)
[![Language](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus)](https://en.cppreference.com/w/cpp/20)
[![RTOS](https://img.shields.io/badge/FreeRTOS-SMP-228B22)](https://www.freertos.org/)
[![Build](https://img.shields.io/badge/build-Docker%20%7C%20Dev%20Container-2496ED?logo=docker)](https://code.visualstudio.com/docs/devcontainers/containers)

<p align="center">
  <img src="docs/assets/hardware/electronics_top.jpg" alt="Top-down view of the Selective Pet Access electronics assembly" width="85%">
</p>

---

## 📖 About the Project

Two cats, one feeder, and only **Frodo** is supposed to eat from it.

**Cinnamon** wears a Bluetooth beacon on her collar. The lid stays open, so Frodo eats whenever he wants without wearing anything. When the beacon gets close to the bowl, the lid closes, and it opens again after Cinnamon leaves.

The feeder is in daily use at home. It is a personal project, built to solve that problem and to practice embedded C++ with a layered architecture, dependency injection and static allocation.

---

## 🎬 See it in action

> **These videos show the first version, which worked the other way around:** Frodo wore the beacon and the lid opened for him. The policy was later inverted, and new videos are pending.

<table>
  <tr>
    <td align="center" width="33%">
      <b>Frodo approaching</b><br>
      <sub>First version: beacon detected, lid opens.</sub><br><br>
      <a href="https://youtu.be/cU2Rki4ZUi0"><img src="https://img.youtube.com/vi/cU2Rki4ZUi0/hqdefault.jpg" alt="Video: Frodo approaching the feeder" width="100%"></a>
    </td>
    <td align="center" width="33%">
      <b>Cinnamon approaching</b><br>
      <sub>First version: no beacon, lid stays closed.</sub><br><br>
      <a href="https://youtu.be/vrwV5VoLu70"><img src="https://img.youtube.com/vi/vrwV5VoLu70/hqdefault.jpg" alt="Video: Cinnamon approaching the feeder" width="100%"></a>
    </td>
    <td align="center" width="33%">
      <b>Both cats</b><br>
      <sub>First version: Frodo leaves, lid closes, Cinnamon gets nothing.</sub><br><br>
      <a href="https://youtu.be/7AZfh4SvZfM"><img src="https://img.youtube.com/vi/7AZfh4SvZfM/hqdefault.jpg" alt="Video: both cats at the feeder" width="100%"></a>
    </td>
  </tr>
</table>

---

## ⚙️ How it works

1. A passive BLE scan receives the beacon's Eddystone frames and puts them in a FreeRTOS queue.
2. The proximity tracker identifies the collar, smooths the signal strength and decides whether it is away, approaching or at the feeder.
3. The application state machine closes the lid when the beacon is at the feeder and opens it after the beacon leaves or goes silent for 5 seconds.
4. In the background, a telemetry task reads temperature, humidity and feed level once a minute, and a Wi-Fi task keeps the connection up. Nothing is sent over the network yet.

Hardware drivers, services and decision logic live in separate components, wired together once at startup in `main/main.cpp`.

For a full technical breakdown — FSM, task priorities, memory model, and component graph — see **[docs/02_Architecture.md](docs/02_Architecture.md)**.

---

## 🔧 Hardware

<table>
  <tr>
    <td width="50%" align="center">
      <img src="docs/assets/hardware/lid_close.jpg" alt="Lid closed" width="100%"><br>
      <sub><b>Lid closed</b> — only while Cinnamon's beacon is at the feeder.</sub>
    </td>
    <td width="50%" align="center">
      <img src="docs/assets/hardware/lid_open.jpg" alt="Lid open" width="100%"><br>
      <sub><b>Lid open</b> — resting position, on boot and whenever the beacon is out of range.</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <img src="docs/assets/hardware/sensors_overview.jpg" alt="Sensors installed on top of the food container" width="100%"><br>
      <sub><b>Sensors</b> — AHT25 (temp/humidity) &amp; VL53L0X (feed level) on the container top.</sub>
    </td>
    <td width="50%" align="center">
      <img src="docs/assets/hardware/sensors_closeup.jpg" alt="Close-up of both sensors mounted together" width="100%"><br>
      <sub><b>Close-up</b> — both I²C sensors sharing the same mounting bracket.</sub>
    </td>
  </tr>
</table>

Full BOM, pin map, and partition layout: **[docs/03_Hardware.md](docs/03_Hardware.md)**.
3D mechanical design (fully printed & assembled): **[Onshape CAD project](https://cad.onshape.com/documents/6f40efa1f36a90fcf6397240/w/0a5a0feb560c707967c8b055/e/a400aabde5c6b8c67bfb5760)**.

---

## 🐱 The cats

<table>
  <tr>
    <td width="25%" align="center">
      <img src="docs/assets/pets/frodo_01.jpeg" alt="Frodo" width="100%"><br>
      <sub><b>Frodo</b> — no collar, free access.</sub>
    </td>
    <td width="25%" align="center">
      <img src="docs/assets/pets/frodo_02.jpeg" alt="Frodo" width="100%"><br>
      <sub><b>Frodo</b></sub>
    </td>
    <td width="25%" align="center">
      <img src="docs/assets/pets/cinnamon_01.jpg" alt="Cinnamon" width="100%"><br>
      <sub><b>Cinnamon</b> — wears the beacon, blocked.</sub>
    </td>
    <td width="25%" align="center">
      <img src="docs/assets/pets/cinnamon_02.jpg" alt="Cinnamon" width="100%"><br>
      <sub><b>Cinnamon</b></sub>
    </td>
  </tr>
</table>

---

## 🧪 Tests

Code that does not depend on the hardware is tested on the computer, without ESP-IDF, with AddressSanitizer and UndefinedBehaviorSanitizer enabled. Today that covers the Eddystone parser, including frames captured from the real collar.

```bash
cmake -S tests/host -B build/host
cmake --build build/host --parallel
ctest --test-dir build/host --output-on-failure
```

CI runs these tests, checks the code format and builds the firmware.

---

## 🚧 Known limitations

- **False closings.** Cinnamon resting about 1.6 m from the feeder sometimes closes the lid. A single strong packet can be enough.
- **Collar identity.** The firmware looks for the beacon maker's factory ID, which other beacons of the same brand share.
- **BLE recovery.** If the Bluetooth stack resets itself, scanning does not restart until the next boot, and the lid stays open.
- **Status LED.** It only reports a Bluetooth failure at boot. A servo or sensor failure is logged, but the LED stays green.
- **Test coverage.** The proximity logic and the state machine have no automated tests yet.

---

## 🚀 Getting started

Prereqs: VS Code · Docker · the Dev Containers extension · ESP32-S3 plugged into USB **before** opening VS Code.

```bash
git clone https://github.com/JoaoBerlese/selective_pet_access.git
cd selective_pet_access

# Verify your host environment before opening VS Code (Docker, groups, USB):
./tools/sanity_check.sh

code .                                 # → click "Reopen in Container"

# Inside the container:
idf.py reconfigure
idf.py build
idf.py -p /dev/ttyACM0 flash monitor  # Ctrl+] to exit
```

> **First build:** On a fresh clone `managed_components/` will be absent. Running `idf.py build` automatically invokes the ESP-IDF Component Manager, which restores all dependencies from `dependencies.lock` at their pinned versions — no manual step needed.
>
> **After updating `.devcontainer/`:** Open the Command Palette and run **Dev Containers: Rebuild Container**. Do not skip this — a stale container will silently use the old toolchain.

Full walk-through: **[docs/01_Developer_guide.md](docs/01_Developer_guide.md)**.

---

## 📚 Documentation

These documents are being brought up to date. Where they disagree with the code, trust the code.

| # | Doc | Contents |
|:--:|---|---|
| 01 | [Developer Guide](docs/01_Developer_guide.md) | Build, flash, debug, day-to-day workflow |
| 02 | [Architecture](docs/02_Architecture.md) | FSM, task priorities, component graph, memory model |
| 03 | [Hardware](docs/03_Hardware.md) | BOM, wiring, sensor placement, partition layout |
| 04 | [Environment Setup](docs/04_Environment_setup.md) | From-scratch machine setup, Git/SSH, optional Claude Code |
| 05 | [Contributing](docs/05_Contributing.md) | Code style, RAII contract, how to add a new component |
| 06 | [Firmware Design Guidelines](docs/06_Firmware_Design_Guidelines.md) | The coding rules every component follows |

---

## 📄 License

[MIT](LICENSE). Component datasheets included in the repository belong to their manufacturers.

**Author:** João Berlese — [LinkedIn](https://www.linkedin.com/in/joao-berlese/)
