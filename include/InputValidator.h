#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace memsim {

class InputValidator {
public:
    static int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
        int value = 0;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                char nextChar = std::cin.peek();
                if (nextChar == '\n' || nextChar == EOF || std::isspace(static_cast<unsigned char>(nextChar))) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    if (value >= minVal && value <= maxVal) {
                        return value;
                    }
                    std::cout << "Invalid input. Please enter a number between "
                              << minVal << " and " << maxVal << ".\n";
                    continue;
                }
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a valid integer.\n";
        }
    }

    static int readPositiveInt(const std::string& prompt) {
        return readIntInRange(prompt, 1, std::numeric_limits<int>::max());
    }

    static std::vector<int> readPartitions() {
        int count = readPositiveInt("Enter number of memory partitions: ");
        std::vector<int> partitions;
        partitions.reserve(static_cast<size_t>(count));

        for (int i = 1; i <= count; ++i) {
            int size = readPositiveInt("Enter size for partition " + std::to_string(i) + ": ");
            partitions.push_back(size);
        }
        return partitions;
    }
};

} // namespace memsim

#endif // INPUT_VALIDATOR_H