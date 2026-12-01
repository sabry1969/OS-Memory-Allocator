#include "Allocator.h"
#include <limits>
#include <string>

using namespace std;

namespace memsim {

Allocator::Allocator(const vector<int>& partitionSizes) {
    setPartitions(partitionSizes);
}

void Allocator::setPartitions(const vector<int>& partitionSizes) {
    blocks_.clear();
    int nextId = 1;
    for (int size : partitionSizes) {
        if (size > 0) {
            blocks_.emplace_back(nextId++, size);
        }
    }
}

void Allocator::reset() {
    for (auto& block : blocks_) {
        block.isAllocated = false;
        block.processId = -1;
        block.requestedSize = 0;
    }
}

AllocationResult Allocator::allocate(int processId, int requestedSize, AllocationStrategy strategy) {
    if (processId <= 0) {
        return {false, -1, "Invalid process ID: must be greater than 0."};
    }
    if (requestedSize <= 0) {
        return {false, -1, "Invalid requested size: must be greater than 0."};
    }
    if (hasProcess(processId)) {
        return {false, -1, "Process P" + to_string(processId) + " is already allocated."};
    }

    int idx = -1;
    switch (strategy) {
        case AllocationStrategy::FirstFit:
            idx = findFirstFit(requestedSize);
            break;
        case AllocationStrategy::BestFit:
            idx = findBestFit(requestedSize);
            break;
        case AllocationStrategy::WorstFit:
            idx = findWorstFit(requestedSize);
            break;
    }

    if (idx == -1) {
        return {false, -1, "Allocation failed for P" + to_string(processId) +
                           " (" + to_string(requestedSize) + "): no suitable free partition."};
    }

    blocks_[idx].isAllocated = true;
    blocks_[idx].processId = processId;
    blocks_[idx].requestedSize = requestedSize;

    return {true, blocks_[idx].id,
            "Allocated P" + to_string(processId) + " (" + to_string(requestedSize) +
            ") to Partition #" + to_string(blocks_[idx].id) +
            " (Size: " + to_string(blocks_[idx].size) + ") using " + strategyToString(strategy) + "."};
}

AllocationResult Allocator::deallocate(int processId) {
    for (auto& block : blocks_) {
        if (block.isAllocated && block.processId == processId) {
            int freedBlockId = block.id;
            block.isAllocated = false;
            block.processId = -1;
            block.requestedSize = 0;
            coalesceFreeBlocks();
            return {true, freedBlockId,
                    "Deallocated P" + to_string(processId) +
                    " from Partition #" + to_string(freedBlockId) + "."};
        }
    }
    return {false, -1, "Deallocation failed: Process P" + to_string(processId) + " not found."};
}

const vector<MemoryBlock>& Allocator::getBlocks() const {
    return blocks_;
}

bool Allocator::hasProcess(int processId) const {
    for (const auto& block : blocks_) {
        if (block.isAllocated && block.processId == processId) {
            return true;
        }
    }
    return false;
}

int Allocator::findFirstFit(int requestedSize) const {
    for (int i = 0; i < static_cast<int>(blocks_.size()); ++i) {
        if (!blocks_[i].isAllocated && blocks_[i].size >= requestedSize) {
            return i;
        }
    }
    return -1;
}

int Allocator::findBestFit(int requestedSize) const {
    int bestIdx = -1;
    int minSize = numeric_limits<int>::max();
    for (int i = 0; i < static_cast<int>(blocks_.size()); ++i) {
        if (!blocks_[i].isAllocated && blocks_[i].size >= requestedSize && blocks_[i].size < minSize) {
            minSize = blocks_[i].size;
            bestIdx = i;
        }
    }
    return bestIdx;
}

int Allocator::findWorstFit(int requestedSize) const {
    int worstIdx = -1;
    int maxSize = -1;
    for (int i = 0; i < static_cast<int>(blocks_.size()); ++i) {
        if (!blocks_[i].isAllocated && blocks_[i].size >= requestedSize && blocks_[i].size > maxSize) {
            maxSize = blocks_[i].size;
            worstIdx = i;
        }
    }
    return worstIdx;
}

void Allocator::coalesceFreeBlocks() {
    // Reserved for adjacent free-block merging when dynamic splitting is used.
}

} // namespace memsim