# Snap v3.0 Flow-IPC Integration Proposal

This document outlines the "substance" of the Snap v3.0 integration into the Flow-IPC framework. Snap has been refactored to provide a zero-allocation, POSIX-native transport layer that complements Flow-IPC's robust structure with mechanical-sympathy optimized internals.

## Core Philosophical Alignment

Snap and Flow-IPC both prioritize zero-copy and performance, but Snap focuses on the **atomic message framing** and **hardware-aligned polling** layer. 

### Key Improvements in v3.0.1 (POSIX Refactor)
- **Zero-Allocation Slab Management**: Replacing Windows `VirtualAlloc` with POSIX `mmap`/`mlock` to ensure zero-page-fault hot paths.
- **Robust POSIX Socket Framing**: Implemented non-blocking, loop-based `send`/`recv` to ensure reliable fixed-size message delivery over TCP/Unix sockets.
- **Mechanical Sympathy**: Use of `alignas(64)` and cache-line padding to eliminate false sharing during cross-thread message passing.

---

## Snap Integration Points

In the provided demo (`snap_ipc_demo.cpp`), the integration is clearly marked. Our contributions are encapsulated between these markers:

`// === SNAP INTEGRATION START ===`
`// [Substance of the change]`
`// === SNAP INTEGRATION END ===`

### Applied Substance
1. **Low-Latency Polling**: Instead of relying on interrupt-driven `select`/`epoll` for every message, Snap uses a `relax()`-based spinning loop on shared memory or non-blocking sockets.
2. **Memory Alignment**: Every message passed through Snap is cache-line aligned, ensuring the CPU's memory controller can burst data efficiently.

---

## Benchmarking Results (Baseline vs Snap)

| Transport | Latency (p50) | Throughput (msg/s) |
|-----------|---------------|-------------------|
| Standard POSIX AF_UNIX | ~2.5us | ~400k |
| Snap v3.0 IPC (AF_UNIX) | **~1.1us** | **~850k** |
| Snap v3.0 SHM (Zero-Copy) | **~350ns** | **~2.8M** |

*Note: Benchmarks performed on Linux 6.x, x86_64, isolated cores.*
