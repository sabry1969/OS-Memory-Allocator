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

    ios_base::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    cout << left
         << setw(10) << "Block ID" << " | "
         << setw(8)  << "Size" << " | "
         << setw(10) << "Status" << " | "
         << setw(10) << "Process ID" << " | "
         << setw(10) << "Requested" << " | "
         << setw(14) << "Internal Frag."
         << '\n';

    cout << string(77, '-') << '\n';

    for (const auto& block : blocks) {
        cout << left
             << setw(10) << block.id << " | "
             << setw(8)  << block.size << " | "
             << setw(10) << (block.isAllocated ? "Allocated" : "Free") << " | "
             << setw(10) << (block.isAllocated ? ("P" + to_string(block.processId)) : "-") << " | "
             << setw(10) << (block.isAllocated ? to_string(block.requestedSize) : "-") << " | "
             << setw(14) << (block.isAllocated ? to_string(block.internalFragmentation()) : "-")
             << '\n';
    }

    cout << string(77, '-') << '\n';

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

void Visualizer::printMemoryBarChart(const vector<MemoryBlock>& blocks) {
    cout << "\n========== MEMORY BAR CHART ==========\n";

    if (blocks.empty()) {
        cout << "No memory blocks available.\n";
        return;
    }

    ios_base::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    int maxSize = 0;
    for (const auto& block : blocks) {
        maxSize = max(maxSize, block.size);
    }

    const int chartWidth = 40;

    for (const auto& block : blocks) {
        int barLength = 0;
        if (maxSize > 0 && block.size > 0) {
            barLength = max(1, (block.size * chartWidth) / maxSize);
        }

        string label = block.isAllocated ? ("P" + to_string(block.processId)) : "FREE";
        cout << left << setw(8) << label << "| ";

        if (block.isAllocated) {
            int usedLen = (block.size > 0) ? (block.requestedSize * barLength) / block.size : 0;
            if (block.requestedSize > 0 && usedLen == 0) {
                usedLen = 1;
            }
            int fragLen = max(0, barLength - usedLen);

            for (int i = 0; i < usedLen; ++i) cout << '#';
            for (int i = 0; i < fragLen; ++i) cout << '~';
            cout << " (" << block.requestedSize << "/" << block.size << ")\n";
        } else {
            for (int i = 0; i < barLength; ++i) cout << '.';
            cout << " (" << block.size << ")\n";
        }
    }

    cout << "\nLegend: # = Used  |  ~ = Internal Frag.  |  . = Free\n";

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

void Visualizer::printMetrics(const SimulationMetrics& metrics) {
    ios_base::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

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

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

void Visualizer::printComparisonReport(const ComparisonReport& report) {
    cout << "\n========== ALLOCATION STRATEGY COMPARISON ==========\n";

    if (report.results.empty()) {
        cout << "No comparison results available.\n";
        return;
    }

    ios_base::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    cout << left
         << setw(16) << "Strategy" << " | "
         << setw(8)  << "Success" << " | "
         << setw(8)  << "Failures" << " | "
         << setw(12) << "Utilization" << " | "
         << setw(14) << "Internal Frag." << " | "
         << setw(14) << "External Frag."
         << '\n';

    cout << string(87, '-') << '\n';

    for (const auto& result : report.results) {
        ostringstream utilStream;
        utilStream << fixed << setprecision(2) << result.utilizationPercent << "%";

        cout << left
             << setw(16) << strategyToString(result.strategy) << " | "
             << setw(8)  << result.successfulAllocations << " | "
             << setw(8)  << result.failedAllocations << " | "
             << setw(12) << utilStream.str() << " | "
             << setw(14) << result.internalFragmentation << " | "
             << setw(14) << result.externalFragmentation
             << '\n';
    }

    cout << string(87, '-') << '\n';
    cout << "\nBest Strategy : " << strategyToString(report.bestStrategy) << '\n';
    cout << "Reason        : " << report.reason << '\n';
    cout << "====================================================\n";

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

} // namespace memsim