#ifndef MEMORY_BLOCK_H
#define MEMORY_BLOCK_H

#include <string>

using namespace std;

namespace memsim {

enum class AllocationStrategy {
    FirstFit = 1,
    BestFit  = 2,
    WorstFit = 3
};

inline string strategyToString(AllocationStrategy strategy) {
    switch (strategy) {
        case AllocationStrategy::FirstFit: return "First-Fit";
        case AllocationStrategy::BestFit:  return "Best-Fit";
        case AllocationStrategy::WorstFit: return "Worst-Fit";
        default:                           return "Unknown";
    }
}

struct MemoryBlock {
    int id = 0;               // Partition ID (1-based)
    int size = 0;             // Total partition size
    bool isAllocated = false; // Allocation status
    int processId = -1;       // Allocated process ID (-1 if free)
    int requestedSize = 0;    // Requested size by process (0 if free)

    MemoryBlock() = default;
    MemoryBlock(int blockId, int blockSize)
        : id(blockId), size(blockSize), isAllocated(false), processId(-1), requestedSize(0) {}

    int internalFragmentation() const {
        return isAllocated ? (size - requestedSize) : 0;
    }

    int freeSize() const {
        return isAllocated ? 0 : size;
    }
};

struct ProcessRequest {
    int processId = 0;
    int requestedSize = 0;
};

struct AllocationResult {
    bool success = false;
    int blockId = -1;
    string message;
};

} // namespace memsim

#endif // MEMORY_BLOCK_H