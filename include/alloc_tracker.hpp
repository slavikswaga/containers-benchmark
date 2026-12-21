#pragma once
#include <cstdint>
#include <cstdlib>
#include <new>
#include <memory>
#include <memory_resource>
#include <cstddef>
#include <benchmark/benchmark.h>

struct AllocStats {
    std::uint64_t count = 0;
    std::uint64_t bytes = 0;
};

inline AllocStats g_alloc_stats;
inline thread_local bool g_track_allocations = false;

inline void* operator new(std::size_t sz) {
    if (g_track_allocations) {
        ++g_alloc_stats.count;
        g_alloc_stats.bytes += sz;
    }
    void* p = std::malloc(sz);
    if (!p) throw std::bad_alloc();
    return p;
}
inline void* operator new[](std::size_t sz) { return ::operator new(sz); }

inline void operator delete(void* p) noexcept { std::free(p); }
inline void operator delete[](void* p) noexcept { std::free(p); }
inline void operator delete(void* p, std::size_t) noexcept { std::free(p); }
inline void operator delete[](void* p, std::size_t) noexcept { std::free(p); }

struct ScopedAllocTracking {
    std::uint64_t count_before;
    std::uint64_t bytes_before;

    ScopedAllocTracking()
        : count_before(g_alloc_stats.count),
          bytes_before(g_alloc_stats.bytes) {
        g_track_allocations = true;
    }
    ~ScopedAllocTracking() { g_track_allocations = false; }

    std::uint64_t allocs() const {
        return g_alloc_stats.count - count_before;
    }
    std::uint64_t total_bytes() const {
        return g_alloc_stats.bytes - bytes_before;
    }
    double avg_block() const {
        auto a = allocs();
        return a ? double(total_bytes()) / double(a) : 0.0;
    }
};

inline void show_counters(benchmark::State& s, const ScopedAllocTracking& t) {
    s.counters["allocs"] = double(t.allocs());
    s.counters["bytes"] = double(t.total_bytes());
    s.counters["avg_block"] = t.avg_block();
}

struct PmrArena {
    static constexpr std::size_t buf_size = 8 * 1024 * 1024;
    std::unique_ptr<std::byte[]> buf{new std::byte[buf_size]};
    std::pmr::monotonic_buffer_resource mono{buf.get(), buf_size};

    void release() { mono.release(); }
};