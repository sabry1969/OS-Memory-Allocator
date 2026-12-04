#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <vector>

#include "MemoryBlock.h"
#include "Metrics.h"

using namespace std;

namespace memsim {

class Visualizer {
public:
    static void printMemoryTable(const vector<MemoryBlock>& blocks);
    static void printMemoryBarChart(const vector<MemoryBlock>& blocks);
    static void printMetrics(const SimulationMetrics& metrics);
    static void printComparisonReport(const ComparisonReport& report);
};

} // namespace memsim

#endif // VISUALIZER_H