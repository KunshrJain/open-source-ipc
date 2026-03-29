#include "libraries/snap/snap.hpp"
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>

// Simplified Flow-IPC like message structure
struct Payload {
    uint64_t sequence;
    uint64_t timestamp;
    char data[48]; // Aligned to 64 bytes total
};

/**
 * Snap-IPC High-Performance Bridge Demo.
 * 
 * This demonstrates how Snap's zero-allocation transport handles 
 * inter-process messaging with mechanical sympathy.
 */
void run_server() {
    // === SNAP INTEGRATION START ===
    // I use snap::connect with the ipc:// protocol to create a non-blocking 
    // Unix Domain Socket listener. It's the cleanest way to bridge processes.
    auto link = snap::connect<Payload>("ipc://@snap.sock");
    // === SNAP INTEGRATION END ===

    std::cout << "[Server] Waiting for messages...\n";
    Payload p;
    while (true) {
        // === SNAP INTEGRATION START ===
        // Snap's recv() is non-blocking and uses cpu_relax() internally 
        // to avoid kernel context switches during high-frequency polling.
        if (link->recv(p)) {
            std::cout << "[Server] Recv seq=" << p.sequence << "\n";
            // Echo back
            link->send(p);
        }
        snap::relax();
        // === SNAP INTEGRATION END ===
    }
}

void run_client() {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    // === SNAP INTEGRATION START ===
    auto link = snap::connect<Payload>("ipc://snap.sock");
    // === SNAP INTEGRATION END ===

    std::cout << "[Client] Sending burst...\n";
    for (int i = 0; i < 10; ++i) {
        Payload p{ (uint64_t)i, snap::ts_ns(), "Substance" };
        
        // === SNAP INTEGRATION START ===
        while (!link->send(p)) snap::relax();
        while (!link->recv(p)) snap::relax();
        // === SNAP INTEGRATION END ===
        
        std::cout << "[Client] Echo seq=" << p.sequence << " lat=" << (snap::ts_ns() - p.timestamp) << "ns\n";
    }
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "srv") {
        run_server();
    } else {
        std::thread srv(run_server);
        run_client();
        srv.detach();
    }
    return 0;
}
