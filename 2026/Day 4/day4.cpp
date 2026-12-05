#include <iostream>
#include <fstream>

int minInstructions(const std::string& barcode) {
    int knownsCount = 0;
    bool substringFits = true;

    for (int i = 0; i < (int)barcode.length(); i++) {
        if (barcode[i] != '?') {
            knownsCount++;
        }
    }

    if (knownsCount == 1 || knownsCount == 0) {
        return 1;
    }

    for (int j = 1; j <= (int)barcode.length(); j++) {
        std::string availableSlots(j, '?');
        substringFits = true;

        for (int k = 0; k < (int)barcode.length() && substringFits; k++) {
            if (barcode[k] == '?') {
                continue;
            }
            if (availableSlots[k % j] == '?') {
                availableSlots[k % j] = barcode[k];
            } else if (availableSlots[k % j] != barcode[k]) {
                substringFits = false;
            }
        }

        if (substringFits) {
            return j;
        }
    }
    return (int)barcode.length();
}

int main() {

    std::string line;
    std::string fullBarcode;
    long long part1Total = 0;
    std::ifstream inputFile("input.txt");

    while(std::getline(inputFile, line)) {
        part1Total += minInstructions(line);
        fullBarcode += line;
    }

    std::cout << "Part 1: " << part1Total << std::endl;
    std::cout << "Part 2: " << minInstructions(fullBarcode) << std::endl;
    return 0;
}