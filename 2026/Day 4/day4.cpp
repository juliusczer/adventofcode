#include <iostream>
#include <fstream>

/**
 * @brief Returns the minimum number of instructions for repairing 
 * the given broken barcode string
 * 
 * @param barcode broken barcode string to repair
 * @return int 
 */
int minInstructions(const std::string& barcode) {
    int knownsCount = 0;
    bool substringFits = true;

    // Iterate over barcode to find all known characters
    for (int i = 0; i < (int)barcode.length(); i++) {
        if (barcode[i] != '?') {
            knownsCount++;
        }
    }

    // If there is one or zero known characters, the barcode takes one step to repair
    if (knownsCount == 1 || knownsCount == 0) {
        return 1;
    }

    // If there are more known characters, iterate over the barcode to find the smallest repeating 
    // instruction count where no slot needs two different colors.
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

    // Open and read the input file
    std::ifstream inputFile("input.txt");

    while(std::getline(inputFile, line)) {
        part1Total += minInstructions(line); // For part 1, calculate minimum number of instructions for each line in the input file
        fullBarcode += line;                 // For part 2, calculate minimum number of instructions for the entire file as one line
    }

    std::cout << "Part 1: " << part1Total << std::endl;
    std::cout << "Part 2: " << minInstructions(fullBarcode) << std::endl;
    return 0;
}