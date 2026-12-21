#include <benchmark/benchmark.h>
#include <vector>
#include <list>
#include <deque>
#include <map>
#include <unordered_map>
#include <memory_resource>
#include <algorithm>
#include <boost/container/flat_map.hpp>

#include "list.hpp"
#include "hash_map.hpp"
#include "vector.hpp"
#include "alloc_tracker.hpp"
#include "scenarios.hpp"

// СЦЕНАРИЙ 1: Build (построение 100 000 элементов)

static void BM_Build_Vector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) { // цикл Google Benchmark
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

static void BM_Build_Map(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_Map);

static void BM_Build_UnorderedMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::unordered_map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_UnorderedMap);

static void BM_Build_MyVector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        Vector<Value> c;
        c.reserve(base.size());
        for (auto x : base) c.push_back(x);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_MyVector);

static void BM_Build_MyList(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        DoubleLinkedList<Value> c;
        for (auto x : base) c.push_back(x);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_MyList);

static void BM_Build_MyHashMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        Hash_map<Value, Value> m;
        for (auto x : base) m.insert(x, x);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_MyHashMap);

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

static void BM_Build_FlatMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        boost::container::flat_map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Build_FlatMap);

// СЦЕНАРИЙ 2: InsertMid (вставка в середину) и InsertKey (вставка нового ключа)

static void BM_InsertMid_Vector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::vector<Value> c(base.begin(), base.end());
        c.insert(c.begin() + c.size() / 2, 12345);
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
        auto it = std::next(c.begin(), c.size() / 2);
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
        c.insert(c.begin() + c.size() / 2, 12345);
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
        c.reserve(base.size());
        for (auto x : base) c.push_back(x);
        c.insert(c.size() / 2, 12345);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertMid_MyVector);

static void BM_InsertMid_MyList(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        DoubleLinkedList<Value> c;
        for (auto x : base) c.push_back(x);
        c.insert(c.size() / 2, 12345);
        benchmark::DoNotOptimize(c);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertMid_MyList);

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

static void BM_InsertKey_Map(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        m.emplace(100001, 1);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertKey_Map);

static void BM_InsertKey_UnorderedMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::unordered_map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        m.emplace(100001, 1);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertKey_UnorderedMap);

static void BM_InsertKey_FlatMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        boost::container::flat_map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        m.emplace(100001, 1);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertKey_FlatMap);

static void BM_InsertKey_MyHashMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        Hash_map<Value, Value> m;
        for (auto x : base) m.insert(x, x);
        m.insert(100001, 1);
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_InsertKey_MyHashMap);

// СЦЕНАРИЙ 3: Find (1000 поисковых запросов)

static void BM_Find_Map(benchmark::State& s) {
    auto base = make_base();
    auto keys = make_keys();
    std::map<Value, Value> m;
    for (auto x : base) m.emplace(x, x);
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) hits += m.count(k);
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_Map);

static void BM_Find_UnorderedMap(benchmark::State& s) {
    auto base = make_base();
    auto keys = make_keys();
    std::unordered_map<Value, Value> m;
    for (auto x : base) m.emplace(x, x);
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) hits += m.count(k);
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_UnorderedMap);

static void BM_Find_MyHashMap(benchmark::State& s) {
    auto base = make_base();
    auto keys = make_keys();
    Hash_map<Value, Value> m;
    for (auto x : base) m.insert(x, x);
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) hits += m.count(k);
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_MyHashMap);

static void BM_Find_FlatMap(benchmark::State& s) {
    auto base = make_base();
    auto keys = make_keys();
    boost::container::flat_map<Value, Value> m;
    for (auto x : base) m.emplace(x, x);
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) hits += m.count(k);
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_FlatMap);

static void BM_Find_Vector(benchmark::State& s) {
    auto base = make_base();
    auto keys = make_keys();
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) {
            if (std::find(base.begin(), base.end(), k) != base.end()) ++hits;
        }
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_Vector);

static void BM_Find_List(benchmark::State& s) {
    auto base = make_base();
    std::list<Value> c(base.begin(), base.end());
    auto keys = make_keys();
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) {
            if (std::find(c.begin(), c.end(), k) != c.end()) ++hits;
        }
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_List);

static void BM_Find_Deque(benchmark::State& s) {
    auto base = make_base();
    std::deque<Value> c(base.begin(), base.end());
    auto keys = make_keys();
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) {
            if (std::find(c.begin(), c.end(), k) != c.end()) ++hits;
        }
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_Deque);

static void BM_Find_MyVector(benchmark::State& s) {
    auto base = make_base();
    Vector<Value> c;
    c.reserve(base.size());
    for (auto x : base) c.push_back(x);
    auto keys = make_keys();
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) {
            if (std::find(c.begin(), c.end(), k) != c.end()) ++hits;
        }
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_MyVector);

static void BM_Find_MyList(benchmark::State& s) {
    auto base = make_base();
    DoubleLinkedList<Value> c;
    for (auto x : base) c.push_back(x);
    auto keys = make_keys();
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) {
            for (auto it = c.begin(); it != c.end(); ++it) {
                if (*it == k) { ++hits; break; }
            }
        }
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_MyList);

static void BM_Find_PmrVector(benchmark::State& s) {
    auto base = make_base();
    PmrArena a;
    std::pmr::vector<Value> c(base.begin(), base.end(), &a.mono);
    auto keys = make_keys();
    for (auto _ : s) {
        std::size_t hits = 0;
        for (auto k : keys) {
            if (std::find(c.begin(), c.end(), k) != c.end()) ++hits;
        }
        benchmark::DoNotOptimize(hits);
    }
}
BENCHMARK(BM_Find_PmrVector);

// СЦЕНАРИЙ 4: Particles (append + swap-erase)

static void BM_Particles_Vector(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::vector<Value> parts;
        parts.reserve(100000);
        for (std::size_t i = 0; i < 100000; ++i) parts.push_back(i);
        for (std::size_t i = 0; i < parts.size();) {
            if (parts[i] % 2 == 0) { parts[i] = parts.back(); parts.pop_back(); }
            else ++i;
        }
        benchmark::DoNotOptimize(parts);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_Vector);

static void BM_Particles_PmrVector(benchmark::State& s) {
    for (auto _ : s) {
        PmrArena a;
        ScopedAllocTracking t;
        std::pmr::vector<Value> parts(&a.mono);
        parts.reserve(100000);
        for (std::size_t i = 0; i < 100000; ++i) parts.push_back(i);
        for (std::size_t i = 0; i < parts.size();) {
            if (parts[i] % 2 == 0) { parts[i] = parts.back(); parts.pop_back(); }
            else ++i;
        }
        benchmark::DoNotOptimize(parts);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_PmrVector);

static void BM_Particles_Deque(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::deque<Value> parts;
        for (std::size_t i = 0; i < 100000; ++i) parts.push_back(i);
        for (std::size_t i = 0; i < parts.size();) {
            if (parts[i] % 2 == 0) { parts[i] = parts.back(); parts.pop_back(); }
            else ++i;
        }
        benchmark::DoNotOptimize(parts);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_Deque);

static void BM_Particles_MyVector(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        Vector<Value> parts;
        parts.reserve(100000);
        for (std::size_t i = 0; i < 100000; ++i) parts.push_back(i);
        for (std::size_t i = 0; i < parts.size();) {
            if (parts[i] % 2 == 0) { parts[i] = parts.back(); parts.pop_back(); }
            else ++i;
        }
        benchmark::DoNotOptimize(parts);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_MyVector);

static void BM_Particles_List(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::list<Value> parts;
        for (std::size_t i = 0; i < 100000; ++i) parts.push_back(i);
        for (auto it = parts.begin(); it != parts.end();) {
            if (*it % 2 == 0) it = parts.erase(it);
            else ++it;
        }
        benchmark::DoNotOptimize(parts);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_List);

static void BM_Particles_MyList(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        DoubleLinkedList<Value> parts;
        for (std::size_t i = 0; i < 100000; ++i) parts.push_back(i);
        for (std::size_t i = 0; i < parts.size();) {
            if (parts[i] % 2 == 0) {
                parts.erase(i);
            } else {
                ++i;
            }
        }
        benchmark::DoNotOptimize(parts);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_MyList);

static void BM_Particles_Map(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::map<Value, Value> m;
        for (std::size_t i = 0; i < 100000; ++i) m.emplace(i, i);
        for (auto it = m.begin(); it != m.end();) {
            if (it->first % 2 == 0) it = m.erase(it);
            else ++it;
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_Map);

static void BM_Particles_UnorderedMap(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::unordered_map<Value, Value> m;
        for (std::size_t i = 0; i < 100000; ++i) m.emplace(i, i);
        for (auto it = m.begin(); it != m.end();) {
            if (it->first % 2 == 0) it = m.erase(it);
            else ++it;
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_UnorderedMap);

static void BM_Particles_FlatMap(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        boost::container::flat_map<Value, Value> m;
        for (std::size_t i = 0; i < 100000; ++i) m.emplace(i, i);
        for (auto it = m.begin(); it != m.end();) {
            if (it->first % 2 == 0) it = m.erase(it);
            else ++it;
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_FlatMap);

static void BM_Particles_MyHashMap(benchmark::State& s) {
    for (auto _ : s) {
        ScopedAllocTracking t;
        Hash_map<Value, Value> m;
        for (std::size_t i = 0; i < 100000; ++i) m.insert(i, i);
        for (std::size_t i = 0; i < 100000; ++i) {
            if (i % 2 == 0) m.erase(i);
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_Particles_MyHashMap);

// СЦЕНАРИЙ 5: EnemyPool (1000 insert/erase в середине)

static void BM_EnemyPool_List(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::list<Value> pool(base.begin(), base.end());
        for (int i = 0; i < 1000; ++i) {
            auto mid = std::next(pool.begin(), pool.size() / 2);
            pool.insert(mid, 1);
            pool.erase(mid);
        }
        benchmark::DoNotOptimize(pool);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_List);

static void BM_EnemyPool_Vector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::vector<Value> pool;
        pool.reserve(base.size() + 1000);
        for (auto x : base) pool.push_back(x);
        for (int i = 0; i < 1000; ++i) {
            pool.insert(pool.begin() + pool.size() / 2, 1);
            pool.erase(pool.begin() + pool.size() / 2);
        }
        benchmark::DoNotOptimize(pool);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_Vector);

static void BM_EnemyPool_MyList(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        DoubleLinkedList<Value> pool;
        for (auto x : base) pool.push_back(x);
        for (int i = 0; i < 1000; ++i) {
            pool.insert(pool.size() / 2, 1);
            pool.erase(pool.size() / 2);
        }
        benchmark::DoNotOptimize(pool);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_MyList);

static void BM_EnemyPool_MyVector(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        Vector<Value> pool;
        pool.reserve(base.size() + 1000);
        for (auto x : base) pool.push_back(x);
        for (int i = 0; i < 1000; ++i) {
            pool.insert(pool.size() / 2, 1);
            pool.erase(pool.size() / 2);
        }
        benchmark::DoNotOptimize(pool);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_MyVector);

static void BM_EnemyPool_Deque(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::deque<Value> pool(base.begin(), base.end());
        for (int i = 0; i < 1000; ++i) {
            pool.insert(pool.begin() + pool.size() / 2, 1);
            pool.erase(pool.begin() + pool.size() / 2);
        }
        benchmark::DoNotOptimize(pool);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_Deque);

static void BM_EnemyPool_PmrVector(benchmark::State& s) {
    auto base = make_base();
    PmrArena a;
    for (auto _ : s) {
        a.mono.release();
        ScopedAllocTracking t;
        std::pmr::vector<Value> pool(base.begin(), base.end(), &a.mono);
        for (int i = 0; i < 1000; ++i) {
            pool.insert(pool.begin() + pool.size() / 2, 1);
            pool.erase(pool.begin() + pool.size() / 2);
        }
        benchmark::DoNotOptimize(pool);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_PmrVector);

static void BM_EnemyPool_Map(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        for (int i = 0; i < 1000; ++i) {
            m.emplace(100000 + i, 1);
            m.erase(100000 + i);
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_Map);

static void BM_EnemyPool_UnorderedMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        std::unordered_map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        for (int i = 0; i < 1000; ++i) {
            m.emplace(100000 + i, 1);
            m.erase(100000 + i);
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_UnorderedMap);

static void BM_EnemyPool_FlatMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        boost::container::flat_map<Value, Value> m;
        for (auto x : base) m.emplace(x, x);
        for (int i = 0; i < 1000; ++i) {
            m.emplace(100000 + i, 1);
            m.erase(100000 + i);
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_FlatMap);

static void BM_EnemyPool_MyHashMap(benchmark::State& s) {
    auto base = make_base();
    for (auto _ : s) {
        ScopedAllocTracking t;
        Hash_map<Value, Value> m;
        for (auto x : base) m.insert(x, x);
        for (int i = 0; i < 1000; ++i) {
            m.insert(100000 + i, 1);
            m.erase(100000 + i);
        }
        benchmark::DoNotOptimize(m);
        show_counters(s, t);
    }
}
BENCHMARK(BM_EnemyPool_MyHashMap);