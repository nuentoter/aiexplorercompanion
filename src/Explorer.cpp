#include "Explorer.h"
#include <limits.h>
namespace explorer {
void reset(State& s) { s = State{}; s.version = VERSION; }
bool valid(const State& s) {
    if (s.version != VERSION || s.size > CAPACITY || s.head >= CAPACITY ||
        s.sequence < s.size) return false;
    for (const auto& score : s.scores) if (score.failures > score.trials) return false;
    for (unsigned i=0; i<s.size; ++i) {
        const auto* o = recent(s,i);
        if (o->sequence != s.sequence-i || o->boot > s.boots ||
            static_cast<uint32_t>(o->kind) > static_cast<uint32_t>(Kind::Radio) ||
            (o->kind == Kind::Experiment && o->subject >= EXPERIMENTS)) return false;
    }
    return true;
}
void record(State& s, uint32_t sec, Kind kind, uint32_t subject, uint32_t value, uint32_t detail) {
    // Refuse sequence rollover rather than silently reusing identities.
    if (s.sequence == UINT32_MAX) return;
    s.journal[s.head] = {++s.sequence,s.boots,sec,kind,subject,value,detail};
    s.head = (s.head+1)%CAPACITY;
    if (s.size < CAPACITY) ++s.size;
}
const Observation* recent(const State& s, unsigned age) {
    if (age >= s.size || age >= CAPACITY || s.head >= CAPACITY) return nullptr;
    return &s.journal[(s.head+CAPACITY-1-age)%CAPACITY];
}
unsigned choose(const State& s) {
    unsigned best=0;
    for (unsigned i=1; i<EXPERIMENTS; ++i)
        if (s.scores[i].trials < s.scores[best].trials) best=i;
    return best;
}
const char* experimentName(unsigned id) {
    static const char* n[]={"Triangular sums","Shift equivalence","XOR reversibility"};
    return id < EXPERIMENTS ? n[id] : "Unknown";
}
static uint32_t next(uint32_t& x) {
    x = x*1664525u+1013904223u; return x;
}
Result experiment(unsigned id, uint32_t seed) {
    if (id >= EXPERIMENTS) return {0,0};
    Result r{64,0};
    for (unsigned i=0; i<r.checks; ++i) {
        const uint32_t x=next(seed);
        bool ok=false;
        if (id==0) {
            uint32_t n=x%512u, sum=0;
            for (uint32_t j=1;j<=n;++j) sum+=j;
            ok=(sum==n*(n+1u)/2u);
        } else if (id==1) {
            unsigned shift=next(seed)%16u;
            ok=(x*(uint32_t(1)<<shift)==(x<<shift));
        } else {
            const uint32_t key=next(seed);
            const uint32_t encoded=x^key;
            ok=((encoded^key)==x);
        }
        r.failures += !ok;
    }
    return r;
}
void recordResult(State& s,uint32_t sec,unsigned id,Result r) {
    if (id>=EXPERIMENTS || !r.checks || r.failures>r.checks) return;
    auto& score=s.scores[id];
    if (score.trials != UINT32_MAX) {
        ++score.trials;
        if (r.failures) ++score.failures;
    }
    record(s,sec,Kind::Experiment,id,r.checks,r.failures);
}
}
