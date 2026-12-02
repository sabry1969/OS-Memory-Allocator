#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include "MemoryBlock.h"
#include <vector>

namespace memsim {

class Allocator {
public:
    Allocator() = default;
    explicit Allocator(const std::vector<int>& partitionSizes);

    void setPartitions(const std::vector<int>& partitionSizes);
    void reset();

    AllocationResult allocate(int processId, int requestedSize, AllocationStrategy strategy);
    AllocationResult deallocate(int processId);

    const std::vector<MemoryBlock>& getBlocks() const;
    bool hasProcess(int processId) const;

private:
    std::vector<MemoryBlock> blocks_;

    int findFirstFit(int requestedSize) const;
    int findBestFit(int requestedSize) const;
    int findWorstFit(int requestedSize) const;
    void coalesceFreeBlocks();
};

} // namespace memsim

#endif // ALLOCATOR_H