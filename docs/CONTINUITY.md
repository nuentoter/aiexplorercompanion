# Continuity / research journal

User's target: an independent traveling explorer inhabiting an Ideaspark ESP32
1.9-inch TFT. Not the previous Freenove board, not a premade pet simulation.
Preserve the original ambition: self model, observations, experimentation, memory,
eventual knowledge graph and reasoning. No assumption of consciousness.
Use DRE's differential computation spirit, but measure before claiming benefits.

## Epoch 0 (this commit)
- Correct misspelled PlatformIO config and target board.
- Fixed safe hardware map and observational firmware.
- Implement persistent bounded memory, deterministic experiment selector and checks.
- Expose self, experiments, memory and opt-in aggregate radio observations on LCD.
- Native C++ test checks 300 runs / 19,200 sampled cases, fairness, journal eviction,
  invalid state rejection and failure counting.
- No claim of hardware validation: inspect first physical screen and serial output.

## Next milestones (not yet implemented)
1. Physical bring-up: verify display colors/orientation, USB, boot controls, NVS
   recovery and scan toggles. Record firmware size, peak heap, runtime.
2. Observation semantics: typed facts, provenance, uncertainty, novelty threshold
   and relation identifiers; distinguish observed, inferred, and assumed.
3. Experiment framework: explicit prediction, measurement, controls, refusal on
   inadequate evidence, bounded runtime and memory. Include paired benchmarks.
4. Learning: compare baseline and candidate policies using measured prediction
   quality or information gained per unit energy. Keep a no-learning control.
5. Portable context model: optional real sensors; local aggregate sequences only
   unless user explicitly requests and authorizes richer data. Never claim GPS
   without a GPS/location source. Add user-triggered annotated moments.
6. Communication: concise evidence reports, question/answer UI, uncertainty display.
7. Power: test consumption, backlight and sleep; no claim of battery level without
   measurement hardware. Preserve power-loss continuity with bounded writes.
