
#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <vector>

#include "MemoryBlock.h"
#include "Metrics.h"

namespace memsim {

class Visualizer {
public:

    
    static void printMemoryTable(
        const std::vector<MemoryBlock>& blocks
    );

   
    static void printMemoryBarChart(
        const std::vector<MemoryBlock>& blocks
    );

    
    static void printMetrics(
        const SimulationMetrics& metrics
    );

    
    static void printComparisonReport(
        const ComparisonReport& report
    );

};

} 

#endif 
