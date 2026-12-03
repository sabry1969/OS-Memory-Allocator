#include "Visualizer.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <string>

namespace memsim {



void Visualizer::printMemoryTable(
    const std::vector<MemoryBlock>& blocks
) {
    std::cout << "\n========== MEMORY PARTITIONS ==========\n";

    if (blocks.empty()) {
        std::cout << "No memory blocks available.\n";
        return;
    }

    std::cout << std::left
              << std::setw(12) << "Block ID"
              << std::setw(12) << "Size"
              << std::setw(14) << "Status"
              << std::setw(14) << "Process ID"
              << std::setw(14) << "Requested"
              << std::setw(18) << "Internal Frag."
              << '\n';

    std::cout << std::string(84, '-') << '\n';

    for (const auto& block : blocks) {

        std::cout << std::left
                  << std::setw(12) << block.id
                  << std::setw(12) << block.size
                  << std::setw(14)
                  << (block.isAllocated ? "Allocated" : "Free")
                  << std::setw(14)
                  << (block.isAllocated
                          ? std::to_string(block.processId)
                          : "-")
                  << std::setw(14) << block.requestedSize
                  << std::setw(18)
                  << block.internalFragmentation()
                  << '\n';
    }

    std::cout << std::string(84, '-') << '\n';
}



void Visualizer::printMemoryBarChart(
    const std::vector<MemoryBlock>& blocks
) {
    std::cout << "\n========== MEMORY BAR CHART ==========\n";

    if (blocks.empty()) {
        std::cout << "No memory blocks available.\n";
        return;
    }

    int maxSize = 0;

    for (const auto& block : blocks) {
        maxSize = std::max(maxSize, block.size);
    }

    const int chartWidth = 40;

    for (const auto& block : blocks) {

        int barLength = 0;

        if (maxSize > 0 && block.size > 0) {
            barLength = (block.size * chartWidth) / maxSize;
            barLength = std::max(1, barLength);
        }

        std::string label;

        if (block.isAllocated) {
            label = "P" + std::to_string(block.processId);
        } else {
            label = "FREE";
        }

        std::cout << std::left << std::setw(8) << label << "| ";

        char barCharacter = block.isAllocated ? '#' : '-';

        for (int i = 0; i < barLength; ++i) {
            std::cout << barCharacter;
        }

        std::cout << " (" << block.size << ")\n";
    }

    std::cout << "\nLegend:\n";
    std::cout << "# = Allocated Memory\n";
    std::cout << "- = Free Memory\n";
}




void Visualizer::printMetrics(
    const SimulationMetrics& metrics
) {
    std::cout << "\n========== MEMORY METRICS ==========\n";

    std::cout << "Allocation Strategy : "
              << strategyToString(metrics.strategy) << '\n';

    std::cout << "Total Memory        : "
              << metrics.totalMemory << '\n';

    std::cout << "Used Memory         : "
              << metrics.usedMemory << '\n';

    std::cout << "Free Memory         : "
              << metrics.freeMemory << '\n';

    std::cout << "Memory Utilization  : "
              << std::fixed << std::setprecision(2)
              << metrics.utilizationPercent << "%\n";

    std::cout << "Internal Fragment. : "
              << metrics.internalFragmentation << '\n';

    std::cout << "External Fragment. : "
              << metrics.externalFragmentation << '\n';

    std::cout << "Successful Allocs. : "
              << metrics.successfulAllocations << '\n';

    std::cout << "Failed Allocs.     : "
              << metrics.failedAllocations << '\n';

    std::cout << "====================================\n";
}




void Visualizer::printComparisonReport(
    const ComparisonReport& report
) {
    std::cout << "\n========== ALLOCATION STRATEGY COMPARISON ==========\n";

    if (report.results.empty()) {
        std::cout << "No comparison results available.\n";
        return;
    }

    std::cout << std::left
              << std::setw(16) << "Strategy"
              << std::setw(14) << "Success"
              << std::setw(14) << "Failures"
              << std::setw(16) << "Utilization"
              << std::setw(16) << "Internal Frag."
              << std::setw(16) << "External Frag."
              << '\n';

    std::cout << std::string(92, '-') << '\n';

    for (const auto& result : report.results) {

        std::cout << std::left
                  << std::setw(16)
                  << strategyToString(result.strategy)

                  << std::setw(14)
                  << result.successfulAllocations

                  << std::setw(14)
                  << result.failedAllocations

                  << std::setw(16)
                  << (std::to_string(result.utilizationPercent) + "%")

                  << std::setw(16)
                  << result.internalFragmentation

                  << std::setw(16)
                  << result.externalFragmentation

                  << '\n';
    }

    std::cout << std::string(92, '-') << '\n';

    std::cout << "\nBest Strategy : "
              << strategyToString(report.bestStrategy) << '\n';

    std::cout << "Reason        : "
              << report.reason << '\n';

    std::cout << "====================================================\n";
}

} 