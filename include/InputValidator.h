#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

namespace memsim {

class InputValidator {
public:
    static int readIntInRange(const string& prompt, int minVal, int maxVal) {
        string line;
        while (true) {
            cout << prompt;
            if (!getline(cin, line)) {
                throw runtime_error("Input stream closed.");
            }

            istringstream iss(line);
            int value = 0;
            char extra = '\0';

            if ((iss >> value) && !(iss >> extra)) {
                if (value >= minVal && value <= maxVal) {
                    return value;
                }
                cout << "Invalid input. Please enter a number between "
                     << minVal << " and " << maxVal << ".\n";
                continue;
            }

            cout << "Invalid input. Please enter a valid integer.\n";
        }
    }

    static int readPositiveInt(const string& prompt) {
        return readIntInRange(prompt, 1, numeric_limits<int>::max());
    }

    static vector<int> readPartitions() {
        int count = readPositiveInt("Enter number of memory partitions: ");
        vector<int> partitions;
        partitions.reserve(static_cast<size_t>(count));

        for (int i = 1; i <= count; ++i) {
            int size = readPositiveInt("Enter size for partition " + to_string(i) + ": ");
            partitions.push_back(size);
        }
        return partitions;
    }
};

} // namespace memsim

#endif // INPUT_VALIDATOR_H