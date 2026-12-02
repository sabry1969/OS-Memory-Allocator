#include "Allocator.h"
#include "Metrics.h"
#include <iostream>
#include <vector>

int main() {
    memsim::Allocator allocator;
    int numPartitions = 0;

    std::cout << "=== OS Memory Allocator Simulator ===\n";
    std::cout << "Enter number of memory partitions: ";
    std::cin >> numPartitions;

    std::vector<int> partitions(numPartitions);
    for (int i = 0; i < numPartitions; ++i) {
        std::cout << "Partition " << (i + 1) << " size: ";
        std::cin >> partitions[i];
    }

    allocator.setPartitions(partitions);
    std::cout << "Partitions configured successfully.\n";

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Allocate process\n";
        std::cout << "2. Deallocate process\n";
        std::cout << "3. Reset memory\n";
        std::cout << "4. Show memory blocks\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 1) {
            int pid = 0, size = 0, algoChoice = 1;
            std::cout << "Process ID: ";
            std::cin >> pid;
            std::cout << "Requested size: ";
            std::cin >> size;
            std::cout << "Algorithm (1: First-Fit, 2: Best-Fit, 3: Worst-Fit): ";
            std::cin >> algoChoice;

            memsim::AllocationStrategy strategy = memsim::AllocationStrategy::FirstFit;
            if (algoChoice == 2) {
                strategy = memsim::AllocationStrategy::BestFit;
            } else if (algoChoice == 3) {
                strategy = memsim::AllocationStrategy::WorstFit;
            }

            auto res = allocator.allocate(pid, size, strategy);
            std::cout << res.message << "\n";
        } else if (choice == 2) {
            int pid = 0;
            std::cout << "Process ID to deallocate: ";
            std::cin >> pid;
            auto res = allocator.deallocate(pid);
            std::cout << res.message << "\n";
        } else if (choice == 3) {
            allocator.reset();
            std::cout << "Memory reset.\n";
        } else if (choice == 4) {
            for (const auto& block : allocator.getBlocks()) {
                std::cout << "Block " << block.id << " | Size: " << block.size << " | ";
                if (block.isAllocated) {
                    std::cout << "Allocated to P" << block.processId << " (" << block.requestedSize << ")\n";
                } else {
                    std::cout << "Free\n";
                }
            }
        } else if (choice == 0) {
            std::cout << "Exiting...\n";
        } else {
            std::cout << "Invalid choice.\n";
        }
    }

    return 0;
}