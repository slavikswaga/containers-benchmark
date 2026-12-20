#include <benchmark/benchmark.h>
#include <vector>
#include <list>
#include <deque>
#include <memory_resource>

#include "vector.hpp"
#include "alloc_tracker.hpp"
#include "scenarios.hpp"

static void BM_Build_Vector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::vector<Value> c(base.begin(), base.end());
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_Vector);

static void BM_Build_List(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::list<Value> c(base.begin(), base.end());
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_List);

static void BM_Build_Deque(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::deque<Value> c(base.begin(), base.end());
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_Deque);

static void BM_Build_MyVector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        Vector<Value> c;
        for (auto x : base) c.push_back(x);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_MyVector);

static void BM_Build_PmrVector(benchmark::State& s) {
    auto base = make_base();
    PmrArena a;
    for (auto _ : s) {
        a.mono.release();
        ScopedAllocTracking t;
        std::pmr::vector<Value> c(base.begin(), base.end(), &a.mono);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_PmrVector);

static void BM_InsertMid_Vector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::vector<Value> c(base.begin(), base.end());
        c.insert(c.begin() + c.size()/2, 12345);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertMid_Vector);

static void BM_InsertMid_List(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::list<Value> c(base.begin(), base.end());
        auto it = std::next(c.begin(), c.size()/2);
        c.insert(it, 12345);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertMid_List);

static void BM_InsertMid_Deque(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::deque<Value> c(base.begin(), base.end());
        c.insert(c.begin() + c.size()/2, 12345);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertMid_Deque);

static void BM_InsertMid_MyVector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        Vector<Value> c;
        for (auto x : base) c.push_back(x);
        c.insert(c.size() / 2, 12345);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertMid_MyVector);

static void BM_InsertMid_PmrVector(benchmark::State& s) {
    auto base = make_base();
    PmrArena a;
    for (auto _ : s) {
        a.mono.release();
        ScopedAllocTracking t;
        std::pmr::vector<Value> c(base.begin(), base.end(), &a.mono);
        c.insert(c.begin() + c.size() / 2, 12345);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertMid_PmrVector);