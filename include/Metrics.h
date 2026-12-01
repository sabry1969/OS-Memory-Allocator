#ifndef METRICS_H
#define METRICS_H

#include "MemoryBlock.h"
#include <string>
#include <vector>

using namespace std;

namespace memsim {

struct SimulationMetrics {
    AllocationStrategy strategy = AllocationStrategy::FirstFit;
    int totalMemory = 0;
    int usedMemory = 0;
    int freeMemory = 0;
    double utilizationPercent = 0.0;
    int internalFragmentation = 0;
    int externalFragmentation = 0;
    int successfulAllocations = 0;
    int failedAllocations = 0;
};

struct ComparisonReport {
    vector<SimulationMetrics> results;
    AllocationStrategy bestStrategy = AllocationStrategy::FirstFit;
    string reason;
};

class Metrics {
public:
    static SimulationMetrics calculate(
        const vector<MemoryBlock>& blocks,
        AllocationStrategy strategy,
        int successCount = 0,
        int failCount = 0
    );

    static ComparisonReport compareAll(
        const vector<int>& partitionSizes,
        const vector<ProcessRequest>& requests
    );
};

} // namespace memsim

#endif // METRICS_H