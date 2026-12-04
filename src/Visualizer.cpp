#include "Visualizer.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

namespace memsim {

void Visualizer::printMemoryTable(const vector<MemoryBlock>& blocks) {
    cout << "\n========== MEMORY PARTITIONS ==========\n";

    if (blocks.empty()) {
        cout << "No memory blocks available.\n";
        return;
    }

    cout << left
         << setw(12) << "Block ID"
         << setw(12) << "Size"
         << setw(14) << "Status"
         << setw(14) << "Process ID"
         << setw(14) << "Requested"
         << setw(18) << "Internal Frag."
         << '\n';

    cout << string(84, '-') << '\n';

    for (const auto& block : blocks) {
        cout << left
             << setw(12) << block.id
             << setw(12) << block.size
             << setw(14) << (block.isAllocated ? "Allocated" : "Free")
             << setw(14) << (block.isAllocated ? to_string(block.processId) : "-")
             << setw(14) << block.requestedSize
             << setw(18) << block.internalFragmentation()
             << '\n';
    }

    cout << string(84, '-') << '\n';
}

void Visualizer::printMemoryBarChart(const vector<MemoryBlock>& blocks) {
    cout << "\n========== MEMORY BAR CHART ==========\n";

    if (blocks.empty()) {
        cout << "No memory blocks available.\n";
        return;
    }

    int maxSize = 0;
    for (const auto& block : blocks) {
        maxSize = max(maxSize, block.size);
    }

    const int chartWidth = 40;

    for (const auto& block : blocks) {
        int barLength = 0;
        if (maxSize > 0 && block.size > 0) {
            barLength = (block.size * chartWidth) / maxSize;
            barLength = max(1, barLength);
        }

        string label = block.isAllocated ? ("P" + to_string(block.processId)) : "FREE";

        cout << left << setw(8) << label << "| ";

        char barCharacter = block.isAllocated ? '#' : '-';
        for (int i = 0; i < barLength; ++i) {
            cout << barCharacter;
        }

        cout << " (" << block.size << ")\n";
    }

    cout << "\nLegend:\n";
    cout << "# = Allocated Memory\n";
    cout << "- = Free Memory\n";
}

void Visualizer::printMetrics(const SimulationMetrics& metrics) {
    cout << "\n========== MEMORY METRICS ==========\n";
    cout << "Allocation Strategy : " << strategyToString(metrics.strategy) << '\n';
    cout << "Total Memory        : " << metrics.totalMemory << '\n';
    cout << "Used Memory         : " << metrics.usedMemory << '\n';
    cout << "Free Memory         : " << metrics.freeMemory << '\n';
    cout << "Memory Utilization  : " << fixed << setprecision(2) << metrics.utilizationPercent << "%\n";
    cout << "Internal Fragment.  : " << metrics.internalFragmentation << '\n';
    cout << "External Fragment.  : " << metrics.externalFragmentation << '\n';
    cout << "Successful Allocs.  : " << metrics.successfulAllocations << '\n';
    cout << "Failed Allocs.      : " << metrics.failedAllocations << '\n';
    cout << "====================================\n";
}

void Visualizer::printComparisonReport(const ComparisonReport& report) {
    cout << "\n========== ALLOCATION STRATEGY COMPARISON ==========\n";

    if (report.results.empty()) {
        cout << "No comparison results available.\n";
        return;
    }

    cout << left
         << setw(16) << "Strategy"
         << setw(14) << "Success"
         << setw(14) << "Failures"
         << setw(16) << "Utilization"
         << setw(16) << "Internal Frag."
         << setw(16) << "External Frag."
         << '\n';

    cout << string(92, '-') << '\n';

    for (const auto& result : report.results) {
        ostringstream utilStream;
        utilStream << fixed << setprecision(2) << result.utilizationPercent << "%";

        cout << left
             << setw(16) << strategyToString(result.strategy)
             << setw(14) << result.successfulAllocations
             << setw(14) << result.failedAllocations
             << setw(16) << utilStream.str()
             << setw(16) << result.internalFragmentation
             << setw(16) << result.externalFragmentation
             << '\n';
    }

    cout << string(92, '-') << '\n';
    cout << "\nBest Strategy : " << strategyToString(report.bestStrategy) << '\n';
    cout << "Reason        : " << report.reason << '\n';
    cout << "====================================================\n";
}

} // namespace memsim