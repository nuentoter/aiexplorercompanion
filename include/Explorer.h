#pragma once
#include <stdint.h>
#include <stddef.h>

namespace explorer {
constexpr uint32_t VERSION = 1;
constexpr unsigned CAPACITY = 48;
constexpr unsigned EXPERIMENTS = 3;
enum class Kind : uint32_t { Boot, Heap, Experiment, Radio };
struct Observation {
    uint32_t sequence, boot, seconds;
    Kind kind;
    uint32_t subject, value, detail;
};
struct Score { uint32_t trials, failures; };
struct State {
    uint32_t version, boots, sequence, size, head;
    Score scores[EXPERIMENTS];
    Observation journal[CAPACITY];
};
struct Result { unsigned checks, failures; };
void reset(State& state);
bool valid(const State& state);
void record(State& state, uint32_t seconds, Kind kind, uint32_t subject,
            uint32_t value, uint32_t detail);
const Observation* recent(const State& state, unsigned age);
unsigned choose(const State& state);
const char* experimentName(unsigned id);
Result experiment(unsigned id, uint32_t seed);
void recordResult(State& state, uint32_t seconds, unsigned id, Result result);
}
