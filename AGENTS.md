# AGENTS.md

Instructions for coding agents working in this repository. This is the only agent instructions file: do not add a
`CLAUDE.md`, because Claude Code would then read it instead of this one.

## What this is

Firmware for a gravity cat feeder on an **ESP32-S3-N16R8**: C++20, FreeRTOS, ESP-IDF 5.3.4, NimBLE. One cat wears a
Bluetooth beacon (Eddystone) on her collar. The lid is **open by default** and **closes while that cat is at the
feeder**, so only the other cat can eat.

The state names come from the first version, where the collar opened the lid, and now read backwards:

| `SystemState` | Lid |
|---|---|
| `Standby`, `Approaching` | open |
| `MealInProgress` | **closed**, blocking |
| `Fault` | declared, never entered |

Do not "fix" the lid calls or log messages to match the names.

## Commands

```bash
# Host tests: no ESP-IDF needed
cmake -S tests/host -B build/host
cmake --build build/host --parallel
ctest --test-dir build/host --output-on-failure

# Firmware: inside the Dev Container, or any shell with ESP-IDF 5.3.4 exported
idf.py build

# Format: same version as CI
pipx run clang-format==20.1.8 -i <files>
```

CI runs all three on every pull request. `idf.py flash` writes to a real device: run it only when asked to.

## Where things are

| Path | What |
|---|---|
| `main/main.cpp` | `SystemController`: builds every component and wires them. Read it first |
| `main/include/sys_config.hpp` | Task priorities, single source |
| `main/include/board_mapping.hpp` | GPIO pins, single source |
| `components/bluetooth/` | `beacon_core` (parser and types, no hardware) and `nimble_scanner` |
| `components/pet_tracking/` | RSSI filter and proximity decision |
| `components/application_manager/` | State machine that drives the lid |
| `components/example_service/` | Template for a new service that owns a task |
| `tests/host/` | GoogleTest suite that runs on the computer |
| `sdkconfig.defaults` | ESP-IDF configuration. `sdkconfig` is generated |
| `partitions.csv` | Flash layout |

Flow: `NimbleScanner` → queue → `PetProximityTracker` → `IProximityObserver` → `ApplicationManager` → `LidController`.

## Rules

`docs/06_Firmware_Design_Guidelines.md` is the full standard, and its §13.2 is the checklist before a pull request.
The essentials:

- **No heap after boot.** No `new`, `malloc`, `make_unique` or `make_shared` in steady state.
- **RAII for every OS resource.** `rtos::StaticMutex` with `rtos::LockGuard`, never raw `xSemaphoreTake` or
  `xSemaphoreGive`. Types that own a resource delete copy and move.
- **Errors:** `[[nodiscard]] esp_err_t` in drivers, `std::optional<T>` in services. No exceptions, no RTTI.
  `ESP_ERROR_CHECK` only for fatal errors at boot.
- **Concrete classes first.** Add an `I*` interface only for several runtime implementations or a real test fake.
  No globals, no singletons: dependencies come through the constructor.
- **Logs:** `ESP_LOGx` with a per-file `TAG`, never `printf`.
- **State shared between tasks:** a mutex, or `std::atomic` with explicit memory order.
- **Logic that needs no hardware** goes in plain classes without FreeRTOS or ESP-IDF includes, like `beacon_core`, and
  comes with host tests.
- **Configuration:** change it with `idf.py menuconfig`, then `idf.py save-defconfig`. Never edit `sdkconfig`.

## Working here

- One subject per commit, on a branch, merged through a pull request. Do not squash: a failing test and its fix stay as
  separate commits.
- Never commit credentials. Wi-Fi credentials live in `sdkconfig.defaults.local`, which Git ignores. Flash dumps and
  built binaries contain them too.
- Documentation states only what exists or was measured. Say what was tested and what was not.
- When code and documentation disagree, trust the code and report the difference.
