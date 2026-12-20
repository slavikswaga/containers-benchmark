#pragma once
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <memory>
#include <memory_resource>
#include <cstddef>  
#include <benchmark/benchmark.h>

struct AllocStats {
    std::atomic<std::uint64_t> count{0};
    std::atomic<std::uint64_t> bytes{0};
};

inline AllocStats g_alloc_stats;
inline thread_local bool g_track_allocations = false;

inline void* operator new(std::size_t sz) {
    if (g_track_allocations) {
        g_alloc_stats.count.fetch_add(1, std::memory_order_relaxed);
        g_alloc_stats.bytes.fetch_add(sz, std::memory_order_relaxed);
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
        : count_before(g_alloc_stats.count.load()),
          bytes_before(g_alloc_stats.bytes.load()) {
        g_track_allocations = true;
    }
    ~ScopedAllocTracking() { g_track_allocations = false; }

    std::uint64_t allocs() const {
        return g_alloc_stats.count.load() - count_before;
    }
    std::uint64_t total_bytes() const {
        return g_alloc_stats.bytes.load() - bytes_before;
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
    static constexpr std::size_t buf_size = 8 * 1024 * 1024;   // 8 Mbyte
    std::unique_ptr<std::byte[]> buf{new std::byte[buf_size]};
    std::pmr::monotonic_buffer_resource mono{buf.get(), buf_size};

    void release() { mono.release(); }
};