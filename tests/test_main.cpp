#include "Allocator.h"
#include "Metrics.h"
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;
using namespace memsim;

void testFirstFit() {
    // Partitions: [100, 500, 200, 300, 600]
    // Request 212 -> First-Fit picks block 2 (size 500)
    Allocator allocator({100, 500, 200, 300, 600});
    AllocationResult res = allocator.allocate(1, 212, AllocationStrategy::FirstFit);

    assert(res.success);
    assert(res.blockId == 2);
    assert(allocator.hasProcess(1));
}

void testBestFit() {
    // Partitions: [100, 500, 200, 300, 600]
    // Request 212 -> Best-Fit picks block 4 (size 300, smallest >= 212)
    Allocator allocator({100, 500, 200, 300, 600});
    AllocationResult res = allocator.allocate(1, 212, AllocationStrategy::BestFit);

    assert(res.success);
    assert(res.blockId == 4);
    assert(allocator.hasProcess(1));
}

void testWorstFit() {
    // Partitions: [100, 500, 200, 300, 600]
    // Request 212 -> Worst-Fit picks block 5 (size 600, largest >= 212)
    Allocator allocator({100, 500, 200, 300, 600});
    AllocationResult res = allocator.allocate(1, 212, AllocationStrategy::WorstFit);

    assert(res.success);
    assert(res.blockId == 5);
    assert(allocator.hasProcess(1));
}

void testFailedAllocation() {
    Allocator allocator({100, 200});

    // No block large enough
    AllocationResult tooLarge = allocator.allocate(1, 300, AllocationStrategy::FirstFit);
    assert(!tooLarge.success);
    assert(!allocator.hasProcess(1));

    // Size <= 0
    AllocationResult zeroSize = allocator.allocate(2, 0, AllocationStrategy::BestFit);
    assert(!zeroSize.success);
    assert(!allocator.hasProcess(2));
    AllocationResult negativeSize = allocator.allocate(3, -20, AllocationStrategy::WorstFit);
    assert(!negativeSize.success);
    assert(!allocator.hasProcess(3));
}

void testDeallocateAndReallocate() {
    Allocator allocator({100, 200});

    AllocationResult alloc1 = allocator.allocate(10, 180, AllocationStrategy::FirstFit);
    assert(alloc1.success);
    assert(alloc1.blockId == 2);

    // Block 2 is busy, so another 180 allocation fails
    AllocationResult alloc2 = allocator.allocate(20, 180, AllocationStrategy::FirstFit);
    assert(!alloc2.success);

    // Free process 10 and re-allocate process 20
    AllocationResult deallocRes = allocator.deallocate(10);
    assert(deallocRes.success);
    assert(!allocator.hasProcess(10));

    AllocationResult alloc3 = allocator.allocate(20, 180, AllocationStrategy::FirstFit);
    assert(alloc3.success);
    assert(alloc3.blockId == 2);
    assert(allocator.hasProcess(20));
}

void testMetricsCompareAll() {
    vector<int> partitions = {100, 500, 200, 300, 600};
    vector<ProcessRequest> requests = {
        {1, 212},
        {2, 417},
        {3, 112},
        {4, 426}
    };

    ComparisonReport report = Metrics::compareAll(partitions, requests);

    assert(report.results.size() == 3);
    assert(
        report.bestStrategy == AllocationStrategy::FirstFit ||
        report.bestStrategy == AllocationStrategy::BestFit ||
        report.bestStrategy == AllocationStrategy::WorstFit
    );
}

int main() {
    testFirstFit();
    testBestFit();
    testWorstFit();
    testFailedAllocation();
    testDeallocateAndReallocate();
    testMetricsCompareAll();

    cout << "All unit tests passed successfully!\n";
    return 0;
}