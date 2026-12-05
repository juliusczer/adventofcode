#include <iostream>
#include <fstream>

int main() {

    std::string line;
    int knownsCount = 0;
    int totalInstructions = 0;
    bool substringFits = true;
    std::ifstream inputFile("input.txt");

    while(std::getline(inputFile, line)) {
        for (int i = 0; i < (int)line.length(); i++) {
            if (line[i] != '?') {
                knownsCount++;
            }
        }

        if (knownsCount == 1 || knownsCount == 0) {
            totalInstructions++;
        } else {
            for (int j = 1; j <= line.length(); j++) {
                std::string availableSlots(j, '?');
                substringFits = true;

                for (int k = 0; k < line.length() && substringFits; k++) {
                    if (line[k] == '?') {
                        continue;
                    }
                    if (availableSlots[k % j] == '?') {
                        availableSlots[k % j] = line[k];
                    } else if (availableSlots[k % j] != line[k]) {
                        substringFits = false;
                    }
                }

                if (substringFits) {
                    totalInstructions += j;
                    break;
                }
            }
        }

        knownsCount = 0;
    }
    std::cout << totalInstructions << std::endl;
    return 0;
}