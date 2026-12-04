#include "Allocator.h"
#include "InputValidator.h"
#include "Metrics.h"
#include "Visualizer.h"
#include <iostream>
#include <vector>

using namespace std;
using namespace memsim;

int main() {
    cout << "=== OS Memory Allocator Simulator ===\n";

    vector<int> partitions = InputValidator::readPartitions();
    Allocator allocator(partitions);
    cout << "Partitions configured successfully.\n";

    int algoChoice = InputValidator::readIntInRange(
        "Algorithm (1: First-Fit, 2: Best-Fit, 3: Worst-Fit): ", 1, 3);

    AllocationStrategy strategy = AllocationStrategy::FirstFit;
    if (algoChoice == 2) {
        strategy = AllocationStrategy::BestFit;
    } else if (algoChoice == 3) {
        strategy = AllocationStrategy::WorstFit;
    }

    int successCount = 0;
    int failCount = 0;
    int choice = -1;

    while (choice != 0) {
        cout << "\n--- Menu (" << strategyToString(strategy) << ") ---\n";
        cout << "1. Allocate process\n";
        cout << "2. Deallocate process\n";
        cout << "3. Switch algorithm\n";
        cout << "4. Show memory blocks\n";
        cout << "5. Show metrics\n";
        cout << "6. Compare all 3 algorithms\n";
        cout << "7. Reset memory\n";
        cout << "8. Enter new partitions\n";
        cout << "0. Exit\n";

        choice = InputValidator::readIntInRange("Choice: ", 0, 8);

        if (choice == 1) {
            int pid = InputValidator::readPositiveInt("Process ID: ");
            int size = InputValidator::readPositiveInt("Requested size: ");

            auto res = allocator.allocate(pid, size, strategy);
            cout << res.message << "\n";

            if (res.success) successCount++;
            else failCount++;

            Visualizer::printMemoryTable(allocator.getBlocks());
            Visualizer::printMemoryBarChart(allocator.getBlocks());
        } else if (choice == 2) {
            int pid = InputValidator::readPositiveInt("Process ID to deallocate: ");
            auto res = allocator.deallocate(pid);
            cout << res.message << "\n";

            Visualizer::printMemoryTable(allocator.getBlocks());
            Visualizer::printMemoryBarChart(allocator.getBlocks());
        } else if (choice == 3) {
            algoChoice = InputValidator::readIntInRange(
                "Algorithm (1: First-Fit, 2: Best-Fit, 3: Worst-Fit): ", 1, 3);

            strategy = AllocationStrategy::FirstFit;
            if (algoChoice == 2) strategy = AllocationStrategy::BestFit;
            else if (algoChoice == 3) strategy = AllocationStrategy::WorstFit;

            cout << "Switched to " << strategyToString(strategy) << ".\n";
        } else if (choice == 4) {
            Visualizer::printMemoryTable(allocator.getBlocks());
            Visualizer::printMemoryBarChart(allocator.getBlocks());
        } else if (choice == 5) {
            auto metrics = Metrics::calculate(allocator.getBlocks(), strategy, successCount, failCount);
            Visualizer::printMetrics(metrics);
        } else if (choice == 6) {
            int count = InputValidator::readPositiveInt("Number of processes to compare: ");
            vector<ProcessRequest> requests;

            for (int i = 0; i < count; i++) {
                int pid = InputValidator::readPositiveInt("Process " + to_string(i + 1) + " ID: ");
                int size = InputValidator::readPositiveInt("Process " + to_string(i + 1) + " size: ");
                requests.push_back({pid, size});
            }

            auto report = Metrics::compareAll(partitions, requests);
            Visualizer::printComparisonReport(report);
        } else if (choice == 7) {
            allocator.reset();
            successCount = 0;
            failCount = 0;
            cout << "Memory reset.\n";
        } else if (choice == 8) {
            partitions = InputValidator::readPartitions();
            allocator.setPartitions(partitions);
            successCount = 0;
            failCount = 0;
            cout << "Partitions updated.\n";
        } else if (choice == 0) {
            cout << "Exiting...\n";
        }
    }

    return 0;
}