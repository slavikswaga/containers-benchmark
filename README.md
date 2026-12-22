# Containers Benchmark — курсовой проект

Бенчмарк-фреймворк для сравнения стандартных и кастомных контейнеров C++
на типичных игровых сценариях с анализом времени, аллокаций, памяти
и фрагментации.

## Что сравнивается

- `std::vector`, `std::list`, `std::deque`
- `std::map`, `std::unordered_map`, `boost::container::flat_map`
- `std::pmr::vector` (с `monotonic_buffer_resource`)
- собственные контейнеры: `Vector<T>`, `DoubleLinkedList<T>`, `Hash_map<K,V>`

## Сценарии

1. **Build** — построение контейнера из 100 000 элементов.
2. **InsertMid** — вставка одного элемента в середину.
6. **InsertKey** — вставка нового ключа в ассоциативный контейнер (аналог InsertMid для `map`/`unordered_map`/`flat_map`/`Hash_map`).
4. **Find** — 1000 поисковых запросов по ключу.
5. **Particles** — append + массовое удаление через `swap-erase`.
6. **EnemyPool** — 1000 вставок/удалений в середине.

## Метрики

- `Time` — время выполнения (в миллисекундах при запуске с `--benchmark_time_unit=ms`).
- `allocs` — число вызовов `operator new` (через перехват `new/delete`).
- `bytes` — суммарный объём выделенной памяти.
- `avg_block` — средний размер блока (`bytes / allocs`) — метрика фрагментации.

## Сборка

- cmake -B build
- cmake --build build

## Запуск
- .\bm_test.exe --benchmark_time_unit=ms 

## Запуск отдельных сценариев
- .\bm_test.exe --benchmark_filter=Build_ --benchmark_time_unit=ms
- .\bm_test.exe --benchmark_filter=InsertMid_ --benchmark_time_unit=ms
- .\bm_test.exe --benchmark_filter=Find_ --benchmark_time_unit=ms
- .\bm_test.exe --benchmark_filter=Particles_ --benchmark_time_unit=ms
- .\bm_test.exe --benchmark_filter=EnemyPool_ --benchmark_time_unit=ms

## Список всех бенчмарков
- .\bm_test.exe --benchmark_list_tests

## Запуск с сохранением в json
- mkdir results
- .\bm_test.exe --benchmark_repetitions=5 ^
             --benchmark_report_aggregates_only=true ^
             --benchmark_format=json ^
             --benchmark_time_unit=ms ^
             --benchmark_out=results/bench.json
