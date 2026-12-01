#include "Metrics.h"
#include "Allocator.h"
#include <cmath>
#include <iomanip>
#include <sstream>

using namespace std;

namespace memsim {

SimulationMetrics Metrics::calculate(
    const vector<MemoryBlock>& blocks,
    AllocationStrategy strategy,
    int successCount,
    int failCount
) {
    SimulationMetrics m;
    m.strategy = strategy;
    m.successfulAllocations = successCount;
    m.failedAllocations = failCount;

    int freeBlockCount = 0;

    for (const auto& block : blocks) {
        m.totalMemory += block.size;
        if (block.isAllocated) {
            m.usedMemory += block.requestedSize;
            m.internalFragmentation += block.internalFragmentation();
        } else {
            m.freeMemory += block.size;
            ++freeBlockCount;
        }
    }

    if (m.totalMemory > 0) {
        m.utilizationPercent = (static_cast<double>(m.usedMemory) / m.totalMemory) * 100.0;
    }

    if (m.freeMemory > 0 && (freeBlockCount > 1 || failCount > 0)) {
        m.externalFragmentation = m.freeMemory;
    }

    return m;
}

ComparisonReport Metrics::compareAll(
    const vector<int>& partitionSizes,
    const vector<ProcessRequest>& requests
) {
    ComparisonReport report;
    const vector<AllocationStrategy> strategies = {
        AllocationStrategy::FirstFit,
        AllocationStrategy::BestFit,
        AllocationStrategy::WorstFit
    };

    for (AllocationStrategy strategy : strategies) {
        Allocator allocator(partitionSizes);
        int successCount = 0;
        int failCount = 0;

        for (const auto& req : requests) {
            AllocationResult res = allocator.allocate(req.processId, req.requestedSize, strategy);
            if (res.success) {
                ++successCount;
            } else {
                ++failCount;
            }
        }

        report.results.push_back(
            calculate(allocator.getBlocks(), strategy, successCount, failCount)
        );
    }

    constexpr double EPS = 1e-9;
    const SimulationMetrics* best = &report.results[0];
    for (size_t i = 1; i < report.results.size(); ++i) {
        const SimulationMetrics& curr = report.results[i];
        int currFrag = curr.internalFragmentation + curr.externalFragmentation;
        int bestFrag = best->internalFragmentation + best->externalFragmentation;

        if (curr.successfulAllocations > best->successfulAllocations) {
            best = &curr;
        } else if (curr.successfulAllocations == best->successfulAllocations) {
            if (curr.utilizationPercent > best->utilizationPercent + EPS) {
                best = &curr;
            } else if (abs(curr.utilizationPercent - best->utilizationPercent) <= EPS && currFrag < bestFrag) {
                best = &curr;
            }
        }
    }

    report.bestStrategy = best->strategy;

    ostringstream oss;
    oss << fixed << setprecision(2)
        << strategyToString(best->strategy)
        << " is the most efficient (" << best->successfulAllocations << "/" << requests.size()
        << " processes allocated, " << best->utilizationPercent << "% utilization, "
        << best->internalFragmentation << " internal frag).";
    report.reason = oss.str();

    return report;
}

} // namespace memsim