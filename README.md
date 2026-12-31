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
