# AI Explorer Companion — Epoch 0 / v0.2

Experimental ESP32 autonomous cognition, not a virtual pet or an LLM. The aim is a
portable instrument that observes itself and its surroundings, remembers evidence,
chooses bounded experiments, and communicates what it actually learned.

## Project direction and beta roadmap
The owner has confirmed working firmware, BOOT navigation and persistent memory
on physical hardware. Further environmental/radio validation remains pending.
The goal for v1.0-beta.1 is independent, situated exploration and individuality,
autonomous category formation and revision, GitHub-backed long-term memory,
and reciprocal text dialogue with the owner through an offline Android BLE app.
Two-way speech is a post-beta interface milestone.

- [Foundational philosophy](docs/FOUNDATIONAL_PHILOSOPHY.md) — mandatory design principles.
- [Distributed memory architecture](docs/EPOCH_01_DISTRIBUTED_MEMORY.md).
- [Roadmap to beta](docs/ROADMAP_TO_BETA.md) — B0–B8 with acceptance and safety gates.

These are planned features, not claims about this v0.2 firmware.

## Hardware
Ideaspark ESP32 1.9-inch ST7789 (170x320, no touchscreen), CH340 serial. GPIO23 MOSI,
18 SCLK, 15 CS, 2 DC, 4 reset, 32 backlight; GPIO0 BOOT button. These match the
[board documentation](https://manuals.plus/asin/B0D6QXC813.pdf#page=6).
Release BOOT when powering on/resetting; it is a boot strap. No soldering required.
Other ESP32 boards require a different profile.

## Build and run
Requires PlatformIO, USB cable and permission to access the serial port.
```sh
pio run -e ideaspark19
pio run -e ideaspark19 -t upload --upload-port /dev/ttyUSB0
pio device monitor -p /dev/ttyUSB0 -b 115200
```
Back up existing firmware first if you want to preserve it; uploading replaces
the application. Use esptool flash-id to find the actual capacity prior to a full
read-flash backup. Do not hold BOOT unless entering the serial loader.
The cloud native test does not verify actual TFT orientation, offsets, backlight,
radio performance or upload; verify on the physical board.

## Controls
Tap BOOT to change page. Hold for ~0.85 seconds for its action.
- Self: chip, clocks, flash, heap, uptime and memory status; hold to save.
- Experiments: hypothesis selector and result counters; hold to pause/resume.
- Memory: newest six of 48 persistent observations; hold to save.
- Surroundings: hold to enable/disable passive Wi-Fi AP count scans (~90s cadence).
  Radio is disabled at every boot. Only aggregate count is journaled; no SSIDs,
  MAC addresses, packet content, GPS, association or internet is needed.
  A count is not a location or a reliable unique environment fingerprint.

## Model and boundaries
State = versioned ring journal + boot counter + per-experiment pass/fail counters.
Samples record sequence, boot and monotonic uptime, not invented wall clock time.
Three finite experiments check integer triangular sums, unsigned shift equivalence,
and XOR round trips using deterministic inputs, 64 checks per run every ~30s.
The selector chooses the fewest-tested hypothesis, not conscious curiosity.
Sampled equivalence is evidence, not mathematical proof; timings and speedups are
not claimed. Heap observations are generated only when >=1 KiB different.
A journal with 48 events is intentionally lossy; no external logging required.
NVS checkpoints are at most every five minutes automatically, or on explicit hold;
unsaved events may be lost with power removal. NVS load checks schema and invariants.
No arbitrary GPIO probing, flash self-modification, automatic network login,
unbounded experimentation or autonomous code generation.

## Native tests
```sh
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude src/Explorer.cpp tests/core_test.cpp -o /tmp/explorer-test
/tmp/explorer-test
```
See [continuity notes](docs/CONTINUITY.md) for next research milestones.
