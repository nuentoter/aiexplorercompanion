#include "Explorer.h"
#include <cassert>
#include <cstdio>
using namespace explorer;
int main() {
    State s; reset(s); assert(valid(s)); assert(!recent(s,0));
    ++s.boots;
    for(unsigned i=0;i<300;++i) {
        unsigned id=choose(s);
        assert(id==i%3);
        Result r=experiment(id,i);
        assert(r.checks==64 && r.failures==0);
        recordResult(s,i,id,r);
        assert(valid(s));
    }
    assert(s.size==CAPACITY && s.sequence==300);
    assert(recent(s,0)->sequence==300);
    assert(recent(s,47)->sequence==253);
    assert(!recent(s,48));
    recordResult(s,301,0,{64,1});
    assert(s.scores[0].failures==1 && valid(s));
    State copy=s; copy.journal[(copy.head+CAPACITY-1)%CAPACITY].sequence=5;
    assert(!valid(copy)); copy=s; copy.head=CAPACITY; assert(!valid(copy));
    assert(experiment(99,1).checks==0);
    puts("Core tests passed: scheduling, 19,200 checks, ring eviction and corruption rejection.");
}
