# Stow

A compact, embedded key-value storage engine in C++20 built around a paged B+ tree, an RAII buffer pool, and Write-Ahead Logging (WAL). Designed as a focused learning build to practice modern C++ systems programming—move-only resource guards, fixed-size binary page layouts, explicit durability, and sanitizer-clean testing.

Status: Active learning build (targeting working paged storage, B+ tree indexes, and crash recovery—not a distributed database or SQL engine).

## Why Stow Exists

Most toy databases either stop at an in-memory map or drown in SQL parsing boilerplate. Stow focuses on the storage and indexing layer first:

- Explicit memory & page lifetimes: Move-only PageGuard handles pin frames in the buffer pool so callers cannot read or mutate evicted pages.
- On-disk discipline: Fixed-size pages (4 KB) with slotted record layouts, explicit little-endian encoding, and checksummed WAL records before dirty-page flushes.
- Testable invariants: Built from day one for AddressSanitizer, UndefinedBehaviorSanitizer, and deterministic crash/restart tests.

## Planned Architecture (Paged B+ Tree)

- Disk Manager: Manages page allocation and positional pread/pwrite I/O by PageId, wrapped in a move-only UniqueFd.
- Buffer Pool Manager: Fixed frame table with pin counts, dirty flags, LRU/Clock eviction, and RAII PageGuard read/write handles.
- Slotted Pages: Compact 4 KB page format with header metadata, slot directory, and bounds-checked key/value storage.
- B+ Tree Index: Internal and leaf nodes supporting point lookups, updates/deletes, node splits/merges, and linked leaf sibling pointers for range scans.
- WAL & Recovery: Append-only checksummed log replayed on startup to restore committed mutations after a crash.

## Quick Build (CMake + Ninja)

```bash
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DSTOW_ENABLE_SANITIZERS=ON
cmake --build build/debug
ctest --test-dir build/debug --output-on-failure
```

## Project layout

```
stow/
├── CMakeLists.txt
├── README.md
├── include/
│   └── stow/
│       ├── db.hpp                # Public DB handle, Options, Status/Result types
│       ├── slice.hpp             # Non-owning byte/string view helpers over std::span
│       └── iterator.hpp          # Range-scan iterator over B+ tree leaves
├── src/
│   ├── CMakeLists.txt
│   ├── db.cpp                  # Open, Get, Put, Remove, recovery orchestration
│   ├── pager/
│   │   ├── disk_manager.hpp      # PageId allocation, positional read/write, sync
│   │   ├── disk_manager.cpp
│   │   ├── buffer_pool.hpp       # Frame table, pin counts, dirty tracking, eviction
│   │   ├── buffer_pool.cpp
│   │   └── page_guard.hpp        # Move-only RAII read/write page pin handles
│   ├── btree/
│   │   ├── slotted_page.hpp      # 4 KB page header, slot array, compaction
│   │   ├── slotted_page.cpp
│   │   ├── btree_node.hpp        # Internal/leaf node views over pinned frames
│   │   ├── btree.hpp             # Point lookup, insert/split, delete/merge, scan
│   │   └── btree.cpp
│   ├── wal/
│   │   ├── wal_writer.hpp        # Append-only checksummed log & replay
│   │   └── wal_writer.cpp
│   └── io/
│       ├── file_guard.hpp        # Move-only POSIX fd wrapper (UniqueFd)
│       └── coding.hpp            # Little-endian fixed/varint helpers, CRC32
├── tests/
│   ├── CMakeLists.txt
│   ├── buffer_pool_test.cpp
│   ├── slotted_page_test.cpp
│   ├── btree_test.cpp
│   └── crash_recovery_test.cpp
└── bench/
    ├── CMakeLists.txt
    └── kv_bench.cpp
```
